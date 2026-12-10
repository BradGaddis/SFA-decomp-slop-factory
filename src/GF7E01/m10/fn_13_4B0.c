#include "types.h"

typedef struct { u8 rest : 6; u8 b1 : 1; u8 b0 : 1; } B177;
typedef struct { u8 b7 : 1; u8 rest : 7; } B0;

extern u8 lbl_13_bss_0[];
extern u8 lbl_13_data_0[];
extern u8 lbl_13_rodata_110[];
extern const f32 lbl_13_rodata_128;
extern const f32 lbl_13_rodata_130;
extern const f32 lbl_13_rodata_134;
extern const f32 lbl_13_rodata_138;
extern const f32 lbl_13_rodata_13C;
extern u8 lbl_802A2B50[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802A2D20[];
extern u8 lbl_802B2900[];
extern const f32 lbl_80385B08;

extern void fn_13_234(void);
extern void fn_13_241C(void);
extern void fn_13_298C(u8 *);
extern void fn_13_CF0(u8 *, u8 *);
extern s32 fn_8001AF34(void);
extern void fn_8001D398(s32);
extern void fn_8001D458(s32);
extern void fn_8001D4F8(void);
extern void fn_8001DCD4(void);
extern void fn_8001E04C(void);
extern u32 fn_8002010C(void *, u32, u32);
extern void fn_8003CE84(void *, void *);
extern void fn_8003CFD0(void *, void *);
extern u32 fn_8003DBDC(void *);
extern u8 *fn_8003DBF4(u32, s32, s32, s32, f32);
extern u8 *fn_8003D1D4(void *, void *, s32, s32);
extern void fn_8003E828(s32);
extern void fn_8003E878(s32);
extern void fn_80040EFC(s32, u8 *, f32);
extern u8 *fn_80055430(u32, u32);
extern void fn_80057E9C(void);
extern s32 fn_80059138(s32);
extern void fn_8007323C(s32);
extern void fn_80073C40(void);
extern u8 *fn_80079250(u32, u32, u32, void *, void *, void *);
extern void fn_8008FD50(s32, s32);
extern void fn_800B4028(void);
extern void fn_800C29C4(void);
extern void fn_80107118(f32, f32, f32);
extern void fn_8010712C(s32);
extern void fn_8010C758(void);
extern void fn_801143CC(void);
extern s32 fn_8011442C(void);
extern void fn_80114454(void);
extern void fn_80177900(u32, u32);

void fn_13_4B0(u8 *arg0) {
    u8 *obj = arg0;
    u8 *r;
    u8 *o;
    u32 tmp;
    s32 idx;
    f32 d;

    fn_8001DCD4();

    if (M2C_FIELD(lbl_802A2B60, u8 *, 0x14C) != 0) {
        fn_8001D398(7);
        return;
    }

    if (M2C_FIELD(lbl_802A2B60, u16 *, 0x148) == 0) {
        M2C_FIELD(lbl_802A2B60, u32 *, 0x15C)++;
    }

    if (M2C_FIELD(lbl_802A2B60, u16 *, 0x148) & 1) {
        return;
    }

    if (M2C_FIELD(lbl_13_bss_0, u32 *, 0) != 0) {
        if (fn_8001AF34() <= 0) {
            if (fn_80059138(0x1000) != 0) {
                fn_80057E9C();
            }
        }
    }

    if (M2C_FIELD(lbl_802A2B60, u16 *, 0x148) & 1) {
        return;
    }

    switch (M2C_FIELD(obj, s32 *, 0x34)) {
    case 0:
        switch (M2C_FIELD(obj, s32 *, 0x38)) {
        case 0:
            fn_8001D398(1);
            M2C_FIELD(lbl_802A2B60, u32 *, 0x15C) = 0;
            fn_13_CF0(obj, lbl_802A2B60);
            fn_8003E878(0);
            fn_8003E828(0);
            fn_8010C758();
            fn_80114454();
            M2C_FIELD(obj, s32 *, 0x38)++;
            /* fallthrough */
        case 1:
            if (M2C_FIELD(lbl_802A2B60, u8 *, 0x142) < 3) {
                break;
            }
            fn_8010712C(M2C_FIELD(lbl_802A2B60, s16 *, 0x150));
            fn_80107118(lbl_13_rodata_128, lbl_13_rodata_128, lbl_13_rodata_128);
            fn_8003E878(1);
            fn_8001D398(4);
            fn_8001D398(5);
            M2C_FIELD(obj, s32 *, 0x34) = 1;
            M2C_FIELD(obj, s32 *, 0x38) = 0;
            break;
        default:
            break;
        }
        break;
    case 1:
        switch (M2C_FIELD(obj, s32 *, 0x38)) {
        case 0:
            fn_8003E828(1);
            M2C_FIELD(lbl_13_bss_0, u32 *, 0) = 1;
            if (M2C_FIELD(obj, u32 *, 0x48) != 0) {
                fn_8003CFD0(lbl_802B2900, (void *)M2C_FIELD(obj, u32 *, 0x48));
                M2C_FIELD(obj, u32 *, 0x48) = 0;
            }
            M2C_FIELD(obj, u32 *, 0x48) = (u32)fn_8003DBF4(
                M2C_FIELD(lbl_802A2B60, u32 *, 0x178), 0xFF, 0, 1, lbl_13_rodata_130);
            fn_8001D4F8();
            M2C_FIELD(lbl_802A2B60, u8 *, 0x15) = M2C_FIELD(lbl_802A2D20, u8 *, 0);
            M2C_FIELD(lbl_802A2B60, u16 *, 0x148) = 0;
            M2C_FIELD(obj, s32 *, 0x38)++;
            /* fallthrough */
        case 1:
            if (M2C_FIELD(obj, u32 *, 0x48) != 0) {
                if (fn_8003DBDC((void *)M2C_FIELD(obj, u32 *, 0x48)) != 0) {
                    fn_8003CFD0(lbl_802B2900, (void *)M2C_FIELD(obj, u32 *, 0x48));
                    M2C_FIELD(obj, u32 *, 0x48) = 0;
                }
            }
            if (M2C_FIELD(lbl_802A2B60, u8 *, 0x142) == 5) {
                d = lbl_80385B08;
                M2C_FIELD(lbl_802A2B60, f32 *, 0x160) += d;
                if (M2C_FIELD(lbl_802A2B60, f32 *, 0x160) > lbl_13_rodata_134) {
                    M2C_FIELD(lbl_802A2B60, f32 *, 0x160) = lbl_13_rodata_134;
                }
                M2C_FIELD(lbl_802A2B60, f32 *, 0x164) -= d;
                if (M2C_FIELD(lbl_802A2B60, f32 *, 0x164) < lbl_13_rodata_128) {
                    M2C_FIELD(lbl_802A2B60, f32 *, 0x164) = lbl_13_rodata_128;
                }
                M2C_FIELD(lbl_13_bss_0, u32 *, 0) = 1;
            } else {
                M2C_FIELD(lbl_13_bss_0, u32 *, 0) = 0;
                if (M2C_FIELD(lbl_802A2B60, u8 *, 0x142) < 6) {
                    break;
                }
                if (M2C_FIELD(lbl_802A2D20, u8 *, 0xA8) != 0) {
                    M2C_FIELD(obj, s32 *, 0x34) = 2;
                    M2C_FIELD(obj, s32 *, 0x38) = 0;
                } else {
                    M2C_FIELD(obj, s32 *, 0x34) = 5;
                    M2C_FIELD(obj, s32 *, 0x38) = 0;
                }
            }
            break;
        default:
            break;
        }
        break;
    case 5:
        switch (M2C_FIELD(obj, s32 *, 0x38)) {
        case 0:
            M2C_FIELD(lbl_802A2D20, f32 *, 0xB4) -= lbl_80385B08;
            if (M2C_FIELD(lbl_802A2D20, f32 *, 0xB4) <= lbl_13_rodata_128) {
                M2C_FIELD(lbl_802A2D20, f32 *, 0xB4) = lbl_13_rodata_128;
                fn_8001D398(7);
                M2C_FIELD(obj, s32 *, 0x38)++;
            }
            break;
        case 1:
            break;
        default:
            break;
        }
        break;
    case 2:
        switch (M2C_FIELD(obj, s32 *, 0x38)) {
        case 0:
            fn_13_241C();
            if (M2C_FIELD(lbl_802A2D20, s8 *, 0) <= 0) {
                fn_8008FD50(6, 2);
            }
            fn_800C29C4();
            M2C_FIELD(obj, f32 *, 0x3C) = lbl_13_rodata_128;
            M2C_FIELD(obj, s32 *, 0x38)++;
            /* fallthrough */
        case 1:
            M2C_FIELD(obj, f32 *, 0x3C) += lbl_80385B08;
            if (M2C_FIELD(obj, f32 *, 0x3C) > lbl_13_rodata_138) {
                if (M2C_FIELD(obj, u32 *, 0x48) != 0) {
                    fn_8003CFD0(lbl_802B2900, (void *)M2C_FIELD(obj, u32 *, 0x48));
                    M2C_FIELD(obj, u32 *, 0x48) = 0;
                }
                M2C_FIELD(obj, u32 *, 0x48) = (u32)fn_8003DBF4(
                    M2C_FIELD(lbl_802A2B60, u32 *, 0x178), 0, 0xFF, 1, lbl_13_rodata_13C);
                M2C_FIELD(lbl_802A2B60, u16 *, 0x14A) |= 0x400;
                M2C_FIELD(obj, s32 *, 0x38)++;
            }
            break;
        case 2:
            if (fn_8003DBDC((void *)M2C_FIELD(obj, u32 *, 0x48)) == 0) {
                break;
            }
            fn_8001E04C();
            fn_8003E828(0);
            ((B177 *)(lbl_802A2B60 + 0x173))->b1 = 1;
            if (M2C_FIELD(lbl_802A2D20, s8 *, 0) > 0) {
                M2C_FIELD(lbl_802A2D20, s8 *, 0)--;
                M2C_FIELD(lbl_802A2B60, u16 *, 0x148) = 0;
                fn_80177900(3, 1);
                M2C_FIELD(obj, s32 *, 0x34) = 3;
                M2C_FIELD(obj, s32 *, 0x38) = 0;
            } else {
                M2C_FIELD(lbl_802A2D20, u8 *, 1) = 1;
                M2C_FIELD(obj, s32 *, 0x34) = 4;
                M2C_FIELD(obj, s32 *, 0x38) = 0;
            }
            break;
        default:
            break;
        }
        break;
    case 3:
        switch (M2C_FIELD(obj, s32 *, 0x38)) {
        case 0:
            fn_8003CE84(lbl_802B2900, (void *)M2C_FIELD(lbl_802A2B60, u32 *, 0x188));
            fn_8003CE84(lbl_802B2900, (void *)M2C_FIELD(lbl_802A2B60, u32 *, 0x18C));
            fn_8003CE84(lbl_802B2900, (void *)M2C_FIELD(lbl_802A2B60, u32 *, 0x190));
            fn_8003CE84(lbl_802B2900, (void *)M2C_FIELD(lbl_802A2B60, u32 *, 0x184));
            ((B177 *)(lbl_802A2B60 + 0x173))->b0 = 0;
            ((B177 *)(lbl_802A2B60 + 0x173))->b1 = 0;
            fn_8010712C(M2C_FIELD(lbl_802A2B60, s16 *, 0x150));
            fn_80107118(lbl_13_rodata_128, lbl_13_rodata_128, lbl_13_rodata_128);
            fn_80073C40();
            M2C_FIELD(obj, s32 *, 0x38)++;
            break;
        case 1:
        case 2:
        case 3:
            M2C_FIELD(obj, s32 *, 0x38)++;
            break;
        default:
            M2C_FIELD(lbl_802A2B60, u16 *, 0x148) = 0;
            fn_13_298C((u8 *)M2C_FIELD(lbl_802A2B60, u32 *, 0x180));
            tmp = M2C_FIELD(lbl_802A2B60, u32 *, 0x17C);
            if (M2C_FIELD(lbl_802A2D20, s8 *, 0) >= 0) {
                fn_8001D458(0);
                M2C_FIELD(lbl_802A2B60, u8 *, 0x15) = M2C_FIELD(lbl_802A2D20, u8 *, 0);
                if (M2C_FIELD(lbl_802A2B60, u8 *, 0x13E) == 2) {
                    r = fn_80055430(M2C_FIELD(lbl_802A2B60, u32 *, 0x188), 0);
                    idx = 0;
                } else {
                    r = fn_80055430(M2C_FIELD(lbl_802A2B60, u32 *, 0x188), 1);
                    o = fn_8003D1D4(lbl_802B2900, r, -1, 0xD0);
                    if (o != NULL) {
                        fn_8002010C(o, 1, 0xFFFFFFFF);
                        M2C_FIELD(o, void **, 0x20) = (void *)fn_13_234;
                        M2C_FIELD(o, s32 *, 0xA8) = 0x1F96;
                        M2C_FIELD(o, f32 *, 0x80) = M2C_FIELD(lbl_13_data_0, f32 *, 0);
                        M2C_FIELD(o, f32 *, 0x84) = M2C_FIELD(lbl_13_data_0, f32 *, 4);
                        M2C_FIELD(o, f32 *, 0x88) = M2C_FIELD(lbl_13_data_0, f32 *, 8);
                        M2C_FIELD(o, u32 *, 0x90) = M2C_FIELD(lbl_802A2B50, u32 *, 0);
                        M2C_FIELD(o, u32 *, 0x94) = M2C_FIELD(lbl_802A2B50, u32 *, 4);
                        M2C_FIELD(o, u32 *, 0x98) = M2C_FIELD(lbl_802A2B50, u32 *, 8);
                        ((B0 *)(o + 0xB0))->b7 = 1;
                        M2C_FIELD(o, void **, 0xC0) = r;
                        if (r != NULL) {
                            M2C_FIELD(o, u32 *, 0xC4) = *(u32 *)r;
                        }
                    }
                    idx = 1;
                }
                fn_80040EFC(0, fn_80079250(tmp, 0, 0, lbl_13_rodata_110 + idx * 0xC,
                                            lbl_802A2B50, r),
                            lbl_13_rodata_128);
            }
            fn_800B4028();
            fn_8010C758();
            fn_80114454();
            fn_8007323C(0);
            fn_8007323C(1);
            fn_80177900(3, 1);
            fn_8001D398(4);
            fn_8001D398(5);
            M2C_FIELD(obj, s32 *, 0x34) = 1;
            M2C_FIELD(obj, s32 *, 0x38) = 0;
            break;
        }
        break;
    case 4:
        switch (M2C_FIELD(obj, s32 *, 0x38)) {
        case 0:
            M2C_FIELD(lbl_802A2D20, u8 *, 0xAE) = 0;
            M2C_FIELD(lbl_802A2B60, u16 *, 0x14A) |= 0x400;
            fn_801143CC();
            M2C_FIELD(obj, s32 *, 0x38)++;
            /* fallthrough */
        case 1:
            if (fn_8011442C() == 0) {
                fn_8001D398(7);
            }
            break;
        default:
            break;
        }
        break;
    }
}
