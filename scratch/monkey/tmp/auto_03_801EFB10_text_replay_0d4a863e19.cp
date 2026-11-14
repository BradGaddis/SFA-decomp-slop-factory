/* Ghidra emitter builtins (x is the high part, y the low part). A raw decompiler body
 * names these but the lifting scaffold's prefix is not stored with it, so MWCC emitted a
 * CALL to an undefined function - `bl CONCAT11` - in a body the factory ranked best
 * (lane121 #293). Definitions use plain C types, so they cannot clash with a body's own
 * typedefs. */
#ifndef CONCAT11
#define CONCAT11(x, y) ((unsigned short)(((unsigned short)(unsigned char)(x) << 8) | (unsigned char)(y)))
#define CONCAT12(x, y) ((unsigned int)(((unsigned int)(unsigned char)(x) << 16) | (unsigned short)(y)))
#define CONCAT13(x, y) ((unsigned int)(((unsigned int)(unsigned char)(x) << 24) | (unsigned int)(y)))
#define CONCAT21(x, y) ((unsigned int)(((unsigned int)(unsigned short)(x) << 8) | (unsigned char)(y)))
#define CONCAT22(x, y) ((unsigned int)(((unsigned int)(unsigned short)(x) << 16) | (unsigned short)(y)))
#define CONCAT31(x, y) ((unsigned int)(((unsigned int)(x) << 8) | (unsigned char)(y)))
#define CONCAT44(x, y) ((unsigned long long)(((unsigned long long)(unsigned int)(x) << 32) | (unsigned int)(y)))
#define SUB41(x, y) ((unsigned char)((unsigned char)(x) - (unsigned char)(y)))
#define SUB42(x, y) ((unsigned short)((unsigned short)(x) - (unsigned short)(y)))
#define SUB84(x, y) ((unsigned int)((unsigned long long)(x) - (unsigned int)(y)))
#define CARRY4(x, y) ((unsigned int)(((unsigned long long)(unsigned int)(x) + (unsigned int)(y)) >> 32) & 1)
#endif

#include "types.h"


















#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" M2C_UNK CONCAT44(M2C_UNK, M2C_UNK);

extern "C" M2C_UNK CARRY4(M2C_UNK, M2C_UNK);

extern "C" M2C_UNK LZCOUNT(M2C_UNK);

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

extern "C" u8 lbl_8021C8E4[];
extern "C" f64 lbl_8021C8F0;
extern "C" char * fn_801EFB10(void)

{
  return (char *) (lbl_8021C8E4);
}
extern "C" int fn_801EFB1C(double param_1)

{
  int iVar1;
  m2c_bool bVar2;
  
  iVar1 = 0;
  if ((lbl_8021C8F0 <= param_1) && (iVar1 = -1, param_1 < *(f64 *)((u8 *)&lbl_8021C8F0 + 0x8))) {
    bVar2 = *(f64 *)((u8 *)&lbl_8021C8F0 + 0x10) <= param_1;
    if (bVar2) {
      param_1 = param_1 - *(f64 *)((u8 *)&lbl_8021C8F0 + 0x10);
    }
    iVar1 = (int)param_1;
    if (bVar2) {
      iVar1 = iVar1 + -0x80000000;
    }
  }
  return iVar1;
}
extern "C" void __save_fpr(void)

{
  int in_r11;
  u64 unaff_f14;
  u64 unaff_f15;
  u64 unaff_f16;
  u64 unaff_f17;
  u64 unaff_f18;
  u64 unaff_f19;
  u64 unaff_f20;
  u64 unaff_f21;
  u64 unaff_f22;
  u64 unaff_f23;
  u64 unaff_f24;
  u64 unaff_f25;
  u64 unaff_f26;
  u64 unaff_f27;
  u64 unaff_f28;
  u64 unaff_f29;
  u64 unaff_f30;
  u64 unaff_f31;
  
  *(u64 *)(in_r11 + -0x90) = unaff_f14;
  *(u64 *)(in_r11 + -0x88) = unaff_f15;
  *(u64 *)(in_r11 + -0x80) = unaff_f16;
  *(u64 *)(in_r11 + -0x78) = unaff_f17;
  *(u64 *)(in_r11 + -0x70) = unaff_f18;
  *(u64 *)(in_r11 + -0x68) = unaff_f19;
  *(u64 *)(in_r11 + -0x60) = unaff_f20;
  *(u64 *)(in_r11 + -0x58) = unaff_f21;
  *(u64 *)(in_r11 + -0x50) = unaff_f22;
  *(u64 *)(in_r11 + -0x48) = unaff_f23;
  *(u64 *)(in_r11 + -0x40) = unaff_f24;
  *(u64 *)(in_r11 + -0x38) = unaff_f25;
  *(u64 *)(in_r11 + -0x30) = unaff_f26;
  *(u64 *)(in_r11 + -0x28) = unaff_f27;
  *(u64 *)(in_r11 + -0x20) = unaff_f28;
  *(u64 *)(in_r11 + -0x18) = unaff_f29;
  *(u64 *)(in_r11 + -0x10) = unaff_f30;
  *(u64 *)(in_r11 + -8) = unaff_f31;
  return;
}
extern "C" void __restore_fpr(void)

{
  return;
}
extern "C" void __save_gpr(void)

{
  int in_r11;
  u32 unaff_r14;
  u32 unaff_r15;
  u32 unaff_r16;
  u32 unaff_r17;
  u32 unaff_r18;
  u32 unaff_r19;
  u32 unaff_r20;
  u32 unaff_r21;
  u32 unaff_r22;
  u32 unaff_r23;
  u32 unaff_r24;
  u32 unaff_r25;
  u32 unaff_r26;
  u32 unaff_r27;
  u32 unaff_r28;
  u32 unaff_r29;
  u32 unaff_r30;
  u32 unaff_r31;
  
  *(u32 *)(in_r11 + -0x48) = unaff_r14;
  *(u32 *)(in_r11 + -0x44) = unaff_r15;
  *(u32 *)(in_r11 + -0x40) = unaff_r16;
  *(u32 *)(in_r11 + -0x3c) = unaff_r17;
  *(u32 *)(in_r11 + -0x38) = unaff_r18;
  *(u32 *)(in_r11 + -0x34) = unaff_r19;
  *(u32 *)(in_r11 + -0x30) = unaff_r20;
  *(u32 *)(in_r11 + -0x2c) = unaff_r21;
  *(u32 *)(in_r11 + -0x28) = unaff_r22;
  *(u32 *)(in_r11 + -0x24) = unaff_r23;
  *(u32 *)(in_r11 + -0x20) = unaff_r24;
  *(u32 *)(in_r11 + -0x1c) = unaff_r25;
  *(u32 *)(in_r11 + -0x18) = unaff_r26;
  *(u32 *)(in_r11 + -0x14) = unaff_r27;
  *(u32 *)(in_r11 + -0x10) = unaff_r28;
  *(u32 *)(in_r11 + -0xc) = unaff_r29;
  *(u32 *)(in_r11 + -8) = unaff_r30;
  *(u32 *)(in_r11 + -4) = unaff_r31;
  return;
}
extern "C" void __restore_gpr(void)

{
  return;
}
extern "C" u64 __div2u(u32 param_1,u32 param_2,u32 param_3,u32 param_4)

{
  u32 uVar1;
  u32 uVar2;
  u32 uVar3;
  u32 uVar4;
  u32 uVar5;
  u32 uVar6;
  int iVar7;
  u32 uVar8;
  m2c_bool bVar9;
  m2c_bool bVar10;
  
  uVar1 = LZCOUNT(param_1);
  if (param_1 == 0) {
    uVar1 = LZCOUNT(param_2) + 0x20;
  }
  uVar6 = LZCOUNT(param_3);
  if (param_3 == 0) {
    uVar6 = LZCOUNT(param_4) + 0x20;
  }
  if (uVar1 <= uVar6) {
    iVar7 = 0x40 - (uVar6 + 1);
    uVar6 = uVar1 + iVar7;
    uVar1 = (0x40 - uVar1) - iVar7;
    if ((int)uVar1 < 0x20) {
      uVar4 = param_2 >> (uVar1 & 0x3f) | param_1 << (0x20 - uVar1 & 0x3f);
      uVar3 = param_1 >> (uVar1 & 0x3f);
    }
    else {
      uVar4 = param_1 >> (uVar1 - 0x20 & 0x3f);
      uVar3 = 0;
    }
    if ((int)uVar6 < 0x20) {
      uVar2 = param_1 << (uVar6 & 0x3f) | param_2 >> (0x20 - uVar6 & 0x3f);
      param_2 = param_2 << (uVar6 & 0x3f);
    }
    else {
      uVar2 = param_2 << (uVar6 - 0x20 & 0x3f);
      param_2 = 0;
    }
    bVar9 = false;
    do {
      bVar10 = CARRY4(param_2,(u32)bVar9) || CARRY4(param_2,param_2 + bVar9);
      param_2 = param_2 * 2 + (u32)bVar9;
      uVar6 = (u32)bVar10;
      bVar9 = CARRY4(uVar2,uVar6) || CARRY4(uVar2,uVar2 + uVar6);
      uVar2 = uVar2 * 2 + (u32)bVar10;
      uVar6 = (u32)bVar9;
      uVar5 = uVar4 * 2 + (u32)bVar9;
      uVar6 = uVar3 * 2 + (u32)(CARRY4(uVar4,uVar6) || CARRY4(uVar4,uVar4 + uVar6));
      uVar8 = uVar6 - (param_3 + (uVar5 < param_4));
      uVar3 = uVar6;
      *((s32 *) &uVar4) = uVar5;
      if (0 <= (int)uVar8) {
        *((s32 *) &uVar3) = uVar8;
        uVar4 = uVar5 - param_4;
      }
      bVar9 = 0 <= (int)uVar8 || param_3 <= uVar6 && (u32)(uVar5 < param_4) <= uVar6 - param_3;
      uVar1 = uVar1 - 1;
    } while (uVar1 != 0);
    return CONCAT44(param_2 * 2 + (u32)bVar9,
                    uVar2 * 2 +
                    (u32)(CARRY4(param_2,(u32)bVar9) || CARRY4(param_2,param_2 + bVar9)));
  }
  return 0;
}
extern "C" u64 __div2i(u32 param_1,u32 param_2,u32 param_3,u32 param_4)

{
  u32 uVar1;
  u32 uVar2;
  u32 uVar3;
  u32 uVar4;
  int iVar5;
  u32 uVar6;
  u32 uVar7;
  u32 uVar8;
  u32 uVar9;
  int iVar10;
  u32 uVar11;
  m2c_bool bVar12;
  m2c_bool bVar13;
  
  uVar1 = param_1 & 0x80000000;
  if (uVar1 != 0) {
    bVar12 = param_2 != 0;
    param_2 = -param_2;
    param_1 = -(bVar12 + param_1);
  }
  uVar2 = param_3 & 0x80000000;
  if (uVar2 != 0) {
    bVar12 = param_4 != 0;
    param_4 = -param_4;
    param_3 = -(bVar12 + param_3);
  }
  uVar3 = LZCOUNT(param_1);
  if (param_1 == 0) {
    uVar3 = LZCOUNT(param_2) + 0x20;
  }
  uVar9 = LZCOUNT(param_3);
  if (param_3 == 0) {
    uVar9 = LZCOUNT(param_4) + 0x20;
  }
  if (uVar9 < uVar3) {
    iVar10 = 0;
    iVar5 = 0;
  }
  else {
    iVar10 = 0x40 - (uVar9 + 1);
    uVar9 = uVar3 + iVar10;
    uVar3 = (0x40 - uVar3) - iVar10;
    if ((int)uVar3 < 0x20) {
      uVar7 = param_2 >> (uVar3 & ~0xFFFFFFC0) | param_1 << (0x20 - uVar3 & 0x3f);
      uVar6 = param_1 >> (uVar3 & 0x3f);
    }
    else {
      uVar7 = param_1 >> (uVar3 - 0x20 & 0x3f);
      uVar6 = 0;
    }
    if ((int)uVar9 < 0x20) {
      uVar4 = param_1 << (uVar9 & 0x3f) | param_2 >> (0x20 - uVar9 & 0x3f);
      param_2 = param_2 << (uVar9 & 0x3f);
    }
    else {
      uVar4 = param_2 << (uVar9 - 0x20 & 0x3f);
      param_2 = 0;
    }
    bVar12 = false;
    do {
      bVar13 = CARRY4(param_2,(u32)bVar12) || CARRY4(param_2,param_2 + bVar12);
      param_2 = param_2 * 2 + (u32)bVar12;
      uVar9 = (u32)bVar13;
      bVar12 = CARRY4(uVar4,uVar9) || CARRY4(uVar4,uVar4 + uVar9);
      uVar4 = uVar4 * 2 + (u32)bVar13;
      uVar9 = (u32)bVar12;
      uVar8 = uVar7 * 2 + (u32)bVar12;
      uVar9 = uVar6 * 2 + (u32)(CARRY4(uVar7,uVar9) || CARRY4(uVar7,uVar7 + uVar9));
      uVar11 = uVar9 - (param_3 + (uVar8 < param_4));
      uVar6 = uVar9;
      *((s32 *) &uVar7) = uVar8;
      if (0 <= (int)uVar11) {
        uVar6 = uVar11;
        uVar7 = uVar8 - param_4;
      }
      bVar12 = 0 <= (int)uVar11 || param_3 <= uVar9 && (u32)(uVar8 < param_4) <= uVar9 - param_3;
      uVar3 = uVar3 - 1;
    } while (uVar3 != 0);
    iVar10 = param_2 * 2 + (u32)bVar12;
    iVar5 = uVar4 * 2 + (u32)(CARRY4(param_2,(u32)bVar12) || CARRY4(param_2,param_2 + bVar12));
    if (uVar1 != uVar2) {
      bVar12 = iVar10 != 0;
      iVar10 = -iVar10;
      iVar5 = -((u32)bVar12 + iVar5);
    }
  }
  return CONCAT44(iVar10,iVar5);
}
extern "C" u64 __mod2u(u32 param_1,u32 param_2,u32 param_3,u32 param_4)

{
  u32 uVar1;
  u32 uVar2;
  u32 uVar3;
  u32 uVar4;
  u32 uVar5;
  u32 uVar6;
  int iVar7;
  u32 uVar8;
  m2c_bool bVar9;
  m2c_bool bVar10;
  
  uVar1 = LZCOUNT(param_1);
  if (param_1 == 0) {
    uVar1 = LZCOUNT(param_2) + 0x20;
  }
  uVar6 = LZCOUNT(param_3);
  if (param_3 == 0) {
    uVar6 = LZCOUNT(param_4) + 0x20;
  }
  if (uVar6 < uVar1) {
    return CONCAT44(param_2,param_1);
  }
  iVar7 = 0x40 - (uVar6 + 1);
  uVar6 = uVar1 + iVar7;
  uVar1 = (0x40 - uVar1) - iVar7;
  if ((int)uVar1 < 0x20) {
    uVar4 = param_2 >> (uVar1 & 0x3f) | param_1 << (0x20 - uVar1 & 0x3f);
    uVar3 = param_1 >> (uVar1 & 0x3f);
  }
  else {
    uVar4 = param_1 >> (uVar1 - 0x20 & 0x3f);
    uVar3 = 0;
  }
  if ((int)uVar6 < 0x20) {
    uVar2 = param_1 << (uVar6 & 0x3f) | param_2 >> (0x20 - uVar6 & 0x3f);
    param_2 = param_2 << (uVar6 & 0x3f);
  }
  else {
    uVar2 = param_2 << (uVar6 - 0x20 & 0x3f);
    param_2 = 0;
  }
  bVar9 = false;
  do {
    bVar10 = CARRY4(param_2,(u32)bVar9) || CARRY4(param_2,param_2 + bVar9);
    param_2 = param_2 * 2 + (u32)bVar9;
    uVar6 = (u32)bVar10;
    bVar9 = CARRY4(uVar2,uVar6) || CARRY4(uVar2,uVar2 + uVar6);
    uVar2 = uVar2 * 2 + (u32)bVar10;
    uVar6 = (u32)bVar9;
    uVar5 = uVar4 * 2 + (u32)bVar9;
    uVar6 = uVar3 * 2 + (u32)(CARRY4(uVar4,uVar6) || CARRY4(uVar4,uVar4 + uVar6));
    uVar8 = uVar6 - (param_3 + (uVar5 < param_4));
    uVar3 = uVar6;
    uVar4 = uVar5;
    if (0 <= (int)uVar8) {
      uVar3 = uVar8;
      uVar4 = uVar5 - param_4;
    }
    bVar9 = 0 <= (int)uVar8 || param_3 <= uVar6 && (u32)(uVar5 < param_4) <= uVar6 - param_3;
    uVar1 = uVar1 - 1;
  } while (uVar1 != 0);
  return CONCAT44(uVar4,uVar3);
}
extern "C" u64 fn_801EFFB0(u32 param_1,u32 param_2,u32 param_3,u32 param_4)

{
  m2c_bool bVar1;
  u32 uVar2;
  u32 uVar3;
  u32 uVar4;
  u32 uVar5;
  u32 uVar6;
  int iVar7;
  u32 uVar8;
  m2c_bool bVar9;
  m2c_bool bVar10;
  
  bVar1 = (int)param_1 < 0;
  if (bVar1) {
    bVar9 = param_2 != 0;
    param_2 = -param_2;
    param_1 = -(bVar9 + param_1);
  }
  if ((int)param_3 < 0) {
    bVar9 = param_4 != 0;
    param_4 = -param_4;
    param_3 = -(bVar9 + param_3);
  }
  uVar2 = LZCOUNT(param_1);
  if (param_1 == 0) {
    uVar2 = LZCOUNT(param_2) + 0x20;
  }
  uVar6 = LZCOUNT(param_3);
  if (param_3 == 0) {
    uVar6 = LZCOUNT(param_4) + 0x20;
  }
  if (uVar2 <= uVar6) {
    iVar7 = 0x40 - (uVar6 + 1);
    uVar6 = uVar2 + iVar7;
    uVar2 = (0x40 - uVar2) - iVar7;
    if ((int)uVar2 < 0x20) {
      uVar5 = param_2 >> (uVar2 & 0x3f) | param_1 << (0x20 - uVar2 & 0x3f);
      uVar4 = param_1 >> (uVar2 & 0x3f);
    }
    else {
      uVar5 = param_1 >> (uVar2 - 0x20 & 0x3f);
      uVar4 = 0;
    }
    if ((int)uVar6 < 0x20) {
      uVar3 = param_1 << (uVar6 & 0x3f) | param_2 >> (0x20 - uVar6 & 0x3f);
      uVar6 = param_2 << (uVar6 & 0x3f);
    }
    else {
      uVar3 = param_2 << (uVar6 - 0x20 & 0x3f);
      uVar6 = 0;
    }
    bVar9 = false;
    param_1 = uVar4;
    param_2 = uVar5;
    do {
      bVar10 = CARRY4(uVar6,(u32)bVar9) || CARRY4(uVar6,uVar6 + bVar9);
      uVar6 = uVar6 * 2 + (u32)bVar9;
      uVar4 = (u32)bVar10;
      bVar9 = CARRY4(uVar3,uVar4) || CARRY4(uVar3,uVar3 + uVar4);
      uVar3 = uVar3 * 2 + (u32)bVar10;
      uVar4 = (u32)bVar9;
      uVar5 = param_2 * 2 + (u32)bVar9;
      uVar4 = param_1 * 2 + (u32)(CARRY4(param_2,uVar4) || CARRY4(param_2,param_2 + uVar4));
      uVar8 = uVar4 - (param_3 + (uVar5 < param_4));
      param_1 = uVar4;
      param_2 = uVar5;
      if (0 <= (int)uVar8) {
        param_1 = uVar8;
        param_2 = uVar5 - param_4;
      }
      bVar9 = 0 <= (int)uVar8 || param_3 <= uVar4 && (u32)(uVar5 < param_4) <= uVar4 - param_3;
      uVar2 = uVar2 - 1;
    } while (uVar2 != 0);
  }
  if (bVar1) {
    return CONCAT44(-param_2,-((param_2 != 0) + param_1));
  }
  return CONCAT44(param_2,param_1);
}
extern "C" u64 __shl2i(int param_1,u32 param_2,u32 param_3)

{
  return CONCAT44(param_2 << (param_3 & 0x3f),
                  param_1 << (param_3 & 0x3f) | param_2 >> (0x20 - param_3 & 0x3f) |
                  param_2 << (param_3 - 0x20 & 0x3f));
}
extern "C" u64 __shr2u(u32 param_1,u32 param_2,u32 param_3)

{
  return CONCAT44(param_2 >> (param_3 & 0x3f) | param_1 << (0x20 - param_3 & 0x3f) |
                  param_1 >> (param_3 - 0x20 & 0x3f),param_1 >> (param_3 & 0x3f));
}
extern "C" u64 __shr2i(int param_1,u32 param_2,u32 param_3)

{
  u32 uVar1;
  
  uVar1 = param_2 >> (param_3 & 0x3f) | param_1 << (0x20 - param_3 & 0x3f);
  if (0 < (int)(param_3 - 0x20)) {
    uVar1 = uVar1 | param_1 >> (param_3 - 0x20 & 0x3f);
  }
  return CONCAT44(uVar1,param_1 >> (param_3 & 0x3f));
}
extern "C" double fn_801F012C(u32 param_1,u32 param_2)

{
  u32 uVar1;
  u32 uVar2;
  int iVar3;
  u32 uVar4;
  m2c_bool bVar5;
  m2c_bool bVar6;
  
  uVar1 = param_1 & 0x80000000;
  if (uVar1 != 0) {
    bVar5 = param_2 != 0;
    param_2 = -param_2;
    param_1 = -(bVar5 + param_1);
  }
  if (param_1 != 0 || param_2 != 0) {
    uVar4 = LZCOUNT(param_1) + ((LZCOUNT(param_1) << 0x1a) >> 0x1f & LZCOUNT(param_2));
    uVar2 = param_1 << (uVar4 & 0x3f) | param_2 >> (0x20 - uVar4 & 0x3f) |
            param_2 << (uVar4 - 0x20 & 0x3f);
    param_2 = param_2 << (uVar4 & 0x3f);
    iVar3 = 0x43e - uVar4;
    if ((0x3ff < (param_2 & 0x7ff)) && ((0x400 < (param_2 & 0x7ff) || ((param_2 & 0x800) != 0)))) {
      bVar5 = 0xfffff7ff < param_2;
      param_2 = param_2 + 0x800;
      bVar6 = CARRY4(uVar2,(u32)bVar5);
      uVar2 = uVar2 + bVar5;
      iVar3 = iVar3 + (u32)bVar6;
    }
    param_2 = uVar2 << 0x15 | param_2 >> 0xb;
    param_1 = uVar1 | iVar3 << 0x14 | uVar2 >> 0xb & 0xfffff;
  }
  return (double)(float)(double)CONCAT44(param_1,param_2);
}
extern "C" u64 fn_801F01E0(u64 param_1)

{
  m2c_bool bVar1;
  u32 uVar2;
  u32 uVar3;
  u32 uVar4;
  u32 local_8;
  u32 uStack_4;
  
  local_8 = (u32)(param_1 >> 0x20);
  uStack_4 = (u32)param_1;
  uVar3 = local_8 >> 0x14 & 0x7ff;
  if (uVar3 < 0x3ff) {
    uVar2 = 0;
    uStack_4 = 0;
  }
  else {
    uVar2 = local_8 & 0xfffff | 0x100000;
    uVar4 = uVar3 - 0x433;
    if ((int)uVar4 < 0) {
      uVar4 = -uVar4;
      uStack_4 = uStack_4 >> (uVar4 & 0x3f) | uVar2 << (uVar3 - 0x413 & 0x3f) |
                 uVar2 >> (uVar4 - 0x20 & 0x3f);
      uVar2 = uVar2 >> (uVar4 & 0x3f);
    }
    else {
      if (10 < (int)uVar4) {
        if ((param_1 & 0x8000000000000000) == 0) {
          uVar2 = 0x7fffffff;
          uStack_4 = 0xffffffff;
        }
        else {
          uVar2 = 0x80000000;
          uStack_4 = 0;
        }
        goto LAB_801f02a4;
      }
      uVar2 = uVar2 << (uVar4 & 0x3f) | uStack_4 >> (0x20 - uVar4 & 0x3f) |
              uStack_4 << (uVar3 - 0x453 & 0x3f);
      uStack_4 = uStack_4 << (uVar4 & 0x3f);
    }
    if ((param_1 & 0x8000000000000000) != 0) {
      bVar1 = uStack_4 != 0;
      uStack_4 = -uStack_4;
      uVar2 = -(bVar1 + uVar2);
    }
  }
LAB_801f02a4:
  return CONCAT44(uStack_4,uVar2);
}
