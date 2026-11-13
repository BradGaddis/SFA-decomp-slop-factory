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
      piVar4[0] = uVar2;
      piVar4[1] = uVar2;
      piVar4[2] = uVar2;
      piVar4[3] = uVar2;
      piVar4[4] = uVar2;
      piVar4[5] = uVar2;
      piVar4[6] = uVar2;
      piVar4[7] = uVar2;
      piVar4[8] = uVar2;
      piVar4[9] = uVar2;
      piVar4[10] = uVar2;
      piVar4[11] = uVar2;
      piVar4[12] = uVar2;
      piVar4[13] = uVar2;
      piVar4[14] = uVar2;
      piVar4[15] = uVar2;
      piVar4[16] = uVar2;
      piVar4[17] = uVar2;
      piVar4[18] = uVar2;
      piVar4[19] = uVar2;
      piVar4[20] = uVar2;
      piVar4[21] = uVar2;
      piVar4[22] = uVar2;
      piVar4[23] = uVar2;
      piVar4[24] = uVar2;
      piVar4[25] = uVar2;
      piVar4[26] = uVar2;
      piVar4[27] = uVar2;
      piVar4[28] = uVar2;
      piVar4[29] = uVar2;
      piVar4[30] = uVar2;
      piVar4[31] = uVar2;
      piVar4[32] = uVar2;
      piVar4[33] = uVar2;
      piVar4[34] = uVar2;
      piVar4[35] = uVar2;
      piVar4[36] = uVar2;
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
      while (1) {
        iVar4 = 0x10;
        if (param_3 - 1 < 0x10) {
          iVar4 = param_3 - 1;
        }
        if (iVar4 <= iVar3) break;
        piVar4[5] = uVar5;
        uVar5 = uVar5 + param_4;
        iVar3 = iVar3 + 1;
        piVar4[6] = 0;
        piVar4 = piVar4 + 2;
      }
      uVar2 = 0;
    }
  }
  return uVar2;
}
