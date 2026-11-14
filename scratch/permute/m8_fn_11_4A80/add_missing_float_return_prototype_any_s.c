#include "types.h"

extern void fn_11_4DA0();
extern void fn_11_4E58();
extern void fn_11_4F94();
extern void fn_11_5440();
extern u8 lbl_11_rodata_640[];
extern f32 lbl_11_rodata_680[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802B2900[];

extern u8 *fn_8003D1D4(void *, s32, s32, s32);
extern void fn_8002010C(void *, s32, s32);
extern void fn_8001F4C0(void *, s32);
extern void fn_80025FD0(void *, s32, void *, s32);
extern void fn_80067D2C(s32, void *, s32, void *, s32);

s32 fn_11_4A80(s32 arg0) {
    u8 *p;
    u8 *e;
    u32 i;

    e = lbl_11_rodata_640 + 0xE;
    for (i = 0; i < 6; i++) {
        /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
        p = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x180);
        if (p != NULL) {
            fn_8002010C(p, 4, *(u16 *) (lbl_11_rodata_640 + 0x16));
            *(u16 *) (p + 0xC8) = 0xA00;
            if (*(u8 *) (lbl_11_rodata_640 + 0x1A) & 2) {
                *(u16 *) (p + 0xC8) |= 0xC000;
            }
            fn_8001F4C0(p, *(u16 *) e);
            *(s16 *) (p + 0xE4) = 0;
            *(s32 *) (p + 0xA8) = *(u16 *) (lbl_11_rodata_640 + 0x10);
            if (*(u8 *) (lbl_802A2B60 + 0x13E) == 1 &&
                *(s16 *) (lbl_11_rodata_640 + 0x12) == 0x94) {
                *(s32 *) (p + 0xA8) = 0x59C;
            }
            *(u16 *) (p + 0x16C) = *(u16 *) (lbl_11_rodata_640 + 0x18);
            if (*(s16 *) (lbl_11_rodata_640 + 0x12) >= 0) {
                fn_80025FD0(p, *(s16 *) (lbl_11_rodata_640 + 0x12), p, 0x1FF);
                if (*(s16 *) (lbl_11_rodata_640 + 0x12) == 0x29F) {
                    fn_80067D2C(0x2A0, p, 0, p + 0x40, 0x200E);
                }
            }
            *(void **) (p + 0x20) = (void *) fn_11_4F94;
            *(void **) (p + 0x24) = (void *) fn_11_5440;
            *(void **) (p + 0x2C) = (void *) fn_11_4E58;
            *(void **) (p + 0xC4) = (void *) fn_11_4DA0;
            *(f32 *) (p + 0x80) = lbl_11_rodata_680[i * 3];
            *(f32 *) (p + 0x84) = lbl_11_rodata_680[i * 3 + 1];
            *(f32 *) (p + 0x88) = lbl_11_rodata_680[i * 3 + 2];
            *(s16 *) (p + 0x168) = *(s16 *) (lbl_11_rodata_640 + 0x14);
            *(void **) (p + 0x170) = (void *) e;
        }
    }
    return 0;
}
