#include "types.h"

extern u8 lbl_802272B8[];
extern u8 lbl_802B2BC0[];
extern s32 lbl_80385D60;
extern const f32 lbl_80387660;

void* fn_8003E900(s32 idx, u32 i);
void fn_80040C8C(void *arg0, void *arg1, s32 arg2, f32 farg0);

void fn_8004363C(s32 idx, s32 arg1, s32 arg2, u32 arg3, f32 farg4) {
    u8 *p;

    p = (u8*)fn_8003E900(idx, 0);
    if (p == NULL) {
        return;
    }
    if (*(s32*)(p + 0x300) == arg1) {
        return;
    }
    *(s32*)(p + 0x2F4) = arg1;
    *(s32*)(p + 0x2F8) = (s32)farg4;
    *(s32*)(p + 0x2FC) = arg2;
    if (arg3 == 0 && !(*(f32*)(p + 0x170) >= lbl_80387660)) {
        return;
    }
    if (*(s32*)(p + 0x2F4) < 5) {
        fn_80040C8C(p + 0x110, lbl_802272B8 + lbl_80385D60 * 0xA0 + *(s32*)(p + 0x2F4) * 0x20,
                    *(s32*)(p + 0x2FC), (f32)*(s32*)(p + 0x2F8));
    } else {
        fn_80040C8C(p + 0x110, lbl_802B2BC0, *(s32*)(p + 0x2FC), (f32)*(s32*)(p + 0x2F8));
    }
    *(s32*)(p + 0x300) = *(s32*)(p + 0x2F4);
    *(s32*)(p + 0x2F4) = -1;
}
