#include "types.h"

extern void fn_15_AE8(u8 *);
extern void fn_800C25B8(s32);
extern void fn_800FCD0C(s32);
extern void fn_800FCC9C(f32);
extern f32 lbl_15_rodata_C8;
extern f32 lbl_15_rodata_CC;
extern f32 lbl_15_rodata_D0;
extern f32 lbl_15_rodata_D4;
extern f32 lbl_15_rodata_D8;
extern f32 lbl_15_rodata_E0;
extern f32 lbl_80385B08;
extern u8 lbl_802A2B60[];

void fn_15_474(u8 *a) {
    u8 *p;
    s32 t;

    if (*(u8 *)(a + 0x12B) == 0) {
        *(f32 *)(a + 0x134) = *(f32 *)(a + 0x134) + lbl_80385B08;
    }
    p = *(u8 **)(a + 0xC8);
    if (*(u32 *)p == *(u32 *)(a + 0xCC)) {
        *(f32 *)(a + 0xD0) = *(f32 *)(p + 0x2B4);
        *(f32 *)(a + 0xD4) = *(f32 *)(*(u8 **)(a + 0xC8) + 0x2B8);
        *(f32 *)(a + 0xD8) = *(f32 *)(*(u8 **)(a + 0xC8) + 0x2BC);
        *(f32 *)(a + 0xDC) = *(f32 *)(*(u8 **)(a + 0xC8) + 0x80);
        *(f32 *)(a + 0xE0) = *(f32 *)(*(u8 **)(a + 0xC8) + 0x84);
        *(f32 *)(a + 0xE4) = *(f32 *)(*(u8 **)(a + 0xC8) + 0x88);
        *(f32 *)(a + 0xE8) = *(f32 *)(*(u8 **)(a + 0xC8) + 0x2CC);
        *(f32 *)(a + 0xEC) = *(f32 *)(*(u8 **)(a + 0xC8) + 0x2D0);
        *(f32 *)(a + 0xF0) = *(f32 *)(*(u8 **)(a + 0xC8) + 0x2D4);
        *(u8 *)(a + 0xF5) = 1;
    } else {
        *(u8 *)(a + 0xF5) = 0;
    }
    if (*(u8 *)(a + 0xF5) != 0) {
        if (*(u8 *)(*(u8 **)(a + 0xC8) + 0x2EC) != 0) {
            *(u8 *)(a + 0x150) = 1;
        }
        t = *(s32 *)(a + 0x174);
        if (t == 0) {
            if (*(u8 *)(*(u8 **)(a + 0xC8) + 0x2EC) >= 2) {
                *(u8 *)(a + 0x14F) = 1;
                *(s32 *)(a + 0x174) = *(s32 *)(a + 0x174) + 1;
            }
        } else if (*(u8 *)(*(u8 **)(a + 0xC8) + 0x2EC) == 0) {
            *(s32 *)(a + 0x174) = t - 1;
        }
    }
    fn_15_AE8(a);
    *(f32 *)(a + 0x80) = *(f32 *)(a + 0x10C) + *(f32 *)(a + 0x118);
    *(f32 *)(a + 0x84) = *(f32 *)(a + 0x110) + *(f32 *)(a + 0x11C);
    *(f32 *)(a + 0x88) = *(f32 *)(a + 0x114) + *(f32 *)(a + 0x120);
    if (lbl_802A2B60[0x142] == 5 && (lbl_802A2B60[0x177] & 1) == 0 && *(u8 *)(a + 0x12B) == 0) {
        if (*(u8 *)(a + 0x144) != 0) {
            fn_800C25B8(0x4A);
            *(u8 *)(a + 0x144) = 0;
        }
        if (*(u8 *)(a + 0x145) != 0) {
            fn_800C25B8(0x40);
            fn_800C25B8(0xA7);
            *(u8 *)(a + 0x145) = 0;
        }
        if (*(u8 *)(a + 0x146) != 0) {
            *(u32 *)(a + 0x154) = *(u32 *)(a + 0x154) + 1;
            if (*(u32 *)(a + 0x154) != 2) {
                switch (*(u32 *)(a + 0x154) % 3) {
                case 0:
                    fn_800C25B8(0x4B);
                    break;
                case 1:
                    break;
                case 2:
                    fn_800C25B8(0x4C);
                    break;
                }
            }
            *(u8 *)(a + 0x146) = 0;
        }
        if (*(u8 *)(a + 0x147) != 0) {
            *(s32 *)(a + 0x158) = *(s32 *)(a + 0x158) + 1;
            if (*(u8 *)(a + 0x124) >= 0xA) {
                fn_800C25B8(0x56);
            } else {
                switch (*(s32 *)(a + 0x158) & 3) {
                case 0:
                    fn_800C25B8(0x60);
                    break;
                case 1:
                    break;
                case 2:
                    fn_800C25B8(0x5F);
                    break;
                }
            }
            *(u8 *)(a + 0x147) = 0;
        }
        if (*(u8 *)(a + 0x148) != 0) {
            switch (*(u8 *)(a + 0x131)) {
            case 2:
                fn_800C25B8(0x4F);
                break;
            case 6:
                if (*(f32 *)(a + 0x134) >= lbl_15_rodata_C8) {
                    fn_800C25B8(0x54);
                }
                break;
            case 8:
                if (*(f32 *)(a + 0x134) < lbl_15_rodata_CC) {
                    fn_800C25B8(0x21);
                } else {
                    fn_800C25B8(0x51);
                }
                break;
            }
            *(u8 *)(a + 0x148) = 0;
        }
        if (*(u8 *)(a + 0x149) != 0) {
            *(u32 *)(a + 0x15C) = *(u32 *)(a + 0x15C) + 1;
            if (*(u32 *)(a + 0x15C) == 1) {
                fn_800C25B8(0x52);
                fn_800C25B8(0xA2);
            }
            *(u8 *)(a + 0x149) = 0;
        }
        if (*(u8 *)(a + 0x14A) != 0) {
            *(s32 *)(a + 0x160) = *(s32 *)(a + 0x160) + 1;
            switch (*(s32 *)(a + 0x160) & 3) {
            case 0:
                fn_800C25B8(0xA6);
                break;
            case 1:
            case 3:
                fn_800C25B8(0xA4);
                break;
            case 2:
                fn_800C25B8(0xA3);
                break;
            }
            *(u8 *)(a + 0x14A) = 0;
        }
        if (*(u8 *)(a + 0x14B) != 0) {
            *(s32 *)(a + 0x164) = *(s32 *)(a + 0x164) + 1;
            switch (*(s32 *)(a + 0x164)) {
            case 1:
                fn_800C25B8(0x5D);
                break;
            case 2:
                fn_800C25B8(0xA1);
                break;
            }
            *(u8 *)(a + 0x14B) = 0;
        }
        if (*(u8 *)(a + 0x14C) != 0) {
            *(u32 *)(a + 0x168) = *(u32 *)(a + 0x168) + 1;
            if (*(u32 *)(a + 0x168) == 1) {
                fn_800C25B8(0x53);
            }
            *(u8 *)(a + 0x14C) = 0;
        }
        if (*(u8 *)(a + 0x14D) != 0) {
            *(s32 *)(a + 0x16C) = *(s32 *)(a + 0x16C) + 1;
            switch (*(s32 *)(a + 0x16C)) {
            case 1:
                fn_800C25B8(0x50);
                break;
            case 2:
                break;
            case 3:
                if (*(f32 *)(a + 0x134) < lbl_15_rodata_D0) {
                    if (*(u8 *)(a + 0x150) != 0) {
                        fn_800C25B8(0x22);
                    } else {
                        fn_800C25B8(0x23);
                        fn_800C25B8(0x24);
                    }
                } else {
                    fn_800C25B8(0x4E);
                }
                break;
            }
            *(u8 *)(a + 0x14D) = 0;
        }
        switch (*(u8 *)(a + 0x170)) {
        case 0:
            if (*(f32 *)(a + 0x134) >= lbl_15_rodata_D4) {
                fn_800C25B8(0x45);
                *(u8 *)(a + 0x170) = *(u8 *)(a + 0x170) + 1;
            }
            break;
        case 1:
            if (*(f32 *)(a + 0x134) >= lbl_15_rodata_D8) {
                fn_800C25B8(0x44);
                *(u8 *)(a + 0x170) = *(u8 *)(a + 0x170) + 1;
            }
            break;
        }
        if (*(u8 *)(a + 0x14F) != 0) {
            *(u8 *)(a + 0x171) = *(u8 *)(a + 0x171) + 1;
            switch (*(u8 *)(a + 0x171)) {
            case 1:
                fn_800C25B8(0x0E);
                break;
            case 2:
                break;
            case 3:
                fn_800C25B8(0x4D);
                break;
            }
            *(u8 *)(a + 0x14F) = 0;
        }
    }
    if (*(u8 *)(a + 0x138) != 0) {
        fn_800FCD0C(1);
        fn_800FCC9C((f32) *(s32 *)(a + 0x13C) / (f32) *(s32 *)(a + 0x140));
    }
    *(s32 *)(a + 0x13C) = 0;
}
