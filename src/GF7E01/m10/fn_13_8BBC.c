#include "types.h"

extern s8 lbl_13_bss_1DA4[];
extern const f32 lbl_13_rodata_6A0[];
extern const f32 lbl_13_rodata_6BC[];

extern void fn_80091020(s16, f32);
extern s16 fn_800911D4(s32, u8 *, s32, s32, f32, f32);

void fn_13_8BBC(u8 *self) {
    s32 r;

    if (!lbl_13_bss_1DA4[0x21])
        return;
    r = -1;
    switch (*(s16 *) (lbl_13_bss_1DA4 + 6)) {
    case 23:
        r = 0x66;
        break;
    case 22:
        r = 0x69;
        break;
    case 21:
        r = 0x67;
        break;
    case 14:
        r = 0x68;
        break;
    case 24:
        r = 0x6B;
        break;
    case 28:
        r = 0x6C;
        break;
    case 31:
        r = 0x6C;
        break;
    case 27:
        r = 0x6D;
        break;
    }
    if (r >= 0) {
        fn_80091020(*(s16 *) (self + 0x234), lbl_13_rodata_6A0[0]);
        *(s16 *) (self + 0x234) = fn_800911D4(r, self + 0x80, 0, 0,
                                              lbl_13_rodata_6BC[0],
                                              lbl_13_rodata_6A0[0]);
    }
}
