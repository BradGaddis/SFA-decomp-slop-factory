#include "types.h"

extern const f32 lbl_803874A8;
extern const f32 lbl_803874AC;
extern const f32 lbl_803874B0;
extern const f32 lbl_803874B4;

f32 fn_8015F068(s32 x);

void fn_8003BAB4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0) {
    f32 v = farg0;
    f32 t;
    f32 r;
    s32 a0;
    s32 a1;

    switch (arg3) {
    case 0:
        v = farg0;
        break;
    case 1:
        v = lbl_803874A8 * fn_8015F068((s32) (lbl_803874AC * v - lbl_803874B0)) + lbl_803874A8;
        break;
    case 2:
        v = fn_8015F068((s32) (lbl_803874B0 * v));
        break;
    case 3:
        if (v > lbl_803874A8) {
            t = lbl_803874B4 - fn_8015F068((s32) (lbl_803874AC * v - lbl_803874B0));
            r = lbl_803874B4 - t * t;
        } else {
            t = lbl_803874B4 + fn_8015F068((s32) (lbl_803874AC * v - lbl_803874B0));
            r = t * t - lbl_803874B4;
        }
        v = lbl_803874A8 * r + lbl_803874A8;
        break;
    case 4:
        t = lbl_803874B4 - fn_8015F068((s32) (lbl_803874B0 * v));
        v = lbl_803874B4 - t * t;
        break;
    case 5:
        if (v > lbl_803874A8) {
            t = lbl_803874B4 - fn_8015F068((s32) (lbl_803874AC * v - lbl_803874B0));
            r = lbl_803874B4 - t * t * t;
        } else {
            t = lbl_803874B4 + fn_8015F068((s32) (lbl_803874AC * v - lbl_803874B0));
            r = t * t * t - lbl_803874B4;
        }
        v = lbl_803874A8 * r + lbl_803874A8;
        break;
    case 6:
        t = lbl_803874B4 - fn_8015F068((s32) (lbl_803874B0 * v));
        v = lbl_803874B4 - t * t * t;
        break;
    default:
        v = lbl_803874B4;
        break;
    }
    a1 = M2C_FIELD(arg1, s32 *, 0);
    M2C_FIELD(arg0, s32 *, 0) =
        (s32) (v * (f32) (M2C_FIELD(arg2, s32 *, 0) - a1) + (f32) a1);
    a0 = M2C_FIELD(arg1, s32 *, 4);
    M2C_FIELD(arg0, s32 *, 4) =
        (s32) (v * (f32) (M2C_FIELD(arg2, s32 *, 4) - a0) + (f32) a0);
    t = M2C_FIELD(arg1, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 8) = v * (M2C_FIELD(arg2, f32 *, 8) - t) + t;
}
