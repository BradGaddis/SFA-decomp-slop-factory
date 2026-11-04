#include "types.h"

extern const f32 lbl_803874A8;
extern f32 lbl_803874AC;
extern const f32 lbl_803874B0;
extern f32 lbl_803874B4;

extern f32 fn_8015F068(s32 idx, f32 *base, f32 t);

void fn_8003B898(f32 *dst, f32 *src, f32 *tgt, u32 mode, f32 v) {
    f32 x;

    switch (mode) {
    case 0:
        v = v;
        break;
    case 1:
        x = fn_8015F068((s32) ((lbl_803874AC * v) - lbl_803874B0), src, v);
        v = (lbl_803874A8 * x) + lbl_803874A8;
        break;
    case 2:
        v = fn_8015F068((s32) (lbl_803874B0 * v), src, v);
        break;
    case 3:
        if (v > lbl_803874A8) {
            x = lbl_803874B4 - fn_8015F068((s32) ((lbl_803874AC * v) - lbl_803874B0), src, v);
            v = -(x * x - lbl_803874B4);
        } else {
            x = lbl_803874B4 + fn_8015F068((s32) ((lbl_803874AC * v) - lbl_803874B0), src, v);
            v = (x * x) - lbl_803874B4;
        }
        v = (lbl_803874A8 * v) + lbl_803874A8;
        break;
    case 4:
        x = lbl_803874B4 - fn_8015F068((s32) (lbl_803874B0 * v), src, v);
        v = -(x * x - lbl_803874B4);
        break;
    case 5:
        if (v > lbl_803874A8) {
            x = lbl_803874B4 - fn_8015F068((s32) ((lbl_803874AC * v) - lbl_803874B0), src, v);
            v = -(x * (x * x) - lbl_803874B4);
        } else {
            x = lbl_803874B4 + fn_8015F068((s32) ((lbl_803874AC * v) - lbl_803874B0), src, v);
            v = (x * (x * x)) - lbl_803874B4;
        }
        v = (lbl_803874A8 * v) + lbl_803874A8;
        break;
    case 6:
        x = lbl_803874B4 - fn_8015F068((s32) (lbl_803874B0 * v), src, v);
        v = -(x * (x * x) - lbl_803874B4);
        break;
    default:
        v = lbl_803874B4;
        break;
    }
    dst[0] = (v * (tgt[0] - src[0])) + src[0];
    dst[1] = (v * (tgt[1] - src[1])) + src[1];
    dst[2] = (v * (tgt[2] - src[2])) + src[2];
}
