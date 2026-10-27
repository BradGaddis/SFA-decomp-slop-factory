#include "types.h"

extern s32 lbl_80386AA0;

u32 fn_8017A6F0(u32 arg0) {
    if (arg0 < 0x10000000U) {
        return arg0 + lbl_80386AA0;
    }
    return arg0;
}
