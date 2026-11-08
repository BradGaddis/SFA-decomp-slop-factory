#include "types.h"
typedef unsigned int size_t;
typedef signed char int8_t;
typedef unsigned char uint8_t;
typedef signed short int16_t;
typedef unsigned short uint16_t;
typedef signed int int32_t;
typedef unsigned int uint32_t;
typedef int bool;
extern f32 lbl_802FA2B0[];
extern f32 fn_8015F068(void *);
extern f32 fn_8015EFD0(void *);
void fn_8018095C(void *param_1)
{
  f32 s = fn_8015F068(param_1);
  f32 c = fn_8015EFD0(param_1);
  f32 m0 = lbl_802FA2B0[4];
  f32 m1 = lbl_802FA2B0[5];
  f32 m2 = lbl_802FA2B0[6];
  f32 m3 = lbl_802FA2B0[7];
  f32 m4 = lbl_802FA2B0[8];
  f32 m5 = lbl_802FA2B0[9];
  f32 m6 = lbl_802FA2B0[10];
  f32 m7 = lbl_802FA2B0[11];
  f32 a0 = m0 * c;
  f32 a1 = m1 * c;
  f32 a2 = m2 * c;
  f32 a3 = m3 * c;
  f32 b0 = m0 * s;
  f32 b1 = m1 * s;
  f32 b2 = m2 * s;
  f32 b3 = m3 * s;
  lbl_802FA2B0[4] = a0 - m4 * s;
  lbl_802FA2B0[8] = b0 + m4 * c;
  lbl_802FA2B0[5] = a1 - m5 * s;
  lbl_802FA2B0[9] = b1 + m5 * c;
  lbl_802FA2B0[6] = a2 - m6 * s;
  lbl_802FA2B0[10] = b2 + m6 * c;
  lbl_802FA2B0[7] = a3 - m7 * s;
  lbl_802FA2B0[11] = b3 + m7 * c;
}
