#include "types.h"

extern const f32 lbl_803874A8;
extern f32 lbl_803874AC;
extern const f32 lbl_803874B0;
extern f32 lbl_803874B4;

extern f32 fn_8015F068(s32 idx, u32 arg1, f32 t);

s32 fn_8003BD40(s32 arg0, s32 arg1, u32 mode, f32 v) {
    f32 x;

    switch (mode) {
    case 0:
        v = v;
        break;
    case 1:
        x = fn_8015F068((s32) ((lbl_803874AC * v) - lbl_803874B0), arg1, v);
        v = (lbl_803874A8 * x) + lbl_803874A8;
        break;
    case 2:
        v = fn_8015F068((s32) (lbl_803874B0 * v), arg1, v);
        break;
    case 3:
        if (v > lbl_803874A8) {
            x = lbl_803874B4 - fn_8015F068((s32) ((lbl_803874AC * v) - lbl_803874B0), arg1, v);
            v = -(x * x - lbl_803874B4);
        } else {
            x = lbl_803874B4 + fn_8015F068((s32) ((lbl_803874AC * v) - lbl_803874B0), arg1, v);
            v = (x * x) - lbl_803874B4;
        }
        v = (lbl_803874A8 * v) + lbl_803874A8;
        break;
    case 4:
        x = lbl_803874B4 - fn_8015F068((s32) (lbl_803874B0 * v), arg1, v);
        v = -(x * x - lbl_803874B4);
        break;
    case 5:
        if (v > lbl_803874A8) {
            x = lbl_803874B4 - fn_8015F068((s32) ((lbl_803874AC * v) - lbl_803874B0), arg1, v);
            v = -(x * (x * x) - lbl_803874B4);
        } else {
            x = lbl_803874B4 + fn_8015F068((s32) ((lbl_803874AC * v) - lbl_803874B0), arg1, v);
            v = (x * (x * x)) - lbl_803874B4;
        }
        v = (lbl_803874A8 * v) + lbl_803874A8;
        break;
    case 6:
        x = lbl_803874B4 - fn_8015F068((s32) (lbl_803874B0 * v), arg1, v);
        v = -(x * (x * x) - lbl_803874B4);
        break;
    default:
        v = lbl_803874B4;
        break;
    }
    return (s32) ((v * (f32) ((u16) ((arg1 - arg0) + 0x8000) - 0x8000)) +
                  (f32) arg0);
}
