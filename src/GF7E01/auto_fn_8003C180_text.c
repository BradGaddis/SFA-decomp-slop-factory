#include "types.h"

extern const f32 lbl_803874A8;
extern const f32 lbl_803874AC;
extern const f32 lbl_803874B0;
extern const f32 lbl_803874B4;

extern f32 fn_8015F068(s32);

f32 fn_8003C180(u32 mode, f32 a, f32 b, f32 t) {
    f32 x;

    switch (mode) {
    case 0:
        t = t;
        break;
    case 1:
        t = fn_8015F068((s32) (lbl_803874AC * t - lbl_803874B0));
        t = lbl_803874A8 * t + lbl_803874A8;
        break;
    case 2:
        t = fn_8015F068((s32) (lbl_803874B0 * t));
        break;
    case 3:
        if (t > lbl_803874A8) {
            t = fn_8015F068((s32) (lbl_803874AC * t - lbl_803874B0));
            t = lbl_803874B4 - t;
            t = lbl_803874B4 - t * t;
        } else {
            t = fn_8015F068((s32) (lbl_803874AC * t - lbl_803874B0));
            t = lbl_803874B4 + t;
            t = t * t - lbl_803874B4;
        }
        t = lbl_803874A8 * t + lbl_803874A8;
        break;
    case 4:
        t = fn_8015F068((s32) (lbl_803874B0 * t));
        t = lbl_803874B4 - t;
        t = lbl_803874B4 - t * t;
        break;
    case 5:
        if (t > lbl_803874A8) {
            t = fn_8015F068((s32) (lbl_803874AC * t - lbl_803874B0));
            t = lbl_803874B4 - t;
            t = lbl_803874B4 - t * (t * t);
        } else {
            t = fn_8015F068((s32) (lbl_803874AC * t - lbl_803874B0));
            t = lbl_803874B4 + t;
            t = t * (t * t) - lbl_803874B4;
        }
        t = lbl_803874A8 * t + lbl_803874A8;
        break;
    case 6:
        t = fn_8015F068((s32) (lbl_803874B0 * t));
        t = lbl_803874B4 - t;
        t = lbl_803874B4 - t * (t * t);
        break;
    default:
        t = lbl_803874B4;
        break;
    }
    return (t * (b - a)) + a;
}
