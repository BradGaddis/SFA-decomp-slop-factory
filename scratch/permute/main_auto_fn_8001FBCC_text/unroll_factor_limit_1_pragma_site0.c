#pragma ppc_unroll_factor_limit 1
#include "types.h"

typedef struct { f32 x, y, z; } Vec;

extern void fn_8001FB80();
extern void fn_8001FA30();
extern void fn_8001F928();
extern void fn_80024BB0(void *, s32);
extern u8 lbl_80385C90;
extern f32 lbl_80386EF8;
extern f32 lbl_80386F04;
extern u8 lbl_80223CE8[];
extern Vec lbl_80223460;

void fn_8001FBCC(u8 *arg0, s32 arg1) {
    u8 *temp_r31;

    temp_r31 = arg0 + 0xC0;
    *(void **)(arg0 + 0x24) = fn_8001FB80;
    *(void **)(arg0 + 0x2C) = fn_8001FA30;
    arg0[4] = 4;
    *(u16 *)(arg0 + 6) |= 1;
    *(s16 *)(arg0 + 0xE4) = 1;
    *(s16 *)(arg0 + 0xE0) = 1;
    *(s16 *)(arg0 + 0xDE) = lbl_80385C90 ? 1 : 1;
    *(f32 *)(arg0 + 0x9C) = lbl_80223460.x;
    *(f32 *)(arg0 + 0xA0) = lbl_80223460.y;
    *(f32 *)(arg0 + 0xA4) = lbl_80223460.z;
    *(f32 *)(arg0 + 0xEC) = lbl_80386F04;
    *(f32 *)(arg0 + 0xF0) = lbl_80386EF8;
    *(s16 *)(arg0 + 0xDC) = -1;
    if ((arg1 > 0) && (arg1 < 0xD8)) {
        fn_80024BB0(temp_r31, arg1);
        *(void **)(temp_r31 + 0) = &lbl_80223CE8[arg1 * 32];
        *(s16 *)(temp_r31 + 8) = 0x100;
        *(u16 *)(arg0 + 6) |= 2;
        *(void **)(temp_r31 + 4) = fn_8001F928;
    } else {
        *(u16 *)(arg0 + 6) &= ~2;
        *(void **)(temp_r31 + 4) = fn_8001F928;
    }
}
