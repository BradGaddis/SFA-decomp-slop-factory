#include "types.h"

extern s16 lbl_80234558[];
extern const f32 lbl_80388780;
extern const f32 lbl_80388784;

extern u32 fn_80160E14(s16, s32, void *);
extern f32 fn_80070A88(s16, void *, f32);
extern void fn_80016D70(s16, void *, f32);

void fn_80097F84(u8 *a) {
    __declspec(align(16)) u8 buf[0x10];
    s32 off;
    f32 t;

    off = (*(s16 *)(a + 224)) * 0x54;
    if (fn_80160E14(*(s16 *)((u8 *)lbl_80234558 + off), -1, buf) != 0) {
        t = fn_80070A88(*(s16 *)((u8 *)lbl_80234558 + off), a + 264, lbl_80388780) * *(f32 *)(a + 256);
        if (t > lbl_80388784) {
            fn_80016D70(*(s16 *)((u8 *)lbl_80234558 + off), a + 264, t);
        }
    }
}
