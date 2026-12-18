/* util.c -- misc utility functions
 *
 * Copyright (C) 2021 fgsfds, Andy Nguyen
 *
 * This software may be modified and distributed under the terms
 * of the MIT license.  See the LICENSE file for details.
 */

#include <string.h>
#include <switch.h>

#include "util.h"

int printf_fake(char *text, ...) {
  (void)text;
  return 0;
}

void install_bionic_tls(void *buf) {
  memset(buf, 0, BIONIC_TLS_SIZE);
  armSetTlsRw((uint8_t *)buf + BIONIC_TLS_TP_OFFSET);
}

#define NX_PERF_CFG_HANDHELD_460 0x92220008u
#define NX_PERF_CFG_HANDHELD_384 0x00020004u

void perf_init_handheld_460(void) {
  if (R_FAILED(apmSetPerformanceConfiguration(ApmPerformanceMode_Normal,
                                              NX_PERF_CFG_HANDHELD_460))) {
    apmSetPerformanceConfiguration(ApmPerformanceMode_Normal,
                                   NX_PERF_CFG_HANDHELD_384);
  }
}

void cpu_boost(int on) {
  static volatile int s_boost_state = -1;
  int want = on ? 1 : 0;
  int prev = __atomic_exchange_n(&s_boost_state, want, __ATOMIC_ACQ_REL);
  if (prev == want) return;
  appletSetCpuBoostMode(want ? ApmCpuBoostMode_FastLoad : ApmCpuBoostMode_Normal);
  if (!want)
    perf_init_handheld_460();
}
