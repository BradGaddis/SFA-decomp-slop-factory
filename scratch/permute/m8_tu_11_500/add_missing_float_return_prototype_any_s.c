#include "types.h"

extern u8 lbl_802A2B60[];
extern u8 lbl_802A2D20[];
extern u8 lbl_802B2900[];
extern u8 lbl_80223560[];
extern u32 lbl_11_bss_0;
extern const f32 lbl_80385B08;
extern f32 lbl_11_rodata_348[];
extern f32 lbl_11_rodata_34C[];

extern void fn_8001DCD4(void);
extern void fn_8001D398(s32);
extern s32 fn_8001AF34(void);
extern s32 fn_80059138(s32);
extern void fn_80057E9C(void);
extern void fn_8003E878(s32);
extern void fn_8003E828(s32);
extern void fn_8010C758(void);
extern void fn_80114454(void);
extern void fn_8001D4F8(void);
extern void fn_8001D100(f32);
extern void fn_8008FD50(s32, s32);
extern void fn_80114188(void);
extern s32 fn_80114404(void);
extern void fn_800A9C40(s32);
extern void fn_8003CE84(void *, u32);
extern void fn_8001E04C(void);
extern void fn_80073C40(void);
extern void fn_8001D458(s32);
extern void fn_11_34918(void *, void *, void *);
extern u8 *fn_8003AB80_helper(void *, void *, s32);
extern u32 fn_8003AB80(void *, void *, s32);
extern void fn_800796A4(u32, s32, u8, void *, void *, u8 *);
extern void fn_80042068(s32, u8 *, f32 *, f32, s32);
extern void fn_80042DE4(s32, u8 *, f32 *, f32);
extern void fn_80040EFC(s32, u8 *, f32);
extern void fn_11_31198(s32);
extern void fn_800B4028(void);
extern void fn_8007323C(s32);
extern void fn_80096ECC(void);
extern void fn_80177900(s32, s32);
extern void fn_801143CC(void);
extern s32 fn_8011442C(void);
extern void fn_11_D50(u8 *);

extern void fn_80019C7C(void);
extern void fn_80162610(s32);
extern u8 *fn_8003D1D4(void *, s32, s32, s32);
extern void fn_8003E968(u8 *, u8 *);
extern void fn_801075BC(u8 *);
extern void fn_800A9984(u8 *, u8 *);
extern void fn_80032DF8(u8 *);
extern void fn_8008D8A8(u8 *, u8);
extern void fn_80092358(u8 *);
extern void fn_80073084(u8 *, u8);
extern void fn_8001F840(u8 *);
extern void fn_80057378(u32);
extern void fn_801272AC(u32);
extern void fn_11_30664(u32);
extern void fn_801101BC(u8 *, s32);
extern void fn_80029108(u8 *);
extern void fn_80028FCC(u8 *);
extern void fn_80096CD4(u8 *);
extern void fn_800A2164(s32, s32);
extern void fn_800A1878(u8 *);
extern void fn_800A9904(u8 *, s32);
extern void fn_80072F98(u8 *, u8);
extern void fn_800A16BC(u8 *);
extern void fn_800F4F34(void);
extern void fn_800D35D0(u8 *, s32, s32);
extern void fn_800D35B8(void);
extern void fn_800D134C(u8);
extern void fn_800EB2E4(u8 *);
extern void fn_80101D0C(u8 *, s32);
extern void fn_800369CC(u8 *);
extern void fn_80115BB8(u8 *);
extern void fn_800B16D4(u8 *);
extern void fn_800C29C4(void);
extern void fn_8008FEF8(u8 *, u8);
extern void fn_11_35C(void);
extern void fn_11_348(void);
extern void fn_11_27C(void);
extern void fn_11_334(void);

void fn_11_500(u8 *arg0) {
    u8 sp1C[12];
    u8 sp10[12];
    s16 sp8[4];
    u8 *p;
    u8 *j;
    f32 d;
    s32 i;
    u32 t;

    fn_8001DCD4();
    if (*(u8 *)(lbl_802A2B60 + 0x14C) != 0) {
        fn_8001D398(7);
        return;
    }
    if (*(u16 *)(lbl_802A2B60 + 0x148) == 0) {
        *(u32 *)(lbl_802A2B60 + 0x15C) = *(u32 *)(lbl_802A2B60 + 0x15C) + 1;
    }
    if ((*(u16 *)(lbl_802A2B60 + 0x148) & 1) != 0) {
        return;
    }
    if (lbl_11_bss_0 != 0) {
        if (fn_8001AF34() <= 0) {
            if (fn_80059138(0x1000) != 0) {
                fn_80057E9C();
            }
        }
    }
    if ((*(u16 *)(lbl_802A2B60 + 0x148) & 1) != 0) {
        return;
    }
    switch (*(u32 *)(arg0 + 0x34)) {
    case 0:
        fn_8001D398(1);
        *(u32 *)(lbl_802A2B60 + 0x15C) = 0;
        fn_11_D50(arg0);
        fn_8003E878(0);
        fn_8003E828(0);
        fn_8010C758();
        fn_80114454();
        *(u32 *)(arg0 + 0x38) = *(u32 *)(arg0 + 0x38) + 1;
        *(u32 *)(arg0 + 0x34) = 1;
        *(u32 *)(arg0 + 0x38) = 0;
    case 1:
        if (*(u8 *)(lbl_802A2B60 + 0x142) >= 3) {
            fn_8003E878(1);
            fn_8001D398(4);
            fn_8001D398(5);
            *(u32 *)(arg0 + 0x34) = 2;
            *(u32 *)(arg0 + 0x38) = 0;
        }
        break;
    case 2:
        switch (*(s32 *)(arg0 + 0x38)) {
        case 0:
            fn_8003E828(1);
            lbl_11_bss_0 = 1;
            fn_8001D4F8();
            *(u16 *)(lbl_802A2B60 + 0x148) = 0;
            *(u8 *)(lbl_802A2D20 + 0xB8) = 0;
            *(u32 *)(arg0 + 0x38) = *(u32 *)(arg0 + 0x38) + 1;
        case 1:
            if (*(u8 *)(lbl_802A2B60 + 0x142) == 5) {
                lbl_11_bss_0 = 1;
                d = lbl_80385B08;
                *(f32 *)(lbl_802A2B60 + 0x160) = *(f32 *)(lbl_802A2B60 + 0x160) + d;
                if (*(f32 *)(lbl_802A2B60 + 0x160) > lbl_11_rodata_34C[0]) {
                    *(f32 *)(lbl_802A2B60 + 0x160) = lbl_11_rodata_34C[0];
                }
                *(f32 *)(lbl_802A2B60 + 0x164) = *(f32 *)(lbl_802A2B60 + 0x164) - d;
                if (*(f32 *)(lbl_802A2B60 + 0x164) < lbl_11_rodata_348[0]) {
                    *(f32 *)(lbl_802A2B60 + 0x164) = lbl_11_rodata_348[0];
                }
                p = *(u8 **)(lbl_802A2B60 + 0);
                if (p != 0) {
                    if (*(u32 *)p != *(u32 *)(lbl_802A2B60 + 4)) {
                        p = 0;
                    }
                } else {
                    p = 0;
                }
                if (p == 0) {
                    fn_8001D100(lbl_11_rodata_348[0]);
                }
                break;
            }
            lbl_11_bss_0 = 0;
            if (*(u8 *)(lbl_802A2B60 + 0x142) >= 6) {
                if (*(u8 *)(lbl_802A2D20 + 0xA8) != 0) {
                    if (*(u8 *)(lbl_802A2B60 + 0x13C) == 0x19 || *(u8 *)(lbl_802A2B60 + 0x13C) == 0x1A) {
                        if (*(s16 *)(lbl_802A2B60 + 0x1C) > 0) {
                            *(u32 *)(arg0 + 0x34) = 9;
                            *(u32 *)(arg0 + 0x38) = 0;
                            break;
                        }
                    }
                    *(u32 *)(arg0 + 0x34) = 4;
                    *(u32 *)(arg0 + 0x38) = 0;
                    break;
                }
                *(u32 *)(arg0 + 0x34) = 3;
                *(u32 *)(arg0 + 0x38) = 0;
                break;
            }
            if (*(u8 *)(lbl_802A2B60 + 0x142) < 5) {
                *(u32 *)(arg0 + 0x34) = 1;
                *(u32 *)(arg0 + 0x38) = 0;
            }
            break;
        }
        break;
    case 3:
        switch (*(s32 *)(arg0 + 0x38)) {
        case 0:
            if (((*(u8 *)(lbl_802A2B60 + 0x16F) >> 1) & 1) == 0) {
                *(f32 *)(lbl_802A2D20 + 0xB4) = *(f32 *)(lbl_802A2D20 + 0xB4) - lbl_80385B08;
                if (*(f32 *)(lbl_802A2D20 + 0xB4) <= lbl_11_rodata_348[0]) {
                    *(f32 *)(lbl_802A2D20 + 0xB4) = *lbl_11_rodata_348;
                    fn_8001D398(7);
                    *(u32 *)(arg0 + 0x38) = *(u32 *)(arg0 + 0x38) + 1;
                }
            }
        case 1:
            if (*(u8 *)(lbl_802A2B60 + 0x142) >= 9 || *(u8 *)(lbl_802A2B60 + 0x142) <= 5) {
                *(u32 *)(arg0 + 0x34) = 1;
                *(u32 *)(arg0 + 0x38) = 0;
            }
            break;
        }
        break;
    case 4:
        switch (*(s32 *)(arg0 + 0x38)) {
        case 0:
            if (*(s8 *)lbl_802A2D20 <= 0) {
                *(u8 *)(lbl_802A2D20 + 1) = 1;
            }
            if (((*(u8 *)(lbl_802A2B60 + 0x16F) >> 1) & 1) == 0) {
                if (*(s8 *)lbl_802A2D20 <= 0) {
                    fn_8008FD50(6, 2);
                }
                *(u32 *)(arg0 + 0x38) = *(u32 *)(arg0 + 0x38) + 1;
            }
        case 1:
            *(f32 *)(lbl_802A2D20 + 0xB4) = *(f32 *)(lbl_802A2D20 + 0xB4) - lbl_80385B08;
            if (*(f32 *)(lbl_802A2D20 + 0xB4) <= lbl_11_rodata_348[0]) {
                *(f32 *)(lbl_802A2D20 + 0xB4) = lbl_11_rodata_348[0];
                if (*(s16 *)(lbl_802A2B60 + 0x18) > 0 || *(s16 *)(lbl_802A2B60 + 0x1C) > 0) {
                    *(u16 *)(lbl_802A2B60 + 0x14A) = *(u16 *)(lbl_802A2B60 + 0x14A) | 0x400;
                    fn_80114188();
                    *(u32 *)(arg0 + 0x38) = 2;
                    break;
                }
                *(u32 *)(arg0 + 0x34) = 6;
                *(u32 *)(arg0 + 0x38) = 0;
            }
            break;
        case 2:
            if (fn_80114404() == 0) {
                *(u32 *)(arg0 + 0x34) = 6;
                *(u32 *)(arg0 + 0x38) = 0;
            }
            break;
        }
        break;
    case 9:
        if (*(s32 *)(arg0 + 0x38) == 0) {
            if (*(s8 *)lbl_802A2D20 <= 0) {
                *(u8 *)(lbl_802A2D20 + 1) = 1;
            }
            fn_800A9C40(0x21);
            fn_8001D398(1);
            fn_80114188();
            *(u32 *)(arg0 + 0x38) = *(u32 *)(arg0 + 0x38) + 1;
            break;
        } else {
            if (*(u8 *)(lbl_802A2B60 + 0x142) >= 3) {
                *(u32 *)(arg0 + 0x34) = 6;
                *(u32 *)(arg0 + 0x38) = 0;
                fn_80114454();
            }
            break;
        }
    case 6:
        switch (*(s32 *)(arg0 + 0x38)) {
        case 0:
            fn_8003CE84(lbl_802B2900, *(u32 *)(lbl_802A2B60 + 0x17C));
            fn_8003CE84(lbl_802B2900, *(u32 *)(lbl_802A2B60 + 0x188));
            fn_8001E04C();
            if (*(s8 *)lbl_802A2D20 <= 0) {
                *(u32 *)(arg0 + 0x34) = 7;
                *(u32 *)(arg0 + 0x38) = 0;
                break;
            }
            *(u8 *)lbl_802A2D20 = *(u8 *)lbl_802A2D20 - 1;
            *(u8 *)(lbl_802A2B60 + 0x15) = *(u8 *)lbl_802A2D20;
            fn_80073C40();
            j = 0;
            if (*(s8 *)lbl_802A2D20 >= 0) {
                fn_8001D458(0);
                *(u8 *)(lbl_802A2B60 + 0x15) = *(u8 *)lbl_802A2D20;
                fn_11_34918(sp10, sp1C, lbl_802A2D20);
                t = *(u8 *)(lbl_80223560 + *(u8 *)(lbl_802A2B60 + 0x13C) * 0x14 + 6);
                if ((t & 4) != 0) {
                    i = 1;
                } else if ((t & 2) != 0) {
                    i = 3;
                } else {
                    i = 0;
                }
                if (i != 0) {
                    j = (u8 *)fn_8003AB80(sp10, sp1C, i);
                    if (j == 0) {
                        i = 0;
                    }
                }
                sp8[0] = *(s32 *)(sp1C + 0);
                sp8[1] = *(s32 *)(sp1C + 4);
                sp8[2] = *(s32 *)(sp1C + 8);
                fn_800796A4(*(u32 *)(lbl_802A2B60 + 0x17C), 0, *(u8 *)(lbl_802A2B60 + 0x143), sp10, sp8, j);
                switch (i) {
                case 1:
                    fn_80042068(0, j, lbl_11_rodata_348, lbl_11_rodata_348[0], 0);
                    break;
                case 3:
                    fn_80042DE4(0, j, lbl_11_rodata_348, lbl_11_rodata_348[0]);
                    break;
                case 0:
                case 2:
                default:
                    fn_80040EFC(0, j, lbl_11_rodata_348[0]);
                    break;
                }
            }
            fn_8003E828(1);
            fn_8003E878(1);
            *(u32 *)(arg0 + 0x38) = *(u32 *)(arg0 + 0x38) + 1;
            break;
        case 1:
            fn_11_31198(0);
            fn_800B4028();
            fn_8010C758();
            fn_80114454();
            fn_8007323C(0);
            fn_8007323C(1);
            fn_80096ECC();
            fn_8008FD50(7, 0);
            fn_80177900(3, 1);
            i = *(u8 *)(lbl_802A2B60 + 0x13C);
            if (i < 0xB) {
                if (i >= 9) {
                    *(u8 *)(lbl_802A2B60 + 0x154) = 1;
                } else {
                }
            }
            fn_8001D398(4);
            fn_8001D398(5);
            *(u32 *)(arg0 + 0x34) = 2;
            *(u32 *)(arg0 + 0x38) = 0;
            break;
        }
        break;
    case 7:
        switch (*(s32 *)(arg0 + 0x38)) {
        case 0:
            *(u16 *)(lbl_802A2B60 + 0x14A) = *(u16 *)(lbl_802A2B60 + 0x14A) | 0x400;
            fn_801143CC();
            *(u32 *)(arg0 + 0x38) = *(u32 *)(arg0 + 0x38) + 1;
        case 1:
            if (fn_8011442C() == 0) {
                fn_8001D398(7);
            }
            break;
        }
        break;
    }
}

void fn_11_D50(u8 *arg0) {
    u8 sp1C[12];
    u8 sp10[12];
    s16 sp8[4];
    u8 *p;
    u8 *q;
    u8 *r;
    u8 *b;
    s32 n;
    u32 t;

    fn_80019C7C();
    fn_80162610(0);
    p = fn_8003D1D4(lbl_802B2900, 0, -1, 0x38);
    if (p == 0) {
        return;
    }
    *(u32 *)(arg0 + 0x40) = (u32)p;
    fn_8003E968(arg0, p);
    fn_801075BC(arg0);
    fn_800A9984(arg0, p);
    fn_80032DF8(p);
    fn_8008D8A8(p, *(u8 *)(lbl_802A2B60 + 0x13E));
    fn_80092358(p);
    fn_80073084(p, *(u8 *)(lbl_802A2B60 + 0x13E));
    fn_8001F840(p);
    fn_80057378(*(u32 *)(lbl_802A2B60 + 0x180));
    fn_801272AC(*(u32 *)(lbl_802A2B60 + 0x180));
    fn_11_30664(*(u32 *)(lbl_802A2B60 + 0x180));
    fn_801101BC(p, 0);
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    q = fn_8003D1D4(lbl_802B2900, (s32)p, -1, 0x38);
    if (q != 0) {
        *(u32 *)(q + 0x28) = (u32)fn_11_35C;
    }
    *(u32 *)(lbl_802A2B60 + 0x188) = (u32)q;
    r = fn_8003D1D4(lbl_802B2900, (s32)p, -1, 0x38);
    if (r != 0) {
        *(u32 *)(r + 0x28) = (u32)fn_11_348;
    }
    *(u32 *)(lbl_802A2B60 + 0x17C) = (u32)r;
    b = 0;
    if (*(s8 *)lbl_802A2D20 >= 0) {
        fn_8001D458(0);
        *(u8 *)(lbl_802A2B60 + 0x15) = *(u8 *)lbl_802A2D20;
        fn_11_34918(sp10, sp1C, lbl_802A2D20);
        t = *(u8 *)(lbl_80223560 + *(u8 *)(lbl_802A2B60 + 0x13C) * 0x14 + 6);
        if ((t & 4) != 0) {
            n = 1;
        } else if ((t & 2) != 0) {
            n = 3;
        } else {
            n = 0;
        }
        if (n != 0) {
            b = (u8 *)fn_8003AB80(sp10, sp1C, n);
            if (b == 0) {
                n = 0;
            }
        }
        sp8[0] = *(s32 *)(sp1C + 0);
        sp8[1] = *(s32 *)(sp1C + 4);
        sp8[2] = *(s32 *)(sp1C + 8);
        fn_800796A4(*(u32 *)(lbl_802A2B60 + 0x17C), 0, *(u8 *)(lbl_802A2B60 + 0x143), sp10, sp8, b);
        switch (n) {
        case 1:
            fn_80042068(0, b, lbl_11_rodata_348, lbl_11_rodata_348[0], 0);
            break;
        case 3:
            fn_80042DE4(0, b, lbl_11_rodata_348, lbl_11_rodata_348[0]);
            break;
        case 0:
        case 2:
        default:
            fn_80040EFC(0, b, lbl_11_rodata_348[0]);
            break;
        }
    }
    fn_80029108(p);
    fn_80028FCC(p);
    q = fn_8003D1D4(lbl_802B2900, (s32)p, -1, 0x400);
    if (q != 0) {
        *(u32 *)(q + 0x20) = (u32)fn_11_27C;
        *(u32 *)(q + 0x28) = (u32)fn_11_334;
    }
    *(u32 *)(lbl_802A2B60 + 0x184) = (u32)q;
    fn_80096CD4(p);
    fn_800A2164(0xA0, 0xA0);
    fn_800A1878(arg0);
    fn_800A9904(p, 0);
    fn_80072F98(p, *(u8 *)(lbl_802A2B60 + 0x13E));
    fn_800A16BC(p);
    fn_800F4F34();
    fn_800D35D0(p, 0x2EE, 1);
    fn_800D35B8();
    fn_800D134C(*(u8 *)(lbl_802A2B60 + 0x13E));
    fn_800EB2E4(p);
    fn_800A9904(p, 1);
    fn_80101D0C(p, 0);
    fn_800369CC(p);
    fn_80115BB8(p);
    fn_800B16D4(p);
    fn_800C29C4();
    fn_8008FEF8(p, *(u8 *)(lbl_802A2B60 + 0x13E));
}
