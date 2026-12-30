/** Copyright (c) Wasted Audio 2023 - GPL-3.0-or-later */

#ifndef _HEAVY_WSTD_FLDR_H_
#define _HEAVY_WSTD_FLDR_H_

#include "HvHeavy.h"

#ifdef __cplusplus
extern "C" {
#endif

#if HV_APPLE
#pragma mark - Heavy Context
#endif

typedef enum {
  HV_WSTD_FLDR_PARAM_IN_FLDR = 0xE42C892E, // Fldr
  HV_WSTD_FLDR_PARAM_IN_LMTR = 0xCB23DC60, // Lmtr
  HV_WSTD_FLDR_PARAM_IN_MIX = 0x97D46AC6, // Mix
} Hv_WSTD_FLDR_ParameterIn;


/**
 * Creates a new patch instance.
 * Sample rate should be positive and in Hertz, e.g. 44100.0.
 */
HeavyContextInterface *hv_WSTD_FLDR_new(double sampleRate);

/**
 * Creates a new patch instance.
 * @param sampleRate  Sample rate should be positive (> 0) and in Hertz, e.g. 48000.0.
 * @param poolKb  Pool size is in kilobytes, and determines the maximum amount of memory
 *   allocated to messages at any time. By default this is 10 KB.
 * @param inQueueKb  The size of the input message queue in kilobytes. It determines the
 *   amount of memory dedicated to holding scheduled messages between calls to
 *   process(). Default is 2 KB.
 * @param outQueueKb  The size of the output message queue in kilobytes. It determines the
 *   amount of memory dedicated to holding scheduled messages to the default sendHook.
 *   See getNextSentMessage() for info on accessing these messages. Default is 0 KB.
 */
HeavyContextInterface *hv_WSTD_FLDR_new_with_options(double sampleRate, int poolKb, int inQueueKb, int outQueueKb);

/**
 * Free the patch instance.
 */
void hv_WSTD_FLDR_free(HeavyContextInterface *instance);


#ifdef __cplusplus
} // extern "C"
#endif

#endif // _HEAVY_WSTD_FLDR_H_
