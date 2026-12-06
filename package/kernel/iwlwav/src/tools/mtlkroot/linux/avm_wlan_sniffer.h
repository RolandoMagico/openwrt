/******************************************************************************

                                Copyright (c) 2018
                                     AVM GmbH

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

******************************************************************************/

#ifndef _AVM_WLAN_SNIFFER_H_
#define _AVM_WLAN_SNIFFER_H_

#include <avm/net_trace/net_trace.h>

#ifndef CONFIG_AVM_NET_TRACE
/*
 * Without AVM's net trace facility there is nothing to capture into.
 * avm_wlan_sniffer.c is not built then, since it BUG()s when it cannot
 * register its capture devices; these stand in for its functions.
 */
static inline void avm_wlan_sniffer_init(void) {}
static inline void avm_wlan_sniffer_deinit(void) {}
static inline int avm_wlan_sniffer_trace_mgnt_filter(const void *buf, const int len) { return 0; }
static inline void avm_wlan_sniffer_trace_mgnt(const u8 *buf, const int len, int dir, int type) {}
static inline struct avm_net_trace_device *avm_wlan_sniffer_register_rtlog(const char *dev_name) { return NULL; }
static inline void avm_wlan_sniffer_deregister_rtlog(struct avm_net_trace_device *ntd) {}
static inline void avm_wlan_sniffer_trace_rtlog(struct avm_net_trace_device *ntd, struct sk_buff *skb) {}
static inline int avm_wlan_sniffer_get_minor(char *dev_name) { return 0; }
#else
void avm_wlan_sniffer_init(void);
void avm_wlan_sniffer_deinit(void);

int avm_wlan_sniffer_trace_mgnt_filter(const void *buf, const int len);
void avm_wlan_sniffer_trace_mgnt(const u8 *buf, const int len, int dir, int type);

struct avm_net_trace_device * avm_wlan_sniffer_register_rtlog(const char *dev_name);
void avm_wlan_sniffer_deregister_rtlog(struct avm_net_trace_device *ntd);
static inline void avm_wlan_sniffer_trace_rtlog(struct avm_net_trace_device *ntd, struct sk_buff *skb) {
	if (ntd) {
		avm_net_trace_func(ntd, skb, AVM_NET_TRACE_COPY_SKB, AVM_NET_TRACE_DIRECTION_HOST);
	}
}

int avm_wlan_sniffer_get_minor(char *dev_name);
#endif /* CONFIG_AVM_NET_TRACE */

#endif
