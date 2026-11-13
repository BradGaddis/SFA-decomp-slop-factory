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
void fn_801F862C(int param_1,int param_2)

{
  char cVar1;
  char cVar2;
  char *pcVar3;
  int iVar4;
  uint uVar5;
  char *pcVar6;
  
  if (-1 < param_2) {
    if ((int)(uint)*(byte *)(param_1 + 4) <= param_2) {
      return;
    }
    iVar4 = param_1 + param_2;
    pcVar6 = (char *)(iVar4 + 5);
    uVar5 = (uint)(char)(*(char *)(iVar4 + 5) + -0x30);
    if (uVar5 == 5) {
      pcVar3 = (char *)(param_1 + (uint)*(byte *)(param_1 + 4) + 5);
      do {
        pcVar3 = pcVar3 + -1;
        if (pcVar3 <= pcVar6) break;
      } while (*pcVar3 == '0');
      if (pcVar3 == pcVar6) {
        uVar5 = *(byte *)(iVar4 + 4) & 1;
      }
      else {
        uVar5 = 1;
      }
    }
    else {
      uVar5 = ((int)(uVar5 ^ 5) >> 1) - ((uVar5 ^ 5) & uVar5) >> 0x1f;
    }
    for (; param_2 != 0; param_2 = param_2 + -1) {
      pcVar6 = pcVar6 + -1;
      cVar1 = pcVar6[0] + (char)uVar5;
      cVar2 = cVar1 + -0x30;
      uVar5 = (int)cVar2 ^ 9;
      uVar5 = -((int)(((int)uVar5 >> 1) - (uVar5 & (int)cVar2)) >> 0x1f);
      if ((uVar5 == 0) && (cVar2 != '\0')) {
        *pcVar6 = cVar1;
        break;
      }
    }
    if (uVar5 != 0) {
      *(short *)(param_1 + 2) = *(short *)(param_1 + 2) + 1;
      *(undefined1 *)(param_1 + 4) = 1;
      *(undefined1 *)(param_1 + 5) = 0x31;
      return;
    }
    if (param_2 != 0) {
      *(char *)(param_1 + 4) = (char)param_2;
      return;
    }
  }
  *(undefined2 *)(param_1 + 2) = 0;
  *(undefined1 *)(param_1 + 4) = 1;
  *(undefined1 *)(param_1 + 5) = 0x30;
  return;
}
