#include "types.h"

extern s32 lbl_803862E8;
extern f32 lbl_80385B08;

void fn_800FC6D4(void) {
    lbl_803862E8 = 0;
}

void fn_800FC6E0(u8* p) {
    *(f32*)(p + 0x38) = *(f32*)(p + 0x38) + lbl_80385B08;
    *(f32*)(p + 0x3C) = *(f32*)(p + 0x3C) - lbl_80385B08;
    if (*(f32*)(p + 0x3C) < 0.0f) {
        *(f32*)(p + 0x3C) = 0.0f;
    }
}
