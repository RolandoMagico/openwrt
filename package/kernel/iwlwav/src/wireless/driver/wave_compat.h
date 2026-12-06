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

/* A helper from the old backports; the kernel has only the flag now. */
#ifndef netdev_set_def_destructor
#define netdev_set_def_destructor(_dev) ((_dev)->needs_free_netdev = true)
#endif

#endif /* __WAVE_COMPAT_H__ */
