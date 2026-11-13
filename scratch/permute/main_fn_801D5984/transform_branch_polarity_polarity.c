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
  if (!(iVar1 != 0)) {
      return uVar2;
  }
      uVar2 = fn_801CEB3C(0, 0xff000185);
      }
      else {
      iVar1 = *(s32 *)(param_1 + 0x1fb8);
      piVar4 = (s32 *)(iVar1 + 0xf80);
      if ((param_2 == 0) || (param_3 == 0) || (param_4 == 0)) {
      uVar2 = 0;
      piVar4[0] = 0;
      piVar4[1] = 0;
      piVar4[2] = 0;
      piVar4[3] = 0;
      piVar4[4] = 0;
      piVar4[5] = 0;
      piVar4[6] = 0;
      piVar4[7] = 0;
      piVar4[8] = 0;
      piVar4[9] = 0;
      piVar4[10] = 0;
      piVar4[11] = 0;
      piVar4[12] = 0;
      piVar4[13] = 0;
      piVar4[14] = 0;
      piVar4[15] = 0;
      piVar4[16] = 0;
      piVar4[17] = 0;
      piVar4[18] = 0;
      piVar4[19] = 0;
      piVar4[20] = 0;
      piVar4[21] = 0;
      piVar4[22] = 0;
      piVar4[23] = 0;
      piVar4[24] = 0;
      piVar4[25] = 0;
      piVar4[26] = 0;
      piVar4[27] = 0;
      piVar4[28] = 0;
      piVar4[29] = 0;
      piVar4[30] = 0;
      piVar4[31] = 0;
      piVar4[32] = 0;
      piVar4[33] = 0;
      piVar4[34] = 0;
      piVar4[35] = 0;
      piVar4[36] = 0;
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
