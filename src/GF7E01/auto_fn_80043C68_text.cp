#include "types.h"

extern u8 *lbl_80385D58;
extern const f32 lbl_80387674;
extern f32 lbl_80387678;
extern const f32 lbl_8038767C;
extern void fn_80043D24();
extern void fn_80043D20();

void fn_80043C68(u8 *arg0) {
    u32 var_r0;
    s32 n;

    if (lbl_80385D58 != NULL) {
        var_r0 = (u32)(lbl_80385D58 + *(s32 *)(lbl_80385D58 + 4));
    } else {
        var_r0 = 0;
    }
    *(u32 *)(arg0 + 0x17C) = var_r0;
    if (lbl_80385D58 != NULL) {
        n = *(s32 *)(lbl_80385D58 + 8);
    } else {
        n = 0;
    }
    *(s32 *)(arg0 + 0x180) = n;
    if (*(s32 *)(arg0 + 0x180) > 1) {
        *(f32 *)(arg0 + 0x184) = (f32)((*(s32 *)(arg0 + 0x180) * 0xF) - 0x1E);
    } else {
        *(f32 *)(arg0 + 0x184) = lbl_80387678;
    }
    *(f32 *)(arg0 + 0x184) = *(f32 *)(arg0 + 0x184) - lbl_8038767C;
    *(f32 *)(arg0 + 0x188) = lbl_80387674;
    *(u32 *)(arg0 + 0x20) = (u32)fn_80043D24;
    *(u32 *)(arg0 + 0x24) = (u32)fn_80043D20;
}
