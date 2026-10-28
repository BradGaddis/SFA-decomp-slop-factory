#include "types.h"

typedef struct { u8 pad[0xA04]; u32 arr[1]; } S;
u32 fn_801D946C(S *arg0, s32 arg1) { return arg0->arr[arg1]; }
