#include "types.h"

u32 fn_8017C6A8(u32, u32 *, u32 *, u32 *, u32 *);   /* extern */

u32 fn_8017DCE0(u32 arg0, u32 arg1, u32 arg2) {
    u32 sp14;
    u32 sp10;
    u32 spC;
    u32 sp8;

    if (fn_8017C6A8(arg2, &sp14, &sp10, &spC, &sp8) != 0U) {
        return fn_8017DD58(arg0, arg1, sp14, sp10, spC, sp8);
    }
    return 0U;
}
