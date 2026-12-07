/* SPDX-License-Identifier: GPL-2.0-only OR BSD-2-Clause */
/*
 * Glue between the iwlwav driver and an upstream cfg80211/mac80211.
 *
 * The driver was written against the cfg80211/mac80211 of MaxLinear's
 * and AVM's backports, which carry extensions upstream does not have.
 * This header gives the driver one place to ask for what those
 * extensions provided, and says what it gets instead.
 */
#ifndef __WAVE_COMPAT_H__
#define __WAVE_COMPAT_H__

#include <net/mac80211.h>

/*
 * The vendor mac80211 kept its own multi-link state in sta->ml_sta_info.
 * Upstream marks an MLD peer with sta->mlo and then holds the MLD
 * address in sta->addr. WAV600 parts do not do MLO, so this is false
 * in practice.
 */
static inline bool wave_sta_is_mld(const struct ieee80211_sta *sta)
{
	return sta->mlo;
}

static inline const u8 *wave_sta_mld_addr(const struct ieee80211_sta *sta)
{
	return sta->addr;
}

/*
 * The vendor mac80211 exported these two. Upstream has
 * wdev_to_ieee80211_vif() and ieee80211_vif_to_wdev() instead.
 *
 * net_device_to_ieee80211_vif() of the vendor returned the vif of any
 * mac80211 netdev, running or not. wdev_to_ieee80211_vif() returns NULL
 * unless the interface is up and known to the driver. Netdevs that
 * mac80211 does not own, such as the driver's secondary netdevs, have
 * no ieee80211_ptr and give NULL as well.
 */
static inline struct ieee80211_vif *
net_device_to_ieee80211_vif(struct net_device *dev)
{
	if (!dev || !dev->ieee80211_ptr)
		return NULL;

	return wdev_to_ieee80211_vif(dev->ieee80211_ptr);
}

static inline const char *ieee80211_vif_to_name(struct ieee80211_vif *vif)
{
	struct wireless_dev *wdev = ieee80211_vif_to_wdev(vif);

	if (!wdev || !wdev->netdev)
		return NULL;

	return wdev->netdev->name;
}

/*
 * Values of the NSTS field in the first octet of the HE PPE thresholds,
 * named in the vendor ieee80211.h only.
 */
#ifndef IEEE80211_PPE_THRES0_NSTS_1
#define IEEE80211_PPE_THRES0_NSTS_1		0x1
#define IEEE80211_PPE_THRES0_NSTS_3		0x3
#endif

/*
 * The vendor mac80211 and hostapd handed the driver the (re)association
 * request of a station in sta->resp. The driver took three things from
 * it: the 20/40 MHz BSS coexistence element, the operating mode
 * notification, and the AVM vendor element, which tells AVM repeaters
 * that want four-address frames. Upstream has no such field, so the
 * driver goes without; stations still associate.
 */
static inline const u8 *wave_sta_assoc_req(const struct ieee80211_sta *sta)
{
	return NULL;
}

static inline size_t wave_sta_assoc_req_len(const struct ieee80211_sta *sta)
{
	return 0;
}

/*
 * The vendor mac80211 also gave the driver the station's listen interval
 * and the RSSI of its association request. Upstream mac80211 keeps the
 * listen interval in its private sta_info and has no RSSI to offer.
 * The firmware gets the common default of 10 beacon intervals, and an
 * RSSI meaning "not measured", until the next received frame.
 * TODO: pass the real listen interval with a small mac80211 patch.
 */
#define WAVE_DEFAULT_LISTEN_INTERVAL	10

static inline u16 wave_sta_listen_interval(const struct ieee80211_sta *sta)
{
	return WAVE_DEFAULT_LISTEN_INTERVAL;
}

/*
 * More vendor station fields without an upstream counterpart:
 * - ht_cap.tx_BF_cap_info, the transmit beamforming capabilities of the
 *   HT capabilities element. Without it the firmware sees none.
 * - opmode_notif, whether the station announced operating mode
 *   notification support.
 * - vendor_wds, set for AVM repeaters that use four-address frames
 *   (3 for reliable multicast).
 */
static inline u32 wave_sta_ht_tx_bf_cap(const struct ieee80211_sta *sta)
{
	return 0;
}

static inline bool wave_sta_opmode_notif(const struct ieee80211_sta *sta)
{
	return false;
}

static inline int wave_sta_vendor_wds(const struct ieee80211_sta *sta)
{
	return 0;
}

/* The AVM vendor element, from the ieee80211.h of AVM's backports. */
#ifndef WLAN_EID_AVM_VENDOR_VERSION_1
#define WLAN_EID_AVM_VENDOR_VERSION_1			1
#define WLAN_EID_AVM_VENDOR_WDS_CAPABLE_FLAG		0x00000001
#define WLAN_EID_AVM_VENDOR_WDS_R_MC_CAPABLE_FLAG	0x00000002

struct avm_ie {
	u8 oui[3];
	u8 type;
	u8 version;
	u8 sta_type;
	__le32 capabilities;
	u8 tlvs[2];
} __packed;
#endif

/* Wireless extensions key algorithms that AVM's wireless.h added. */
#ifndef IW_ENCODE_ALG_GCMP
#define IW_ENCODE_ALG_GCMP		6
#define IW_ENCODE_ALG_GCMP_256		7
#define IW_ENCODE_ALG_BIP_GMAC_128	8
#define IW_ENCODE_ALG_BIP_GMAC_256	9
#endif

/* The longest CAC (weather radar channels), named in the vendor cfg80211.h. */
#ifndef IEEE80211_DFS_MAX_CAC_TIME_MS
#define IEEE80211_DFS_MAX_CAC_TIME_MS	600000
#endif

/* A helper from the old backports; the kernel has only the flag now. */
#ifndef netdev_set_def_destructor
#define netdev_set_def_destructor(_dev) ((_dev)->needs_free_netdev = true)
#endif

/*
 * MaxLinear's hostapd always brings up a first interface per radio that
 * carries no BSS, and the driver maps it onto the master VAP and keeps
 * that VAP silent: no beacon, and unicast management frames to it are
 * dropped. The firmware relies on that too: a BSS on the master VAP
 * beacons on 2.4 GHz only and gets no authentication response out.
 * With dummy_master=1 (the default) the driver keeps the master VAP as
 * that dummy itself and gives every AP interface a VAP of its own; with
 * dummy_master=0 the first interface lands on the master VAP.
 */
uint32 mtlk_mmb_drv_get_dummy_master(void);
int mtlk_mmb_drv_get_bf_mode_2g(void);
#define wave_vap_is_dummy_master(vap) \
  (mtlk_mmb_drv_get_dummy_master() && mtlk_vap_is_master(vap))

#endif /* __WAVE_COMPAT_H__ */
