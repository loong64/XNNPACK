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
#include <lsxintrin.h>
#include "xnnpack/common.h"
#include "xnnpack/vbinary.h"

void xnn_f32_vsqrdiffc_ukernel__lsx_u4(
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
  const __m128 vb = (__m128) __lsx_vreplgr2vr_w(bits);
  for (; batch >= 4 * sizeof(float); batch -= 4 * sizeof(float)) {
    const __m128 va = (__m128) __lsx_vld(input_a, 0);
    input_a += 4;
    __m128 vacc = __lsx_vfsub_s(va, vb);
    vacc = __lsx_vfmul_s(vacc, vacc);
    __lsx_vst((__m128i) vacc, output, 0);
    output += 4;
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
