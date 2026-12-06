/*
 * AVM-specific core module definitions.
 */
#ifndef __CORE_AVM_H__
#define __CORE_AVM_H__

#ifdef __KERNEL__
#include <linux/types.h>
#else
#include <net/ethernet.h> // ETH_ALEN
#include <net/if.h> // IFNAMSIZ
#include <stdint.h>
#endif

typedef struct avm_vendor_event_stats {
  uint64_t timestamp;

  uint32_t rxc_pct, rxf_pct, txf_pct;
  int32_t nf;
  uint32_t frequency; // in kHz
  uint32_t center_freq; // in kHz
  uint32_t bandwidth; // in kHz
  uint16_t nc;
  uint8_t ps;
} __attribute__ ((packed)) avm_vendor_event_stats_t;

typedef struct avm_vendor_event_bum {
  char ifname[IFNAMSIZ];
  uint8_t bum_flood;
} __attribute__ ((packed)) avm_vendor_event_bum_t;

typedef struct avm_vendor_event_auto_coc {
  uint64_t timestamp;
  uint16_t mode, trigger1, trigger2;
  int32_t effective_rssi, effective_tp;
} __attribute__ ((packed)) avm_vendor_event_auto_coc_t;

typedef struct avm_vendor_event_bcn_rssi {
  uint64_t timestamp;
  uint8_t ap_mac[ETH_ALEN];
  int8_t rssi[4];
  int8_t max_rssi;
} __attribute__ ((packed)) avm_vendor_event_bcn_rssi_t;

typedef struct avm_vendor_event_sta_active {
  uint8_t mac[ETH_ALEN];
  int8_t active;
} __attribute__ ((packed)) avm_vendor_event_sta_active_t;

typedef struct avm_vendor_event_interference {
  uint8_t channel;
} __attribute__ ((packed)) avm_vendor_event_interference_t;

typedef struct avm_vendor_event_sta_rssi {
  uint8_t mac[ETH_ALEN];
  int8_t rssi_dbm;
  int8_t snr_db;
} __attribute__ ((packed)) avm_vendor_event_sta_rssi_t;

#endif // __CORE_AVM_H__
