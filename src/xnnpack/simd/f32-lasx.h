// Copyright 2024 Google LLC
//
// This source code is licensed under the BSD-style license found in the
// LICENSE file in the root directory of this source tree.

#ifndef __XNNPACK_SRC_XNNPACK_SIMD_F32_LASX_H_
#define __XNNPACK_SRC_XNNPACK_SIMD_F32_LASX_H_

#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <lasxintrin.h>

#include "xnnpack/common.h"

typedef __m256 xnn_simd_f32_t;
#define xnn_simd_size_f32 8
#define xnn_simd_log2_size_f32 3
#define xnn_simd_bytes_f32 (xnn_simd_size_f32 * sizeof(float))
#define XNN_SIMD_HAS_NATIVE_FMA 1
#define XNN_SIMD_SHIFTS_ARE_MACROS 1

static XNN_INLINE xnn_simd_f32_t xnn_set1_f32(float v) {
  uint32_t bits;
  memcpy(&bits, &v, sizeof(bits));
  return (__m256) __lasx_xvreplgr2vr_w(bits);
}

#define XNN_SIMD_CONST_F32(var, val) \
  const xnn_simd_f32_t var = xnn_set1_f32(val);
#define XNN_SIMD_CONST_F32_FROM_INT32(var, val) \
  const xnn_simd_f32_t var = (__m256) __lasx_xvreplgr2vr_w(val);

#define xnn_sll_f32(a, bits) \
  ((__m256) __lasx_xvslli_w((__m256i) (a), bits))
#define xnn_srl_f32(a, bits) \
  ((__m256) __lasx_xvsrli_w((__m256i) (a), bits))
#define xnn_sra_f32(a, bits) \
  ((__m256) __lasx_xvsrai_w((__m256i) (a), bits))

#include "xnnpack/simd/f32-generic-functions.h"

static XNN_INLINE xnn_simd_f32_t xnn_zero_f32(void) {
  return (__m256) __lasx_xvreplgr2vr_w(0);
}

static XNN_INLINE xnn_simd_f32_t xnn_add_f32(
    xnn_simd_f32_t a, xnn_simd_f32_t b) {
  return __lasx_xvfadd_s(a, b);
}

static XNN_INLINE xnn_simd_f32_t xnn_sub_f32(
    xnn_simd_f32_t a, xnn_simd_f32_t b) {
  return __lasx_xvfsub_s(a, b);
}

static XNN_INLINE xnn_simd_f32_t xnn_mul_f32(
    xnn_simd_f32_t a, xnn_simd_f32_t b) {
  return __lasx_xvfmul_s(a, b);
}

static XNN_INLINE xnn_simd_f32_t xnn_div_f32(
    xnn_simd_f32_t a, xnn_simd_f32_t b) {
  return __lasx_xvfdiv_s(a, b);
}

static XNN_INLINE xnn_simd_f32_t xnn_max_f32(
    xnn_simd_f32_t a, xnn_simd_f32_t b) {
  return __lasx_xvfmax_s(a, b);
}

static XNN_INLINE xnn_simd_f32_t xnn_min_f32(
    xnn_simd_f32_t a, xnn_simd_f32_t b) {
  return __lasx_xvfmin_s(a, b);
}

static XNN_INLINE xnn_simd_f32_t xnn_and_f32(
    xnn_simd_f32_t a, xnn_simd_f32_t b) {
  return (__m256) __lasx_xvand_v((__m256i) a, (__m256i) b);
}

static XNN_INLINE xnn_simd_f32_t xnn_or_f32(
    xnn_simd_f32_t a, xnn_simd_f32_t b) {
  return (__m256) __lasx_xvor_v((__m256i) a, (__m256i) b);
}

static XNN_INLINE xnn_simd_f32_t xnn_xor_f32(
    xnn_simd_f32_t a, xnn_simd_f32_t b) {
  return (__m256) __lasx_xvxor_v((__m256i) a, (__m256i) b);
}

static XNN_INLINE xnn_simd_f32_t xnn_abs_f32(xnn_simd_f32_t a) {
  XNN_SIMD_CONST_F32_FROM_INT32(mask, 0x7FFFFFFF)
  return xnn_and_f32(a, mask);
}

static XNN_INLINE xnn_simd_f32_t xnn_neg_f32(xnn_simd_f32_t a) {
  XNN_SIMD_CONST_F32_FROM_INT32(mask, 0x80000000U)
  return xnn_xor_f32(a, mask);
}

static XNN_INLINE xnn_simd_f32_t xnn_fmadd_f32(
    xnn_simd_f32_t a, xnn_simd_f32_t b, xnn_simd_f32_t c) {
  return __lasx_xvfmadd_s(a, b, c);
}

static XNN_INLINE xnn_simd_f32_t xnn_fmsub_f32(
    xnn_simd_f32_t a, xnn_simd_f32_t b, xnn_simd_f32_t c) {
  return __lasx_xvfmsub_s(a, b, c);
}

static XNN_INLINE xnn_simd_f32_t xnn_fnmadd_f32(
    xnn_simd_f32_t a, xnn_simd_f32_t b, xnn_simd_f32_t c) {
  return __lasx_xvfmadd_s(xnn_neg_f32(a), b, c);
}

static XNN_INLINE xnn_simd_f32_t xnn_cmpeq_f32(
    xnn_simd_f32_t a, xnn_simd_f32_t b) {
  return (__m256) __lasx_xvfcmp_ceq_s(a, b);
}

// Reciprocal-estimate refinement policies are not defined for this backend.
#define XNN_SIMD_HAVE_RCP_F32 0
#define XNN_SIMD_HAVE_RSQRT_F32 0

static XNN_INLINE xnn_simd_f32_t xnn_getexp_f32(xnn_simd_f32_t a) {
  return xnn_generic_getexp_f32(a);
}

static XNN_INLINE xnn_simd_f32_t xnn_loadu_f32(const float* ptr) {
  return (__m256) __lasx_xvld(ptr, 0);
}

static XNN_INLINE xnn_simd_f32_t xnn_load_f32(const float* ptr) {
  return xnn_loadu_f32(ptr);
}

static XNN_INLINE void xnn_storeu_f32(float* ptr, xnn_simd_f32_t v) {
  __lasx_xvst((__m256i) v, ptr, 0);
}

static XNN_INLINE void xnn_store_f32(float* ptr, xnn_simd_f32_t v) {
  xnn_storeu_f32(ptr, v);
}

static XNN_INLINE xnn_simd_f32_t xnn_set1_or_load_f32(const float* ptr) {
  return xnn_set1_f32(*ptr);
}

static XNN_INLINE xnn_simd_f32_t xnn_load_tail_f32(
    const float* input, size_t num_elements) {
  assert(num_elements > 0 && num_elements < xnn_simd_size_f32);
  float lanes[xnn_simd_size_f32] = {0};
  memcpy(lanes, input, num_elements * sizeof(float));
  return xnn_loadu_f32(lanes);
}

static XNN_INLINE void xnn_store_tail_f32(
    float* output, xnn_simd_f32_t v, size_t num_elements) {
  assert(num_elements > 0 && num_elements < xnn_simd_size_f32);
  float lanes[xnn_simd_size_f32];
  xnn_storeu_f32(lanes, v);
  memcpy(output, lanes, num_elements * sizeof(float));
}

#endif  // __XNNPACK_SRC_XNNPACK_SIMD_F32_LASX_H_
