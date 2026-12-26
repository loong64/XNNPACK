// Auto-generated file. Do not edit!
//   Template: src/f32-vbinary/vop-loongarch.c.in
//   Generator: tools/xngen
//
// Copyright 2019 Google LLC
//
// This source code is licensed under the BSD-style license found in the
// LICENSE file in the root directory of this source tree.

#include <assert.h>
#include <stdint.h>
#include <string.h>
#include <lasxintrin.h>
#include "xnnpack/common.h"
#include "xnnpack/vbinary.h"

void xnn_f32_vsqrdiffc_ukernel__lasx_u8(
    size_t batch,
    const float* input_a,
    const float* input_b,
    float* output,
    const struct xnn_f32_default_params params[restrict XNN_MIN_ELEMENTS(1)])
{
  assert(batch != 0);
  assert(batch % sizeof(float) == 0);
  assert(input_a != NULL);
  assert(input_b != NULL);
  assert(output != NULL);

  int32_t bits;
  memcpy(&bits, input_b, sizeof(bits));
  const __m256 vb = (__m256) __lasx_xvreplgr2vr_w(bits);
  for (; batch >= 8 * sizeof(float); batch -= 8 * sizeof(float)) {
    const __m256 va = (__m256) __lasx_xvld(input_a, 0);
    input_a += 8;
    __m256 vacc = __lasx_xvfsub_s(va, vb);
    vacc = __lasx_xvfmul_s(vacc, vacc);
    __lasx_xvst((__m256i) vacc, output, 0);
    output += 8;
  }
  while (batch != 0) {
    const float a = *input_a++;
    const float b = *input_b;
    float y = a - b;
    y *= y;
    *output++ = y;
    batch -= sizeof(float);
  }
}
