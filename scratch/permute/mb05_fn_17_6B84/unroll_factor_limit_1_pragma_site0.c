#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern void fn_17_7D9C();
extern void *lbl_17_bss_268;
__declspec(section ".data") extern f32 lbl_17_rodata_12C;
__declspec(section ".data") extern const f32 lbl_17_rodata_13C;
__declspec(section ".data") extern const f32 lbl_17_rodata_150;
__declspec(section ".data") extern f32 lbl_17_rodata_154;
__declspec(section ".data") extern f32 lbl_17_rodata_1B8;
__declspec(section ".data") extern f32 lbl_17_rodata_1BC;
__declspec(section ".data") extern f32 lbl_17_rodata_1C0;
__declspec(section ".data") extern f32 lbl_17_rodata_1C4;
__declspec(section ".data") extern f32 lbl_17_rodata_1C8;
__declspec(section ".data") extern M2C_UNK lbl_17_rodata_A0;
__declspec(section ".data") extern f32 lbl_17_rodata_C0;
__declspec(section ".data") extern f32 lbl_17_rodata_C8;
__declspec(section ".data") extern f32 lbl_17_rodata_CC;
__declspec(section ".data") extern f32 lbl_17_rodata_D8;
__declspec(section ".data") extern f32 lbl_17_rodata_F8;
extern M2C_UNK lbl_80385418;
extern f32 lbl_80385B08;

void fn_17_6B84(u8 * __restrict arg0, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    u8 *self = arg0;
    s32 spB8;
    s32 spB4;
    s32 spB0;
    s32 spAC;
    s32 spA8;
    s32 spA4;
    s32 spA0;
    s32 sp9C;
    s32 sp98;
    s32 sp94;
    s32 sp90;
    s32 sp8C;
    s32 sp88;
    s32 sp84;
    s32 sp80;
    s32 sp7C;
    s32 sp78;
    M2C_UNK sp70;
    s32 sp6C;
    s32 sp68;
    s32 sp64;
    s32 sp60;
    s32 sp5C;
    s32 sp58;
    s32 sp54;
    s32 sp50;
    s32 sp4C;
    s32 sp48;
    M2C_UNK sp40;
    s32 sp3C;
    s32 sp38;
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    M2C_UNK sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r0;
    s32 temp_r0_10;
    s32 temp_r0_11;
    s32 temp_r0_12;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r0_6;
    s32 temp_r0_7;
    s32 temp_r0_8;
    s32 temp_r0_9;
    s32 temp_r3;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 temp_r4_4;
    s32 temp_r5_2;
    s32 var_r3;
    s32 var_r5;
    s32 var_r5_2;
    u8 temp_r3_4;
    u8 *temp_r31;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r5;
    void *temp_r4;

    temp_r31 = M2C_FIELD(self, void **, 0x100);
    temp_r3 = M2C_FIELD(self, s32 *, 0x10C);
    temp_r5 = temp_r31 + temp_r3;
    if ((u8) M2C_FIELD(temp_r5, u8 *, 0x168) == 4) {
        temp_r0 = M2C_FIELD(self, s32 *, 0x34);
        switch (temp_r0) {                          /* switch 1; irregular */
        case 1:                                     /* switch 1 */
            if ((s32) M2C_FIELD(self, s32 *, 0x108) == 2) {
                M2C_FIELD(temp_r31, u8 *, 0x170) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x170) - 1);
            }
            break;
        case 2:                                     /* switch 1 */
            if ((s32) M2C_FIELD(self, s32 *, 0x108) >= 0xC) {
                M2C_FIELD(temp_r31, u8 *, 0x170) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x170) - 1);
                M2C_FIELD(temp_r31, u8 *, 0x172) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x172) - 1);
            }
            break;
        case 3:                                     /* switch 1 */
            M2C_FIELD(temp_r31, u8 *, 0x170) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x170) - 1);
            M2C_FIELD(temp_r31, u8 *, 0x174) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x174) - 1);
            break;
        }
        M2C_FIELD((temp_r31 + M2C_FIELD(self, s32 *, 0x10C)), s8 *, 0x196) = 0;
        M2C_FIELD((temp_r31 + (M2C_FIELD(self, s32 *, 0x10C) * 4)), s32 *, 0x1BC) = 0;
        M2C_FIELD(temp_r31, u8 *, 0x177) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x177) + 1);
        M2C_FIELD(temp_r31, s8 *, 0x23C) = 1;
        M2C_FIELD(self, s32 *, 0x34) = 0;
        M2C_FIELD(self, s8 *, 0x2D2) = 1;
        M2C_FIELD(self, M2C_UNK **, 0x20) = (int *) (&fn_17_7D9C);
        return;
    }
    temp_r0_2 = M2C_FIELD(self, s32 *, 0x34);
    switch (temp_r0_2) {                            /* switch 2; irregular */
    case 0:                                         /* switch 2 */
        temp_r0_3 = M2C_FIELD(self, s32 *, 0x108);
        switch (temp_r0_3) {                        /* switch 3; irregular */
        case 0:                                     /* switch 3 */
            M2C_FIELD(temp_r5, s8 *, 0x196) = 0;
            var_r5 = 1;
            if ((M2C_FIELD(self, s32 *, 0x10C) % 3) == 0) {
                var_r5 = 2;
            }
            M2C_FIELD(self, s32 *, 0x2B8) = var_r5;
            fn_80094B80((s32) (self + 0x114), M2C_FIELD(self, s32 *, 0x2B8), (s32) &lbl_17_rodata_150, arg3, arg4, arg5, arg6);
            M2C_FIELD(self, f32 *, 0x2BC) = (f32) (lbl_17_rodata_C8 + fn_8003C92C((s32) &lbl_17_rodata_154, (s32) &lbl_17_rodata_1B8));
            M2C_FIELD(self, s32 *, 0x108) = (s32) (M2C_FIELD(self, s32 *, 0x108) + 1);
            /* fallthrough */
        case 1:                                     /* switch 3 */
            temp_r3_2 = temp_r31 + M2C_FIELD(self, s32 *, 0x10C);
            if ((u8) M2C_FIELD(temp_r3_2, u8 *, 0x178) != 0) {
                M2C_FIELD(temp_r3_2, u8 *, 0x178) = 0U;
                M2C_FIELD(self, s32 *, 0x34) = (s32) M2C_FIELD((temp_r31 + M2C_FIELD(self, s32 *, 0x10C)), u8 *, 0x168);
                M2C_FIELD(self, s32 *, 0x108) = 0;
            }
            break;
        }
        break;
    case 1:                                         /* switch 2 */
        temp_r0_4 = M2C_FIELD(self, s32 *, 0x108);
        switch (temp_r0_4) {                        /* switch 4; irregular */
        case 0:                                     /* switch 4 */
            M2C_FIELD(temp_r5, s8 *, 0x196) = 0;
            M2C_FIELD(self, s32 *, 0x2B8) = 6;
            fn_80094B80((s32) (self + 0x114), M2C_FIELD(self, s32 *, 0x2B8), (s32) temp_r5, arg3, arg4, arg5, arg6);
            M2C_FIELD(self, f32 *, 0x2BC) = (f32) lbl_17_rodata_D8;
            M2C_FIELD(self, f32 *, 0x2C4) = (f32) lbl_17_rodata_1BC;
            spB0 = M2C_FIELD(&lbl_17_rodata_A0, s32 *, 0);
            spB4 = M2C_FIELD(&lbl_17_rodata_A0, s32 *, 4);
            spB8 = M2C_FIELD(&lbl_17_rodata_A0, s32 *, 8);
            sp68 = 0;
            sp6C = -1;
            fn_800D335C((u32) &sp70, (u32) &sp68, (u32) self, 0xE4U, (u32) &spB0, 0U, 0U, 1U, lbl_17_rodata_13C);
            sp78 = sp68;
            *((s32 *) &sp7C) = sp6C;
            fn_800D2EF8(&sp78, (s32) (self + 0x40));
            sp80 = sp68;
            sp84 = sp6C;
            fn_800D2718(&sp80, (s32) &lbl_17_rodata_C0);
            sp88 = sp68;
            sp8C = sp6C;
            fn_800D32DC(&sp88, 0, (s32) &lbl_17_rodata_CC, sp68);
            sp90 = sp68;
            sp94 = sp6C;
            fn_800D23DC(&sp90);
            M2C_FIELD(self, s32 *, 0x108) = (s32) (M2C_FIELD(self, s32 *, 0x108) + 1);
            break;
        case 1:                                     /* switch 4 */
            M2C_FIELD(self, f32 *, 0x2C4) = (f32) (M2C_FIELD(self, f32 *, 0x2C4) - lbl_80385B08);
            ((s32)0);
            if (M2C_FIELD(self, f32 *, 0x2C4) == lbl_17_rodata_C0) {
                M2C_FIELD((temp_r31 + M2C_FIELD(self, s32 *, 0x10C)), s8 *, 0x196) = 1;
                M2C_FIELD(temp_r31, u8 *, 0x171) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x171) - 1);
                M2C_FIELD(self, s32 *, 0x108) = (s32) (M2C_FIELD(self, s32 *, 0x108) + 1);
            }
            break;
        case 2:                                     /* switch 4 */
            if ((s8) M2C_FIELD(self, u8 *, 0x134) != 0) {
                M2C_FIELD(self, s32 *, 0x2B8) = 7;
                fn_80094B80((s32) (self + 0x114), M2C_FIELD(self, s32 *, 0x2B8), (s32) temp_r5, arg3, arg4, arg5, arg6);
                M2C_FIELD(self, f32 *, 0x2C4) = (f32) lbl_17_rodata_1C0;
                M2C_FIELD(self, s32 *, 0x108) = (s32) (M2C_FIELD(self, s32 *, 0x108) + 1);
            }
            break;
        case 3:                                     /* switch 4 */
            M2C_FIELD(self, f32 *, 0x2C4) = (f32) (M2C_FIELD(self, f32 *, 0x2C4) - lbl_80385B08);
            ((s32)0);
            if (M2C_FIELD(self, f32 *, 0x2C4) == lbl_17_rodata_C0) {
                M2C_FIELD(self, s32 *, 0x2B8) = 8;
                fn_80094B80((s32) (self + 0x114), M2C_FIELD(self, s32 *, 0x2B8), (s32) temp_r5, arg3, arg4, arg5, arg6);
                M2C_FIELD(self, s32 *, 0x108) = (s32) (M2C_FIELD(self, s32 *, 0x108) + 1);
            }
            break;
        case 4:                                     /* switch 4 */
            if ((s8) M2C_FIELD(self, u8 *, 0x134) != 0) {
                M2C_FIELD(temp_r5, s8 *, 0x196) = 0;
                M2C_FIELD((temp_r31 + M2C_FIELD(self, s32 *, 0x10C)), s8 *, 0x168) = 0;
                M2C_FIELD(temp_r31, u8 *, 0x170) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x170) - 1);
                M2C_FIELD(self, s32 *, 0x34) = 0;
                M2C_FIELD(self, s32 *, 0x108) = 0;
            }
            break;
        }
        break;
    case 2:                                         /* switch 2 */
        temp_r4 = temp_r31 + (temp_r3 * 4);
        M2C_FIELD(temp_r4, s32 *, 0x1A4) = (s32) (M2C_FIELD(temp_r4, s32 *, 0x1A4) + 1);
        temp_r0_5 = M2C_FIELD(self, s32 *, 0x108);
        if ((u32) temp_r0_5 <= 0xEU) {
            switch (temp_r0_5) {                    /* switch 5 */
            case 0:                                 /* switch 5 */
                M2C_FIELD(temp_r31, s8 *, 0x19C) = 1;
                if (M2C_FIELD(temp_r31, f32 *, 0x1A0) > lbl_17_rodata_C8) {
                    M2C_FIELD(self, s32 *, 0x108) = 1;
                }
                break;
            case 1:                                 /* switch 5 */
                if (M2C_FIELD(temp_r31, f32 *, 0x1A0) < lbl_17_rodata_C8) {
                    M2C_FIELD((temp_r31 + M2C_FIELD(self, s32 *, 0x10C)), s8 *, 0x17E) = 1;
                    M2C_FIELD(self, s32 *, 0x108) = 2;
                }
                break;
            case 2:                                 /* switch 5 */
                M2C_FIELD((temp_r31 + M2C_FIELD(self, s32 *, 0x10C)), s8 *, 0x17E) = 2;
                M2C_FIELD(self, f32 *, 0x2C8) = (f32) lbl_17_rodata_C8;
                if ((u8) M2C_FIELD((M2C_FIELD(self, u8 **, 0x100) + M2C_FIELD(self, s32 *, 0x10C)), u8 *, 0x184) == 0) {
                    M2C_FIELD(self, s32 *, 0x2B8) = 9;
                } else {
                    M2C_FIELD(self, s32 *, 0x2B8) = 0x12;
                }
                fn_80094B80((s32) (self + 0x114), M2C_FIELD(self, s32 *, 0x2B8), (s32) &lbl_17_rodata_150, arg3, arg4, arg5, arg6);
                M2C_FIELD(self, f32 *, 0x2BC) = (f32) lbl_17_rodata_C8;
                M2C_FIELD(self, s32 *, 0x108) = 3;
                /* fallthrough */
            case 3:                                 /* switch 5 */
                M2C_FIELD(self, f32 *, 0x2C8) = (f32) (M2C_FIELD(self, f32 *, 0x2C8) - lbl_80385B08);
                ((s32)0);
                if (M2C_FIELD(self, f32 *, 0x2C8) == lbl_17_rodata_C0) {
                    M2C_FIELD((temp_r31 + M2C_FIELD(self, s32 *, 0x10C)), s8 *, 0x17E) = 3;
                    M2C_FIELD(temp_r31, s8 *, 0x23A) = 1;
                    M2C_FIELD(self, s32 *, 0x108) = 4;
                }
                break;
            case 4:                                 /* switch 5 */
                if ((s8) M2C_FIELD(self, u8 *, 0x134) != 0) {
                    if ((u8) M2C_FIELD((M2C_FIELD(self, u8 **, 0x100) + M2C_FIELD(self, s32 *, 0x10C)), u8 *, 0x184) == 0) {
                        M2C_FIELD(self, s32 *, 0x2B8) = 0xA;
                    } else {
                        M2C_FIELD(self, s32 *, 0x2B8) = 0x13;
                    }
                    fn_80094B80((s32) (self + 0x114), M2C_FIELD(self, s32 *, 0x2B8), (s32) &lbl_17_rodata_150, arg3, arg4, arg5, arg6);
                    M2C_FIELD(self, f32 *, 0x2BC) = (f32) lbl_17_rodata_C8;
                    M2C_FIELD((temp_r31 + M2C_FIELD(self, s32 *, 0x10C)), s8 *, 0x17E) = 4;
                    M2C_FIELD(self, s32 *, 0x108) = 5;
                }
                break;
            case 5:                                 /* switch 5 */
                temp_r4_2 = M2C_FIELD(self, s32 *, 0x10C);
                if ((u8) M2C_FIELD((temp_r31 + temp_r4_2), u8 *, 0x190) != 0) {
                    M2C_FIELD(self, s32 *, 0x108) = 0xC;
                } else if ((s32) M2C_FIELD(temp_r31, s32 *, 0xC8) != 2) {
                    M2C_FIELD(self, s32 *, 0x108) = 0xA;
                } else if ((u8) M2C_FIELD(temp_r31, u8 *, 0x20F) != 0) {
                    temp_r0_6 = M2C_FIELD(temp_r31, s32 *, 0x1A4);
                    var_r5_2 = 0;
                    var_r3 = 0;
                    if (temp_r0_6 > 0) {
                        var_r5_2 = temp_r0_6;
                        var_r3 = 0;
                    }
                    temp_r0_7 = M2C_FIELD(temp_r31, s32 *, 0x1A8);
                    if ((var_r5_2 < temp_r0_7) != 0) {
                        var_r5_2 = temp_r0_7;
                        var_r3 = 1;
                    }
                    temp_r0_8 = M2C_FIELD(temp_r31, s32 *, 0x1AC);
                    if (var_r5_2 < temp_r0_8) {
                        var_r5_2 = temp_r0_8;
                        var_r3 = 2;
                    }
                    temp_r0_9 = M2C_FIELD(temp_r31, s32 *, 0x1B0);
                    if (var_r5_2 < temp_r0_9) {
                        var_r5_2 = temp_r0_9;
                        var_r3 = 3;
                    }
                    temp_r0_10 = M2C_FIELD(temp_r31, s32 *, 0x1B4);
                    if (var_r5_2 < temp_r0_10) {
                        var_r5_2 = temp_r0_10;
                        var_r3 = 4;
                    }
                    if (var_r5_2 < (s32) M2C_FIELD(temp_r31, s32 *, 0x1B8)) {
                        var_r3 = 5;
                    }
                    if (var_r3 == temp_r4_2) {
                        if ((u8) M2C_FIELD((M2C_FIELD(self, u8 **, 0x100) + M2C_FIELD(self, s32 *, 0x10C)), u8 *, 0x184) == 0) {
                            M2C_FIELD(self, s32 *, 0x2B8) = 0xB;
                        } else {
                            M2C_FIELD(self, s32 *, 0x2B8) = 0x14;
                        }
                        fn_80094B80((s32) (self + 0x114), M2C_FIELD(self, s32 *, 0x2B8), (s32) &lbl_17_rodata_150, arg3, arg4, arg5, arg6);
                        M2C_FIELD(self, f32 *, 0x2BC) = (f32) lbl_17_rodata_C8;
                        M2C_FIELD(temp_r31, u8 *, 0x173) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x173) + 1);
                        M2C_FIELD((temp_r31 + M2C_FIELD(self, s32 *, 0x10C)), s8 *, 0x17E) = 5;
                        M2C_FIELD(self, s32 *, 0x108) = 6;
                    }
                }
                break;
            case 6:                                 /* switch 5 */
                if ((u8) M2C_FIELD((temp_r31 + M2C_FIELD(self, s32 *, 0x10C)), u8 *, 0x190) != 0) {
                    M2C_FIELD(temp_r31, u8 *, 0x173) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x173) - 1);
                    M2C_FIELD(temp_r31, u8 *, 0x20F) = 0U;
                    M2C_FIELD(self, s32 *, 0x108) = 0xC;
                } else if ((s8) M2C_FIELD(self, u8 *, 0x134) != 0) {
                    sp38 = 0;
                    spA4 = M2C_FIELD(&lbl_17_rodata_A0, s32 *, 0);
                    spA8 = M2C_FIELD(&lbl_17_rodata_A0, s32 *, 4);
                    spAC = M2C_FIELD(&lbl_17_rodata_A0, s32 *, 8);
                    sp3C = -1;
                    fn_800D335C((u32) &sp40, (u32) &sp38, (u32) self, 0xE4U, (u32) &spA4, 0U, 0U, 1U, lbl_17_rodata_13C);
                    sp48 = sp38;
                    sp4C = sp3C;
                    fn_800D2EF8(&sp48, (s32) (self + 0x40));
                    sp50 = sp38;
                    sp54 = sp3C;
                    fn_800D2718(&sp50, (s32) &lbl_17_rodata_C0);
                    sp58 = sp38;
                    sp5C = sp3C;
                    fn_800D32DC(&sp58, 0, (s32) &lbl_17_rodata_CC, sp38);
                    sp60 = sp38;
                    sp64 = sp3C;
                    fn_800D23DC(&sp60);
                    if ((u8) M2C_FIELD((M2C_FIELD(self, u8 **, 0x100) + M2C_FIELD(self, s32 *, 0x10C)), u8 *, 0x184) == 0) {
                        M2C_FIELD(self, s32 *, 0x2B8) = 0xC;
                    } else {
                        M2C_FIELD(self, s32 *, 0x2B8) = 0x15;
                    }
                    fn_80094B80((s32) (self + 0x114), M2C_FIELD(self, s32 *, 0x2B8), (s32) &lbl_17_rodata_150, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    M2C_FIELD(self, f32 *, 0x2BC) = (f32) lbl_17_rodata_C8;
                    if ((u8) M2C_FIELD((temp_r31 + M2C_FIELD(self, s32 *, 0x10C)), u8 *, 0x184) == 0) {
                        M2C_FIELD(self, f32 *, 0x2C8) = (f32) M2C_FIELD(lbl_17_bss_268, f32 *, 0xC);
                    } else {
                        M2C_FIELD(self, f32 *, 0x2C8) = (f32) M2C_FIELD(lbl_17_bss_268, f32 *, 0x14);
                    }
                    M2C_FIELD(self, s8 *, 0x2D0) = 1;
                    M2C_FIELD(self, s32 *, 0x108) = 7;
                }
                break;
            case 7:                                 /* switch 5 */
                if ((u8) M2C_FIELD((temp_r31 + M2C_FIELD(self, s32 *, 0x10C)), u8 *, 0x190) != 0) {
                    M2C_FIELD(temp_r31, u8 *, 0x173) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x173) - 1);
                    M2C_FIELD(temp_r31, u8 *, 0x20F) = 0U;
                    M2C_FIELD(self, s32 *, 0x108) = 0xC;
                } else {
                    M2C_FIELD(self, f32 *, 0x2C8) = (f32) (M2C_FIELD(self, f32 *, 0x2C8) - lbl_80385B08);
                    ((s32)0);
                    if (M2C_FIELD(self, f32 *, 0x2C8) == lbl_17_rodata_C0) {
                        M2C_FIELD((temp_r31 + M2C_FIELD(self, s32 *, 0x10C)), s8 *, 0x17E) = 6;
                        M2C_FIELD((temp_r31 + M2C_FIELD(self, s32 *, 0x10C)), s8 *, 0x18A) = 0;
                        M2C_FIELD(self, s32 *, 0x2CC) = 0;
                        M2C_FIELD(self, s32 *, 0x108) = 8;
                    }
                }
                break;
            case 8:                                 /* switch 5 */
                temp_r4_3 = M2C_FIELD(self, s32 *, 0x10C);
                temp_r3_3 = temp_r31 + temp_r4_3;
                if ((u8) M2C_FIELD(temp_r3_3, u8 *, 0x190) != 0) {
                    M2C_FIELD(temp_r31, u8 *, 0x173) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x173) - 1);
                    M2C_FIELD(temp_r31, u8 *, 0x20F) = 0U;
                    M2C_FIELD(self, s32 *, 0x108) = 0xC;
                } else {
                    temp_r5_2 = M2C_FIELD(self, s32 *, 0x2CC);
                    if (temp_r5_2 < (s32) M2C_FIELD(temp_r3_3, u8 *, 0x18A)) {
                        if ((u8) M2C_FIELD((M2C_FIELD(self, u8 **, 0x100) + temp_r4_3), u8 *, 0x184) == 0) {
                            M2C_FIELD(self, s32 *, 0x2B8) = 0xD;
                            fn_80094D18((s32) (self + 0x114), M2C_FIELD(self, s32 *, 0x2B8), temp_r5_2, arg3, arg4, arg5);
                            M2C_FIELD(self, f32 *, 0x2BC) = (f32) lbl_17_rodata_C8;
                            M2C_FIELD(self, s32 *, 0x2C0) = 1;
                        } else if (!temp_r5_2) {
                            M2C_FIELD(self, s32 *, 0x2B8) = 0x16;
                            fn_80094D18((s32) (self + 0x114), M2C_FIELD(self, s32 *, 0x2B8), temp_r5_2, arg3, arg4, arg5);
                            M2C_FIELD(self, f32 *, 0x2BC) = (f32) lbl_17_rodata_C8;
                            M2C_FIELD(self, s32 *, 0x2C0) = 1;
                        }
                        M2C_FIELD(self, s32 *, 0x2CC) = (s32) M2C_FIELD((temp_r31 + M2C_FIELD(self, s32 *, 0x10C)), u8 *, 0x18A);
                    }
                    if ((u8) M2C_FIELD((temp_r31 + M2C_FIELD(self, s32 *, 0x10C)), u8 *, 0x17E) == 7) {
                        M2C_FIELD(self, s8 *, 0x2D0) = 0;
                        M2C_FIELD(self, f32 *, 0x2C8) = (f32) lbl_17_rodata_154;
                        M2C_FIELD(self, s32 *, 0x108) = 9;
                    }
                }
                break;
            case 9:                                 /* switch 5 */
                if ((u8) M2C_FIELD((temp_r31 + M2C_FIELD(self, s32 *, 0x10C)), u8 *, 0x190) != 0) {
                    M2C_FIELD(temp_r31, u8 *, 0x173) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x173) - 1);
                    M2C_FIELD(temp_r31, u8 *, 0x20F) = 0U;
                    M2C_FIELD(self, s32 *, 0x108) = 0xC;
                } else {
                    M2C_FIELD(self, f32 *, 0x2C8) = (f32) (M2C_FIELD(self, f32 *, 0x2C8) - lbl_80385B08);
                    ((s32)0);
                    if (M2C_FIELD(self, f32 *, 0x2C8) == lbl_17_rodata_C0) {
                        temp_r3_4 = M2C_FIELD(temp_r31, u8 *, 0x19D);
                        if (temp_r3_4 != 0) {
                            M2C_FIELD(temp_r31, u8 *, 0x19D) = (u8) (temp_r3_4 - 1);
                        } else {
                            M2C_FIELD(temp_r31, u8 *, 0x19D) = 3U;
                            M2C_FIELD(temp_r31, u8 *, 0x173) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x173) - 1);
                            M2C_FIELD(temp_r31, u8 *, 0x20F) = 0U;
                            M2C_FIELD((temp_r31 + (M2C_FIELD(self, s32 *, 0x10C) * 4)), s32 *, 0x1A4) = 0;
                            if ((u8) M2C_FIELD((M2C_FIELD(self, u8 **, 0x100) + M2C_FIELD(self, s32 *, 0x10C)), u8 *, 0x184) == 0) {
                                M2C_FIELD(self, s32 *, 0x2B8) = 0xA;
                            } else {
                                M2C_FIELD(self, s32 *, 0x2B8) = 0x13;
                            }
                            fn_80094B80((s32) (self + 0x114), M2C_FIELD(self, s32 *, 0x2B8), (s32) &lbl_17_rodata_150, arg3, arg4, arg5, arg6);
                            M2C_FIELD(self, f32 *, 0x2BC) = (f32) lbl_17_rodata_C8;
                            M2C_FIELD((temp_r31 + M2C_FIELD(self, s32 *, 0x10C)), s8 *, 0x17E) = 4;
                            M2C_FIELD(self, s32 *, 0x108) = 5;
                        }
                    }
                }
                break;
            case 10:                                /* switch 5 */
                temp_r4_4 = M2C_FIELD(self, s32 *, 0x10C);
                if ((u8) M2C_FIELD((temp_r31 + temp_r4_4), u8 *, 0x190) != 0) {
                    M2C_FIELD(self, s32 *, 0x108) = 0xC;
                } else {
                    temp_r0_11 = M2C_FIELD(temp_r31, s32 *, 0xC8);
                    if (temp_r0_11 != 2) {
                        if (temp_r0_11 < 2) {
                            if (temp_r0_11 < 0) {

                            } else {
                                if ((u8) M2C_FIELD((M2C_FIELD(self, u8 **, 0x100) + temp_r4_4), u8 *, 0x184) == 0) {
                                    M2C_FIELD(self, s32 *, 0x2B8) = 0x11;
                                } else {
                                    M2C_FIELD(self, s32 *, 0x2B8) = 0x1A;
                                }
                                fn_80094B80((s32) (self + 0x114), M2C_FIELD(self, s32 *, 0x2B8), (s32) &lbl_17_rodata_150, arg3, arg4, arg5, arg6);
                                M2C_FIELD(self, f32 *, 0x2BC) = (f32) lbl_17_rodata_C8;
                                M2C_FIELD((temp_r31 + M2C_FIELD(self, s32 *, 0x10C)), s8 *, 0x17E) = 8;
                                M2C_FIELD(self, s32 *, 0x108) = 0xB;
                            }
                        }
                    } else {
                        if ((u8) M2C_FIELD((M2C_FIELD(self, u8 **, 0x100) + temp_r4_4), u8 *, 0x184) == 0) {
                            M2C_FIELD(self, s32 *, 0x2B8) = 0xA;
                        } else {
                            M2C_FIELD(self, s32 *, 0x2B8) = 0x13;
                        }
                        fn_80094B80((s32) (self + 0x114), M2C_FIELD(self, s32 *, 0x2B8), (s32) &lbl_17_rodata_150, arg3, arg4, arg5, arg6);
                        M2C_FIELD(self, f32 *, 0x2BC) = (f32) lbl_17_rodata_C8;
                        M2C_FIELD((temp_r31 + M2C_FIELD(self, s32 *, 0x10C)), s8 *, 0x17E) = 4;
                        M2C_FIELD(self, s32 *, 0x108) = 5;
                    }
                }
                break;
            case 11:                                /* switch 5 */
                if ((s8) M2C_FIELD(self, u8 *, 0x134) != 0) {
                    M2C_FIELD((temp_r31 + M2C_FIELD(self, s32 *, 0x10C)), s8 *, 0x168) = 0;
                    M2C_FIELD((temp_r31 + M2C_FIELD(self, s32 *, 0x10C)), s8 *, 0x17E) = 0;
                    M2C_FIELD((temp_r31 + (M2C_FIELD(self, s32 *, 0x10C) * 4)), s32 *, 0x1A4) = 0;
                    M2C_FIELD(temp_r31, u8 *, 0x170) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x170) - 1);
                    M2C_FIELD(temp_r31, u8 *, 0x172) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x172) - 1);
                    M2C_FIELD(self, s32 *, 0x34) = 0;
                    M2C_FIELD(self, s32 *, 0x108) = 0;
                }
                break;
            case 12:                                /* switch 5 */
                M2C_FIELD(self, s8 *, 0x2D0) = 0;
                if ((u8) M2C_FIELD((M2C_FIELD(self, u8 **, 0x100) + M2C_FIELD(self, s32 *, 0x10C)), u8 *, 0x184) == 0) {
                    M2C_FIELD(self, s32 *, 0x2B8) = 0xE;
                } else {
                    M2C_FIELD(self, s32 *, 0x2B8) = 0x17;
                }
                fn_80094B80((s32) (self + 0x114), M2C_FIELD(self, s32 *, 0x2B8), (s32) &lbl_17_rodata_150, arg3, arg4, arg5, arg6);
                M2C_FIELD(self, f32 *, 0x2BC) = (f32) lbl_17_rodata_C8;
                M2C_FIELD(self, f32 *, 0x2C8) = (f32) lbl_17_rodata_C0;
                M2C_FIELD((temp_r31 + M2C_FIELD(self, s32 *, 0x10C)), s8 *, 0x196) = 1;
                M2C_FIELD(self, s32 *, 0x108) = 0xD;
                break;
            case 13:                                /* switch 5 */
                M2C_FIELD(self, f32 *, 0x2C8) = (f32) (M2C_FIELD(self, f32 *, 0x2C8) + lbl_80385B08);
                if ((s8) M2C_FIELD(self, u8 *, 0x134) != 0) {
                    if ((u8) M2C_FIELD((M2C_FIELD(self, u8 **, 0x100) + M2C_FIELD(self, s32 *, 0x10C)), u8 *, 0x184) == 0) {
                        M2C_FIELD(self, s32 *, 0x2B8) = 0xF;
                    } else {
                        M2C_FIELD(self, s32 *, 0x2B8) = 0x18;
                    }
                    fn_80094B80((s32) (self + 0x114), M2C_FIELD(self, s32 *, 0x2B8), (s32) &lbl_17_rodata_150, arg3, arg4, arg5, arg6);
                    M2C_FIELD(self, f32 *, 0x2BC) = (f32) lbl_17_rodata_C8;
                }
                ((s32)0);
                if (M2C_FIELD(self, f32 *, 0x2C8) == lbl_17_rodata_12C) {
                    if ((u8) M2C_FIELD((M2C_FIELD(self, u8 **, 0x100) + M2C_FIELD(self, s32 *, 0x10C)), u8 *, 0x184) == 0) {
                        M2C_FIELD(self, s32 *, 0x2B8) = 0x10;
                    } else {
                        M2C_FIELD(self, s32 *, 0x2B8) = 0x19;
                    }
                    fn_80094B80((s32) (self + 0x114), M2C_FIELD(self, s32 *, 0x2B8), (s32) &lbl_17_rodata_150, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    M2C_FIELD(self, f32 *, 0x2BC) = (f32) lbl_17_rodata_C8;
                    M2C_FIELD(self, s32 *, 0x108) = 0xE;
                }
                break;
            case 14:                                /* switch 5 */
                if ((s8) M2C_FIELD(self, u8 *, 0x134) != 0) {
                    M2C_FIELD((temp_r31 + M2C_FIELD(self, s32 *, 0x10C)), s8 *, 0x196) = 0;
                    M2C_FIELD((temp_r31 + M2C_FIELD(self, s32 *, 0x10C)), s8 *, 0x168) = 0;
                    M2C_FIELD((temp_r31 + M2C_FIELD(self, s32 *, 0x10C)), s8 *, 0x17E) = 0;
                    M2C_FIELD((temp_r31 + (M2C_FIELD(self, s32 *, 0x10C) * 4)), s32 *, 0x1A4) = 0;
                    M2C_FIELD(temp_r31, u8 *, 0x170) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x170) - 1);
                    M2C_FIELD(temp_r31, u8 *, 0x172) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x172) - 1);
                    M2C_FIELD(self, s32 *, 0x34) = 0;
                    M2C_FIELD(self, s32 *, 0x108) = 0;
                }
                break;
            }
        }
        break;
    case 3:                                         /* switch 2 */
        temp_r0_12 = M2C_FIELD(self, s32 *, 0x108);
        switch (temp_r0_12) {                       /* switch 6; irregular */
        case 0:                                     /* switch 6 */
            sp8 = 0;
            sp98 = M2C_FIELD(&lbl_17_rodata_A0, s32 *, 0);
            sp9C = M2C_FIELD(&lbl_17_rodata_A0, s32 *, 4);
            spA0 = M2C_FIELD(&lbl_17_rodata_A0, s32 *, 8);
            spC = -1;
            fn_800D335C((u32) &sp10, (u32) &sp8, (u32) self, 0xE4U, (u32) &sp98, 0U, 0U, 1U, lbl_17_rodata_13C);
            sp18 = sp8;
            sp1C = spC;
            fn_800D2EF8(&sp18, (s32) (self + 0x40));
            sp20 = sp8;
            sp24 = spC;
            fn_800D2718(&sp20, (s32) &lbl_17_rodata_C0);
            sp28 = sp8;
            sp2C = spC;
            fn_800D32DC(&sp28, 0, (s32) &lbl_17_rodata_CC, sp8);
            sp30 = sp8;
            sp34 = spC;
            fn_800D23DC(&sp30);
            M2C_FIELD(self, s32 *, 0x2B8) = 3;
            fn_80094B80((s32) (self + 0x114), M2C_FIELD(self, s32 *, 0x2B8), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            M2C_FIELD(self, f32 *, 0x2BC) = (f32) lbl_17_rodata_C8;
            M2C_FIELD(self, s8 *, 0x2D1) = 0;
            M2C_FIELD(self, s32 *, 0x108) = (s32) (M2C_FIELD(self, s32 *, 0x108) + 1);
            break;
        case 1:                                     /* switch 6 */
            ((s32)0);
            if (M2C_FIELD(temp_r31, f32 *, 0x1F0) == lbl_17_rodata_1C4) {
                M2C_FIELD(self, s8 *, 0x2D1) = 1;
                fn_80091E9C(0x2EU, 0U, 0U, 0U, lbl_17_rodata_C8, lbl_17_rodata_C0);
                M2C_FIELD(self, s32 *, 0x108) = (s32) (M2C_FIELD(self, s32 *, 0x108) + 1);
            }
            break;
        case 2:                                     /* switch 6 */
            ((s32)0);
            if (M2C_FIELD(temp_r31, f32 *, 0x1F0) == lbl_17_rodata_F8) {
                fn_80091020(fn_80091E9C(0x22U, 0U, 0U, 0U, lbl_17_rodata_C8, lbl_17_rodata_C0), lbl_17_rodata_1C8);
                M2C_FIELD(self, s32 *, 0x2B8) = 5;
                fn_80094D18((s32) (self + 0x114), M2C_FIELD(self, s32 *, 0x2B8), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                M2C_FIELD(self, f32 *, 0x2BC) = (f32) lbl_17_rodata_C8;
                M2C_FIELD(self, s32 *, 0x2C0) = 1;
                M2C_FIELD(self, s32 *, 0x108) = (s32) (M2C_FIELD(self, s32 *, 0x108) + 1);
            }
            break;
        case 3:                                     /* switch 6 */
            if ((s8) M2C_FIELD(self, u8 *, 0x134) != 0) {
                M2C_FIELD(temp_r5, u8 *, 0x168) = 0U;
                M2C_FIELD(temp_r31, u8 *, 0x170) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x170) - 1);
                M2C_FIELD(temp_r31, u8 *, 0x174) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x174) - 1);
                M2C_FIELD(self, s32 *, 0x34) = 0;
                M2C_FIELD(self, s32 *, 0x108) = 0;
            }
            break;
        }
        break;
    }
    fn_800940CC((u32) (self + 0x138), (u32) (self + 0x114), (u32) (&lbl_80385418 + 8), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_80094654(M2C_FIELD(self, f32 *, 0x2BC), ((s32)0), ((s32)0));
}
