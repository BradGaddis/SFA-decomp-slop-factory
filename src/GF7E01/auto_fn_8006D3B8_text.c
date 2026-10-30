#include "types.h"

extern s32 lbl_80385DE4;
extern const f32 lbl_80387E0C;
extern const f32 lbl_80387DE8;
extern const f32 lbl_80387E48;
extern f32 lbl_80385DEC;
extern f32 fn_8015F068(s32 v);

void fn_8006D3B8(void) {
    f32 v = fn_8015F068(lbl_80385DE4 >> 2);

    v = lbl_80387E0C * v;
    if (v > lbl_80387DE8) {
        v = lbl_80387DE8;
    }
    if (v < lbl_80387E48) {
        v = lbl_80387E48;
    }
    lbl_80385DEC = v;
}
