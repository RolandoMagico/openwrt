/******************************************************************************

         Copyright (c) 2020, MaxLinear, Inc.
         Copyright 2016 - 2020 Intel Corporation
         Copyright 2015 - 2016 Lantiq Beteiligungs-GmbH & Co. KG
         Copyright 2009 - 2014 Lantiq Deutschland GmbH
         Copyright 2007 - 2008 Infineon Technologies AG

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

*******************************************************************************/

/*
 * $Id$
 *
 *
 *
 * Core configuration interface
 *
 */
#ifndef __CORE_CONFIG_H__
#define __CORE_CONFIG_H__

#include "core_cfg_iface.h"

/* Get/set RadioParmDB by vap_handle */
#define WAVE_VAP_RADIO_PDB_GET_INT(vap_handle, id) \
  wave_pdb_get_int(mtlk_vap_get_radio_pdb(vap_handle), id);

#define WAVE_VAP_RADIO_PDB_SET_INT(vap_handle, id, value) \
  wave_pdb_set_int(mtlk_vap_get_radio_pdb(vap_handle), id, value);

int __MTLK_IFUNC core_cfg_get_station (mtlk_handle_t hcore, const void* data, uint32 data_size);
int __MTLK_IFUNC core_cfg_wmm_param_set (mtlk_handle_t hcore, const void* data, uint32 data_size);
int __MTLK_IFUNC core_cfg_set_chan_clpb (mtlk_handle_t hcore, const void* data, uint32 data_size);
int __MTLK_IFUNC finish_and_prevent_fw_set_chan_clpb (mtlk_handle_t hcore, const void* data, uint32 data_size);
int __MTLK_IFUNC core_cfg_request_aid (mtlk_handle_t hcore, const void *data, uint32 data_size);
int __MTLK_IFUNC core_cfg_internal_request_sid (mtlk_core_t *core, IEEE_ADDR *addr, uint16 *p_sid);
int __MTLK_IFUNC core_cfg_remove_aid (mtlk_handle_t hcore, const void *data, uint32 data_size);
int core_cfg_remove_all_sids_if_needed (mtlk_core_t *core);
int core_cfg_ap_disconnect_all (mtlk_handle_t hcore, const void* data, uint32 data_size);
BOOL core_cfg_is_current_channel (mtlk_handle_t hcore, uint32 channel);
int wv_ieee80211_vendor_event_coc(uint8 event_num, struct wireless_dev *wdev, const void * data, int data_len);

#if 1
int wv_ieee80211_vendor_event_bum (uint8 event_num, struct wireless_dev *wdev, const void * data, int data_len);
#endif

BOOL core_cfg_mbss_check_activation_params (struct nic *nic);
int core_cfg_set_mac_addr (mtlk_core_t *nic, const char *mac);
int core_cfg_set_cur_bonding(mtlk_core_t *core, uint8 bonding);
int core_cfg_set_user_bonding(mtlk_core_t *core, uint8 bonding);

uint8 core_cfg_get_network_mode_cur(mtlk_core_t *core);
uint8 core_cfg_get_network_mode_cfg(mtlk_core_t *core);
uint8 core_cfg_get_network_mode(mtlk_core_t *core);
BOOL core_cfg_net_state_is_connected(uint16 net_state);

int __MTLK_IFUNC core_cfg_set_chan (mtlk_core_t *core, const struct mtlk_chan_def *cd, struct set_chan_param_data *cpd);
int core_cfg_send_set_chan(mtlk_core_t *core,
                           const struct mtlk_chan_def *cd, struct set_chan_param_data *cpd);

int core_cfg_set_calibration_mask(mtlk_handle_t hcore, const void* data, uint32 data_size);
int core_cfg_get_calibration_mask(mtlk_handle_t hcore, const void* data, uint32 data_size);
int __MTLK_IFUNC wave_core_set_nfrp_cfg  (mtlk_handle_t hcore, const void *data, uint32 data_size);

int core_cfg_send_set_chan_by_msg(mtlk_txmm_msg_t *man_msg);
int poll_client_req(mtlk_vap_handle_t vap_handle, sta_entry *sta, int *status);

uint32 __MTLK_IFUNC wave_regd_code_to_regd_region(uint32 regd_code);
uint32 __MTLK_IFUNC wave_core_cfg_get_regd_region(mtlk_core_t *core);

uint32 __MTLK_IFUNC core_cfg_get_regd_code(mtlk_core_t *core);
void   __MTLK_IFUNC core_cfg_country_code_get(mtlk_core_t *core, mtlk_country_code_t *country_code);
int    __MTLK_IFUNC core_cfg_country_code_set(mtlk_core_t *core, const mtlk_country_code_t *country_code);
void   __MTLK_IFUNC core_cfg_country_code_set_default(mtlk_core_t* core);
int    __MTLK_IFUNC core_cfg_country_code_set_by_str(mtlk_core_t *core, char *country, int len);
int _core_send_reg_domain_config (mtlk_core_t *core);

void   __MTLK_IFUNC core_cfg_sta_country_code_set_default_on_activate(mtlk_core_t* core);
void   __MTLK_IFUNC core_cfg_sta_country_code_update_on_connect(mtlk_core_t *core, mtlk_country_code_t *country_code);

void core_cfg_set_tx_power_limit(mtlk_core_t *core, unsigned center_freq,
  enum chanWidth width, unsigned cf_primary,
  mtlk_country_code_t req_country_code, int power_level);

int __MTLK_IFUNC core_cfg_wmm_param_set_by_params(mtlk_core_t *master_core, mtlk_core_t *core);
int core_recovery_cfg_wmm_param_set(mtlk_core_t *core);

int __MTLK_IFUNC _mtlk_core_cfg_create_sec_vap(mtlk_handle_t hcore, const void *data, uint32 data_size);

int __MTLK_IFUNC core_cfg_set_four_addr_cfg (mtlk_handle_t hcore, const void *data, uint32 data_size);
int __MTLK_IFUNC core_cfg_get_four_addr_sta_list (mtlk_handle_t hcore, const void* data, uint32 data_size);
void core_cfg_flush_four_addr_list (mtlk_core_t *nic);
BOOL core_cfg_four_addr_entry_exists (mtlk_core_t *nic,
  const IEEE_ADDR *addr);
BOOL core_cfg_four_addr_list_is_empty (mtlk_core_t *nic);

int  __MTLK_IFUNC mtlk_core_cfg_set_cca_threshold (mtlk_handle_t hcore, const void* data, uint32 data_size);
int  __MTLK_IFUNC mtlk_core_cfg_get_cca_threshold (mtlk_handle_t hcore, const void* data, uint32 data_size);
int  __MTLK_IFUNC mtlk_core_cfg_init_cca_threshold (mtlk_core_t *core);
int  __MTLK_IFUNC mtlk_core_cfg_recovery_cca_threshold (mtlk_core_t *core);
int  __MTLK_IFUNC mtlk_core_cfg_send_actual_cca_threshold (mtlk_core_t *core);

int  mtlk_core_cfg_init_cca_adapt(mtlk_core_t *core);
int  mtlk_core_cfg_read_cca_threshold(mtlk_core_t *core, iwpriv_cca_th_t *cca_th_params);
int  __MTLK_IFUNC mtlk_core_cfg_set_cca_intervals (mtlk_handle_t hcore, const void* data, uint32 data_size);
int  __MTLK_IFUNC mtlk_core_cfg_get_cca_intervals (mtlk_handle_t hcore, const void* data, uint32 data_size);
int  mtlk_core_cfg_recovery_cca_adapt(mtlk_core_t *core);
int  mtlk_core_cfg_init_cca_adapt(mtlk_core_t *core);
int  mtlk_core_cfg_send_cca_threshold_req(mtlk_core_t *core, iwpriv_cca_th_t *cca_th_params);
int  __MTLK_IFUNC mtlk_core_cfg_send_cca_thresholds(mtlk_handle_t core_object, const void *payload, uint32 size);

int  __MTLK_IFUNC mtlk_core_cfg_set_radar_rssi_threshold (mtlk_handle_t hcore, const void* data, uint32 data_size);
int  __MTLK_IFUNC mtlk_core_cfg_get_radar_rssi_threshold (mtlk_handle_t hcore, const void* data, uint32 data_size);
int  __MTLK_IFUNC mtlk_core_cfg_recovery_radar_rssi_threshold (mtlk_core_t *core);

int  __MTLK_IFUNC mtlk_core_cfg_set_fils_beacon_flag (mtlk_handle_t hcore, const void* data, uint32 data_size);
int  __MTLK_IFUNC mtlk_core_cfg_get_fils_beacon_flag (mtlk_handle_t hcore, const void* data, uint32 data_size);

int  mtlk_core_cfg_send_active_ant_mask (mtlk_core_t *core, uint32 mask);
int  mtlk_core_cfg_get_active_ant_mask (mtlk_core_t *core, uint32 *mask);

int __MTLK_IFUNC mtlk_core_cfg_set_static_plan (mtlk_handle_t hcore, const void *data, uint32 data_size);

int __MTLK_IFUNC mtlk_core_send_ssb_mode (mtlk_core_t *core, const mtlk_ssb_mode_cfg_t *ssb_mode_cfg);
void __MTLK_IFUNC mtlk_core_read_ssb_mode (mtlk_core_t *core, mtlk_ssb_mode_cfg_t *ssb_mode_cfg, uint32 *data_size);
int __MTLK_IFUNC mtlk_core_set_ssb_mode (mtlk_handle_t hcore, const void *data, uint32 data_size);
int __MTLK_IFUNC mtlk_core_get_ssb_mode (mtlk_handle_t hcore, const void *data, uint32 data_size);
int __MTLK_IFUNC mtlk_core_cfg_set_atf_quotas (mtlk_handle_t hcore, const void *data, uint32 data_size);

void __MTLK_IFUNC core_cfg_change_chan_width_if_coex_en (mtlk_core_t *core, struct mtlk_chan_def *ccd);
int __MTLK_IFUNC mtlk_core_set_coex_cfg (mtlk_handle_t hcore, const void *data, uint32 data_size);
int __MTLK_IFUNC mtlk_core_get_coex_cfg (mtlk_handle_t hcore, const void *data, uint32 data_size);
int __MTLK_IFUNC mtlk_core_send_coex_config_req (mtlk_core_t *core, uint8 coex_mode, uint32 active_time, uint8 inactive_time, uint8 cts2self_active);

int __MTLK_IFUNC mtlk_core_cfg_set_mcast_range (mtlk_handle_t hcore, const void* data, uint32 data_size);
int __MTLK_IFUNC mtlk_core_cfg_get_mcast_range_list_ipv4 (mtlk_handle_t hcore, const void* data, uint32 data_size);
int __MTLK_IFUNC mtlk_core_cfg_get_mcast_range_list_ipv6 (mtlk_handle_t hcore, const void* data, uint32 data_size);
int __MTLK_IFUNC mtlk_core_cfg_set_forward_unknown_mcast_flag (mtlk_handle_t hcore, const void* data, uint32 data_size);
int __MTLK_IFUNC mtlk_core_cfg_get_forward_unknown_mcast_flag (mtlk_handle_t hcore, const void* data, uint32 data_size);

int __MTLK_IFUNC mtlk_core_get_unconnected_station (mtlk_handle_t hcore, const void* data, uint32 data_size);
int __MTLK_IFUNC mtlk_core_cfg_set_max_mpdu_length (mtlk_handle_t hcore, const void *data, uint32 data_size);
int __MTLK_IFUNC mtlk_core_cfg_get_max_mpdu_length (mtlk_handle_t hcore, const void *data, uint32 data_size);
mtlk_error_t __MTLK_IFUNC wave_core_cfg_set_ap_retry_limit (mtlk_handle_t hcore, const void *data, uint32 data_size);
mtlk_error_t __MTLK_IFUNC wave_core_cfg_get_ap_retry_limit (mtlk_handle_t hcore, const void *data, uint32 data_size);
mtlk_error_t __MTLK_IFUNC wave_core_cfg_set_ap_exce_retry_limit (mtlk_handle_t hcore, const void *data, uint32 data_size);
mtlk_error_t __MTLK_IFUNC wave_core_cfg_get_ap_exce_retry_limit (mtlk_handle_t hcore, const void *data, uint32 data_size);
mtlk_error_t __MTLK_IFUNC wave_core_cfg_receive_retry_limit (mtlk_core_t *core, wave_retry_limit_cfg_t *retry_limit_cfg);
mtlk_error_t __MTLK_IFUNC wave_core_cfg_send_retry_limit (mtlk_core_t *core, wave_retry_limit_cfg_t *retry_limit_cfg);
int __MTLK_IFUNC mtlk_core_cfg_send_max_mpdu_length (mtlk_core_t *core, const uint32 max_mpdu_length);
uint32 __MTLK_IFUNC mtlk_core_cfg_read_max_mpdu_length (mtlk_core_t *core);
mtlk_error_t __MTLK_IFUNC wave_core_cfg_get_20mhz_tx_power (mtlk_handle_t hcore, const void *data, uint32 data_size);

int __MTLK_IFUNC mtlk_core_cfg_set_wds_wep_enc_cfg (mtlk_handle_t hcore, const void* data, uint32 data_size);

int __MTLK_IFUNC mtlk_core_cfg_set_operating_mode (mtlk_handle_t hcore, const void* data, uint32 data_size);
BOOL __MTLK_IFUNC core_cfg_channels_overlap (struct mtlk_chan_def *chandef1, struct mtlk_chan_def *chandef2);

int __MTLK_IFUNC mtlk_core_cfg_set_wds_wpa_entry (mtlk_handle_t hcore, const void* data, uint32 data_size);
void __MTLK_IFUNC mtlk_core_cfg_flush_wds_wpa_list (mtlk_core_t *nic);
BOOL __MTLK_IFUNC mtlk_core_cfg_wds_wpa_entry_exists (mtlk_core_t *nic, const IEEE_ADDR *addr);

void __MTLK_IFUNC mtlk_core_cfg_get_pd_threshold (mtlk_core_t *core, UMI_SET_PD_THRESH *pd_thresh);
int __MTLK_IFUNC mtlk_core_cfg_send_pd_threshold (mtlk_core_t *core, const UMI_SET_PD_THRESH *pd_thresh);
void __MTLK_IFUNC mtlk_core_cfg_get_restricted_ac_mode (mtlk_core_t *core, UMI_SET_RESTRICTED_AC *restricted_ac_mode);
int __MTLK_IFUNC mtlk_core_cfg_send_restricted_ac_mode (mtlk_core_t *core, const UMI_SET_RESTRICTED_AC *restricted_ac_mode);
int __MTLK_IFUNC mtlk_core_cfg_set_restricted_ac_mode_cfg (mtlk_handle_t hcore, const void *data, uint32 data_size);
int __MTLK_IFUNC mtlk_core_cfg_get_restricted_ac_mode_cfg (mtlk_handle_t hcore, const void *data, uint32 data_size);

int __MTLK_IFUNC mtlk_core_receive_coex_config (mtlk_core_t *core, mtlk_coex_data_t *coex_data_cfg);
int __MTLK_IFUNC mtlk_core_set_mu_operation (mtlk_core_t *core, uint8 mu_operation);
int __MTLK_IFUNC mtlk_core_receive_mu_operation (mtlk_core_t *core, BOOL *mu_operation);
int __MTLK_IFUNC mtlk_core_set_rts_mode (mtlk_core_t *core, uint8 dynamic_bw, uint8 static_bw);
int __MTLK_IFUNC mtlk_core_receive_rts_mode (mtlk_core_t *core, mtlk_core_rts_mode_t *rts_params);
int __MTLK_IFUNC mtlk_core_set_reliable_multicast (mtlk_core_t *core, uint8 flag);
int __MTLK_IFUNC mtlk_core_receive_reliable_multicast (mtlk_core_t *core, uint8 *flag);
int __MTLK_IFUNC mtlk_core_get_reliable_multicast (mtlk_core_t *core, uint8 *flag);
int __MTLK_IFUNC mtlk_core_set_rx_duty_cycle (mtlk_core_t *core, const mtlk_rx_duty_cycle_cfg_t *rx_duty_cycle_cfg);
int __MTLK_IFUNC mtlk_core_cfg_set_rx_duty_cycle (mtlk_handle_t hcore, const void* data, uint32 data_size);
int __MTLK_IFUNC mtlk_core_cfg_get_rx_duty_cycle (mtlk_handle_t hcore, const void* data, uint32 data_size);
int __MTLK_IFUNC mtlk_core_set_rx_threshold (mtlk_core_t *core, const mtlk_rx_th_cfg_t *rx_th_cfg);
int __MTLK_IFUNC mtlk_core_cfg_set_rx_threshold (mtlk_handle_t hcore, const void* data, uint32 data_size);
int __MTLK_IFUNC mtlk_core_cfg_get_rx_threshold (mtlk_handle_t hcore, const void* data, uint32 data_size);
mtlk_error_t __MTLK_IFUNC wave_core_cfg_receive_txop_params(mtlk_core_t *core, UMI_SET_TXOP_CONFIG *txop_params);
mtlk_error_t __MTLK_IFUNC wave_core_cfg_send_txop_params(mtlk_core_t *core, const UMI_SET_TXOP_CONFIG *txop_params);
mtlk_error_t __MTLK_IFUNC wave_core_cfg_get_txop_params(mtlk_core_t *core, UMI_SET_TXOP_CONFIG *txop_params);
mtlk_error_t __MTLK_IFUNC wave_core_cfg_send_and_store_txop_params(mtlk_core_t *core, const UMI_SET_TXOP_CONFIG *txop_params);
int __MTLK_IFUNC mtlk_core_set_admission_capacity (mtlk_core_t *core, uint32 value);
int __MTLK_IFUNC mtlk_core_receive_admission_capacity (mtlk_core_t *core, uint32 *value);
int __MTLK_IFUNC mtlk_core_cfg_send_fast_drop (mtlk_core_t *core, uint8 fast_drop);
int __MTLK_IFUNC mtlk_core_cfg_set_fast_drop (mtlk_core_t *core, uint8 fast_drop);
int __MTLK_IFUNC mtlk_core_receive_fast_drop (mtlk_core_t *core, uint8 *fast_drop);
int __MTLK_IFUNC mtlk_core_coc_set_erp_mode (mtlk_handle_t hcore, const void* data, uint32 data_size);
int __MTLK_IFUNC mtlk_core_coc_get_erp_mode (mtlk_handle_t hcore, const void* data, uint32 data_size);

int __MTLK_IFUNC wave_core_get_pvt_sensor(mtlk_handle_t hcore, const void *data, uint32 data_size);

int __MTLK_IFUNC mtlk_core_cfg_set_ssid (mtlk_core_t *core, const u8 *ssid, u8 ssid_len);

int __MTLK_IFUNC mtlk_core_get_tpc_cfg (mtlk_handle_t hcore, const void* data, uint32 data_size);
int __MTLK_IFUNC mtlk_core_set_tpc_cfg (mtlk_handle_t hcore, const void* data, uint32 data_size);
int __MTLK_IFUNC mtlk_reload_tpc_wrapper (struct nic *nic, uint32 channel, psdb_pw_limits_t *pwl);
int __MTLK_IFUNC wave_core_cfg_get_rts_rate (mtlk_handle_t hcore, const void* data, uint32 data_size);
int __MTLK_IFUNC wave_core_cfg_set_rts_rate (mtlk_handle_t hcore, const void* data, uint32 data_size);
int __MTLK_IFUNC wave_core_cfg_get_stations_stats_enabled (mtlk_handle_t hcore, const void* data, uint32 data_size);
int __MTLK_IFUNC wave_core_cfg_set_stations_stats_enabled (mtlk_handle_t hcore, const void* data, uint32 data_size);

int __MTLK_IFUNC wave_core_cfg_recover_cutoff_point (mtlk_core_t *core);

int __MTLK_IFUNC _wave_core_cfg_set_rts_threshold (mtlk_core_t *core, uint32 rts_threshold);
int __MTLK_IFUNC _wave_core_cfg_get_rts_threshold (mtlk_core_t *core, uint32 *rts_threshold);
int __MTLK_IFUNC _wave_core_cfg_receive_rts_threshold (mtlk_core_t *core, uint32 *rts_threshold);
int __MTLK_IFUNC wave_core_set_rts_threshold (mtlk_handle_t hcore, const void* data, uint32 data_size);
int __MTLK_IFUNC wave_core_get_rts_threshold (mtlk_handle_t hcore, const void* data, uint32 data_size);
int __MTLK_IFUNC wave_core_cfg_recover_rts_threshold (mtlk_core_t *core);

unsigned int __MTLK_IFUNC wave_core_cfg_get_nof_channels (mtlk_hw_band_e  hw_band);

/* These 6 functions are required for further Recovery integration of Dynamic MU API */
int __MTLK_IFUNC wave_core_cfg_send_dynamic_mu_type(mtlk_core_t *core, const UMI_DYNAMIC_MU_TYPE *dynamic_mu_type);
int __MTLK_IFUNC wave_core_cfg_send_he_mu_fixed_parameters(mtlk_core_t *core, const UMI_HE_MU_FIXED_PARAMTERS *he_mu_fixed_parameters);
int __MTLK_IFUNC wave_core_cfg_send_he_mu_duration(mtlk_core_t *core, const UMI_HE_MU_DURATION *he_mu_duration);
mtlk_error_t __MTLK_IFUNC wave_core_cfg_get_dynamic_mu_type(mtlk_core_t *core, UMI_DYNAMIC_MU_TYPE *dynamic_mu_type);
void __MTLK_IFUNC wave_core_cfg_get_he_mu_fixed_parameters(mtlk_core_t *core, UMI_HE_MU_FIXED_PARAMTERS *he_mu_fixed_parameters);
void __MTLK_IFUNC wave_core_cfg_get_he_mu_duration(mtlk_core_t *core, UMI_HE_MU_DURATION *he_mu_duration);
mtlk_error_t __MTLK_IFUNC wave_core_recover_dynamic_mu_type (mtlk_core_t *core);
int __MTLK_IFUNC wave_core_cfg_set_dynamic_mu_cfg(mtlk_handle_t hcore, const void *data, uint32 data_size);
int __MTLK_IFUNC wave_core_cfg_get_dynamic_mu_cfg(mtlk_handle_t hcore, const void *data, uint32 data_size);
int __MTLK_IFUNC wave_core_cfg_get_twt_params(mtlk_handle_t hcore, const void *data, uint32 data_size);
int __MTLK_IFUNC wave_core_cfg_get_ax_defaults (mtlk_handle_t hcore, const void *data, uint32 data_size);
int __MTLK_IFUNC mtlk_core_cfg_update_antenna_mask (mtlk_core_t *core, uint8 ant_mask, BOOL update_coc_masks);
int __MTLK_IFUNC wave_core_set_zwdfs_antenna_enabled (mtlk_handle_t hcore, const void *data, uint32 data_size);
int __MTLK_IFUNC wave_core_get_zwdfs_antenna_enabled (mtlk_handle_t hcore, const void* data, uint32 data_size);
int __MTLK_IFUNC wave_core_set_zwdfs_card_antennas_config (mtlk_handle_t hcore, const void *data, uint32 data_size);
int __MTLK_IFUNC mtlk_core_get_amsdu_num (mtlk_handle_t hcore, const void* data, uint32 data_size);

int __MTLK_IFUNC wave_core_cfg_set_etsi_ppdu_duration_limits (mtlk_handle_t hcore, const void *data, uint32 data_size);
int __MTLK_IFUNC wave_core_cfg_get_etsi_ppdu_duration_limits (mtlk_handle_t hcore, const void *data, uint32 data_size);
int __MTLK_IFUNC wave_core_set_cts_to_self_to(mtlk_handle_t hcore, const void *data, uint32 data_size);
int __MTLK_IFUNC wave_core_get_cts_to_self_to(mtlk_handle_t hcore, const void *data, uint32 data_size);

mtlk_error_t __MTLK_IFUNC wave_core_set_tx_ampdu_density(mtlk_handle_t hcore, const void *data, uint32 data_size);
int __MTLK_IFUNC wave_core_get_tx_ampdu_density(mtlk_handle_t hcore, const void *data, uint32 data_size);

mtlk_error_t __MTLK_IFUNC wave_core_cfg_prepare_cac_start (mtlk_handle_t hcore, const void *data, uint32 data_size);
mtlk_error_t __MTLK_IFUNC wave_core_cfg_notify_cac_finished (mtlk_handle_t hcore, const void *data, uint32 data_size);
int __MTLK_IFUNC wave_core_store_fils_discovery_frame(mtlk_handle_t hcore, const void* data, uint32 data_size);

int __MTLK_IFUNC wave_core_set_initial_data      (mtlk_handle_t hcore, const void *data, uint32 data_size);
int __MTLK_IFUNC wave_core_get_he_operation      (mtlk_handle_t hcore, const void* data, uint32 data_size);
int __MTLK_IFUNC wave_core_set_he_non_advertised (mtlk_handle_t hcore, const void *data, uint32 data_size);
int __MTLK_IFUNC wave_core_get_he_non_advertised (mtlk_handle_t hcore, const void *data, uint32 data_size);
int __MTLK_IFUNC wave_core_set_he_debug_data     (mtlk_handle_t hcore, const void *data, uint32 data_size);
int __MTLK_IFUNC wave_core_cfg_set_cca_preamble_puncture_override (mtlk_handle_t hcore, const void* data, uint32 data_size);
int __MTLK_IFUNC wave_core_cfg_get_cca_preamble_puncture_override (mtlk_handle_t hcore, const void* data, uint32 data_size);
int __MTLK_IFUNC wave_core_cfg_send_cca_preamble_puncture_override(mtlk_core_t *core, const UMI_PREAMBLE_PUNCT_CCA_OVERRIDE *req);
int __MTLK_IFUNC _mtlk_core_emulate_interferer (mtlk_handle_t hcore, const void* data, uint32 data_size);
int __MTLK_IFUNC _handle_fw_interference_ind (mtlk_handle_t core_object, const void *data, uint32 data_size);

#if 1
int __MTLK_IFUNC _mtlk_core_avm_emulate_interferer (mtlk_handle_t hcore, const void* data, uint32 data_size);
int __MTLK_IFUNC _avm_handle_fw_interference_ind (mtlk_handle_t core_object, const void *data, uint32 data_size);
#endif
int __MTLK_IFUNC mtlk_core_cfg_send_slow_probing_mask (mtlk_core_t *core, uint32 mask);
int __MTLK_IFUNC mtlk_core_receive_slow_probing_mask  (mtlk_core_t *core, uint32 *mask);
mtlk_error_t __MTLK_IFUNC wave_core_tx_twt_teardown   (mtlk_handle_t hcore, const void* data, uint32 data_size);
int __MTLK_IFUNC mtlk_core_set_fixed_ltf_and_gi       (mtlk_handle_t hcore, const void *data, uint32 data_size);
int __MTLK_IFUNC mtlk_core_get_fixed_ltf_and_gi       (mtlk_handle_t hcore, const void *data, uint32 data_size);
void __MTLK_IFUNC mtlk_core_cfg_get_fixed_ltf_and_gi  (mtlk_core_t *core, UMI_FIXED_LTF_AND_GI_REQ *fixed_ltf_and_gi);

mtlk_error_t __MTLK_IFUNC
wave_core_cfg_send_whm_cfg (mtlk_core_t *core, BOOL whm_enable, BOOL whm_fw_warn, BOOL whm_phy_warn);
mtlk_error_t __MTLK_IFUNC
wave_core_cfg_send_whm_hw_logger_cfg (mtlk_handle_t core_object, const void *data, uint32 data_size);
int __MTLK_IFUNC
wave_core_fw_warning_detection_ind_handle (mtlk_handle_t core_object, const void *data, uint32 data_size);
mtlk_error_t __MTLK_IFUNC wave_hw_copy_fw_trace_buffers (mtlk_hw_t *hw);
mtlk_error_t __MTLK_IFUNC wave_core_set_whm_reset (mtlk_handle_t hcore, const void *data, uint32 data_size);
mtlk_error_t __MTLK_IFUNC wave_core_set_whm_config (mtlk_handle_t hcore, const void *data, uint32 data_size);
mtlk_error_t __MTLK_IFUNC wave_core_set_whm_trigger (mtlk_handle_t hcore, const void *data, uint32 data_size);
mtlk_error_t wave_core_recover_whm (mtlk_core_t *core);
int __MTLK_IFUNC wave_core_set_softblocklist_entry (mtlk_handle_t hcore, const void* data, uint32 data_size);
int __MTLK_IFUNC wave_core_set_blacklist_entry (mtlk_core_t *core, struct intel_vendor_blacklist_cfg *blacklist_cfg);
int __MTLK_IFUNC wave_core_clpb_set_blacklist_entry (mtlk_handle_t hcore, const void* data, uint32 data_size);
int __MTLK_IFUNC wave_core_add_blacklist_addr_entry (mtlk_core_t *nic, struct intel_vendor_blacklist_cfg *addr, ieee_addr_list_t *list, char *name);
BOOL __MTLK_IFUNC wave_core_blacklist_frame_drop (mtlk_core_t *nic, const IEEE_ADDR *addr, unsigned subtype, int8 rx_snr_db, BOOL isbroadcast);
int __MTLK_IFUNC wave_core_mngmnt_softblock_notify (mtlk_core_t *nic, const IEEE_ADDR *addr,
      ieee_addr_list_t *list, char *name, int8 rx_snr_db, BOOL isbroadcast,
      struct intel_vendor_event_msg_drop *prb_req_drop);
int __MTLK_IFUNC wave_core_send_softblock_msg_drop (mtlk_vap_handle_t vap_handle, void *data, int data_len);
int __MTLK_IFUNC wave_core_set_recovery_cfg (mtlk_handle_t hcore, const void *data, uint32 data_size);
int __MTLK_IFUNC wave_core_get_recovery_cfg (mtlk_handle_t hcore, const void *data, uint32 data_size);
int __MTLK_IFUNC wave_core_get_recovery_stats (mtlk_handle_t hcore, const void *data, uint32 data_size);
mtlk_error_t __MTLK_IFUNC wave_core_cfg_send_exce_retry_limit (mtlk_core_t *core, uint8 exce_retry_limit);
#ifdef MTLK_WAVE_700
mtlk_error_t __MTLK_IFUNC wave_core_set_eht_debug_data (mtlk_handle_t hcore, const void *data, uint32 data_size);
mtlk_error_t __MTLK_IFUNC wave_core_set_eht_operation (mtlk_handle_t hcore, const void *data, uint32 data_size);
mtlk_error_t __MTLK_IFUNC wave_core_get_eht_operation (mtlk_handle_t hcore, const void *data, uint32 data_size);
mtlk_error_t __MTLK_IFUNC wave_core_set_eht_non_advertised (mtlk_handle_t hcore, const void *data, uint32 data_size);
mtlk_error_t __MTLK_IFUNC wave_core_get_eht_non_advertised (mtlk_handle_t hcore, const void *data, uint32 data_size);
#endif

mtlk_error_t __MTLK_IFUNC wave_core_set_fixed_rate_thermal (mtlk_handle_t hcore, const void *data, uint32 data_size);
mtlk_error_t __MTLK_IFUNC wave_core_get_fixed_rate_thermal (mtlk_handle_t hcore, const void *data, uint32 data_size);
mtlk_error_t __MTLK_IFUNC
wave_core_cfg_send_and_store_fixed_rate_thermal_cfg (mtlk_core_t *core, wave_thermal_cfg_t *rate_thermal_params);

enum {
  DRV_SOFTBLOCK_ACCEPT = 0,
  DRV_SOFTBLOCK_DROP = 1,
  DRV_SOFTBLOCK_ALLOW = 2,
  DRV_MULTI_AP_BLACKLIST_FOUND = 3
};

mtlk_error_t _wave_core_recover_whm (mtlk_core_t *core);
mtlk_error_t __MTLK_IFUNC wave_core_get_connection_alive (mtlk_handle_t hcore, const void* data, uint32 data_size);

mtlk_error_t __MTLK_IFUNC wave_core_set_mgmt_frame_pwr_ctrl (mtlk_handle_t hcore, const void* data, uint32 data_size);
mtlk_error_t __MTLK_IFUNC wave_core_cfg_recover_mgmt_frame_pwr_ctrl (mtlk_core_t *core);
mtlk_error_t __MTLK_IFUNC wave_core_get_mgmt_frame_pwr_ctrl (mtlk_handle_t hcore, const void* data, uint32 data_size);
mtlk_error_t __MTLK_IFUNC wave_core_cfg_set_rssi_ignore_probe_request (mtlk_handle_t hcore, const void *data, uint32 data_size);
mtlk_error_t __MTLK_IFUNC mtlk_core_get_sta_discnt_whm_warn (mtlk_handle_t hcore, const void* data, uint32 data_size);
mtlk_error_t __MTLK_IFUNC wave_core_sta_discnt_whm_trigger (mtlk_handle_t hcore, const void* data, uint32 data_size);
mtlk_error_t __MTLK_IFUNC
wave_core_handle_sta_excessive_retries (mtlk_handle_t core_object, const void *payload, uint32 size);

mtlk_error_t __MTLK_IFUNC wave_core_set_csi_enable (mtlk_handle_t hcore, const void* data, uint32 data_size);
mtlk_error_t __MTLK_IFUNC wave_core_set_csi_send_qos_null (mtlk_handle_t hcore, const void* data, uint32 data_size);
mtlk_error_t __MTLK_IFUNC wave_core_set_csi_auto_rate (mtlk_handle_t hcore, const void* data, uint32 data_size);
mtlk_error_t __MTLK_IFUNC wave_core_get_csi_enable (mtlk_handle_t hcore, const void *data, uint32 data_size);
mtlk_error_t __MTLK_IFUNC wave_core_get_csi_auto_rate (mtlk_handle_t hcore, const void *data, uint32 data_size);
void __MTLK_IFUNC wave_core_handle_csi (mtlk_core_t *nic, uint8 *csi_data, uint32 data_len);
void __MTLK_IFUNC wave_sta_get_csi_stats (mtlk_core_t *core, sta_entry* sta, wifi_csi_driver_data_t *csi_stats);

mtlk_error_t __MTLK_IFUNC wave_core_set_allow_3addr_mcast (mtlk_handle_t hcore, const void* data, uint32 data_size);
mtlk_error_t __MTLK_IFUNC wave_core_get_allow_3addr_mcast (mtlk_handle_t hcore, const void* data, uint32 data_size);

int __MTLK_IFUNC mtlk_core_get_tx_rx_warn(mtlk_handle_t hcore, const void* data, uint32 data_size);
int __MTLK_IFUNC wave_core_steer_sta (mtlk_handle_t hcore, const void* data, uint32 data_size);
void __MTLK_IFUNC wave_update_psd_paramdb (mtlk_core_t *core, u8 bss_flags);
mtlk_error_t __MTLK_IFUNC wave_nl_send_msg(const uint8 event_id, struct wireless_dev *wdev, const void *data, size_t data_len);

mtlk_error_t __MTLK_IFUNC wave_core_handle_color_change_event (mtlk_handle_t core_object, const void *payload, uint32 size);
mtlk_error_t __MTLK_IFUNC wave_core_bss_color_start_cca (mtlk_core_t *core, uint8 bss_color, uint32 switch_time, uint32 he_oper_offs);
mtlk_error_t __MTLK_IFUNC wave_core_send_abort_cca (mtlk_core_t *core);
#ifdef UNUSED_CODE
mtlk_error_t __MTLK_IFUNC wave_core_abort_cca (mtlk_handle_t hcore, const void* data, uint32 data_size);
#endif /* UNUSED_CODE */
mtlk_error_t __MTLK_IFUNC wave_core_change_role (mtlk_handle_t hcore, const void* data, uint32 data_size);
mtlk_error_t __MTLK_IFUNC wave_core_get_prop_phy_cap (mtlk_handle_t hcore, const void* data, uint32 data_size);

mtlk_error_t __MTLK_IFUNC wave_core_get_csi_capability (mtlk_handle_t hcore, const void* data, uint32 data_size);
mtlk_error_t __MTLK_IFUNC wave_core_set_acl (mtlk_handle_t hcore, const void* data, uint32 data_size);
mtlk_error_t __MTLK_IFUNC wave_core_get_acl (mtlk_handle_t hcore, const void* data, uint32 data_size);
mtlk_error_t __MTLK_IFUNC wave_core_set_and_store_mu_group_cfg_params (mtlk_core_t *core, mtlk_mu_group_config_params_t *mu_group_cfg);
mtlk_error_t __MTLK_IFUNC wave_core_get_mu_group_cfg_params (mtlk_handle_t hcore, const void* data, uint32 data_size);
mtlk_error_t __MTLK_IFUNC wave_core_recover_mu_group_params (mtlk_core_t *core);


#ifdef MTLK_WAVE_700
mtlk_error_t __MTLK_IFUNC wave_core_setup_ap_mld (mtlk_handle_t hcore, const void* data, uint32 data_size);
mtlk_error_t __MTLK_IFUNC wave_core_set_ap_mld_info (mtlk_handle_t hcore, const void* data, uint32 data_size);
int __MTLK_IFUNC wave_core_req_ml_sid (mtlk_handle_t hcore, const void *data, uint32 data_size);
int __MTLK_IFUNC wave_core_set_ml_sid (mtlk_handle_t hcore, const void *data, uint32 data_size);
int __MTLK_IFUNC wave_core_ml_sta_add (mtlk_handle_t hcore, const void *data, uint32 data_size);
int __MTLK_IFUNC wave_core_ml_set_main_vapid (mtlk_handle_t hcore, const void *data, uint32 data_size);
int __MTLK_IFUNC wave_core_remove_mld (mtlk_handle_t hcore, const void *data, uint32 data_size);
int __MTLK_IFUNC wave_core_remove_sta_mld (mtlk_handle_t hcore, const void *data, uint32 data_size);
int __MTLK_IFUNC wave_core_set_ml_link (mtlk_handle_t hcore, const void* data, uint32 data_size);
int __MTLK_IFUNC wave_core_get_ml_linkid (mtlk_handle_t hcore, const void* data, uint32 data_size);
mtlk_error_t wave_core_get_ml_link (struct wiphy *wiphy, struct net_device *ndev, const uint8 *ml_aid);
int __MTLK_IFUNC wave_core_set_ml_critical_update(mtlk_handle_t hcore, const void* data, uint32 data_size);
mtlk_error_t __MTLK_IFUNC
wave_core_handle_ml_chan_switch_done_event (mtlk_handle_t core_object, const void *payload, uint32 size);
#endif

int _mtlk_core_send_stop_vap_traffic(struct nic *nic);

/* DEBUG FUNCTIONS */
#ifdef CONFIG_WAVE_DEBUG
int __MTLK_IFUNC mtlk_core_cfg_get_counters_src       (mtlk_handle_t hcore, const void* data, uint32 data_size);
int __MTLK_IFUNC mtlk_core_cfg_set_counters_src       (mtlk_handle_t hcore, const void* data, uint32 data_size);
int __MTLK_IFUNC wave_core_set_test_bus_mode          (mtlk_handle_t hcore, const void *data, uint32 data_size);
int __MTLK_IFUNC wave_core_send_test_bus_mode         (mtlk_core_t *core, const uint32 mode);
int __MTLK_IFUNC mtlk_core_cfg_get_multi_ap_blacklist_entries (mtlk_handle_t hcore, const void* data, uint32 data_size);
int __MTLK_IFUNC mtlk_core_cfg_get_wds_wpa_entry      (mtlk_handle_t hcore, const void* data, uint32 data_size);
int __MTLK_IFUNC wave_core_cfg_set_debug_cmd          (mtlk_handle_t hcore, const void* data, uint32 data_size);
mtlk_error_t __MTLK_IFUNC wave_core_get_mu_group_plan (mtlk_handle_t hcore, const void *data, uint32 data_size);
mtlk_error_t __MTLK_IFUNC mtlk_core_set_mtlk_log_level (mtlk_handle_t hcore, const void* data, uint32 data_size);
#endif /* CONFIG_WAVE_DEBUG */


#if 1
ie_t *mtlk_core_find_eid(u8 *buf, unsigned len, u8 elem_id, u8 ext_elem_id);
#endif

#endif /*__CORE_CONFIG_H__*/
