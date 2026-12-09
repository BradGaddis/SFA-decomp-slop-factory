#include "types.h"

typedef void (*code_t)();

extern u32 lbl_80298300[];
extern u32 fn_801D0B94();

typedef struct S2 {
    s32 kind;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    void *arg;
} S2;

void fn_801E5D98(int param_1) {
  s32 c;
  S2 *piVar2;
  u32 uVar5;
  int *piVar4;
  s32 iVar3;
  code_t fp;
  
  uVar5 = *(u32 *)(param_1 + 0x40);
  piVar2 = *(S2 **)(param_1 + 0x2a8);
  piVar4 = *(int **)(param_1 + 0x2a0);
  iVar3 = *(s32 *)(param_1 + 0x2a4);
  if (lbl_80298300[0] == 0) {
    c = 0;
  }
  else if (*(s32 *)(param_1 + 0x294) != 1) {
    c = 0;
  }
  else if (piVar2 == (S2 *)0x0) {
    c = 0;
  }
  else {
    c = 1;
  }
  if (c == 1) {
    if (piVar2 != (S2 *)0x0) {
      if (lbl_80298300[0] == 0) {
        c = 0;
      }
      else if (piVar2->kind != 1) {
        c = 0;
      }
      else if (piVar2->arg == 0) {
        c = 0;
      }
      else {
        c = 1;
      }
      if (c == 1) {
        void *arg = piVar2->arg;
        if ((lbl_80298300[0] != 0) && (*(code_t *)(lbl_80298300[0] + 0x18) != (code_t)0x0)) {
          fp = *(code_t *)(lbl_80298300[0] + 0x18);
          (*fp)(arg);
        }
      }
    }
    (*(code_t *)(*(u32 *)piVar4 + 0x14))(piVar4);
    fn_801D0B94(uVar5,iVar3 + 0xc0,piVar4,0,0);
  }
  return;
}
