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
extern u32 _DAT_cc006828;
extern u32 _DAT_cc006834;
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool fn_80200518(undefined4 param_1)

{
  int iVar1;
  int iVar2;
    u32 b0;
  undefined4 local_20 [3];
  
  _DAT_cc006828 = _DAT_cc006828 & 0x405 | 0xc0;
  local_20[0] = 0x40000000;
  iVar1 = fn_80200828(local_20,2,1);
  do {
  } while ((_DAT_cc006834 & 1) != 0);
  iVar2 = fn_80200828(param_1,4,0);
  do {
  } while ((_DAT_cc006834 & 1) != 0);
  _DAT_cc006828 = _DAT_cc006828 & 0x405;
  return iVar1 != 0 && iVar2 != 0;
}
