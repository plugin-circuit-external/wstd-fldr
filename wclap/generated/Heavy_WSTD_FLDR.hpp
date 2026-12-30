/** Copyright (c) Wasted Audio 2023 - GPL-3.0-or-later */

#ifndef _HEAVY_CONTEXT_WSTD_FLDR_HPP_
#define _HEAVY_CONTEXT_WSTD_FLDR_HPP_

// object includes
#include "HeavyContext.hpp"
#include "HvMath.h"
#include "HvSignalEnvelope.h"
#include "HvControlCast.h"
#include "HvSignalVar.h"
#include "HvControlIf.h"
#include "HvControlVar.h"
#include "HvControlBinop.h"
#include "HvSignalLine.h"

class Heavy_WSTD_FLDR : public HeavyContext {

 public:
  Heavy_WSTD_FLDR(double sampleRate, int poolKb=10, int inQueueKb=2, int outQueueKb=0);
  ~Heavy_WSTD_FLDR();

  const char *getName() override { return "WSTD_FLDR"; }
  int getNumInputChannels() override { return 2; }
  int getNumOutputChannels() override { return 2; }

  int process(float **inputBuffers, float **outputBuffer, int n) override;
  int processInline(float *inputBuffers, float *outputBuffer, int n) override;
  int processInlineInterleaved(float *inputBuffers, float *outputBuffer, int n) override;

  int getParameterInfo(int index, HvParameterInfo *info) override;
  struct Parameter {
    struct In {
      enum ParameterIn : hv_uint32_t {
        FLDR = 0xE42C892E, // Fldr
        LMTR = 0xCB23DC60, // Lmtr
        MIX = 0x97D46AC6, // Mix
      };
    };
  };

 private:
  HvTable *getTableForHash(hv_uint32_t tableHash) override;
  void scheduleMessageForReceiver(hv_uint32_t receiverHash, HvMessage *m) override;

  // static sendMessage functions
  static void cBinop_925FX10o_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cBinop_LzlRrziC_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cBinop_DD7895c5_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cBinop_uLNzUUrw_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cCast_gUGq3jEs_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cCast_yQiluNhb_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cBinop_FVJdbz1b_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cMsg_qfb5w37d_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cBinop_tHoax0an_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cBinop_eOUTOhCm_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cBinop_IBsFbbap_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cVar_J7OKMWY8_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cCast_GGTQ1heM_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cVar_5nYOI0rz_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cVar_mkQqUYXy_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cIf_pv0SuhvN_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cIf_ShIqJeBP_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void sEnv_7hy2n4cW_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void sEnv_bAueiqht_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cBinop_IzgRsU2W_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cMsg_hSR33moM_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cBinop_RwQ1z3ek_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cBinop_1vVx6qBN_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cCast_JFqnSB0N_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cCast_m8ysmNVn_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cBinop_4UkeBBLp_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cMsg_WzaCqc27_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cBinop_SaeRPVIN_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cCast_tufaERAB_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cCast_b4YF8dBR_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cCast_Pq7Vq4ky_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cMsg_0WqMyjf8_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cVar_qVNnx8QN_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cIf_Vc8cpG1M_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cIf_G7QUS3Ez_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void sEnv_2opBIXgb_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void sEnv_Tkg5Lfzk_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cBinop_vDr7RGle_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cMsg_yBPQ44pb_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cBinop_Laybf4Sg_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cBinop_MpHJOYqC_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cCast_F0ZaD2HP_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cCast_MQMiYxwN_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cBinop_vbgctEUH_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cMsg_qFldV09s_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cBinop_Q3OttFgj_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cCast_he58iLQ8_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cCast_F2EzU9tB_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cCast_6dzIVybD_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cMsg_4NHuslLp_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cVar_VP7ZxH6U_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cBinop_Uk4tuqW7_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cMsg_Af2GH4If_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cMsg_iVqLR8Tf_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cSend_2LyTwWgX_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cBinop_9KNGIvuk_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cMsg_btWIk4ze_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cMsg_3DB7YrOu_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cMsg_kCMCTGxZ_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cReceive_gDki7Zk1_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cReceive_dtLFL1OG_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cReceive_jYhN3ckp_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cReceive_TY4quZBx_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cReceive_8WU7ehIh_sendMessage(HeavyContextInterface *, int, const HvMessage *);

  // objects
  SignalLine sLine_1CL0cn47;
  SignalEnvelope sEnv_7hy2n4cW;
  SignalEnvelope sEnv_bAueiqht;
  SignalLine sLine_vU4OUnSp;
  SignalEnvelope sEnv_2opBIXgb;
  SignalEnvelope sEnv_Tkg5Lfzk;
  SignalLine sLine_VJ8KtnvT;
  SignalLine sLine_JCLzG91X;
  SignalLine sLine_1ZzoU6BQ;
  ControlBinop cBinop_925FX10o;
  ControlBinop cBinop_LzlRrziC;
  ControlBinop cBinop_DD7895c5;
  ControlBinop cBinop_uLNzUUrw;
  ControlBinop cBinop_FVJdbz1b;
  ControlBinop cBinop_tHoax0an;
  ControlBinop cBinop_eOUTOhCm;
  ControlBinop cBinop_IBsFbbap;
  ControlVar cVar_J7OKMWY8;
  ControlVar cVar_5nYOI0rz;
  ControlVar cVar_mkQqUYXy;
  ControlIf cIf_pv0SuhvN;
  ControlIf cIf_ShIqJeBP;
  ControlBinop cBinop_IzgRsU2W;
  ControlBinop cBinop_RwQ1z3ek;
  ControlBinop cBinop_1vVx6qBN;
  ControlBinop cBinop_4UkeBBLp;
  ControlBinop cBinop_SaeRPVIN;
  ControlVar cVar_qVNnx8QN;
  ControlIf cIf_Vc8cpG1M;
  ControlIf cIf_G7QUS3Ez;
  ControlBinop cBinop_vDr7RGle;
  ControlBinop cBinop_Laybf4Sg;
  ControlBinop cBinop_MpHJOYqC;
  ControlBinop cBinop_vbgctEUH;
  ControlBinop cBinop_Q3OttFgj;
  ControlVar cVar_VP7ZxH6U;
  ControlBinop cBinop_Uk4tuqW7;
  SignalVarf sVarf_wEvPsNzp;
  SignalVarf sVarf_arlSzGdN;
  SignalVarf sVarf_d0ch6D2M;
  SignalVarf sVarf_ebqkQVvz;
  ControlBinop cBinop_9KNGIvuk;
};

#endif // _HEAVY_CONTEXT_WSTD_FLDR_HPP_
