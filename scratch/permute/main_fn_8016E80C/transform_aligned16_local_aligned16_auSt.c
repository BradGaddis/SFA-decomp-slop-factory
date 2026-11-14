typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef long long s64;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef int int3;
typedef unsigned int uint3;
typedef unsigned char undefined;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned int uint;
typedef unsigned long ulong;
typedef long long longlong;
typedef unsigned long long ulonglong;
typedef int size_t;
typedef int ssize_t;
typedef unsigned char bool;
typedef unsigned char byte;
typedef int BOOL;
typedef int M2C_UNK;
typedef signed char M2C_UNK8;
typedef short M2C_UNK16;
typedef int M2C_UNK32;
typedef long long M2C_UNK64;
typedef void code;
#define true 1
#define false 0
#define NULL ((void *)0)
extern s32 lbl_802FA0B0;
extern s32 lbl_802FA2B0;
extern u8 lbl_803868F8;
extern u8 lbl_803868FC;
extern u8 lbl_80386968;
extern u8 lbl_80386A7C;
extern u8 lbl_8038ACDC;
extern u8 lbl_8038ACE0;
void fn_8016E80C(int *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  double dVar3;
  undefined1 __attribute__((aligned(16))) auStack_f0 [48];
  undefined1 __attribute__((aligned(16))) auStack_c0[52];
  undefined4 uStack_90;
  undefined4 uStack_8c;
  undefined4 uStack_88;
  undefined4 uStack_84;
  undefined4 uStack_80;
  undefined4 uStack_7c;
  undefined4 uStack_78;
  undefined4 uStack_74;
  undefined4 uStack_70;
  undefined4 uStack_6c;
  undefined4 uStack_68;
  undefined4 uStack_64;
  undefined4 uStack_60;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  
  *(int *)(&lbl_80386968) = param_1[0x1c];
  if (param_2 != 0) {
    fn_8015CE60(&lbl_802FA2B0,&lbl_802FA0B0,&uStack_60);
    dVar3 = (double)*(float *)(&lbl_8038ACDC);
    uStack_90 = uStack_60;
    *((s32 *) &uStack_8c) = uStack_50;
    uStack_88 = uStack_40;
    uStack_84 = uStack_30;
    uStack_80 = uStack_5c;
    uStack_7c = uStack_4c;
    uStack_78 = uStack_3c;
    uStack_74 = uStack_2c;
    uStack_70 = uStack_58;
    uStack_6c = uStack_48;
    uStack_68 = uStack_38;
    uStack_64 = uStack_28;
    fn_8013AFB8((double)*(float *)(&lbl_803868FC),(double)*(float *)(&lbl_803868F8),
                dVar3,(double)*(float *)(&lbl_8038ACE0),dVar3,dVar3,auStack_c0);
    fn_8013AD04(auStack_c0,&uStack_90,auStack_f0);
    fn_80187990(auStack_f0,param_1[8] + 0x1e,0);
  }
  param_1[param_1[0x1c] + 0x2d] = *param_1;
  iVar1 = param_1[1];
  param_1[1] = iVar1 + 1;
  param_1[param_1[0x1c] + 0x41] = iVar1;
  param_1[param_1[0x1d] + 0x3d] = *param_1 + 1;
  iVar1 = param_1[1];
  param_1[1] = iVar1 + 1;
  param_1[param_1[0x1d] + 0x51] = iVar1;
  fn_801827C4(param_1[0x1c],param_1[0x1d],0,3,1,0,0,0,0,0);
  if (param_1[2] == 0) {
    param_1[param_1[0x1c] + 0x55] = 0xff;
    iVar1 = param_1[0x1c];
    if (iVar1 == 0) {
      fn_80185370(0,0xf,0xf,0xf,8,0,0,0,1,0);
      fn_801855BC(param_1[0x1c],7,7,7,4,0,0,0,1,0,0,0);
    }
    else {
      iVar2 = param_1[0x22];
      if (*(char *)(iVar2 + 0x1e) == -1) {
        fn_80185370(iVar1,0,8,9,0xf,0,0,0,1,0);
      }
      else {
        fn_80185370(iVar1,*(undefined1 *)(iVar2 + 0x1a),*(undefined1 *)(iVar2 + 0x1b),
                    *(undefined1 *)(iVar2 + 0x1c),*(undefined1 *)(iVar2 + 0x1d),
                    *(char *)(iVar2 + 0x1e),0,0,1,0);
      }
      fn_801855BC(param_1[0x1c],7,7,7,0,0,0,0,1,0,0,0);
    }
  }
  else {
    param_1[param_1[0x1c] + 0x55] = 4;
    if ((*(uint *)param_1[0x22] & 0x8000000f) == 0x80000003) {
      fn_80185370(param_1[0x1c],0xf,8,10,0xf,0,0,*(uint *)(param_1[0x23] + 0x10) >> 0x1a & 3,1,0);
    }
    else {
      fn_80185370(param_1[0x1c],0xf,8,10,0xf,0,0,*(undefined4 *)(&lbl_80386A7C),1,0);
    }
    fn_801855BC(param_1[0x1c],7,4,5,7,0,0,0,1,0,0,0);
  }
  return;
}
