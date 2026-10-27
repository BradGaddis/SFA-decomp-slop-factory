#include "types.h"

extern s32 lbl_80385AE0;
extern s32 lbl_80385AEC;
extern s32 lbl_80385B40;
extern s32 lbl_80385B44;
extern s32 lbl_80385B48;
extern s32 lbl_80385B4C;
extern f32 lbl_80385B50;
extern f32 lbl_80386C20;

void fn_8000DE20(void) {
    s32 temp_r0;
    s32 temp_r3;

    lbl_80385AE0 += 1;
    lbl_80385AEC += 0x444;
    if ((s32) lbl_80385B40 > -0x444) {
        lbl_80385B40 -= 0x444;
    }
    temp_r0 = lbl_80385B48 + 1;
    lbl_80385B48 = temp_r0;
    if (temp_r0 >= 0x3C) {
        temp_r3 = lbl_80385B44;
        lbl_80385B4C = temp_r3;
        lbl_80385B48 = 0;
        lbl_80385B44 = 0;
    }
    lbl_80385B50 += lbl_80386C20;
}
