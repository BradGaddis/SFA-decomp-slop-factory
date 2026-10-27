#include "types.h"

s32 fn_8008E018(u32, s32, s32, s32, s32, s32);      /* extern */
extern u32 lbl_80385F00;
extern s32 lbl_80385F04;

s32 fn_8008DFAC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    if ((u32) lbl_80385F00 == 0U) {
        return -2;
    }
    lbl_80385F04 = 1;
    return fn_8008E018(lbl_80385F00, arg0, arg1, arg2, arg3, arg4);
}
