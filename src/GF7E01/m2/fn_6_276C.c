#include "types.h"

extern void fn_80180218(s32, f32, f32, f32);
extern void fn_8018079C(f32, f32, f32, f32, f32, f32);
extern void fn_800A7134(f32, f32, f32, f32);
extern void fn_800A8E6C(u32, u32);
extern void fn_800A8D94(s32, s32);
extern void fn_800A8DA8(s32);
extern u32 fn_800A8E98(u32, u32, u32);
extern void fn_800A8278(u32, u32, s32);
extern void fn_800A1160(s32, s32, s32, f32);
extern void fn_6_B0B0(void *);
extern f32 lbl_6_rodata_510;
extern f32 lbl_6_rodata_514;
extern f32 lbl_6_rodata_588;
extern f32 lbl_6_rodata_58C;
extern f32 lbl_6_rodata_590;
extern f32 lbl_6_rodata_59C;
extern f32 lbl_6_rodata_5AC;
extern f32 lbl_6_rodata_5B0;
extern f32 lbl_6_rodata_5B4;
extern f32 lbl_6_rodata_5B8;
extern u8 lbl_6_rodata_648[];
extern u8 lbl_6_bss_260[];
extern u8 lbl_8021D06C[];
extern u8 lbl_802995E0[];
extern u8 lbl_802A2D0C[];

void fn_6_276C(u8 *self) {
    u8 *tab;
    u8 *p;
    s32 i;
    s32 j;
    s32 k;
    s32 base;
    s32 m;
    s32 lim;
    s32 i2;
    u8 bits;
    u32 v;
    f32 f;

    tab = lbl_8021D06C + ((s8) * (u8 *)(lbl_802995E0 + 4) * 7);
    fn_80180218(0x2000, lbl_6_rodata_588, lbl_6_rodata_58C, lbl_6_rodata_590);
    switch (*(u8 *)(self + 0x50)) {
    case 0xB:
        f = *(f32 *)(self + 0x5C) / lbl_6_rodata_59C;
        *(f32 *)(self + 0x128) = f;
        if (f > lbl_6_rodata_510) {
            *(f32 *)(self + 0x128) = lbl_6_rodata_510;
        }
        fn_6_B0B0(self);
        break;
    }
    if (*(s32 *)(self + 0x88) != 1) {
        fn_8018079C(lbl_6_rodata_514, lbl_6_rodata_5AC, lbl_6_rodata_5B0,
                    lbl_6_rodata_514, lbl_6_rodata_5B4, lbl_6_rodata_5B8);
        return;
    }
    {
        p = (u8 *)(*(u32 *)(*(u32 *)(self + 0x1D4) + 0x10));
        *(u8 *)(p + (*(s32 *)(self + 0x98) * 0x10) + 8) = 1;
        fn_800A7134(lbl_6_rodata_510, lbl_6_rodata_510, lbl_6_rodata_510,
                    *(f32 *)(self + 0xB8));
        fn_800A8E6C(0, 9);
        switch (*(u8 *)(lbl_802A2D0C + 6)) {
        case 1:
            fn_800A8D94(0, 0);
            fn_800A8DA8(0x27);
            break;
        default:
            fn_800A8D94(-2, 0);
            fn_800A8DA8(0x18);
            break;
        }
        v = *(u8 *)(lbl_802A2D0C + 6);
        {
            fn_800A8278(0x280,
                        fn_800A8E98(*(u32 *)(*(u32 *)lbl_6_bss_260 + 0x4C),
                                    (u32)lbl_6_rodata_648, ((1 - v) | (v - 1)) >> 31),
                        3);
        }
        fn_800A8DA8(0);
        fn_800A7134(lbl_6_rodata_510, lbl_6_rodata_510, lbl_6_rodata_510,
                    lbl_6_rodata_510);
        switch (*(u8 *)(self + 0x50)) {
        case 0xC:
        case 0xD:
        case 0xE:
        case 0xF:
        case 0x13:
            *(f32 *)(self + 0x128) = lbl_6_rodata_510;
            fn_6_B0B0(self);
            break;
        case 0x14:
            if (*(f32 *)(self + 0x5C) >= lbl_6_rodata_59C) {
                f = lbl_6_rodata_514;
            } else {
                f = lbl_6_rodata_510 - (*(f32 *)(self + 0x5C) / lbl_6_rodata_59C);
            }
            *(f32 *)(self + 0x128) = f;
            fn_6_B0B0(self);
            break;
        }
        switch (*(u8 *)(self + 0x50)) {
        case 0xE:
        case 0xF:
            base = ((0x15C / (s8) * (u8 *)(self + 0x139)) - 0x49) / 2 + 0x19;
            fn_800A1160(0x10020016, 0x79, 0xEB, lbl_6_rodata_510);
            j = 0;
            k = 0;
            for (i = 0; i < (s8) * (u8 *)(self + 0x139); i++) {
                bits = *(u8 *)(tab + 2);
                while (!(bits & (1 << j))) {
                    j++;
                    k += 2;
                }
                if (*(u8 *)(tab + 4) & (1 << j)) {
                    s32 id;
                    id = 0x10020022;
                    if (j == 0) {
                        id = 0x10020021;
                    }
                    fn_800A1160(id,
                                base + (i * (0x15C / (s8) * (u8 *)(self + 0x139))) + 0x79,
                                0x120, lbl_6_rodata_510);
                } else if (*(u8 *)(tab + 1) & (1 << j)) {
                    fn_800A1160(k + 0x10020018,
                                base + (i * (0x15C / (s8) * (u8 *)(self + 0x139))) + 0x79,
                                0x120, lbl_6_rodata_510);
                } else {
                    fn_800A1160(k + 0x10020017,
                                base + (i * (0x15C / (s8) * (u8 *)(self + 0x139))) + 0x79,
                                0x120, lbl_6_rodata_510);
                }
                j++;
                k += 2;
            }
            switch (*(u8 *)(self + 0x50)) {
            case 0xE:
                m = 0;
                lim = (s8) * (u8 *)(self + 0x138);
                for (i2 = 0; i2 <= lim; i2++) {
                    if (*(u8 *)(tab + 2) & (1 << i2)) {
                        m++;
                    }
                }
                fn_800A1160(0x10020020,
                            base + ((m - 1) * (0x15C / (s8) * (u8 *)(self + 0x139))) + 0x75,
                            0x11D, *(f32 *)(self + 0xB4));
                break;
            case 0xF:
                fn_800A1160(0x1002003C, 0x101, 0x165, *(f32 *)(self + 0xB4));
                break;
            }
            break;
        }
    }
    fn_8018079C(lbl_6_rodata_514, lbl_6_rodata_5AC, lbl_6_rodata_5B0,
                lbl_6_rodata_514, lbl_6_rodata_5B4, lbl_6_rodata_5B8);
}
