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

extern u32 lbl_8021A9B8;
extern u32 lbl_8021AA54;
extern u32 lbl_8021AB04;
extern u32 fn_801AD398();
extern int fn_801D5B28();
extern u32 fn_801D6A94();
extern u32 fn_801D6B08();
extern u32 fn_801DFDBC();
extern u32 fn_801E0538();
extern int fn_801E099C();
extern int fn_801E09C0();
extern u32 fn_801E09E4();
extern u32 fn_801E0B94();
extern u32 fn_801E0E74();
extern u32 fn_801E0EBC();
extern int fn_801E3EE8();
extern int fn_801E5250();
extern u32 fn_801E52E4();
extern u32 memcpy();
extern u32 memset();
void fn_801DFFC8(int param_1, u32 * __restrict param_2) {
    u32 *self = param_2;
  u32 uVar2;
  int iVar1;
  bool bVar3;
  u32 iVar4;
  int iVar5;
  void *local_28;
  size_t local_24;
  int local_20 [2];
  
  iVar1 = fn_801E5250();
  if (iVar1 == 0) {
    fn_801E0538(((u8 *)&lbl_8021AB04 + 0x20));
    *self = 0;
  }
  else {
    uVar2 = fn_801E52E4(param_1);
    fn_801D6B08(uVar2,local_20);
    if ((local_20[0] != 0) && (*(int *)(param_1 + 0x58) == 0)) {
      iVar1 = *(int *)(param_1 + 0x1c);
      for (iVar4 = 0; iVar4 < iVar1; iVar4 = iVar4 + 1) {
        iVar5 = fn_801E5250(param_1);
        if (iVar5 == 0) {
          fn_801E0538(((u8 *)&lbl_8021A9B8 + 0x68));
          iVar5 = 0;
        }
        else {
          fn_801E52E4(param_1);
          iVar5 = fn_801D5B28();
        }
        if (iVar5 != 1) break;
        fn_801D6A94(uVar2,local_20[0]);
        *(int *)(param_1 + 0x88) = *(int *)(param_1 + 0x88) + 1;
        fn_801D6B08(uVar2,local_20);
      }
    }
    if (local_20[0] == 0) {
      *self = 0;
    }
    else {
      *(int *)(param_1 + 0x80) = *(int *)(param_1 + 0x80) + 1;
      *(int *)(param_1 + 0x7c) = local_20[0];
      *(u32 *)(param_1 + 0x8c) = *(u32 *)(local_20[0] + 0x58);
      *(u32 *)(param_1 + 0x90) = *(u32 *)(local_20[0] + 0x5c);
      *(int *)(param_1 + 0x94) = (int)*(char *)(local_20[0] + 0x6c);
      *(int *)(param_1 + 0x98) = (int)*(char *)(local_20[0] + 0x6d);
      *(int *)(param_1 + 0x9c) = (int)*(char *)(local_20[0] + 0x6e);
      *(u32 *)(param_1 + 0xa0) = *(u32 *)(local_20[0] + 0x3c);
      *(u32 *)(param_1 + 0xa4) = *(u32 *)(local_20[0] + 0x40);
      *(u32 *)(param_1 + 0xa8) = 0;
      fn_801DFDBC(param_1,local_20[0],self);
      iVar4 = **(int **)(local_20[0] + 0x38);
      iVar5 = (*(int **)(local_20[0] + 0x38))[1];
      iVar1 = fn_801E3EE8();
      if ((iVar1 == 1) && (*(int *)(param_1 + 0x180) != 0)) {
        if ((iVar4 == 0) || (iVar5 < 5)) {
          local_28 = (void *)0x0;
          local_24 = 0;
        }
        else {
          fn_801AD398(iVar4 + 4,iVar5 + -4,&local_28,&local_24);
        }
        if ((local_28 == (void *)0x0) || ((int)local_24 < 1)) {
          *(u32 *)(param_1 + 0x188) = 0;
          *(u32 *)(param_1 + 0x18c) = 0;
        }
        else {
          if ((int)*(size_t *)(param_1 + 0x184) < (int)local_24) {
            local_24 = *(size_t *)(param_1 + 0x184);
          }
          memset(*(void **)(param_1 + 0x180),0,*(size_t *)(param_1 + 0x184));
          memcpy(*(void **)(param_1 + 0x180),local_28,local_24);
          *(u32 *)(param_1 + 0x188) = *(u32 *)(param_1 + 0x180);
          *(size_t *)(param_1 + 0x18c) = local_24;
        }
        fn_801E09E4(param_1,*(u32 *)(param_1 + 0x188),*(u32 *)(param_1 + 0x18c));
      }
      if (*(int *)(param_1 + 0x1a4) < (int)self[0xb]) {
        fn_801E0B94(param_1);
      }
      *(u32 *)(param_1 + 0x1a4) = self[0xb];
      iVar1 = *(int *)(param_1 + 0xbc) >> 0x1f;
      iVar1 = param_1 + ((iVar1 * 8 | (u32)(*(int *)(param_1 + 0xbc) * 0x20000000 + iVar1) >> 0x1d)
                        - iVar1) * 0x14;
      if (*(int *)(iVar1 + 0xc4) == 0) {
        iVar1 = 0;
      }
      else {
        iVar1 = *(int *)(iVar1 + 0xcc);
      }
      bVar3 = iVar1 == 1;
      if ((int)(-*(u32 *)(param_1 + 0x188) | *(u32 *)(param_1 + 0x188)) < 0) {
        iVar1 = fn_801E09C0(param_1,bVar3);
        if (iVar1 == 1) {
          bVar3 = true;
        }
        else {
          bVar3 = false;
        }
      }
      fn_801E0E74(param_1,bVar3);
      uVar2 = 0;
      iVar1 = *(int *)(*local_20 + 0x58);
      if (iVar1 == 3) {
        if (*(char *)(local_20[0] + 0x6c) == '\0') {
          uVar2 = 2;
        }
      }
      else if (((iVar1 < 3) && (iVar1 != 0)) && (0 <= iVar1)) {
        uVar2 = 2;
      }
      else {
        fn_801E0538(((u8 *)&lbl_8021AA54 + 0x54));
      }
      iVar1 = fn_801E3EE8();
      if ((iVar1 == 1) && (iVar1 = fn_801E099C(param_1), iVar1 == 1)) {
        uVar2 = 2;
      }
      self[0x12] = uVar2;
      *(u32 *)(param_1 + 0xbc) = self[0xb];
      iVar1 = *(int *)(param_1 + 0xbc) >> 0x1f;
      iVar1 = param_1 + ((iVar1 * 8 | (u32)(*(int *)(param_1 + 0xbc) * 0x20000000 + iVar1) >> 0x1d)
                        - iVar1) * 0x14;
      if (*(int *)(iVar1 + 0xc4) == 0) {
        uVar2 = 0x11;
      }
      else {
        uVar2 = *(u32 *)(iVar1 + 0xd4);
      }
      fn_801E0EBC(param_1,uVar2);
    }
  }
  return;
}
