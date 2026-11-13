#include "types.h"

typedef struct Block Block;
struct Block {
    Block *next;
    Block *prev;
    u32 size;
};

u32 fn_801EF7D0(int *param_1)

{
  u32 uVar1;
  
  uVar1 = 1;
  if (*param_1 != 0) {
    return uVar1;
  }
  if (param_1[1] != 0) {
    return uVar1;
  }
  if (param_1[2] != 0) {
    return uVar1;
  }
  return 0;
}
void __ptmf_scall(int param_1)

{
  int *in_r12;
  code_t *UNRECOVERED_JUMPTABLE;
  
  UNRECOVERED_JUMPTABLE = (code_t *)in_r12[2];
  if (0 <= in_r12[1]) {
    UNRECOVERED_JUMPTABLE =
         *(code_t **)(*(int *)(UNRECOVERED_JUMPTABLE + param_1 + *in_r12) + in_r12[1]);
  }
                    (*UNRECOVERED_JUMPTABLE)();
  return;
}
void fn_801EF828(u32 param_1,int param_2)

{
  int *in_r12;
  code_t *UNRECOVERED_JUMPTABLE;
  
  UNRECOVERED_JUMPTABLE = (code_t *)in_r12[2];
  if (0 <= in_r12[1]) {
    UNRECOVERED_JUMPTABLE =
         *(code_t **)(*(int *)(UNRECOVERED_JUMPTABLE + param_2 + *in_r12) + in_r12[1]);
  }
                    (*UNRECOVERED_JUMPTABLE)();
  return;
}
