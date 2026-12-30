/** Copyright (c) Wasted Audio 2023 - GPL-3.0-or-later */

#include "Heavy_WSTD_FLDR.hpp"

#include <new>

#define Context(_c) static_cast<Heavy_WSTD_FLDR *>(_c)


/*
 * C Functions
 */

extern "C" {
  HV_EXPORT HeavyContextInterface *hv_WSTD_FLDR_new(double sampleRate) {
    // allocate aligned memory
    void *ptr = hv_malloc(sizeof(Heavy_WSTD_FLDR));
    // ensure non-null
    if (!ptr) return nullptr;
    // call constructor
    new(ptr) Heavy_WSTD_FLDR(sampleRate);
    return Context(ptr);
  }

  HV_EXPORT HeavyContextInterface *hv_WSTD_FLDR_new_with_options(double sampleRate,
      int poolKb, int inQueueKb, int outQueueKb) {
    // allocate aligned memory
    void *ptr = hv_malloc(sizeof(Heavy_WSTD_FLDR));
    // ensure non-null
    if (!ptr) return nullptr;
    // call constructor
    new(ptr) Heavy_WSTD_FLDR(sampleRate, poolKb, inQueueKb, outQueueKb);
    return Context(ptr);
  }

  HV_EXPORT void hv_WSTD_FLDR_free(HeavyContextInterface *instance) {
    // call destructor
    Context(instance)->~Heavy_WSTD_FLDR();
    // free memory
    hv_free(instance);
  }
} // extern "C"







/*
 * Class Functions
 */

Heavy_WSTD_FLDR::Heavy_WSTD_FLDR(double sampleRate, int poolKb, int inQueueKb, int outQueueKb)
    : HeavyContext(sampleRate, poolKb, inQueueKb, outQueueKb) {
  numBytes += sLine_init(&sLine_1CL0cn47);
  numBytes += sEnv_init(&sEnv_7hy2n4cW, 512, 256);
  numBytes += sEnv_init(&sEnv_bAueiqht, 512, 256);
  numBytes += sLine_init(&sLine_vU4OUnSp);
  numBytes += sEnv_init(&sEnv_2opBIXgb, 512, 256);
  numBytes += sEnv_init(&sEnv_Tkg5Lfzk, 512, 256);
  numBytes += sLine_init(&sLine_VJ8KtnvT);
  numBytes += sLine_init(&sLine_JCLzG91X);
  numBytes += sLine_init(&sLine_1ZzoU6BQ);
  numBytes += cVar_init_f(&cVar_J7OKMWY8, 0.0f);
  numBytes += cVar_init_f(&cVar_5nYOI0rz, 0.0f);
  numBytes += cVar_init_f(&cVar_mkQqUYXy, 0.0f);
  numBytes += cIf_init(&cIf_pv0SuhvN, false);
  numBytes += cIf_init(&cIf_ShIqJeBP, false);
  numBytes += cBinop_init(&cBinop_IzgRsU2W, 0.0f); // __sub
  numBytes += cVar_init_f(&cVar_qVNnx8QN, 0.0f);
  numBytes += cIf_init(&cIf_Vc8cpG1M, false);
  numBytes += cIf_init(&cIf_G7QUS3Ez, false);
  numBytes += cBinop_init(&cBinop_vDr7RGle, 0.0f); // __sub
  numBytes += cVar_init_f(&cVar_VP7ZxH6U, 1.0f);
  numBytes += sVarf_init(&sVarf_wEvPsNzp, 0.0f, 0.0f, false);
  numBytes += sVarf_init(&sVarf_arlSzGdN, 0.0f, 0.0f, false);
  numBytes += sVarf_init(&sVarf_d0ch6D2M, 0.0f, 0.0f, false);
  numBytes += sVarf_init(&sVarf_ebqkQVvz, 0.0f, 0.0f, false);
  
  // schedule a message to trigger all loadbangs via the __hv_init receiver
  scheduleMessageForReceiver(0xCE5CC65B, msg_initWithBang(HV_MESSAGE_ON_STACK(1), 0));
}

Heavy_WSTD_FLDR::~Heavy_WSTD_FLDR() {
  sEnv_free(&sEnv_7hy2n4cW);
  sEnv_free(&sEnv_bAueiqht);
  sEnv_free(&sEnv_2opBIXgb);
  sEnv_free(&sEnv_Tkg5Lfzk);
}

HvTable *Heavy_WSTD_FLDR::getTableForHash(hv_uint32_t tableHash) {
  return nullptr;
}

void Heavy_WSTD_FLDR::scheduleMessageForReceiver(hv_uint32_t receiverHash, HvMessage *m) {
  switch (receiverHash) {
    case 0xE42C892E: { // Fldr
      mq_addMessageByTimestamp(&mq, m, 0, &cReceive_8WU7ehIh_sendMessage);
      break;
    }
    case 0xCB23DC60: { // Lmtr
      mq_addMessageByTimestamp(&mq, m, 0, &cReceive_TY4quZBx_sendMessage);
      break;
    }
    case 0x97D46AC6: { // Mix
      mq_addMessageByTimestamp(&mq, m, 0, &cReceive_dtLFL1OG_sendMessage);
      break;
    }
    case 0xCF8296B9: { // 1001-mix
      mq_addMessageByTimestamp(&mq, m, 0, &cReceive_gDki7Zk1_sendMessage);
      break;
    }
    case 0xCE5CC65B: { // __hv_init
      mq_addMessageByTimestamp(&mq, m, 0, &cReceive_jYhN3ckp_sendMessage);
      break;
    }
    default: return;
  }
}

int Heavy_WSTD_FLDR::getParameterInfo(int index, HvParameterInfo *info) {
  if (info != nullptr) {
    switch (index) {
      case 0: {
        info->name = "Fldr";
        info->hash = 0xE42C892E;
        info->type = HvParameterType::HV_PARAM_TYPE_PARAMETER_IN;
        info->minVal = 1.0f;
        info->maxVal = 13.37f;
        info->defaultVal = 1.0f;
        break;
      }
      case 1: {
        info->name = "Lmtr";
        info->hash = 0xCB23DC60;
        info->type = HvParameterType::HV_PARAM_TYPE_PARAMETER_IN;
        info->minVal = 0.0f;
        info->maxVal = 1.0f;
        info->defaultVal = 1.0f;
        break;
      }
      case 2: {
        info->name = "Mix";
        info->hash = 0x97D46AC6;
        info->type = HvParameterType::HV_PARAM_TYPE_PARAMETER_IN;
        info->minVal = 0.0f;
        info->maxVal = 100.0f;
        info->defaultVal = 50.0f;
        break;
      }
      default: {
        info->name = "invalid parameter index";
        info->hash = 0;
        info->type = HvParameterType::HV_PARAM_TYPE_PARAMETER_IN;
        info->minVal = 0.0f;
        info->maxVal = 0.0f;
        info->defaultVal = 0.0f;
        break;
      }
    }
  }
  return 3;
}



/*
 * Send Function Implementations
 */


void Heavy_WSTD_FLDR::cBinop_925FX10o_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cBinop_k_onMessage(_c, NULL, HV_BINOP_MAX, 0.0f, 0, m, &cBinop_LzlRrziC_sendMessage);
}

void Heavy_WSTD_FLDR::cBinop_LzlRrziC_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cBinop_k_onMessage(_c, NULL, HV_BINOP_MULTIPLY, 2.0f, 0, m, &cBinop_DD7895c5_sendMessage);
}

void Heavy_WSTD_FLDR::cBinop_DD7895c5_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cBinop_k_onMessage(_c, NULL, HV_BINOP_SUBTRACT, 1.0f, 0, m, &cBinop_uLNzUUrw_sendMessage);
}

void Heavy_WSTD_FLDR::cBinop_uLNzUUrw_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cCast_onMessage(_c, HV_CAST_FLOAT, 0, m, &cCast_yQiluNhb_sendMessage);
  cCast_onMessage(_c, HV_CAST_FLOAT, 0, m, &cCast_gUGq3jEs_sendMessage);
}

void Heavy_WSTD_FLDR::cCast_gUGq3jEs_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cMsg_qfb5w37d_sendMessage(_c, 0, m);
}

void Heavy_WSTD_FLDR::cCast_yQiluNhb_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cBinop_k_onMessage(_c, NULL, HV_BINOP_ADD, 1.0f, 0, m, &cBinop_FVJdbz1b_sendMessage);
}

void Heavy_WSTD_FLDR::cBinop_FVJdbz1b_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cBinop_k_onMessage(_c, NULL, HV_BINOP_MULTIPLY, 0.5f, 0, m, &cBinop_eOUTOhCm_sendMessage);
}

void Heavy_WSTD_FLDR::cMsg_qfb5w37d_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *const n) {
  HvMessage *m = nullptr;
  m = HV_MESSAGE_ON_STACK(2);
  msg_init(m, 2, msg_getTimestamp(n));
  msg_setFloat(m, 0, 1.0f);
  msg_setElementToFrom(m, 1, n, 0);
  cBinop_k_onMessage(_c, NULL, HV_BINOP_SUBTRACT, 0.0f, 0, m, &cBinop_tHoax0an_sendMessage);
}

void Heavy_WSTD_FLDR::cBinop_tHoax0an_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cBinop_k_onMessage(_c, NULL, HV_BINOP_MULTIPLY, 0.5f, 0, m, &cBinop_IBsFbbap_sendMessage);
}

void Heavy_WSTD_FLDR::cBinop_eOUTOhCm_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cMsg_Af2GH4If_sendMessage(_c, 0, m);
}

void Heavy_WSTD_FLDR::cBinop_IBsFbbap_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cMsg_iVqLR8Tf_sendMessage(_c, 0, m);
}

void Heavy_WSTD_FLDR::cVar_J7OKMWY8_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cSend_2LyTwWgX_sendMessage(_c, 0, m);
}

void Heavy_WSTD_FLDR::cCast_GGTQ1heM_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cMsg_kCMCTGxZ_sendMessage(_c, 0, m);
  cMsg_btWIk4ze_sendMessage(_c, 0, m);
}

void Heavy_WSTD_FLDR::cVar_5nYOI0rz_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cMsg_3DB7YrOu_sendMessage(_c, 0, m);
}

void Heavy_WSTD_FLDR::cVar_mkQqUYXy_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cBinop_onMessage(_c, &Context(_c)->cBinop_IzgRsU2W, HV_BINOP_SUBTRACT, 0, m, &cBinop_IzgRsU2W_sendMessage);
}

void Heavy_WSTD_FLDR::cIf_pv0SuhvN_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  switch (letIn) {
    case 0: {
      break;
    }
    case 1: {
      cMsg_0WqMyjf8_sendMessage(_c, 0, m);
      break;
    }
    default: return;
  }
}

void Heavy_WSTD_FLDR::cIf_ShIqJeBP_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  switch (letIn) {
    case 0: {
      break;
    }
    case 1: {
      cMsg_0WqMyjf8_sendMessage(_c, 0, m);
      break;
    }
    default: return;
  }
}

void Heavy_WSTD_FLDR::sEnv_7hy2n4cW_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cVar_onMessage(_c, &Context(_c)->cVar_mkQqUYXy, 0, m, &cVar_mkQqUYXy_sendMessage);
}

void Heavy_WSTD_FLDR::sEnv_bAueiqht_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cCast_onMessage(_c, HV_CAST_FLOAT, 0, m, &cCast_tufaERAB_sendMessage);
  cCast_onMessage(_c, HV_CAST_FLOAT, 0, m, &cCast_Pq7Vq4ky_sendMessage);
  cCast_onMessage(_c, HV_CAST_BANG, 0, m, &cCast_b4YF8dBR_sendMessage);
}

void Heavy_WSTD_FLDR::cBinop_IzgRsU2W_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cMsg_hSR33moM_sendMessage(_c, 0, m);
}

void Heavy_WSTD_FLDR::cMsg_hSR33moM_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *const n) {
  HvMessage *m = nullptr;
  m = HV_MESSAGE_ON_STACK(2);
  msg_init(m, 2, msg_getTimestamp(n));
  msg_setFloat(m, 0, 100.0f);
  msg_setElementToFrom(m, 1, n, 0);
  cBinop_k_onMessage(_c, NULL, HV_BINOP_SUBTRACT, 0.0f, 0, m, &cBinop_RwQ1z3ek_sendMessage);
}

void Heavy_WSTD_FLDR::cBinop_RwQ1z3ek_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cBinop_k_onMessage(_c, NULL, HV_BINOP_MIN, 100.0f, 0, m, &cBinop_SaeRPVIN_sendMessage);
}

void Heavy_WSTD_FLDR::cBinop_1vVx6qBN_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cCast_onMessage(_c, HV_CAST_FLOAT, 0, m, &cCast_m8ysmNVn_sendMessage);
  cCast_onMessage(_c, HV_CAST_BANG, 0, m, &cCast_JFqnSB0N_sendMessage);
}

void Heavy_WSTD_FLDR::cCast_JFqnSB0N_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cMsg_WzaCqc27_sendMessage(_c, 0, m);
}

void Heavy_WSTD_FLDR::cCast_m8ysmNVn_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cIf_onMessage(_c, &Context(_c)->cIf_pv0SuhvN, 1, m, &cIf_pv0SuhvN_sendMessage);
}

void Heavy_WSTD_FLDR::cBinop_4UkeBBLp_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cIf_onMessage(_c, &Context(_c)->cIf_ShIqJeBP, 1, m, &cIf_ShIqJeBP_sendMessage);
}

void Heavy_WSTD_FLDR::cMsg_WzaCqc27_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *const n) {
  HvMessage *m = nullptr;
  m = HV_MESSAGE_ON_STACK(1);
  msg_init(m, 1, msg_getTimestamp(n));
  msg_setFloat(m, 0, 100.0f);
  cIf_onMessage(_c, &Context(_c)->cIf_pv0SuhvN, 0, m, &cIf_pv0SuhvN_sendMessage);
}

void Heavy_WSTD_FLDR::cBinop_SaeRPVIN_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cIf_onMessage(_c, &Context(_c)->cIf_ShIqJeBP, 0, m, &cIf_ShIqJeBP_sendMessage);
}

void Heavy_WSTD_FLDR::cCast_tufaERAB_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
}

void Heavy_WSTD_FLDR::cCast_b4YF8dBR_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cVar_onMessage(_c, &Context(_c)->cVar_mkQqUYXy, 0, m, &cVar_mkQqUYXy_sendMessage);
}

void Heavy_WSTD_FLDR::cCast_Pq7Vq4ky_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cBinop_onMessage(_c, &Context(_c)->cBinop_IzgRsU2W, HV_BINOP_SUBTRACT, 1, m, &cBinop_IzgRsU2W_sendMessage);
}

void Heavy_WSTD_FLDR::cMsg_0WqMyjf8_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *const n) {
  HvMessage *m = nullptr;
  m = HV_MESSAGE_ON_STACK(2);
  msg_init(m, 2, msg_getTimestamp(n));
  msg_setElementToFrom(m, 0, n, 0);
  msg_setFloat(m, 1, 10.0f);
  sLine_onMessage(_c, &Context(_c)->sLine_vU4OUnSp, 0, m, NULL);
}

void Heavy_WSTD_FLDR::cVar_qVNnx8QN_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cBinop_onMessage(_c, &Context(_c)->cBinop_vDr7RGle, HV_BINOP_SUBTRACT, 0, m, &cBinop_vDr7RGle_sendMessage);
}

void Heavy_WSTD_FLDR::cIf_Vc8cpG1M_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  switch (letIn) {
    case 0: {
      break;
    }
    case 1: {
      cMsg_4NHuslLp_sendMessage(_c, 0, m);
      break;
    }
    default: return;
  }
}

void Heavy_WSTD_FLDR::cIf_G7QUS3Ez_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  switch (letIn) {
    case 0: {
      break;
    }
    case 1: {
      cMsg_4NHuslLp_sendMessage(_c, 0, m);
      break;
    }
    default: return;
  }
}

void Heavy_WSTD_FLDR::sEnv_2opBIXgb_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cVar_onMessage(_c, &Context(_c)->cVar_qVNnx8QN, 0, m, &cVar_qVNnx8QN_sendMessage);
}

void Heavy_WSTD_FLDR::sEnv_Tkg5Lfzk_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cCast_onMessage(_c, HV_CAST_FLOAT, 0, m, &cCast_F2EzU9tB_sendMessage);
  cCast_onMessage(_c, HV_CAST_FLOAT, 0, m, &cCast_he58iLQ8_sendMessage);
  cCast_onMessage(_c, HV_CAST_BANG, 0, m, &cCast_6dzIVybD_sendMessage);
}

void Heavy_WSTD_FLDR::cBinop_vDr7RGle_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cMsg_yBPQ44pb_sendMessage(_c, 0, m);
}

void Heavy_WSTD_FLDR::cMsg_yBPQ44pb_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *const n) {
  HvMessage *m = nullptr;
  m = HV_MESSAGE_ON_STACK(2);
  msg_init(m, 2, msg_getTimestamp(n));
  msg_setFloat(m, 0, 100.0f);
  msg_setElementToFrom(m, 1, n, 0);
  cBinop_k_onMessage(_c, NULL, HV_BINOP_SUBTRACT, 0.0f, 0, m, &cBinop_Laybf4Sg_sendMessage);
}

void Heavy_WSTD_FLDR::cBinop_Laybf4Sg_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cBinop_k_onMessage(_c, NULL, HV_BINOP_MIN, 100.0f, 0, m, &cBinop_Q3OttFgj_sendMessage);
}

void Heavy_WSTD_FLDR::cBinop_MpHJOYqC_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cCast_onMessage(_c, HV_CAST_FLOAT, 0, m, &cCast_F0ZaD2HP_sendMessage);
  cCast_onMessage(_c, HV_CAST_BANG, 0, m, &cCast_MQMiYxwN_sendMessage);
}

void Heavy_WSTD_FLDR::cCast_F0ZaD2HP_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cIf_onMessage(_c, &Context(_c)->cIf_Vc8cpG1M, 1, m, &cIf_Vc8cpG1M_sendMessage);
}

void Heavy_WSTD_FLDR::cCast_MQMiYxwN_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cMsg_qFldV09s_sendMessage(_c, 0, m);
}

void Heavy_WSTD_FLDR::cBinop_vbgctEUH_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cIf_onMessage(_c, &Context(_c)->cIf_G7QUS3Ez, 1, m, &cIf_G7QUS3Ez_sendMessage);
}

void Heavy_WSTD_FLDR::cMsg_qFldV09s_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *const n) {
  HvMessage *m = nullptr;
  m = HV_MESSAGE_ON_STACK(1);
  msg_init(m, 1, msg_getTimestamp(n));
  msg_setFloat(m, 0, 100.0f);
  cIf_onMessage(_c, &Context(_c)->cIf_Vc8cpG1M, 0, m, &cIf_Vc8cpG1M_sendMessage);
}

void Heavy_WSTD_FLDR::cBinop_Q3OttFgj_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cIf_onMessage(_c, &Context(_c)->cIf_G7QUS3Ez, 0, m, &cIf_G7QUS3Ez_sendMessage);
}

void Heavy_WSTD_FLDR::cCast_he58iLQ8_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cBinop_onMessage(_c, &Context(_c)->cBinop_vDr7RGle, HV_BINOP_SUBTRACT, 1, m, &cBinop_vDr7RGle_sendMessage);
}

void Heavy_WSTD_FLDR::cCast_F2EzU9tB_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
}

void Heavy_WSTD_FLDR::cCast_6dzIVybD_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cVar_onMessage(_c, &Context(_c)->cVar_qVNnx8QN, 0, m, &cVar_qVNnx8QN_sendMessage);
}

void Heavy_WSTD_FLDR::cMsg_4NHuslLp_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *const n) {
  HvMessage *m = nullptr;
  m = HV_MESSAGE_ON_STACK(2);
  msg_init(m, 2, msg_getTimestamp(n));
  msg_setElementToFrom(m, 0, n, 0);
  msg_setFloat(m, 1, 10.0f);
  sLine_onMessage(_c, &Context(_c)->sLine_VJ8KtnvT, 0, m, NULL);
}

void Heavy_WSTD_FLDR::cVar_VP7ZxH6U_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cBinop_k_onMessage(_c, NULL, HV_BINOP_EQ, 0.0f, 0, m, &cBinop_Uk4tuqW7_sendMessage);
  cBinop_k_onMessage(_c, NULL, HV_BINOP_EQ, 0.0f, 0, m, &cBinop_1vVx6qBN_sendMessage);
  cBinop_k_onMessage(_c, NULL, HV_BINOP_EQ, 1.0f, 0, m, &cBinop_4UkeBBLp_sendMessage);
  cBinop_k_onMessage(_c, NULL, HV_BINOP_EQ, 0.0f, 0, m, &cBinop_MpHJOYqC_sendMessage);
  cBinop_k_onMessage(_c, NULL, HV_BINOP_EQ, 1.0f, 0, m, &cBinop_vbgctEUH_sendMessage);
}

void Heavy_WSTD_FLDR::cBinop_Uk4tuqW7_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cVar_onMessage(_c, &Context(_c)->cVar_VP7ZxH6U, 1, m, &cVar_VP7ZxH6U_sendMessage);
}

void Heavy_WSTD_FLDR::cMsg_Af2GH4If_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *const n) {
  HvMessage *m = nullptr;
  m = HV_MESSAGE_ON_STACK(2);
  msg_init(m, 2, msg_getTimestamp(n));
  msg_setElementToFrom(m, 0, n, 0);
  msg_setFloat(m, 1, 100.0f);
  sLine_onMessage(_c, &Context(_c)->sLine_1ZzoU6BQ, 0, m, NULL);
}

void Heavy_WSTD_FLDR::cMsg_iVqLR8Tf_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *const n) {
  HvMessage *m = nullptr;
  m = HV_MESSAGE_ON_STACK(2);
  msg_init(m, 2, msg_getTimestamp(n));
  msg_setElementToFrom(m, 0, n, 0);
  msg_setFloat(m, 1, 100.0f);
  sLine_onMessage(_c, &Context(_c)->sLine_JCLzG91X, 0, m, NULL);
}

void Heavy_WSTD_FLDR::cSend_2LyTwWgX_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cReceive_gDki7Zk1_sendMessage(_c, 0, m);
}

void Heavy_WSTD_FLDR::cBinop_9KNGIvuk_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cVar_onMessage(_c, &Context(_c)->cVar_J7OKMWY8, 0, m, &cVar_J7OKMWY8_sendMessage);
}

void Heavy_WSTD_FLDR::cMsg_btWIk4ze_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *const n) {
  HvMessage *m = nullptr;
  m = HV_MESSAGE_ON_STACK(1);
  msg_init(m, 1, msg_getTimestamp(n));
  msg_setFloat(m, 0, 50.0f);
  cBinop_k_onMessage(_c, NULL, HV_BINOP_DIVIDE, 100.0f, 0, m, &cBinop_9KNGIvuk_sendMessage);
}

void Heavy_WSTD_FLDR::cMsg_3DB7YrOu_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *const n) {
  HvMessage *m = nullptr;
  m = HV_MESSAGE_ON_STACK(2);
  msg_init(m, 2, msg_getTimestamp(n));
  msg_setElementToFrom(m, 0, n, 0);
  msg_setFloat(m, 1, 20.0f);
  sLine_onMessage(_c, &Context(_c)->sLine_1CL0cn47, 0, m, NULL);
}

void Heavy_WSTD_FLDR::cMsg_kCMCTGxZ_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *const n) {
  HvMessage *m = nullptr;
  m = HV_MESSAGE_ON_STACK(1);
  msg_init(m, 1, msg_getTimestamp(n));
  msg_setFloat(m, 0, 1.0f);
  cVar_onMessage(_c, &Context(_c)->cVar_5nYOI0rz, 0, m, &cVar_5nYOI0rz_sendMessage);
  cVar_onMessage(_c, &Context(_c)->cVar_VP7ZxH6U, 0, m, &cVar_VP7ZxH6U_sendMessage);
}

void Heavy_WSTD_FLDR::cReceive_gDki7Zk1_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cBinop_k_onMessage(_c, NULL, HV_BINOP_MIN, 1.0f, 0, m, &cBinop_925FX10o_sendMessage);
}

void Heavy_WSTD_FLDR::cReceive_dtLFL1OG_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cBinop_k_onMessage(_c, NULL, HV_BINOP_DIVIDE, 100.0f, 0, m, &cBinop_9KNGIvuk_sendMessage);
}

void Heavy_WSTD_FLDR::cReceive_jYhN3ckp_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cCast_onMessage(_c, HV_CAST_BANG, 0, m, &cCast_GGTQ1heM_sendMessage);
}

void Heavy_WSTD_FLDR::cReceive_TY4quZBx_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cVar_onMessage(_c, &Context(_c)->cVar_VP7ZxH6U, 0, m, &cVar_VP7ZxH6U_sendMessage);
}

void Heavy_WSTD_FLDR::cReceive_8WU7ehIh_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cVar_onMessage(_c, &Context(_c)->cVar_5nYOI0rz, 0, m, &cVar_5nYOI0rz_sendMessage);
}




/*
 * Context Process Implementation
 */

int Heavy_WSTD_FLDR::process(float **inputBuffers, float **outputBuffers, int n) {
  while (hLp_hasData(&inQueue)) {
    hv_uint32_t numBytes = 0;
    ReceiverMessagePair *p = reinterpret_cast<ReceiverMessagePair *>(hLp_getReadBuffer(&inQueue, &numBytes));
    hv_assert(numBytes >= sizeof(ReceiverMessagePair));
    scheduleMessageForReceiver(p->receiverHash, &p->msg);
    hLp_consume(&inQueue);
  }

  sendBangToReceiver(0xDD21C0EB); // send to __hv_bang~ on next cycle
  const int n4 = n & ~HV_N_SIMD_MASK; // ensure that the block size is a multiple of HV_N_SIMD

  // temporary signal vars
  hv_bufferf_t Bf0, Bf1, Bf2, Bf3;

  // input and output vars
  hv_bufferf_t O0, O1;
  hv_bufferf_t I0, I1;

  // declare and init the zero buffer
  hv_bufferf_t ZERO; __hv_zero_f(VOf(ZERO));

  hv_uint32_t nextBlock = blockStartTimestamp;
  for (int n = 0; n < n4; n += HV_N_SIMD) {

    // process all of the messages for this block
    nextBlock += HV_N_SIMD;
    while (mq_hasMessageBefore(&mq, nextBlock)) {
      MessageNode *const node = mq_peek(&mq);
      node->sendMessage(this, node->let, node->m);
      mq_pop(&mq);
    }

    // load input buffers
    __hv_load_f(inputBuffers[0]+n, VOf(I0));
    __hv_load_f(inputBuffers[1]+n, VOf(I1));

    // zero output buffers
    __hv_zero_f(VOf(O0));
    __hv_zero_f(VOf(O1));

    // process all signal functions
    __hv_varwrite_f(&sVarf_wEvPsNzp, VIf(I0));
    __hv_line_f(&sLine_1CL0cn47, VOf(Bf0));
    __hv_var_k_f(VOf(Bf1), 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
    __hv_fma_f(VIf(I0), VIf(Bf0), VIf(Bf1), VOf(Bf1));
    __hv_var_k_f(VOf(Bf2), 4.0f, 4.0f, 4.0f, 4.0f, 4.0f, 4.0f, 4.0f, 4.0f);
    __hv_div_f(VIf(Bf1), VIf(Bf2), VOf(Bf2));
    __hv_floor_f(VIf(Bf2), VOf(Bf1));
    __hv_sub_f(VIf(Bf2), VIf(Bf1), VOf(Bf1));
    __hv_var_k_f(VOf(Bf2), 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f);
    __hv_sub_f(VIf(Bf1), VIf(Bf2), VOf(Bf2));
    __hv_abs_f(VIf(Bf2), VOf(Bf2));
    __hv_var_k_f(VOf(Bf1), 4.0f, 4.0f, 4.0f, 4.0f, 4.0f, 4.0f, 4.0f, 4.0f);
    __hv_var_k_f(VOf(Bf3), 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
    __hv_fms_f(VIf(Bf2), VIf(Bf1), VIf(Bf3), VOf(Bf3));
    __hv_neg_f(VIf(Bf3), VOf(Bf3));
    sEnv_process(this, &sEnv_7hy2n4cW, VIf(Bf3), &sEnv_7hy2n4cW_sendMessage);
    sEnv_process(this, &sEnv_bAueiqht, VIf(I0), &sEnv_bAueiqht_sendMessage);
    __hv_line_f(&sLine_vU4OUnSp, VOf(Bf1));
    __hv_var_k_f(VOf(Bf2), 100.0f, 100.0f, 100.0f, 100.0f, 100.0f, 100.0f, 100.0f, 100.0f);
    __hv_sub_f(VIf(Bf1), VIf(Bf2), VOf(Bf2));
    __hv_var_k_f(VOf(Bf1), 0.115129254649702f, 0.115129254649702f, 0.115129254649702f, 0.115129254649702f, 0.115129254649702f, 0.115129254649702f, 0.115129254649702f, 0.115129254649702f);
    __hv_mul_f(VIf(Bf2), VIf(Bf1), VOf(Bf1));
    __hv_exp_f(VIf(Bf1), VOf(Bf1));
    __hv_mul_f(VIf(Bf3), VIf(Bf1), VOf(Bf1));
    __hv_varwrite_f(&sVarf_arlSzGdN, VIf(Bf1));
    __hv_varwrite_f(&sVarf_d0ch6D2M, VIf(I1));
    __hv_var_k_f(VOf(Bf1), 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
    __hv_fma_f(VIf(I1), VIf(Bf0), VIf(Bf1), VOf(Bf1));
    __hv_var_k_f(VOf(Bf0), 4.0f, 4.0f, 4.0f, 4.0f, 4.0f, 4.0f, 4.0f, 4.0f);
    __hv_div_f(VIf(Bf1), VIf(Bf0), VOf(Bf0));
    __hv_floor_f(VIf(Bf0), VOf(Bf1));
    __hv_sub_f(VIf(Bf0), VIf(Bf1), VOf(Bf1));
    __hv_var_k_f(VOf(Bf0), 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f);
    __hv_sub_f(VIf(Bf1), VIf(Bf0), VOf(Bf0));
    __hv_abs_f(VIf(Bf0), VOf(Bf0));
    __hv_var_k_f(VOf(Bf1), 4.0f, 4.0f, 4.0f, 4.0f, 4.0f, 4.0f, 4.0f, 4.0f);
    __hv_var_k_f(VOf(Bf3), 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
    __hv_fms_f(VIf(Bf0), VIf(Bf1), VIf(Bf3), VOf(Bf3));
    __hv_neg_f(VIf(Bf3), VOf(Bf3));
    sEnv_process(this, &sEnv_2opBIXgb, VIf(Bf3), &sEnv_2opBIXgb_sendMessage);
    sEnv_process(this, &sEnv_Tkg5Lfzk, VIf(I1), &sEnv_Tkg5Lfzk_sendMessage);
    __hv_line_f(&sLine_VJ8KtnvT, VOf(Bf1));
    __hv_var_k_f(VOf(Bf0), 100.0f, 100.0f, 100.0f, 100.0f, 100.0f, 100.0f, 100.0f, 100.0f);
    __hv_sub_f(VIf(Bf1), VIf(Bf0), VOf(Bf0));
    __hv_var_k_f(VOf(Bf1), 0.115129254649702f, 0.115129254649702f, 0.115129254649702f, 0.115129254649702f, 0.115129254649702f, 0.115129254649702f, 0.115129254649702f, 0.115129254649702f);
    __hv_mul_f(VIf(Bf0), VIf(Bf1), VOf(Bf1));
    __hv_exp_f(VIf(Bf1), VOf(Bf1));
    __hv_mul_f(VIf(Bf3), VIf(Bf1), VOf(Bf1));
    __hv_varwrite_f(&sVarf_ebqkQVvz, VIf(Bf1));
    __hv_varread_f(&sVarf_d0ch6D2M, VOf(Bf1));
    __hv_line_f(&sLine_JCLzG91X, VOf(Bf3));
    __hv_varread_f(&sVarf_ebqkQVvz, VOf(Bf0));
    __hv_line_f(&sLine_1ZzoU6BQ, VOf(Bf2));
    __hv_mul_f(VIf(Bf0), VIf(Bf2), VOf(Bf0));
    __hv_fma_f(VIf(Bf1), VIf(Bf3), VIf(Bf0), VOf(Bf0));
    __hv_add_f(VIf(Bf0), VIf(O1), VOf(O1));
    __hv_varread_f(&sVarf_wEvPsNzp, VOf(Bf0));
    __hv_varread_f(&sVarf_arlSzGdN, VOf(Bf1));
    __hv_mul_f(VIf(Bf1), VIf(Bf2), VOf(Bf2));
    __hv_fma_f(VIf(Bf0), VIf(Bf3), VIf(Bf2), VOf(Bf2));
    __hv_add_f(VIf(Bf2), VIf(O0), VOf(O0));

    // save output vars to output buffer
    __hv_store_f(outputBuffers[0]+n, VIf(O0));
    __hv_store_f(outputBuffers[1]+n, VIf(O1));
  }

  blockStartTimestamp = nextBlock;

  return n4; // return the number of frames processed

}

int Heavy_WSTD_FLDR::processInline(float *inputBuffers, float *outputBuffers, int n4) {
  hv_assert(!(n4 & HV_N_SIMD_MASK)); // ensure that n4 is a multiple of HV_N_SIMD

  // define the heavy input buffer for 2 channel(s)
  float **const bIn = reinterpret_cast<float **>(hv_alloca(2*sizeof(float *)));
  bIn[0] = inputBuffers+(0*n4);
  bIn[1] = inputBuffers+(1*n4);

  // define the heavy output buffer for 2 channel(s)
  float **const bOut = reinterpret_cast<float **>(hv_alloca(2*sizeof(float *)));
  bOut[0] = outputBuffers+(0*n4);
  bOut[1] = outputBuffers+(1*n4);

  int n = process(bIn, bOut, n4);
  return n;
}

int Heavy_WSTD_FLDR::processInlineInterleaved(float *inputBuffers, float *outputBuffers, int n4) {
  hv_assert(n4 & ~HV_N_SIMD_MASK); // ensure that n4 is a multiple of HV_N_SIMD

  // define the heavy input buffer for 2 channel(s), uninterleave
  float *const bIn = reinterpret_cast<float *>(hv_alloca(2*n4*sizeof(float)));
  #if HV_SIMD_SSE || HV_SIMD_AVX
  for (int i = 0, j = 0; j < n4; j += 4, i += 8) {
    __m128 a = _mm_load_ps(inputBuffers+i);                // LRLR
    __m128 b = _mm_load_ps(inputBuffers+4+i);              // LRLR
    __m128 x = _mm_shuffle_ps(a, b, _MM_SHUFFLE(2,0,2,0)); // LLLL
    __m128 y = _mm_shuffle_ps(a, b, _MM_SHUFFLE(3,1,3,1)); // RRRR
    _mm_store_ps(bIn+j, x);
    _mm_store_ps(bIn+n4+j, y);
  }
  #elif HV_SIMD_NEON
  for (int i = 0, j = 0; j < n4; j += 4, i += 8) {
    float32x4x2_t a = vld2q_f32(inputBuffers+i); // load and uninterleave
    vst1q_f32(bIn+j, a.val[0]);
    vst1q_f32(bIn+n4+j, a.val[1]);
  }
  #else // HV_SIMD_NONE
  for (int j = 0; j < n4; ++j) {
    bIn[0*n4+j] = inputBuffers[0+2*j];
    bIn[1*n4+j] = inputBuffers[1+2*j];
  }
  #endif

  // define the heavy output buffer for 2 channel(s)
  float *const bOut = reinterpret_cast<float *>(hv_alloca(2*n4*sizeof(float)));

  int n = processInline(bIn, bOut, n4);

  // interleave the heavy output into the output buffer
  #if HV_SIMD_AVX
  for (int i = 0, j = 0; j < n4; j += 8, i += 16) {
    __m256 x = _mm256_load_ps(bOut+j);    // LLLLLLLL
    __m256 y = _mm256_load_ps(bOut+n4+j); // RRRRRRRR
    __m256 a = _mm256_unpacklo_ps(x, y);  // LRLRLRLR
    __m256 b = _mm256_unpackhi_ps(x, y);  // LRLRLRLR
    _mm256_store_ps(outputBuffers+i, a);
    _mm256_store_ps(outputBuffers+8+i, b);
  }
  #elif HV_SIMD_SSE
  for (int i = 0, j = 0; j < n4; j += 4, i += 8) {
    __m128 x = _mm_load_ps(bOut+j);    // LLLL
    __m128 y = _mm_load_ps(bOut+n4+j); // RRRR
    __m128 a = _mm_unpacklo_ps(x, y);  // LRLR
    __m128 b = _mm_unpackhi_ps(x, y);  // LRLR
    _mm_store_ps(outputBuffers+i, a);
    _mm_store_ps(outputBuffers+4+i, b);
  }
  #elif HV_SIMD_NEON
  // https://community.arm.com/groups/processors/blog/2012/03/13/coding-for-neon--part-5-rearranging-vectors
  for (int i = 0, j = 0; j < n4; j += 4, i += 8) {
    float32x4_t x = vld1q_f32(bOut+j);
    float32x4_t y = vld1q_f32(bOut+n4+j);
    float32x4x2_t z = {x, y};
    vst2q_f32(outputBuffers+i, z); // interleave and store
  }
  #else // HV_SIMD_NONE
  for (int i = 0; i < 2; ++i) {
    for (int j = 0; j < n4; ++j) {
      outputBuffers[i+2*j] = bOut[i*n4+j];
    }
  }
  #endif

  return n;
}
