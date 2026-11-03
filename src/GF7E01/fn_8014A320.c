#include "types.h"

extern f32 lbl_8038AA08;
extern f32 lbl_8038AA0C;
extern f32 lbl_8038AA10;
extern f32 lbl_8038AA14;
extern f32 lbl_8038AA18;
extern f32 lbl_8038AA20;
extern f32 lbl_8038AA24;
extern void (*lbl_8038587C)();
extern s32 fn_80149EA4();

s32 fn_8014A320(u8 *arg0, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5) {
    u8 i;

    if (f1 < lbl_8038AA08 || f1 > lbl_8038AA0C
        || f2 < lbl_8038AA10 || f2 > lbl_8038AA14
        || f3 < lbl_8038AA08 || f3 > lbl_8038AA0C
        || f4 < lbl_8038AA08 || f4 > lbl_8038AA0C
        || f5 < lbl_8038AA08 || f5 > lbl_8038AA18) {
        return 0;
    }
    *(f32 *) (arg0 + 0xF0) = f1;
    *(f32 *) (arg0 + 0x118) = f3;
    *(f32 *) (arg0 + 0x11C) = f4;
    if (*(f32 *) (arg0 + 0x11C) < lbl_8038AA20) {
        *(f32 *) (arg0 + 0x11C) = lbl_8038AA20;
    }
    *(f32 *) (arg0 + 0x11C) = lbl_8038AA0C
        - (lbl_8038AA20 + lbl_8038AA24 * *(f32 *) (arg0 + 0x11C));
    for (i = 0; i < 6; i++) {
        (*lbl_8038587C)(*(u32 *) (arg0 + i * 0x14 + 0xC));
    }
    for (i = 0; i < 6; i++) {
        (*lbl_8038587C)(*(u32 *) (arg0 + i * 0x14 + 0x84));
    }
    if (*(s32 *) (arg0 + 0x120) != 0) {
        for (i = 0; i < 3; i++) {
            (*lbl_8038587C)(*(u32 *) (arg0 + i * 4 + 0x124));
        }
    }
    return fn_80149EA4(arg0, f1, f2, f3, f4, f5);
}
