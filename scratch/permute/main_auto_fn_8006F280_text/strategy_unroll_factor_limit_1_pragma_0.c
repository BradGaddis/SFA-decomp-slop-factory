#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern s16 lbl_80385D98;
extern void *lbl_80385DD0;
extern const f32 lbl_80387DE8;
extern const f32 lbl_80387DEC;
extern const f32 lbl_80387E48;
extern const f32 lbl_80387FA4;
extern f32 fn_800624DC(u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32);

u32 fn_8006F280(u32 arg0, u32 arg1, f32 farg0, f32 farg1) {
    f32 sp[6];
    f32 t0;
    f32 t2;
    f32 t4;
    f32 t5;
    f32 q1;
    f32 q2;
    s32 r3v;

    sp[3] = lbl_80387DEC;
    sp[4] = M2C_FIELD(arg0, f32 *, 4);
    sp[5] = lbl_80387DEC;
    if ((void *) lbl_80385DD0 == NULL) {
        return 0U;
    }
    t5 = M2C_FIELD(arg0, f32 *, 0);
    t4 = M2C_FIELD(arg0, f32 *, 8);
    r3v = M2C_FIELD(lbl_80385DD0, s16 *, 0x3E);
    q1 = t5 * t5;
    q2 = t4 * t4;
    t2 = q1 + q2;
    if ((r3v < 0) || (t2 <= lbl_80387FA4)) {
        if (arg1 != 0) {
            M2C_FIELD(arg1, s16 *, 0) = -1;
            M2C_FIELD(arg1, s16 *, 4) = -1;
            M2C_FIELD(arg1, s16 *, 6) = lbl_80385D98;
            M2C_FIELD(arg1, f32 *, 8) = lbl_80387DEC;
            M2C_FIELD(arg1, f32 *, 0xC) = lbl_80387DE8;
            M2C_FIELD(arg1, f32 *, 0x10) = lbl_80387DEC;
            M2C_FIELD(arg1, f32 *, 0x2C) = lbl_80387E48;
            M2C_FIELD(arg1, f32 *, 0x20) = lbl_80387DEC;
            M2C_FIELD(arg1, f32 *, 0x24) = lbl_80387DEC;
            M2C_FIELD(arg1, f32 *, 0x28) = lbl_80387DEC;
            M2C_FIELD(arg1, s32 *, 0x30) = 0;
        }
        return 0U;
    }
    t0 = (f32) __frsqrte(t2);
    sp[1] = lbl_80387DEC;
    sp[0] = t5 * t0;
    sp[2] = t4 * t0;
    if (fn_800624DC((u32) r3v, 0U, 0U, (u32) &sp[3], (u32) &sp[0], arg1, lbl_80387DE8, t2 * t0, t5 * t0, t5, t4) >=
        lbl_80387DEC) {
        return -1U;
    }
    return 0U;
}
