#include "types.h"

extern const f32 lbl_803874C0;
extern const f32 lbl_803874B4;

f32 fn_8003C844(f32 x) {
    f32 r = x - (f32)(s32)x;

    if (r < lbl_803874C0) {
        r = lbl_803874B4 + r;
    }
    return r;
}
