#include "types.h"

u32 fn_801E9944(u32 *, u32 *);
void fn_801EC140(u32);
void fn_801EC0BC(u32);
u32 fn_801EB2C0(u32, u32 *, u32, u32, u32);
void fn_801E98B4(u32);
u32 fn_801EB6D8(u32 arg0) {
    s32 sp10;
    s32 spC;
    u32 sp8;
    u32 res;

    res = fn_801E9944((u32 *) &spC, (u32 *) &sp8);
    if (res == 0) {
        if (res == 0) {
            if ((s32) arg0 == 0x90) {
                fn_801EC140(sp8);
            } else {
                fn_801EC0BC(sp8);
            }
        }
        res = fn_801EB2C0(sp8, (u32 *) &sp10, 2U, 3U, 1U);
        if (res == 0) {
            fn_801E98B4(sp10);
        }
        fn_801E98B4(spC);
    }
    return res;
}