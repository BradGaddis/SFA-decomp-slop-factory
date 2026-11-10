#include "types.h"

extern f64 lbl_8036A2D8[];

void fn_801B09E8(f32 *arg0) {
    s32 i;
    s32 q;
    s32 p;
    s32 r;
    s32 idx;
    for (i = 0; i < 64; i++) {
        q = i / 8;
        p = i % 8;
        if (q % 2 == 0) {
            r = p * 2;
        } else {
            r = p * 2 + 1;
            q = q - 1;
        }
        idx = q * 8 + r;
        if (idx < 0 || idx >= 0x100) {
            for (;;) {
            }
        }
        arg0[idx] = (f32)lbl_8036A2D8[i];
    }
}
