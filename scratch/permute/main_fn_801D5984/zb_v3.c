typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef int undefined4;
typedef int M2C_UNK;

extern s32 fn_801CEA44();
extern undefined4 fn_801CEB3C();

undefined4 fn_801D5984(u32 param_1, u32 param_2, s32 param_3, s32 param_4)
{
  s32 iVar1;
  undefined4 uVar2;
  s32 iVar3;
  s32 iVar4;
  u32 uVar5;
  s32 *piVar4;

  iVar1 = fn_801CEA44();
  if (iVar1 != 0) {
    uVar2 = fn_801CEB3C(0, 0xff000185);
  }
  else {
    iVar1 = *(s32 *)(param_1 + 0x1fb8);
    piVar4 = (s32 *)(iVar1 + 0xf80);
    if ((param_2 == 0) || (param_3 == 0) || (param_4 == 0)) {
      uVar2 = 0;
      *(u32 *)((u8 *)piVar4 + 0) = 0;
      *(u32 *)((u8 *)piVar4 + 4) = 0;
      *(u32 *)((u8 *)piVar4 + 8) = 0;
      *(u32 *)((u8 *)piVar4 + 12) = 0;
      *(u32 *)((u8 *)piVar4 + 16) = 0;
      *(u32 *)((u8 *)piVar4 + 20) = 0;
      *(u32 *)((u8 *)piVar4 + 24) = 0;
      *(u32 *)((u8 *)piVar4 + 28) = 0;
      *(u32 *)((u8 *)piVar4 + 32) = 0;
      *(u32 *)((u8 *)piVar4 + 36) = 0;
      *(u32 *)((u8 *)piVar4 + 40) = 0;
      *(u32 *)((u8 *)piVar4 + 44) = 0;
      *(u32 *)((u8 *)piVar4 + 48) = 0;
      *(u32 *)((u8 *)piVar4 + 52) = 0;
      *(u32 *)((u8 *)piVar4 + 56) = 0;
      *(u32 *)((u8 *)piVar4 + 60) = 0;
      *(u32 *)((u8 *)piVar4 + 64) = 0;
      *(u32 *)((u8 *)piVar4 + 68) = 0;
      *(u32 *)((u8 *)piVar4 + 72) = 0;
      *(u32 *)((u8 *)piVar4 + 76) = 0;
      *(u32 *)((u8 *)piVar4 + 80) = 0;
      *(u32 *)((u8 *)piVar4 + 84) = 0;
      *(u32 *)((u8 *)piVar4 + 88) = 0;
      *(u32 *)((u8 *)piVar4 + 92) = 0;
      *(u32 *)((u8 *)piVar4 + 96) = 0;
      *(u32 *)((u8 *)piVar4 + 100) = 0;
      *(u32 *)((u8 *)piVar4 + 104) = 0;
      *(u32 *)((u8 *)piVar4 + 108) = 0;
      *(u32 *)((u8 *)piVar4 + 112) = 0;
      *(u32 *)((u8 *)piVar4 + 116) = 0;
      *(u32 *)((u8 *)piVar4 + 120) = 0;
      *(u32 *)((u8 *)piVar4 + 124) = 0;
      *(u32 *)((u8 *)piVar4 + 128) = 0;
      *(u32 *)((u8 *)piVar4 + 132) = 0;
      *(u32 *)((u8 *)piVar4 + 136) = 0;
      *(u32 *)((u8 *)piVar4 + 140) = 0;
      *(u32 *)((u8 *)piVar4 + 144) = 0;
    }
    else if (param_3 < *(s32 *)(param_1 + 0x2c) + 3) {
      uVar2 = fn_801CEB3C(param_1, 0xff000f1d);
    }
    else {
      piVar4[0] = param_2;
      iVar3 = 0;
      piVar4[1] = param_3;
      uVar5 = param_2 + param_4;
      piVar4[2] = param_4;
      piVar4[3] = param_2;
      piVar4[4] = 0;
      for (iVar3 = 0; iVar3 < ((param_3 - 1 < 0x10) ? (param_3 - 1) : 0x10); iVar3++) {
        piVar4[5] = uVar5;
        uVar5 = uVar5 + param_4;
        piVar4[6] = 0;
        piVar4 = piVar4 + 2;
      }
      uVar2 = 0;
    }
  }
  return uVar2;
}
