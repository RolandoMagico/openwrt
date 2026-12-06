/******************************************************************************

                                Copyright (c) 2018
                                     AVM GmbH

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

******************************************************************************/

#include "mtlkinc.h"
#include <linux/time.h>
#include <linux/string.h>
#include <avm/net_trace/net_trace.h>
#include <linux/ieee80211.h>
#include <linux/if_ether.h>

#include "avm_wlan_sniffer.h"
#include "log_drv.h"
#include "mtlk_rtlog.h"

// Max amount of frames stored in ring buffer
#define SUPPORTED_FRAMES_COUNT 500

struct llc_snap_hdr {
	u8 dsap;
	u8 ssap;
	u8 control;
	u8 oui[3];
	u16 type;
};

static struct avm_net_trace_device avm_wlan_sniffer_mgnt;
static int avm_rtlog_running = 0;

static int eth2wlan_hdr(struct sk_buff *skb, int dir_tx) {

	struct ethhdr eh;
	struct ieee80211_hdr_3addr *wh;

	u16 fake_hdr_size;
	u8 fake_mac[ETH_ALEN] = { 0x00, 0xc0, 0xff, 0xee, 0xba, 0xbe };

	memcpy(&eh, skb->data, sizeof(struct ethhdr));
	fake_hdr_size = sizeof(struct ieee80211_hdr_3addr) - sizeof(struct ethhdr);

	if (htons(eh.h_proto) >= ETH_P_802_3_MIN) {
		fake_hdr_size += sizeof(struct llc_snap_hdr);
	}

	if (skb_headroom(skb) < fake_hdr_size) {
		if(pskb_expand_head(skb, fake_hdr_size, 0, GFP_ATOMIC)) {
			return -ENOMEM;
		}
	}

	wh = (struct ieee80211_hdr_3addr *) skb_push(skb, fake_hdr_size);

	if (htons(eh.h_proto) >= ETH_P_802_3_MIN) {
		struct llc_snap_hdr *llc = (struct llc_snap_hdr *)((u8 *)wh + sizeof(struct ieee80211_hdr_3addr));

		llc->dsap = 0xaa;
		llc->ssap = 0xaa;
		llc->control = 0x3;

		llc->oui[0] = 0x0;
		llc->oui[1] = 0x0;
		llc->oui[2] = 0x0;

		llc->type = eh.h_proto;
	} else {
		return -EPROTONOSUPPORT;
	}

	wh->frame_control = cpu_to_le16(IEEE80211_FTYPE_DATA);
	wh->duration_id = 0;
	wh->seq_ctrl = 0;

	if (dir_tx == 1) {
		wh->frame_control |= cpu_to_le16(IEEE80211_FCTL_FROMDS);
		memcpy(&wh->addr1, eh.h_dest, ETH_ALEN);
		memcpy(&wh->addr2, fake_mac, ETH_ALEN);
		memcpy(&wh->addr3, eh.h_source, ETH_ALEN);
	} else {
		wh->frame_control |= cpu_to_le16(IEEE80211_FCTL_TODS);
		memcpy(&wh->addr1, fake_mac, ETH_ALEN);
		memcpy(&wh->addr2, eh.h_source, ETH_ALEN);
		memcpy(&wh->addr3, eh.h_dest, ETH_ALEN);
	}

	return 0;
}

int avm_wlan_sniffer_trace_mgnt_filter(const void *buf, const int len) {

	const struct ieee80211_hdr *hdr = buf;

	int trace = ieee80211_is_assoc_req(hdr->frame_control) ||
		ieee80211_is_assoc_resp(hdr->frame_control) ||
		ieee80211_is_reassoc_req(hdr->frame_control) ||
		ieee80211_is_reassoc_resp(hdr->frame_control) ||
		ieee80211_is_disassoc(hdr->frame_control) ||
		ieee80211_is_auth(hdr->frame_control) ||
		ieee80211_is_deauth(hdr->frame_control);

	if (ieee80211_is_action(hdr->frame_control)) {
		const struct ieee80211_mgmt *mgnt = buf;
		trace |= (mgnt->u.action.category != WLAN_CATEGORY_HT);
	}

	return trace;
}
EXPORT_SYMBOL(avm_wlan_sniffer_trace_mgnt_filter);

/*
 * buf: pointer to wifi header
 * len: length of the packet
 * dir: 0=incoming 1=outgoing
 * type: 0=wireless 1=eth
 */
void avm_wlan_sniffer_trace_mgnt(const u8 *buf, const int len, int dir, int type) {
	struct sk_buff *skb;
	struct timespec64 tv;

	skb = alloc_skb(len, GFP_ATOMIC);
	if (!skb) {
		return;
	}

	memcpy(skb_put(skb, len), buf, len);

	ktime_get_real_ts64(&tv);
	skb->tstamp = ktime_set(tv.tv_sec, tv.tv_nsec);

	/* eth */
	if (type == 1) {
		/* prepend a fake WLAN header */
		if (0 != eth2wlan_hdr(skb, dir)) {
			kfree_skb(skb);
			return;
		}
	}

	if (avm_net_trace_func(&avm_wlan_sniffer_mgnt, skb, AVM_NET_TRACE_USE_SKB, dir) < 0) {
		kfree_skb(skb);
		return;
	}
}
EXPORT_SYMBOL(avm_wlan_sniffer_trace_mgnt);

void avm_wlan_sniffer_init_mgnt(void) {
	avm_wlan_sniffer_mgnt.minor = AVM_NET_TRACE_ID_WLAN_MGMT_TRACE;
	avm_wlan_sniffer_mgnt.iface = 0;
	avm_wlan_sniffer_mgnt.type = AVM_NET_TRACE_TYPE_WLAN;
	avm_wlan_sniffer_mgnt.pcap_encap = PCAP_ENCAP_IEEE802_11;
	avm_wlan_sniffer_mgnt.pcap_protocol = PCAP_ENCAP_IEEE802_11;
	snprintf(avm_wlan_sniffer_mgnt.name, AVM_NET_TRACE_IFNAMSIZ, "%s", "WLAN Management Traffic");

	if (register_avm_net_trace_device_permanent(&avm_wlan_sniffer_mgnt, SUPPORTED_FRAMES_COUNT) < 0) {
		printk(KERN_ERR "Register net trace debug failed.\n");
		BUG();
	}
}

extern struct net_device *rtlog_netdev;

void avm_wlan_sniffer_rtlog_up(void) {
	int res;

	if (rtlog_netdev == NULL) {
		BUG();
	}

	rtnl_lock();

#if LINUX_VERSION_IS_GEQ(5,0,0)
	res = dev_change_flags(rtlog_netdev, rtlog_netdev->flags | IFF_UP, NULL);
#else
	res = dev_change_flags(rtlog_netdev, rtlog_netdev->flags | IFF_UP);
#endif

	rtnl_unlock();

	if (res < 0) {
		BUG();
	}
}

void avm_wlan_sniffer_rtlog_down(void) {
	int res;

	if (rtlog_netdev == NULL) {
		BUG();
	}

	rtnl_lock();

#if LINUX_VERSION_IS_GEQ(5,0,0)
	res = dev_change_flags(rtlog_netdev, rtlog_netdev->flags & ~IFF_UP, NULL);
#else
	res = dev_change_flags(rtlog_netdev, rtlog_netdev->flags & ~IFF_UP);
#endif

	rtnl_unlock();

	if (res < 0) {
		BUG();
	}
}

static void avm_wlan_sniffer_rtlog_cb_open(struct avm_net_trace_device *ntd) {
	char buf[256];
	uint32 wlan_if = mtlk_rtlog_get_wlanif_from_string(ntd->name);

	if (wlan_if >= 16) {
		pr_err("rtlog open invalid ifname %s!\n", ntd->name);
		return;
	}

	pr_info("%s: wlan%u (0x%02x)\n", __func__, wlan_if, avm_rtlog_running);

	// return if rtlog is running
	if ((avm_rtlog_running & (1 << wlan_if)) == (1 << wlan_if)) {
		pr_err("rtlog open overflow!\n");
		return;
	}

	// bring up rtlog0 interface if no FW log is running
	if (avm_rtlog_running == 0) {
		avm_wlan_sniffer_rtlog_up();
	}

	// set running flag
	avm_rtlog_running |= (1 << wlan_if);

	// start FW log
	snprintf(buf, sizeof(buf),
	         "LogHwModuleFifo wlan%u 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0\n",
	         wlan_if);
	mtlk_log_set_rtlog(buf);

	snprintf(buf, sizeof(buf),
	         "LogAddStream 0 wlan%u 0"
	         " 192.168.178.1 00:00:01:02:03:05 2008 192.168.178.42 00:00:01:02:03:06 2009"
	         " 0 1024 0x800003\n",
	         wlan_if);
	mtlk_log_set_rtlog(buf);
}

static void avm_wlan_sniffer_rtlog_cb_release(struct avm_net_trace_device *ntd) {
	char buf[256];
	uint32 wlan_if = mtlk_rtlog_get_wlanif_from_string(ntd->name);

	if (wlan_if >= 16) {
		pr_err("rtlog release invalid ifname %s!\n", ntd->name);
		return;
	}

	pr_info("%s: wlan%u (0x%02x)\n", __func__, wlan_if, avm_rtlog_running);

	// return if rtlog is not running
	if ((avm_rtlog_running & (1 << wlan_if)) != (1 << wlan_if)) {
		pr_err("rtlog release underflow!\n");
		return;
	}

	// unset running flag
	avm_rtlog_running &= ~(1 << wlan_if);

	// stop FW log
	snprintf(buf, sizeof(buf), "LogRemStream 0 wlan%u 0\n", wlan_if);
	mtlk_log_set_rtlog(buf);

	snprintf(buf, sizeof(buf), "LogRemStream 1 wlan%u 0\n", wlan_if);
	mtlk_log_set_rtlog(buf);

	// bring down rtlog0 interface if no FW log is running
	if (avm_rtlog_running == 0) {
		avm_wlan_sniffer_rtlog_down();
	}
}

static void avm_wlan_sniffer_rtlog_cb(struct avm_net_trace_device *ntd, int event) {
	switch (event) {
		case (AVM_NET_TRACE_STATE_CHG_OPEN):
			avm_wlan_sniffer_rtlog_cb_open(ntd);
			break;
		case (AVM_NET_TRACE_STATE_CHG_RELEASE):
			avm_wlan_sniffer_rtlog_cb_release(ntd);
			break;
		default:
			break;
	}
}

struct avm_net_trace_device * avm_wlan_sniffer_register_rtlog(const char *dev_name) {
	int minor  = 0;
	struct avm_net_trace_device *ntd = NULL;

	if (strncmp("wlan", dev_name, 4) != 0) {
		return NULL;
	}

	minor = AVM_NET_TRACE_ID_BASE_WLAN + 10 + mtlk_rtlog_get_wlanif_from_string((char *)dev_name);

	if (AVM_NET_TRACE_ID_BASE_WLAN > minor || AVM_NET_TRACE_ID_MAX_WLAN < minor) {
		printk(KERN_ERR "Invalid rtlog minor '%s'.\n", dev_name);
		return NULL;
	}

	ntd = kzalloc(sizeof(struct avm_net_trace_device), GFP_KERNEL);
	if (ntd) {
		int ret;

		ntd->minor = minor;
		ntd->iface = 0;
		ntd->type = AVM_NET_TRACE_TYPE_WLAN;
		ntd->pcap_encap = PCAP_ENCAP_ETHER;
		ntd->pcap_protocol = PCAP_ENCAP_ETHER;
		snprintf(ntd->name, AVM_NET_TRACE_IFNAMSIZ, "%s FW Log", dev_name);

		ret = register_avm_net_trace_device(ntd);
		printk(KERN_ERR "Register rtlog net trace device '%s' %s (%s).\n",
		       ntd->name, (ret == 0) ? "successful" : "failed", dev_name);
		if (ret) {
			kfree(ntd);
			ntd = NULL;
		}

		if (register_avm_net_device_state_change_cb(ntd, avm_wlan_sniffer_rtlog_cb) < 0) {
			printk(KERN_ERR "Register rtlog net trace device failed.\n");
			BUG();
		}
	} else {
		printk(KERN_ERR "Alloc rtlog trace device failed for '%s'.\n", dev_name);
	}

	return ntd;
}
EXPORT_SYMBOL(avm_wlan_sniffer_register_rtlog);

void avm_wlan_sniffer_deregister_rtlog(struct avm_net_trace_device *ntd) {
	if (ntd) {
		printk(KERN_ERR "Unregister rtlog net trace device '%s'.\n", ntd->name);
		deregister_avm_net_trace_device(ntd);
	}
}
EXPORT_SYMBOL(avm_wlan_sniffer_deregister_rtlog);

void avm_wlan_sniffer_init(void) {
	avm_wlan_sniffer_init_mgnt();
}

void avm_wlan_sniffer_deinit(void) {
	deregister_avm_net_trace_device(&avm_wlan_sniffer_mgnt);
}

int avm_wlan_sniffer_get_minor(char *dev_name)
{
	int offset;

	if (strcmp("vap0", dev_name) == 0)
		offset = 0;
	else if (strcmp("vap1", dev_name) == 0)
		offset = 1;
	else if (strcmp("guest4", dev_name) == 0)
		offset = 2;
	else if (strcmp("guest5", dev_name) == 0)
		offset = 3;
	else if (strcmp("guest4_owe", dev_name) == 0)
		offset = 4;
	else if (strcmp("guest5_owe", dev_name) == 0)
		offset = 5;
	else
		return 0; /* unknown device */

	return AVM_NET_TRACE_ID_BASE_WLAN + offset;
}
EXPORT_SYMBOL(avm_wlan_sniffer_get_minor);
