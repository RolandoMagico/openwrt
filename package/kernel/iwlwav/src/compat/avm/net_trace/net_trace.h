/* SPDX-License-Identifier: GPL-2.0-only OR BSD-2-Clause */
/*
 * Stand-in for <avm/net_trace/net_trace.h> from the FRITZ!OS kernel.
 *
 * AVM's kernel offers "net trace" devices, through which the FRITZ!Box
 * web interface captures packets. The driver registers one per
 * interface, one for management frames and one per firmware log. No
 * other kernel has that facility, so this header declares what the
 * driver uses and makes every registration fail. The parts that cannot
 * live with a failed registration, in tools/mtlkroot/linux/
 * avm_wlan_sniffer.c, are not built; see avm_wlan_sniffer.h.
 */
#ifndef __COMPAT_AVM_NET_TRACE_H__
#define __COMPAT_AVM_NET_TRACE_H__

#include <linux/errno.h>
#include <linux/skbuff.h>

#define AVM_NET_TRACE_IFNAMSIZ			32

#define AVM_NET_TRACE_ID_BASE_WLAN		64
#define AVM_NET_TRACE_ID_MAX_WLAN		127
#define AVM_NET_TRACE_ID_WLAN_MGMT_TRACE	AVM_NET_TRACE_ID_BASE_WLAN

#define AVM_NET_TRACE_TYPE_WLAN			0

#define AVM_NET_TRACE_DIRECTION_HOST		0
#define AVM_NET_TRACE_DIRECTION_OUTGOING	1

#define AVM_NET_TRACE_USE_SKB			0
#define AVM_NET_TRACE_COPY_SKB			1

#define AVM_NET_TRACE_STATE_CHG_OPEN		0
#define AVM_NET_TRACE_STATE_CHG_RELEASE		1

#define PCAP_ENCAP_ETHER			1
#define PCAP_ENCAP_IEEE802_11			105

struct avm_net_trace_device {
	char name[AVM_NET_TRACE_IFNAMSIZ];
	int minor;
	int iface;
	int type;
	int pcap_encap;
	int pcap_protocol;
	int ant;
};

static inline int
register_avm_net_trace_device(struct avm_net_trace_device *ntd)
{
	return -ENODEV;
}

static inline int
register_avm_net_trace_device_permanent(struct avm_net_trace_device *ntd,
					int frames)
{
	return -ENODEV;
}

static inline void
deregister_avm_net_trace_device(struct avm_net_trace_device *ntd)
{
}

static inline int
register_avm_net_device_state_change_cb(struct avm_net_trace_device *ntd,
	void (*cb)(struct avm_net_trace_device *ntd, int event))
{
	return -ENODEV;
}

/*
 * With AVM_NET_TRACE_USE_SKB the callee takes the skb on success, and
 * the caller frees it on failure. Failing keeps that contract.
 */
static inline int
avm_net_trace_func(struct avm_net_trace_device *ntd, struct sk_buff *skb,
		   int mode, int direction)
{
	return -ENODEV;
}

#endif /* __COMPAT_AVM_NET_TRACE_H__ */
