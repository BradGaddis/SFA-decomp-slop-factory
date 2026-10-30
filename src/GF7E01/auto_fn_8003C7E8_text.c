#include "types.h"

extern const f32 lbl_803874A8;
extern const f32 lbl_803874C0;
extern const f32 lbl_803874B4;

f32 fn_8003C7E8(f32 x) {
    f32 t = x + lbl_803874A8;

    t = t - (f32)(s32)t;
    if (t < lbl_803874C0) {
        t = lbl_803874B4 + t;
    }
    return t - lbl_803874A8;
}
