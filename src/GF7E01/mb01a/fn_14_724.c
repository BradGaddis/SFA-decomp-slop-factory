#include "types.h"

extern u32 fn_14_AB4(void);
extern u8 lbl_802A2D20[];
extern f32 lbl_80385B08;
extern const f32 lbl_14_rodata_A8;
extern const f32 lbl_14_rodata_B8;
extern const f32 lbl_14_rodata_C8;
extern const f32 lbl_14_rodata_CC;
extern const f32 lbl_14_rodata_D0;

void fn_14_724(u8 *self) {
    u8 x;

    switch (*(u32 *)(self + 0xF4)) {
    case 0:
        *(u32 *)(self + 0xF4) = 1;
        *(u8 *)(self + 0xF9) = 0;
        *(u8 *)(self + 0xFA) = 0;
        *(f32 *)(self + 0xFC) = lbl_14_rodata_B8;
        if (lbl_802A2D20[0x45] == 0) {
            *(f32 *)(self + 0xFC) = *(f32 *)(self + 0xFC) + lbl_14_rodata_C8;
        }
        *(u8 *)(self + 0x111) = 0;
        *(u8 *)(self + 0x112) = 0;
        *(s32 *)(self + 0x114) = 0;
        *(s32 *)(self + 0x118) = 0;
        break;
    case 1:
        *(f32 *)(self + 0xFC) = *(f32 *)(self + 0xFC) - lbl_80385B08;
        if (*(f32 *)(self + 0xFC) <= lbl_14_rodata_B8) {
            *(u8 *)(self + 0x124) = 1;
        }
        if (*(f32 *)(self + 0xFC) <= lbl_14_rodata_A8) {
            *(u8 *)(self + 0xF8) = 1;
            *(u8 *)(self + 0xFA) = 1;
            *(u8 *)(self + 0xF9) = 1;
            *(u32 *)(self + 0xF4) = 2;
        }
        break;
    case 2:
        if (*(u8 *)(self + 0xFA) == 0) {
            *(u8 *)(self + 0xF8) = 0;
            *(u8 *)(self + 0xFA) = 1;
            *(u8 *)(self + 0xF9) = 1;
            *(u32 *)(self + 0xF4) = 3;
            *(f32 *)(self + 0xFC) = lbl_14_rodata_A8;
            if (lbl_802A2D20[0x35] == 0) {
                *(f32 *)(self + 0xFC) = *(f32 *)(self + 0xFC) + lbl_14_rodata_CC;
            }
        }
        break;
    case 3:
        *(f32 *)(self + 0xFC) = *(f32 *)(self + 0xFC) - lbl_80385B08;
        if (*(f32 *)(self + 0xFC) <= lbl_14_rodata_A8) {
            *(f32 *)(self + 0x11C) = lbl_14_rodata_A8;
            *(u8 *)(self + 0xFA) = 0;
            *(u32 *)(self + 0xF4) = 4;
        }
        break;
    case 4:
        if (fn_14_AB4() != 0) {
            x = *(u8 *)(self + 0x10F);
            if (x == 0) {
                *(u8 *)(self + 0xF8) = 8;
                *(u8 *)(self + 0xFA) = 1;
                *(u8 *)(self + 0xF9) = 1;
            } else if (!(x & 2)) {
                *(u8 *)(self + 0xF8) = 0xC;
                *(u8 *)(self + 0xFA) = 1;
                *(u8 *)(self + 0xF9) = 1;
                *(f32 *)(self + 0x100) = lbl_14_rodata_D0;
            }
            *(u32 *)(self + 0xF4) = 5;
            *(u8 *)(self + 0xE5) = 0;
        }
        break;
    case 5:
        if (fn_14_AB4() != 0) {
            x = *(u8 *)(self + 0x10F);
            if (x == 0) {
                *(u8 *)(self + 0xF8) = 7;
                *(u8 *)(self + 0xFA) = 1;
                *(u8 *)(self + 0xF9) = 1;
            } else if (!(x & 1)) {
                *(u8 *)(self + 0xF8) = 0xB;
                *(u8 *)(self + 0xFA) = 1;
                *(u8 *)(self + 0xF9) = 1;
                *(f32 *)(self + 0x100) = lbl_14_rodata_D0;
            }
            *(u32 *)(self + 0xF4) = 6;
            *(u8 *)(self + 0xE5) = 0;
        }
        break;
    case 6:
        if (fn_14_AB4() != 0) {
            x = *(u8 *)(self + 0x10F);
            if (x == 0) {
                *(u8 *)(self + 0xF8) = 6;
                *(u8 *)(self + 0xFA) = 1;
                *(u8 *)(self + 0xF9) = 1;
            } else {
                if (!(x & 1)) {
                    *(u8 *)(self + 0xF8) = 9;
                    *(u8 *)(self + 0xFA) = 1;
                    *(u8 *)(self + 0xF9) = 1;
                }
                if (!(*(u8 *)(self + 0x10F) & 2)) {
                    *(u8 *)(self + 0xF8) = 0xA;
                    *(u8 *)(self + 0xFA) = 1;
                    *(u8 *)(self + 0xF9) = 1;
                }
            }
            *(u8 *)(self + 0xE5) = 0;
            *(s32 *)(self + 0x118) = *(s32 *)(self + 0x118) + 1;
            if (*(s32 *)(self + 0x118) >= 2 && *(u8 *)(self + 0x10F) == 0) {
                *(s32 *)(self + 0x118) = 0;
                *(u32 *)(self + 0xF4) = 7;
            } else {
                *(u32 *)(self + 0xF4) = 4;
            }
        }
        break;
    case 7:
        if (fn_14_AB4() != 0) {
            *(u8 *)(self + 0xF8) = 1;
            *(u8 *)(self + 0xFA) = 1;
            *(u8 *)(self + 0xF9) = 1;
            *(u32 *)(self + 0xF4) = 4;
            *(u8 *)(self + 0xE5) = 0;
        }
        break;
    case 8:
        if (*(u8 *)(self + 0xFA) == 0) {
            *(u32 *)(self + 0xF4) = 4;
        }
        break;
    }
}
