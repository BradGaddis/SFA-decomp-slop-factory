#include "types.h"





#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" M2C_UNK CONCAT44(M2C_UNK, M2C_UNK);

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef unsigned int size_t;
typedef int ssize_t;
typedef int ptrdiff_t;
typedef int intptr_t;
typedef unsigned int uintptr_t;
typedef signed char int8_t;
typedef unsigned char uint8_t;
typedef signed short int16_t;
typedef unsigned short uint16_t;
typedef signed int int32_t;
typedef unsigned int uint32_t;
typedef signed long long int64_t;
typedef unsigned long long uint64_t;
typedef int m2c_bool;
typedef void (*code_t)();
#define true 1
#define false 0

extern "C" u32 lbl_8025EF30;
extern "C" u32 lbl_802A2B60;
extern "C" f32 lbl_803863D0;
extern "C" f32 lbl_803863D4;
extern "C" u32 lbl_803863D8;
extern "C" f32 lbl_8038A150;
extern "C" f32 lbl_8038A158;
extern "C" f64 lbl_8038A1C0;
extern "C" f32 lbl_8038A1D4;
extern "C" f32 lbl_8038A1DC;
extern "C" f32 lbl_8038A1E4;
extern "C" f32 lbl_8038A1EC;
extern "C" f32 lbl_8038A1F0;
extern "C" f32 lbl_8038A204;
extern "C" f32 lbl_8038A208;
extern "C" f32 lbl_8038A20C;
extern "C" f32 lbl_8038A210;
extern "C" f32 lbl_8038A214;
extern "C" u32 fn_8010C3C4(int param_1)

{
  float fVar1;
  u32 uVar2;
  u32 uVar3;
  u32 uVar4;
  float fVar5;
  u32 in_r0;
  int unaff_r2;
  int iVar6;
  int unaff_r13;
  
  iVar6 = lbl_803863D8;
  if (iVar6 == 0) {
    in_r0 = 0xffffffff;
  }
  else if ((param_1 < 1) || (0xe < param_1)) {
    in_r0 = 0xffffffff;
  }
  else if (param_1 == 0xe) {
    in_r0 = 0xffffffff;
  }
  else if (param_1 == 0xc) {
    in_r0 = 0xffffffff;
  }
  else if (param_1 == 0xd) {
    in_r0 = 0xffffffff;
  }
  else {
    if (param_1 == 0xc) {
      switch(*(u32 *)((u8 *)&lbl_802A2B60 + 0x13c)) {
      case 4:
      case 8:
      case 10:
      case 0xe:
      case 0x12:
      case 0x13:
      case 0x16:
      case 0x1a:
      case 0x1c:
      case 0x1f:
        break;
      case 0:
    default:
        goto fail;
      }
    }
    if (*(int *)(iVar6 + 0x90) == 0) {
      *(int *)(iVar6 + 0x90) = param_1;
      in_r0 = *(u32 *)(lbl_803863D8 + 0x90);
      *(u32 *)(lbl_803863D8 + 0x98) = 0;
      fVar1 = lbl_8038A150;
      fVar5 = (float)((double)CONCAT44(0x43300000, (M2C_UNK)((int)*(short *)((u32 *)((u8 *)&lbl_8025EF30 + 0x4) + param_1 * 0x18) ^ 0x80000000) )
                     - lbl_8038A1C0) * lbl_8038A20C;
      lbl_803863D0 = fVar1 + fVar5;
      lbl_803863D4 = -fVar5;
      if (param_1 == 0xd) {
        switch(*(u32 *)((u8 *)&lbl_802A2B60 + 0x13c)) {
        case 9:
          *(u32 *)(lbl_803863D8 + 0xa0) =
               *(u32 *)(u8 *)&lbl_8038A1D4;
          break;
        case 0:
    default:
          *(u32 *)(lbl_803863D8 + 0xa0) =
               *(u32 *)(u8 *)&lbl_8038A1D4;
          break;
        case 0xe:
          *(u32 *)(lbl_803863D8 + 0xa0) =
               *(u32 *)(u8 *)&lbl_8038A208;
          break;
        case 0x13:
          *(u32 *)(lbl_803863D8 + 0xa0) =
               *(u32 *)(u8 *)&lbl_8038A1D4;
          break;
        case 0x19:
          *(u32 *)(lbl_803863D8 + 0xa0) =
               *(u32 *)(u8 *)&lbl_8038A204;
          break;
        case 0x1a:
          *(u32 *)(lbl_803863D8 + 0xa0) =
               *(u32 *)(u8 *)&lbl_8038A204;
        }
      }
      else if (param_1 < 0xd) {
        if (param_1 == 0xb) {
          uVar2 = *(u32 *)(u8 *)&lbl_8038A1E4;
          *(u32 *)(lbl_803863D8 + 0xa4) =
               *(u32 *)(u8 *)&lbl_8038A1DC;
          *(u32 *)(lbl_803863D8 + 0xa8) = uVar2;
        }
        else if (10 < param_1) {
          uVar2 = *(u32 *)(u8 *)&lbl_8038A1EC;
          *(float *)(lbl_803863D8 + 0xa4) = fVar1;
          uVar3 = *(u32 *)(u8 *)&lbl_8038A204;
          uVar4 = *(u32 *)(u8 *)&lbl_8038A1D4;
          *(u32 *)(lbl_803863D8 + 0xa8) = uVar2;
          *(u32 *)(lbl_803863D8 + 0xac) = uVar2;
          *(u32 *)(lbl_803863D8 + 0xb4) = uVar3;
          *(u32 *)(lbl_803863D8 + 0xb8) = uVar3;
          *(u32 *)(lbl_803863D8 + 0xbc) = uVar4;
          *(u32 *)(lbl_803863D8 + 0xc0) = uVar4;
          switch(*(u32 *)((u8 *)&lbl_802A2B60 + 0x13c)) {
          case 4:
            *(u32 *)(lbl_803863D8 + 0xa0) =
                 *(u32 *)(u8 *)&lbl_8038A210;
            break;
          case 0:
    default:
            *(u32 *)(lbl_803863D8 + 0xa0) =
                 *(u32 *)(u8 *)&lbl_8038A1D4;
            break;
          case 8:
            *(u32 *)(lbl_803863D8 + 0xa0) =
                 *(u32 *)(u8 *)&lbl_8038A1F0;
            break;
          case 10:
            *(u32 *)(lbl_803863D8 + 0xa0) = uVar4;
            break;
          case 0xe:
            *(u32 *)(lbl_803863D8 + 0xa0) =
                 *(u32 *)(u8 *)&lbl_8038A210;
            break;
          case 0x12:
            *(u32 *)(lbl_803863D8 + 0xa0) =
                 *(u32 *)(u8 *)&lbl_8038A214;
            break;
          case 0x13:
            *(u32 *)(lbl_803863D8 + 0xa0) = uVar4;
            break;
          case 0x16:
            *(u32 *)(lbl_803863D8 + 0xa0) =
                 *(u32 *)(u8 *)&lbl_8038A214;
            break;
          case 0x1a:
            *(u32 *)(lbl_803863D8 + 0xa0) =
                 *(u32 *)(u8 *)&lbl_8038A158;
            break;
          case 0x1c:
            *(u32 *)(lbl_803863D8 + 0xa0) = uVar4;
            break;
          case 0x1f:
            *(u32 *)(lbl_803863D8 + 0xa0) =
                 *(u32 *)(u8 *)&lbl_8038A214;
          }
        }
      }
    }
  }
  return in_r0;
}
