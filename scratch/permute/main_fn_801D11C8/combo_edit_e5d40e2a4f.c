#include "types.h"

typedef struct Block Block;
struct Block {
    Block *next;
    Block *prev;
    u32 size;
};

extern u32 lbl_8036CE28;
extern int fn_801B7584();
extern u32 fn_801CEB3C();
extern u32 memcpy();
u32 fn_801D11C8(int param_1)

{
  u32 uVar1;
  int iVar2;
  int *piVar3;
  
  piVar3 = *(int **)(param_1 + 0x1fb8);
  iVar2 = *piVar3;
  if (iVar2 == 0) {
    uVar1 = 0;
  }
  else {
    *(u32 *)((u8 *)&lbl_8036CE28 + 0x58) = piVar3[1];
    *(u32 *)((u8 *)&lbl_8036CE28 + 0x5c) = piVar3[2];
    *(u32 *)((u8 *)&lbl_8036CE28 + 0x60) = piVar3[3];
    *(u32 *)((u8 *)&lbl_8036CE28 + 0x64) = piVar3[4];
    *(u32 *)((u8 *)&lbl_8036CE28 + 0x68) = piVar3[5];
    *(u32 *)((u8 *)&lbl_8036CE28 + 0x6c) = piVar3[6];
    *(u32 *)((u8 *)&lbl_8036CE28 + 0x70) = piVar3[7];
    *(u32 *)((u8 *)&lbl_8036CE28 + 0x74) = piVar3[8];
    *(u32 *)((u8 *)&lbl_8036CE28 + 0x78) = piVar3[9];
    memcpy((u32 *)((u8 *)&lbl_8036CE28 + 0x50),piVar3 + 10,8);
    memcpy((u32 *)((u8 *)&lbl_8036CE28 + 0x10),piVar3 + 0xc,0x40);
    *(u32 *)((u8 *)&lbl_8036CE28 + 0xc) = piVar3[0x3e0];
    *(u32 *)((u8 *)&lbl_8036CE28 + 0x8) = piVar3[0x3e1];
    *(u32 *)((u8 *)&lbl_8036CE28 + 0x4) = piVar3[0x3e2];
    iVar2 = fn_801B7584(iVar2);
    if (iVar2 == 0) {
      uVar1 = 0;
      *piVar3 = 0;
    }
    else {
      uVar1 = fn_801CEB3C(param_1,0xff000f0c);
    }
  }
  return uVar1;
}
