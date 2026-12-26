# Copyright 2022 Google LLC
#
# This source code is licensed under the BSD-style license found in the
# LICENSE file in the root directory of this source tree.
#
# Description: microkernel filename lists for lsx
#
# Auto-generated file. Do not edit!
#   Generator: tools/update-microkernels.py


SET(PROD_LSX_MICROKERNEL_SRCS
  src/f32-vbinary/gen/f32-vadd-lsx-u4.c
  src/f32-vbinary/gen/f32-vaddc-lsx-u4.c
  src/f32-vbinary/gen/f32-vdiv-lsx-u4.c
  src/f32-vbinary/gen/f32-vdivc-lsx-u4.c
  src/f32-vbinary/gen/f32-vmul-lsx-u4.c
  src/f32-vbinary/gen/f32-vmulc-lsx-u4.c
  src/f32-vbinary/gen/f32-vrdivc-lsx-u4.c
  src/f32-vbinary/gen/f32-vrsubc-lsx-u4.c
  src/f32-vbinary/gen/f32-vsqrdiff-lsx-u4.c
  src/f32-vbinary/gen/f32-vsqrdiffc-lsx-u4.c
  src/f32-vbinary/gen/f32-vsub-lsx-u4.c
  src/f32-vbinary/gen/f32-vsubc-lsx-u4.c
  src/f32-vclamp/gen/f32-vclamp-lsx.c
  src/f32-vunary/gen/f32-vabs-lsx.c
  src/f32-vunary/gen/f32-vneg-lsx.c
  src/f32-vunary/gen/f32-vsqr-lsx.c)

SET(NON_PROD_LSX_MICROKERNEL_SRCS)

SET(ALL_LSX_MICROKERNEL_SRCS ${PROD_LSX_MICROKERNEL_SRCS} + ${NON_PROD_LSX_MICROKERNEL_SRCS})
