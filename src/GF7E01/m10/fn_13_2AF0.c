#include "types.h"

extern s32 fn_80110754(u32);
extern s32 fn_13_2ECC(s32, void *, s32);

s32 fn_13_2AF0(s32 a, u8 *p) {
    if (fn_80110754((u8)*(s16 *)(p + 0x14)) != 0) {
        return 0;
    }
    return fn_13_2ECC(a, p, 0);
}
