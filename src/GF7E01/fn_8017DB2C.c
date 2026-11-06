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
undefined4 fn_8017DB2C(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 local_14 [3];
  undefined4 local_18;
  undefined4 local_1c;
  undefined4 local_20;
  undefined4 local_24;
  undefined4 local_28;
  undefined4 local_2c;
  undefined4 local_30;
  undefined4 uVar2;
  undefined4 iVar1;
iVar1 = fn_8017C5A8(param_3,local_14,&local_18,&local_1c,&local_20,&local_24,&local_28,&local_2c,
                      &local_30);
if (iVar1 != 0) {
  uVar2 = fn_8017DBD0(param_1,param_2,local_14[0],local_18,local_1c,local_20,local_24,local_28,
                      local_2c,local_30);
}
else {
  uVar2 = 0;
}
return uVar2;
}
