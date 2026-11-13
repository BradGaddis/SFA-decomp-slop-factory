#include "types.h"

typedef struct Block Block;
struct Block {
    Block *next;
    Block *prev;
    u32 size;
};

extern u32 lbl_802FA458;
extern u32 lbl_802FA5EC;
extern u32 lbl_80386958;
u32 fn_80169430(u32 param_1)

{
  u32 *puVar1;
  u32 uVar2;
  u32 *puVar3;
  int unaff_r13;
  u32 *puVar4;
  
  lbl_802FA5EC = param_1;
  puVar3 = &lbl_802FA458 + param_1 % 0x65;
  while( true ) {
    puVar1 = (u32 *)*puVar3;
    if (param_1 == *puVar1) break;
    if (param_1 > *puVar1) {
      puVar3 = puVar1 + 1;
    }
    else {
      puVar3 = puVar1 + 2;
    }
  }
  if (puVar1 == &lbl_802FA5EC) {
    return 0xffffffff;
  }
  if ((u32 *)puVar1[1] == &lbl_802FA5EC) {
    *puVar3 = puVar1[2];
  }
  else if ((u32 *)puVar1[2] == &lbl_802FA5EC) {
    *puVar3 = puVar1[1];
  }
  else {
    puVar4 = puVar1 + 2;
    while (uVar2 = *puVar4, *(u32 **)(uVar2 + 4) != &lbl_802FA5EC) {
      puVar4 = puVar1 + 1;
    }
    *puVar4 = *(u32 *)(uVar2 + 8);
    *(u32 *)(uVar2 + 4) = puVar1[1];
    *(u32 *)(uVar2 + 8) = puVar1[2];
    *puVar3 = uVar2;
  }
  puVar1[1] = *(u32 *)(u8 *)&lbl_80386958;
  *(u32 **)((u8 *)&lbl_80386958) = puVar1;
  return 0;
}
