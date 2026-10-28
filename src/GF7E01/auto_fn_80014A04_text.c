#include "types.h"

extern void (*lbl_8021D328[])(s32, s32, s32);

s32 fn_80014A04(s32 arg0, s32 arg1, u32 index, s32 arg3) {
    lbl_8021D328[index & 7](arg0, arg1, arg3);
    return arg1;
}
