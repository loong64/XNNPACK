# Copyright 2022 Google LLC
#
# This source code is licensed under the BSD-style license found in the
# LICENSE file in the root directory of this source tree.
#
# Description: microkernel filename lists for lasx
#
# Auto-generated file. Do not edit!
#   Generator: tools/update-microkernels.py


SET(PROD_LASX_MICROKERNEL_SRCS
  src/f32-vbinary/gen/f32-vadd-lasx-u8.c
  src/f32-vbinary/gen/f32-vaddc-lasx-u8.c
  src/f32-vbinary/gen/f32-vdiv-lasx-u8.c
  src/f32-vbinary/gen/f32-vdivc-lasx-u8.c
  src/f32-vbinary/gen/f32-vmul-lasx-u8.c
  src/f32-vbinary/gen/f32-vmulc-lasx-u8.c
  src/f32-vbinary/gen/f32-vrdivc-lasx-u8.c
  src/f32-vbinary/gen/f32-vrsubc-lasx-u8.c
  src/f32-vbinary/gen/f32-vsqrdiff-lasx-u8.c
  src/f32-vbinary/gen/f32-vsqrdiffc-lasx-u8.c
  src/f32-vbinary/gen/f32-vsub-lasx-u8.c
  src/f32-vbinary/gen/f32-vsubc-lasx-u8.c
  src/f32-vclamp/gen/f32-vclamp-lasx.c
  src/f32-vunary/gen/f32-vabs-lasx.c
  src/f32-vunary/gen/f32-vneg-lasx.c
  src/f32-vunary/gen/f32-vsqr-lasx.c)

SET(NON_PROD_LASX_MICROKERNEL_SRCS)

SET(ALL_LASX_MICROKERNEL_SRCS ${PROD_LASX_MICROKERNEL_SRCS} + ${NON_PROD_LASX_MICROKERNEL_SRCS})
