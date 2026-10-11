/* sdk_stubs.c —— 自动生成:签名逐字取自 EG25 SDK 真头(artery 与 modem_mng EG25 同一套 SDK)。
 * 生成时先剥注释再匹配(SDK 头的多行声明嵌了 ///< 参数注释)。 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ql_oe.h>
#include <mcm_client.h>
#include <mcm_nw_v01.h>

static int sim_int(const char* name, int fallback) {
    const char* s = getenv(name);
    return (s && *s) ? atoi(s) : fallback;
}

static int sim_registered(void) {
    return !sim_int("SIM_CARD_ABSENT", 0) && sim_int("SIM_CEREG", 1) != 0;
}

int QL_APN_Add(ql_apn_add_s* apn, unsigned char* profile_idx) {
    return 0;
}

int QL_APN_Del(unsigned char profile_idx) {
    return 0;
}

int QL_APN_Get_Lists(ql_apn_info_list_s* apn_list) {
    return 0;
}

int QL_APN_Set(ql_apn_info_s* apn) {
    return 0;
}

int QL_Data_Call_Info_Get(char profile_idx, ql_data_call_ip_family_e ip_family, ql_data_call_info_s* info,
                          ql_data_call_error_e* err) {
    return 0;
}

int QL_Data_Call_Init(ql_data_call_evt_cb_t evt_cb) {
    return 0;
}

int QL_Data_Call_Init_Precondition() {
    return 0;
}

int QL_Data_Call_Set_Default_Profile(ql_data_call_default_profile_s* profile) {
    return 0;
}

int QL_Data_Call_Start(ql_data_call_s* data_call, ql_data_call_error_e* err) {
    return 0;
}

int QL_Data_Call_Stop(char profile_idx, ql_data_call_ip_family_e ip_family, ql_data_call_error_e* err) {
    return 0;
}

E_QL_ERROR_CODE_T QL_MCM_NW_Client_Init(nw_client_handle_type* ph_nw) {
    return 0;
}

E_QL_ERROR_CODE_T QL_MCM_NW_GetRegStatus(nw_client_handle_type h_nw, QL_MCM_NW_REG_STATUS_INFO_T* pt_info) {
    int registered;
    (void)h_nw;
    if (!pt_info)
        return (E_QL_ERROR_CODE_T)-1;
    memset(pt_info, 0, sizeof(*pt_info));
    registered = sim_registered();
    pt_info->data_registration_valid = 1;
    pt_info->data_registration.tech_domain = E_QL_MCM_NW_TECH_DOMAIN_3GPP;
    pt_info->data_registration.radio_tech = E_QL_MCM_NW_RADIO_TECH_LTE;
    pt_info->data_registration.registration_state =
        (E_QL_MCM_NW_SERVICE_TYPE_T)(registered ? E_QL_MCM_NW_SERVICE_FULL : 0);
    pt_info->data_registration.deny_reason = (E_QL_MCM_NW_DENY_REASON_TYPE_T)sim_int("SIM_DENY", registered ? 0 : 6);
    return (E_QL_ERROR_CODE_T)0;
}

E_QL_ERROR_CODE_T QL_MCM_NW_GetSignalStrength(nw_client_handle_type h_nw, QL_MCM_NW_SIGNAL_STRENGTH_INFO_T* pt_info) {
    int csq, weak;
    (void)h_nw;
    if (!pt_info)
        return (E_QL_ERROR_CODE_T)-1;
    memset(pt_info, 0, sizeof(*pt_info));
    csq = sim_int("SIM_CSQ", 18);
    if (!sim_int("SIM_LTE_VALID", csq != 99))
        return (E_QL_ERROR_CODE_T)0;
    weak = csq < 10;
    pt_info->lte_sig_info_valid = 1;
    pt_info->lte_sig_info.rsrp = (int16_t)sim_int("SIM_RSRP", weak ? -115 : -88);
    pt_info->lte_sig_info.rsrq = (int8_t)sim_int("SIM_RSRQ", weak ? -19 : -10);
    pt_info->lte_sig_info.snr = (int16_t)sim_int("SIM_SNR", weak ? -20 : 180);
    pt_info->lte_sig_info.rssi = (int8_t)sim_int("SIM_RSSI", weak ? -100 : -65);
    return (E_QL_ERROR_CODE_T)0;
}

E_QL_ERROR_CODE_T QL_MCM_NW_GetOperatorName(nw_client_handle_type h_nw, QL_MCM_NW_OPERATOR_NAME_INFO_T* pt_info) {
    (void)h_nw;
    if (!pt_info)
        return (E_QL_ERROR_CODE_T)-1;
    memset(pt_info, 0, sizeof(*pt_info));
    snprintf(pt_info->short_eons, sizeof(pt_info->short_eons), "%s",
             getenv("SIM_OPERATOR") ? getenv("SIM_OPERATOR") : "SIMNET");
    snprintf(pt_info->mcc, sizeof(pt_info->mcc), "%s", "460");
    snprintf(pt_info->mnc, sizeof(pt_info->mnc), "%s", "00");
    return (E_QL_ERROR_CODE_T)0;
}

/* e4930fd: 真头的带超时 MCM 接口。只模拟 SDK 响应，不直接生成产品日志。 */
uint32 mcm_client_execute_command_sync_ex(mcm_client_handle_type hndl, int msg_id,
                                         void *request, int request_len,
                                         void *response, int response_len, uint32 timeout) {
    (void)hndl;
    if (!request || !response || timeout != 1000 || sim_int("SIM_MCM_QUERY_RET", 0))
        return 1;
    if (msg_id == MCM_NW_GET_SIGNAL_STRENGTH_REQ_V01) {
        mcm_nw_get_signal_strength_resp_msg_v01 *r = response;
        QL_MCM_NW_SIGNAL_STRENGTH_INFO_T info;
        if (request_len != sizeof(mcm_nw_get_signal_strength_req_msg_v01) || response_len != sizeof(*r)) return 1;
        memset(r, 0, sizeof(*r));
        QL_MCM_NW_GetSignalStrength(hndl, &info);
        r->lte_sig_info_valid = info.lte_sig_info_valid;
        r->lte_sig_info.rsrp = info.lte_sig_info.rsrp;
        r->lte_sig_info.rsrq = info.lte_sig_info.rsrq;
        r->lte_sig_info.snr = info.lte_sig_info.snr;
        r->lte_sig_info.rssi = info.lte_sig_info.rssi;
    } else if (msg_id == MCM_NW_GET_REGISTRATION_STATUS_REQ_V01) {
        mcm_nw_get_registration_status_resp_msg_v01 *r = response;
        QL_MCM_NW_REG_STATUS_INFO_T info;
        if (request_len != sizeof(mcm_nw_get_registration_status_req_msg_v01) || response_len != sizeof(*r)) return 1;
        memset(r, 0, sizeof(*r));
        QL_MCM_NW_GetRegStatus(hndl, &info);
        r->data_registration_valid = !sim_int("SIM_MCM_REG_INVALID", 0);
        r->data_registration.radio_tech = (mcm_nw_radio_tech_t_v01)info.data_registration.radio_tech;
        r->data_registration.registration_state = (mcm_nw_service_t_v01)info.data_registration.registration_state;
        r->data_registration.deny_reason = (mcm_nw_deny_reason_t_v01)info.data_registration.deny_reason;
    } else if (msg_id == MCM_NW_GET_OPERATOR_NAME_REQ_V01) {
        mcm_nw_get_operator_name_resp_msg_v01 *r = response;
        if (request_len != sizeof(mcm_nw_get_operator_name_req_msg_v01) || response_len != sizeof(*r)) return 1;
        memset(r, 0, sizeof(*r));
        r->operator_name_valid = 1;
        snprintf(r->operator_name.short_eons, sizeof(r->operator_name.short_eons), "%s",
                 getenv("SIM_OPERATOR") ? getenv("SIM_OPERATOR") : "SIMNET");
        snprintf(r->operator_name.mcc, sizeof(r->operator_name.mcc), "460");
        snprintf(r->operator_name.mnc, sizeof(r->operator_name.mnc), "00");
    } else {
        return 1;
    }
    /* MCM_SUCCESS_V01 和 MCM_RESULT_SUCCESS_V01 在 SDK 真头中均为 0。 */
    return 0;
}

int QL_MCM_SIM_Client_Deinit(sim_client_handle_type h_sim) {
    return 0;
}

int QL_MCM_SIM_Client_Init(sim_client_handle_type* ph_sim) {
    return 0;
}

E_QL_ERROR_CODE_T QL_MCM_SIM_GetICCID(sim_client_handle_type h_sim, E_QL_MCM_SIM_SLOT_ID_TYPE_T simId, char* iccid,
                                      size_t iccidLen) {
    return 0;
}

E_QL_ERROR_CODE_T QL_MCM_SIM_GetIMSI(sim_client_handle_type h_sim, QL_SIM_APP_ID_INFO_T* pt_info, char* imsi,
                                     size_t imsiLen) {
    return 0;
}

/* QL_MCM_SIM_GetCardStatus:artery 的 sim_check 经 sim_card_ready 使用 SIM 客户端句柄。
 * 判据为 app_3gpp.app_state == E_QL_MCM_SIM_APP_STATE_READY(0xB0A)。
 * 【实测教训】自动生成的空壳版只 return 0、不填结构体 → app_state=0 →
 * 状态机**永久卡在 dial_stat_sim_check(实测 745 次)**,根本走不到 reg_check,
 * reg 超时那条路自然测不到。桩"返回成功"还不够,**必须填出真代码要读的值**。 */
E_QL_ERROR_CODE_T QL_MCM_SIM_GetCardStatus(sim_client_handle_type h, E_QL_MCM_SIM_SLOT_ID_TYPE_T slot,
                                           QL_MCM_SIM_CARD_STATUS_INFO_T* p_info) {
    (void)h;
    (void)slot;
    if (!p_info)
        return (E_QL_ERROR_CODE_T)-1;
    memset(p_info, 0, sizeof(*p_info));
    const char* absent = getenv("SIM_CARD_ABSENT");
    p_info->e_card_state = (absent && atoi(absent)) ? E_QL_MCM_SIM_CARD_STATE_ABSENT : E_QL_MCM_SIM_CARD_STATE_PRESENT;
    p_info->card_app_info.app_3gpp.app_state =
        (absent && atoi(absent)) ? E_QL_MCM_SIM_APP_STATE_UNKNOWN : E_QL_MCM_SIM_APP_STATE_READY;
    return (E_QL_ERROR_CODE_T)0;
}
