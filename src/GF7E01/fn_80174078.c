#include "types.h"

u32 fn_8015FFD4(u32);
void fn_801750C4(u32, u32);
void fn_801766C0(u32, u32);

s32 fn_80174078(u32 arg0, u32 arg1, u32 arg2) {
    u32 p = fn_8015FFD4(arg0);

    if (p == 0) {
        return 0;
    }
    fn_801750C4(p, arg0);
    fn_801766C0(arg1, arg2);
    return 1;
}
