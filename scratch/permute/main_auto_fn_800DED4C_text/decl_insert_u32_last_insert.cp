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
typedef void (*code_t)();

extern u32 lbl_803861DC;
extern u32 lbl_803861E0;
extern f32 lbl_803894F0;
extern u32 fn_800DABE8(int);
extern u32 fn_800DC5BC(void);
extern u32 fn_800DD68C(int,int,int);
extern "C" void fn_800DED4C(int param_1)

{
  unsigned char cVar1;
  unsigned char bVar2;
  unsigned char bVar3;
  int unaff_r2;
  int iQ;
  int unaff_r13;
  int uVar5;
    u32 b0;
  
  if ((*(u8 *)(param_1 + 4) & 1) != 0) {
    iQ = lbl_803861E0;
    cVar1 = *(unsigned char *)(iQ + 0x71);
    if (cVar1 == '\x02') {
      fn_800DC5BC();
    }
    else if (cVar1 == '\x05') {
      bVar2 = 0;
      if (*(unsigned char *)(iQ + 0x70) != '\0') {
        if (*(float *)(iQ + 0x6c) != lbl_803894F0) {
          bVar2 = 1;
        }
      }
      if (bVar2) {
        fn_800DABE8(param_1);
      }
      else {
        fn_800DD68C(param_1,0,1);
      }
    }
    else {
      if (cVar1 == '\x04') {
        uVar5 = 1;
      }
      else if (cVar1 == '\x01') {
        bVar3 = 0;
        bVar2 = bVar3;
        if (*(unsigned char *)(iQ + 0x70) != '\0') {
          if (*(float *)(iQ + 0x6c) != lbl_803894F0) {
            bVar2 = 1;
          }
        }
        if ((bVar2) &&
           (*(char *)(param_1 + *(u8 *)(lbl_803861DC + 0x55) + 9) != '\0')) {
          bVar3 = 1;
        }
        if (bVar3) {
          uVar5 = (u32)*(u8 *)(param_1 + *(u8 *)(lbl_803861DC + 0x55) + 9);
        }
        else {
          uVar5 = 1;
        }
      }
      else {
        bVar2 = 0;
        if (*(unsigned char *)(iQ + 0x70) != '\0') {
          if (*(float *)(iQ + 0x6c) != lbl_803894F0) {
            bVar2 = 1;
          }
        }
        uVar5 = ((bVar2) ? (u32)*(u8 *)(param_1 + *(u8 *)(lbl_803861DC + 0x55) + 9) : 0) + 1;
      }
      for (int iVar4 = 0; iVar4 < (int)uVar5; iVar4 = iVar4 + 1) {
        fn_800DD68C(param_1,iVar4,uVar5);
      }
    }
  }
  return;
}

