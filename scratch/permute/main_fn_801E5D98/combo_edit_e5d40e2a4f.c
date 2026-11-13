#include "types.h"

typedef struct Block Block;
struct Block {
    Block *next;
    Block *prev;
    u32 size;
};

extern u32 lbl_80298300;
extern u32 fn_801D0B94();
void fn_801E5D98(int param_1)

{
  bool bVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  u32 uVar5;
  
  uVar5 = *(u32 *)(param_1 + 0x40);
  piVar2 = *(int **)(param_1 + 0x2a8);
  piVar4 = *(int **)(param_1 + 0x2a0);
  iVar3 = *(int *)(param_1 + 0x2a4);
  if (lbl_80298300 == 0) {
    bVar1 = false;
  }
  else if (*(int *)(param_1 + 0x294) == 1) {
    if (piVar2 == (int *)0x0) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
  }
  else {
    bVar1 = false;
  }
  if (bVar1) {
    if (piVar2 != (int *)0x0) {
      if (!lbl_80298300) {
        bVar1 = false;
      }
      else if (*piVar2 == 1) {
        if (piVar2[5] == 0) {
          bVar1 = false;
        }
        else {
          bVar1 = true;
        }
      }
      else {
        bVar1 = false;
      }
      if (((bVar1) && (lbl_80298300)) && (*(code_t **)(lbl_80298300 + 0x18) != (code_t *)0x0)) {
        (**(code_t **)(lbl_80298300 + 0x18))(piVar2[5]);
      }
    }
    (**(code_t **)(piVar4[0] + 0x14))(piVar4);
    fn_801D0B94(uVar5,iVar3 + 0xc0,piVar4,0,0);
  }
  return;
}
