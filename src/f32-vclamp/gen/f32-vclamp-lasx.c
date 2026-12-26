// Auto-generated file. Do not edit!
//   Template: src/f32-vclamp/simd.c.in
//   Generator: tools/xngen
//
// Copyright 2024 Google LLC
//
// This source code is licensed under the BSD-style license found in the
// LICENSE file in the root directory of this source tree.

#include <assert.h>
#include <stddef.h>

#include "xnnpack/simd/f32-lasx.h"
#include "xnnpack/common.h"
#include "xnnpack/vunary.h"

void xnn_f32_vclamp_ukernel__lasx_u8(
    size_t batch, const float* input, float* output,
    const union xnn_f32_minmax_params params[restrict XNN_MIN_ELEMENTS(1)])
{
  assert(batch != 0);
  assert(batch % sizeof(float) == 0);
  assert(input != NULL);
  assert(output != NULL);
  assert(xnn_simd_size_f32 == 8);
  const xnn_simd_f32_t vmin = xnn_set1_f32(params->scalar.min);
  const xnn_simd_f32_t vmax = xnn_set1_f32(params->scalar.max);
  for (; batch >= xnn_simd_bytes_f32; batch -= xnn_simd_bytes_f32) {
    const xnn_simd_f32_t vx = xnn_loadu_f32(input);
    xnn_storeu_f32(output, xnn_min_f32(xnn_max_f32(vx, vmin), vmax));
    input += xnn_simd_size_f32;
    output += xnn_simd_size_f32;
  }
  if XNN_UNLIKELY(batch != 0) {
    const size_t count = batch >> XNN_LOG2_SIZEOF_FLOAT;
    const xnn_simd_f32_t vx = xnn_load_tail_f32(input, count);
    xnn_store_tail_f32(output, xnn_min_f32(xnn_max_f32(vx, vmin), vmax), count);
  }
}
void xnn_f32_vclamp_ukernel__lasx_u16(
    size_t batch, const float* input, float* output,
    const union xnn_f32_minmax_params params[restrict XNN_MIN_ELEMENTS(1)])
{
  assert(batch != 0);
  assert(batch % sizeof(float) == 0);
  assert(input != NULL);
  assert(output != NULL);
  assert(xnn_simd_size_f32 == 8);
  const xnn_simd_f32_t vmin = xnn_set1_f32(params->scalar.min);
  const xnn_simd_f32_t vmax = xnn_set1_f32(params->scalar.max);
  for (; batch >= 16 * sizeof(float); batch -= 16 * sizeof(float)) {
    const xnn_simd_f32_t vx0 = xnn_loadu_f32(input + 0 * xnn_simd_size_f32);
    const xnn_simd_f32_t vx1 = xnn_loadu_f32(input + 1 * xnn_simd_size_f32);
    xnn_storeu_f32(output + 0 * xnn_simd_size_f32,
        xnn_min_f32(xnn_max_f32(vx0, vmin), vmax));
    xnn_storeu_f32(output + 1 * xnn_simd_size_f32,
        xnn_min_f32(xnn_max_f32(vx1, vmin), vmax));
    input += 16;
    output += 16;
  }
  for (; batch >= xnn_simd_bytes_f32; batch -= xnn_simd_bytes_f32) {
    const xnn_simd_f32_t vx = xnn_loadu_f32(input);
    xnn_storeu_f32(output, xnn_min_f32(xnn_max_f32(vx, vmin), vmax));
    input += xnn_simd_size_f32;
    output += xnn_simd_size_f32;
  }
  if XNN_UNLIKELY(batch != 0) {
    const size_t count = batch >> XNN_LOG2_SIZEOF_FLOAT;
    const xnn_simd_f32_t vx = xnn_load_tail_f32(input, count);
    xnn_store_tail_f32(output, xnn_min_f32(xnn_max_f32(vx, vmin), vmax), count);
  }
}
void xnn_f32_vclamp_ukernel__lasx_u24(
    size_t batch, const float* input, float* output,
    const union xnn_f32_minmax_params params[restrict XNN_MIN_ELEMENTS(1)])
{
  assert(batch != 0);
  assert(batch % sizeof(float) == 0);
  assert(input != NULL);
  assert(output != NULL);
  assert(xnn_simd_size_f32 == 8);
  const xnn_simd_f32_t vmin = xnn_set1_f32(params->scalar.min);
  const xnn_simd_f32_t vmax = xnn_set1_f32(params->scalar.max);
  for (; batch >= 24 * sizeof(float); batch -= 24 * sizeof(float)) {
    const xnn_simd_f32_t vx0 = xnn_loadu_f32(input + 0 * xnn_simd_size_f32);
    const xnn_simd_f32_t vx1 = xnn_loadu_f32(input + 1 * xnn_simd_size_f32);
    const xnn_simd_f32_t vx2 = xnn_loadu_f32(input + 2 * xnn_simd_size_f32);
    xnn_storeu_f32(output + 0 * xnn_simd_size_f32,
        xnn_min_f32(xnn_max_f32(vx0, vmin), vmax));
    xnn_storeu_f32(output + 1 * xnn_simd_size_f32,
        xnn_min_f32(xnn_max_f32(vx1, vmin), vmax));
    xnn_storeu_f32(output + 2 * xnn_simd_size_f32,
        xnn_min_f32(xnn_max_f32(vx2, vmin), vmax));
    input += 24;
    output += 24;
  }
  for (; batch >= xnn_simd_bytes_f32; batch -= xnn_simd_bytes_f32) {
    const xnn_simd_f32_t vx = xnn_loadu_f32(input);
    xnn_storeu_f32(output, xnn_min_f32(xnn_max_f32(vx, vmin), vmax));
    input += xnn_simd_size_f32;
    output += xnn_simd_size_f32;
  }
  if XNN_UNLIKELY(batch != 0) {
    const size_t count = batch >> XNN_LOG2_SIZEOF_FLOAT;
    const xnn_simd_f32_t vx = xnn_load_tail_f32(input, count);
    xnn_store_tail_f32(output, xnn_min_f32(xnn_max_f32(vx, vmin), vmax), count);
  }
}
