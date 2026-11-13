#include "types.h"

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
typedef int bool;
typedef void (*code_t)();
#define true 1
#define false 0

extern u32 fn_80121FD8();
extern u32 fn_801223CC();
extern u32 fn_801225EC();
extern u32 lbl_8025FF90;
extern u32 lbl_802A2B60;
extern u32 lbl_802B2900;
extern f32 lbl_8038A7E8;
extern f32 lbl_8038A7EC;
extern f32 lbl_8038A7F0;
extern f32 lbl_8038A7F4;
extern f32 lbl_8038A7F8;
extern f32 lbl_8038A7FC;
extern f32 lbl_8038A800;
extern f32 lbl_8038A804;
extern f32 lbl_8038A808;
extern u32 lbl_8038B700;
extern u16 lbl_8038B704;
extern u32 fn_8001295C();
extern u32 fn_800131C4();
extern u16 fn_80015AB8();
extern int fn_8003D1D4();
extern u32 fn_80114BE8();
extern u32 fn_80121FD8();
extern u32 fn_801223CC();
extern u32 fn_801225EC();
int fn_80121C0C(u32 *param_1,float *param_2,u8 param_3)

{
  float fVar1;
  int unaff_r2;
  u32 *puVar2;
  int iVar3;
  u16 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  u32 local_68;
  u16 local_64;
  u8 auStack_60 [52];
  
  puVar2 = (u32 *)fn_80114BE8();
  if (puVar2 == (u32 *)0x0) {
    return 0;
  }
  iVar3 = fn_8003D1D4(&lbl_802B2900,puVar2,0xffffffff,0x130);
  if (iVar3 == 0) {
    return 0;
  }
  *(code_t **)(iVar3 + 0x2c) = (void (**)(...)) ((void (**)(...)) ((void (**)(...)) ((void (**)(...)) ((void (**)(...)) ((void (**)(...)) ((void (**)(...)) ((void (**)(...)) ((void (**)(...)) ((void (**)(...)) (fn_801225EC))))))))));
  *(u16 *)(iVar3 + 6) = *(u16 *)(iVar3 + 6) | 1;
  *(u32 *)(iVar3 + 0x11c) = 0xffffffff;
  switch(param_3) {
  default:
    fVar1 = *(float *)(u8 *)&lbl_8038A7EC;
    *(u32 *)(iVar3 + 0x118) = *(u32 *)(u8 *)&lbl_8038A7E8;
    *(u8 **)(iVar3 + 0x114) = (unsigned char *) ((u32 *)((u8 *)&lbl_8025FF90 + 0x10));
    *(u32 *)(iVar3 + 0x11c) = lbl_8025FF90;
    *(u8 *)(iVar3 + 0x120) = 0;
    *(u8 *)(iVar3 + 0x121) = 0;
    *(u8 *)(iVar3 + 0x122) = param_3;
    break;
  case 1:
    fVar1 = *(float *)(u8 *)&lbl_8038A7EC;
    *(u32 *)(iVar3 + 0x118) = *(u32 *)(u8 *)&lbl_8038A7E8;
    *(u8 **)(iVar3 + 0x114) = (unsigned char *) ((u32 *)((u8 *)&lbl_8025FF90 + 0x10));
    *(u8 *)(iVar3 + 0x122) = param_3;
    break;
  case 2:
    fVar1 = *(float *)(u8 *)&lbl_8038A7EC;
    *(u32 *)(iVar3 + 0x118) = *(u32 *)(u8 *)&lbl_8038A7F0;
    *(u8 **)(iVar3 + 0x114) = (unsigned char *) ((u32 *)((u8 *)&lbl_8025FF90 + 0x20));
    *(u8 *)(iVar3 + 0x122) = param_3;
    break;
  case 3:
    fVar1 = *(float *)(u8 *)&lbl_8038A7F8;
    *(u32 *)(iVar3 + 0x118) = *(u32 *)(u8 *)&lbl_8038A7F4;
    *(u8 **)(iVar3 + 0x114) = (unsigned char *) ((u32 *)((u8 *)&lbl_8025FF90 + 0x30));
    *(u32 *)(iVar3 + 0x11c) = lbl_8025FF90;
    *(u8 *)(iVar3 + 0x120) = 0;
    *(u8 *)(iVar3 + 0x121) = 0;
    *(u8 *)(iVar3 + 0x122) = param_3;
    break;
  case 4:
    iVar6 = 0;
    goto LAB_80121d5c;
  case 5:
    iVar6 = 4;
    goto LAB_80121d5c;
  case 6:
    iVar6 = 8;
LAB_80121d5c:
    fVar1 = *(float *)(u8 *)&lbl_8038A7F8;
    *(u32 *)(iVar3 + 0x118) = *(u32 *)(u8 *)&lbl_8038A7F4;
    *(u8 **)(iVar3 + 0x114) = (unsigned char *) ((u32 *)((u8 *)&lbl_8025FF90 + 0x40) + iVar6 * 4);
    *(u8 *)(iVar3 + 0x122) = param_3;
    break;
  case 7:
    iVar6 = 0;
    goto LAB_80121d94;
  case 8:
    iVar6 = 4;
    goto LAB_80121d94;
  case 9:
    iVar6 = 8;
LAB_80121d94:
    *(u32 *)(iVar3 + 0x118) = *(u32 *)(u8 *)&lbl_8038A7F4;
    fVar1 = *(float *)(u8 *)&lbl_8038A7F8;
    *(u8 **)(iVar3 + 0x114) = (unsigned char *) ((u32 *)((u8 *)&lbl_8025FF90 + 0x70) + iVar6 * 4);
    *(u32 *)(iVar3 + 0x11c) = lbl_8025FF90;
    *(u8 *)(iVar3 + 0x120) = 0;
    *(u8 *)(iVar3 + 0x121) = 0;
    *(u8 *)(iVar3 + 0x122) = param_3;
    break;
  case 10:
    fVar1 = *(float *)(u8 *)&lbl_8038A800;
    *(u32 *)(iVar3 + 0x118) = *(u32 *)(u8 *)&lbl_8038A804;
    *(u8 **)(iVar3 + 0x114) = (unsigned char *) ((u32 *)((u8 *)&lbl_8025FF90 + 0xc0));
    *(u8 *)(iVar3 + 0x122) = param_3;
    break;
  case 0xb:
    fVar1 = *(float *)(u8 *)&lbl_8038A808;
    *(u32 *)(iVar3 + 0x118) = *(u32 *)(u8 *)&lbl_8038A7F4;
    *(u8 **)(iVar3 + 0x114) = (unsigned char *) ((u32 *)((u8 *)&lbl_8025FF90 + 0xd0));
    *(u8 *)(iVar3 + 0x122) = param_3;
    break;
  case 0xf:
    fVar1 = *(float *)(u8 *)&lbl_8038A7FC;
    *(u32 *)(iVar3 + 0x118) = *(u32 *)(u8 *)&lbl_8038A7F4;
    *(u8 **)(iVar3 + 0x114) = (unsigned char *) ((u32 *)((u8 *)&lbl_8025FF90 + 0xa0));
    *(u32 *)(iVar3 + 0x11c) = lbl_8025FF90;
    *(u8 *)(iVar3 + 0x120) = 0;
    *(u8 *)(iVar3 + 0x121) = 0;
    *(u8 *)(iVar3 + 0x122) = param_3;
    break;
  case 0x14:
    fVar1 = *(float *)(u8 *)&lbl_8038A800;
    *(u32 *)(iVar3 + 0x118) = *(u32 *)(u8 *)&lbl_8038A7F4;
    *(u8 **)(iVar3 + 0x114) = (unsigned char *) ((u32 *)((u8 *)&lbl_8025FF90 + 0xb0));
    *(u32 *)(iVar3 + 0x11c) = lbl_8025FF90;
    *(u8 *)(iVar3 + 0x120) = 0;
    *(u8 *)(iVar3 + 0x121) = 0;
    *(u8 *)(iVar3 + 0x122) = param_3;
    break;
  case 0x15:
    fVar1 = *(float *)(u8 *)&lbl_8038A800;
    *(u32 *)(iVar3 + 0x118) = *(u32 *)(u8 *)&lbl_8038A7F4;
    *(u8 **)(iVar3 + 0x114) = (unsigned char *) ((u32 *)((u8 *)&lbl_8025FF90 + 0xe0));
    *(u8 *)(iVar3 + 0x122) = param_3;
    break;
  case 0x16:
    fVar1 = *(float *)(u8 *)&lbl_8038A800;
    *(u32 *)(iVar3 + 0x118) = *(u32 *)(u8 *)&lbl_8038A7F4;
    *(u8 **)(iVar3 + 0x114) = (unsigned char *) ((u32 *)((u8 *)&lbl_8025FF90 + 0xf0));
    *(u8 *)(iVar3 + 0x122) = param_3;
  }
  iVar5 = 0;
  iVar6 = iVar3;
  iVar7 = iVar3;
  do {
    *(u32 *)(iVar6 + 0x38) = *param_1;
    *(u32 *)(iVar6 + 0x3c) = param_1[1];
    *(u32 *)(iVar6 + 0x40) = param_1[2];
    *(u32 *)(iVar6 + 0x74) = *param_1;
    *(u32 *)(iVar6 + 0x78) = param_1[1];
    *(u32 *)(iVar6 + 0x7c) = param_1[2];
    *(float *)(iVar6 + 0xb0) = *param_2 * fVar1;
    *(float *)(iVar6 + 0xb4) = param_2[1] * fVar1;
    *(float *)(iVar6 + 0xb8) = param_2[2] * fVar1;
    local_68 = *(u32 *)(u8 *)&lbl_8038B700;
    local_64 = *(u16 *)(u8 *)&lbl_8038B704;
    uVar4 = fn_80015AB8(1);
    local_68._0_2_ = uVar4;
    local_68._2_2_ = fn_80015AB8(3);
    local_64 = fn_80015AB8(2);
    *(u16 *)(iVar7 + 0xec) = local_68._0_2_;
    *(u16 *)(iVar7 + 0xee) = local_68._2_2_;
    *(u16 *)(iVar7 + 0xf0) = local_64;
    fn_8001295C(auStack_60,&local_68,4);
    fn_800131C4(iVar6 + 0xb0,iVar6 + 0xb0,auStack_60);
    iVar5 = iVar5 + 1;
    iVar7 = iVar7 + 6;
    iVar6 = iVar6 + 0xc;
  } while (iVar5 < 5);
  if (*(u32 *)((u8 *)&lbl_802A2B60 + 0x13c) == '\x02') {
    *(code_t **)(iVar3 + 0x20) = (void (**)(...)) ((void (**)(...)) ((void (**)(...)) ((void (**)(...)) ((void (**)(...)) ((void (**)(...)) ((void (**)(...)) ((void (**)(...)) ((void (**)(...)) ((void (**)(...)) (fn_80121FD8))))))))));
  }
  else {
    *(code_t **)(iVar3 + 0x20) = (void (**)(...)) ((void (**)(...)) ((void (**)(...)) ((void (**)(...)) ((void (**)(...)) ((void (**)(...)) ((void (**)(...)) ((void (**)(...)) ((void (**)(...)) ((void (**)(...)) (fn_801223CC))))))))));
  }
  *(u32 **)(iVar3 + 0x128) = puVar2;
  *(u32 *)(iVar3 + 300) = *puVar2;
  return iVar3;
}
