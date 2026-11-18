#include "types.h"

extern f32 fn_80065284();
extern f32 fn_8015EFD0();
extern f32 fn_8015F068();
M2C_UNK fn_80011CCC(void *, void *);                /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_135C;
__declspec(section ".data") extern f64 lbl_11_rodata_1360;
__declspec(section ".data") extern const f32 lbl_11_rodata_1368;
__declspec(section ".data") extern const f32 lbl_11_rodata_1378;
__declspec(section ".data") extern const f32 lbl_11_rodata_1388;
__declspec(section ".data") extern const f32 lbl_11_rodata_1398;
__declspec(section ".data") extern f32 lbl_11_rodata_13B0;
__declspec(section ".data") extern f32 lbl_11_rodata_13C0;
__declspec(section ".data") extern f32 lbl_11_rodata_13C4;
__declspec(section ".data") extern f32 lbl_11_rodata_13C8;
__declspec(section ".data") extern f32 lbl_11_rodata_13CC;
__declspec(section ".data") extern f32 lbl_11_rodata_13D0;
__declspec(section ".data") extern f32 lbl_11_rodata_13D4;
__declspec(section ".data") extern f32 lbl_11_rodata_13D8;
__declspec(section ".data") extern f32 lbl_11_rodata_13DC;
__declspec(section ".data") extern f32 lbl_11_rodata_13E0;
__declspec(section ".data") extern f32 lbl_11_rodata_13E4;
__declspec(section ".data") extern f32 lbl_11_rodata_13E8;
__declspec(section ".data") extern const f32 lbl_11_rodata_13EC;
__declspec(section ".data") extern f32 lbl_11_rodata_13F0;
__declspec(section ".data") extern f32 lbl_11_rodata_13F4;
__declspec(section ".data") extern f32 lbl_11_rodata_13F8;
__declspec(section ".data") extern f32 lbl_11_rodata_13FC;
__declspec(section ".data") extern f32 lbl_11_rodata_1400;
extern M2C_UNK lbl_8029B2F0;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B00;
extern s32 lbl_80385B04;

void fn_11_2C394(u8 *arg0) {
    M2C_UNK sp4C;
    f32 sp34;
    M2C_UNK sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    M2C_UNK sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f0_7;
    f32 temp_f0_8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f1_9;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f3_5;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f8;
    f32 var_f5;
    f64 var_f1;
    f64 var_f1_2;
    f64 var_f1_3;
    f64 var_f1_4;
    f64 var_f3;
    f64 var_f3_2;
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r0_4;
    s16 temp_r0_5;
    s16 temp_r0_6;
    s16 temp_r0_7;
    s16 temp_r0_8;
    s16 temp_r27;
    s16 temp_r28;
    s16 temp_r29;
    s16 temp_r30;
    s16 temp_r4_2;
    s16 temp_r4_3;
    s16 var_r5;
    s16 var_r6;
    s16 var_r8;
    s32 temp_r3_2;
    s32 temp_r4_4;
    s32 temp_r7;
    s32 var_r21_2;
    s32 var_r22;
    s32 var_r23;
    u32 temp_r3;
    u32 temp_ret;
    u8 *temp_r26;
    void *temp_r4;
    void *var_r21;
    void *var_r25;
    void *var_r27;

    u8 *sp5C;
    u8 *sp58;
    u8 *sp54;
    u8 *sp3C;
    u8 *sp38;
    temp_f31 = lbl_80385B00;
    temp_f29 = temp_f31 * temp_f31;
    if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 0x100)) {
        temp_r26 = M2C_FIELD(arg0, void **, 0x10);
        var_r27 = arg0 + 0x100;
        var_r21 = var_r27;
        var_r25 = arg0 + 0x118;
        if (temp_r26 != NULL) {
            var_r21 = temp_r26 + 0x104;
            var_r25 = temp_r26 + 0x11C;
        }
        temp_r3 = fn_8001DBB8(0U);
        if (temp_r3 != 0) {
            var_r27 = (void *) (temp_r3 + 0x13C);
        }
        temp_f0 = M2C_FIELD(var_r21, f32 *, 0) - M2C_FIELD(arg0, f32 *, 0x100);
        sp10 = temp_f0;
        temp_f0_2 = M2C_FIELD(var_r21, f32 *, 4) - M2C_FIELD(arg0, f32 *, 0x104);
        sp14 = temp_f0_2;
        temp_f3 = M2C_FIELD(var_r21, f32 *, 8) - M2C_FIELD(arg0, f32 *, 0x108);
        sp18 = temp_f3;
        temp_f1 = (temp_f3 * temp_f3) + ((temp_f0 * temp_f0) + (temp_f0_2 * temp_f0_2));
        if (lbl_11_rodata_1368 == temp_f1) {
            var_f3 = lbl_11_rodata_1360;
        } else {
            var_f3 = (f64) temp_f1 * __frsqrte(temp_f1);
        }
        temp_f30 = (f32) var_f3;
        temp_f1_2 = (sp10 * sp10) + (sp18 * sp18);
        if (lbl_11_rodata_1368 == temp_f1_2) {
            var_f1 = lbl_11_rodata_1360;
        } else {
            var_f1 = (f64) temp_f1_2 * __frsqrte(temp_f1_2);
        }
        /* add `extern f32 fn_8015F1BC(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_r30 = fn_8015F1BC(-sp14, (f32) var_f1, (f32) var_f3);
        temp_r29 = fn_8015F1BC(sp10, sp18, ((s32)0));
        temp_f0_3 = M2C_FIELD(var_r27, f32 *, 0) - M2C_FIELD(arg0, f32 *, 0x100);
        sp10 = temp_f0_3;
        temp_f0_4 = M2C_FIELD(var_r27, f32 *, 4) - M2C_FIELD(arg0, f32 *, 0x104);
        sp14 = temp_f0_4;
        temp_f3_2 = M2C_FIELD(var_r27, f32 *, 8) - M2C_FIELD(arg0, f32 *, 0x108);
        sp18 = temp_f3_2;
        temp_f1_3 = (temp_f3_2 * temp_f3_2) + ((temp_f0_3 * temp_f0_3) + (temp_f0_4 * temp_f0_4));
        if (lbl_11_rodata_1368 == temp_f1_3) {
            var_f3_2 = lbl_11_rodata_1360;
        } else {
            var_f3_2 = (f64) temp_f1_3 * __frsqrte(temp_f1_3);
        }
        temp_f28 = (f32) var_f3_2;
        temp_f1_4 = (sp10 * sp10) + (sp18 * sp18);
        if (lbl_11_rodata_1368 == temp_f1_4) {
            var_f1_2 = lbl_11_rodata_1360;
        } else {
            var_f1_2 = (f64) temp_f1_4 * __frsqrte(temp_f1_4);
        }
        temp_r28 = fn_8015F1BC(-sp14, (f32) var_f1_2, (f32) var_f3_2);
        temp_ret = fn_8015F1BC(sp10, sp18, ((s32)0));
        temp_f1_5 = M2C_BITWISE(f32, temp_ret);
        temp_r27 = temp_ret;
        if ((s8) M2C_FIELD(arg0, u8 *, 0x167) != 0) {
            if (temp_f30 < lbl_11_rodata_13B0) {
                M2C_FIELD(arg0, u8 *, 0x167) = 0U;
            }
        } else if (temp_f30 > lbl_11_rodata_13C0) {
            M2C_FIELD(arg0, u8 *, 0x167) = 1U;
        }
        if ((s8) M2C_FIELD(arg0, u8 *, 0x168) != 0) {
            if (lbl_11_rodata_13B0 > temp_f28) {
                M2C_FIELD(arg0, u8 *, 0x168) = 0U;
            }
        } else if (temp_f28 > lbl_11_rodata_13C0) {
            M2C_FIELD(arg0, u8 *, 0x168) = 1U;
        }
        if (temp_r3 == 0) {
            M2C_FIELD(arg0, u8 *, 0x168) = 1U;
        }
        var_r23 = 0;
        if ((temp_r26 != NULL) && ((temp_r0 = M2C_FIELD(temp_r26, s16 *, 0x172), ((temp_r0 == 1) != 0)) || (temp_r0 == 2) || (temp_r0 == 3))) {
            var_r23 = 1;
        }
        var_r22 = 0;
        var_r21_2 = 0;
        if ((var_r23 != 0) && ((u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), u8 *, 4) != 4) && (M2C_FIELD(arg0, s16 *, 0x17A) & 7) && (M2C_FIELD(temp_r26, s16 *, 0x232) > 0)) {
            var_r21_2 = 1;
        }
        temp_r0_2 = M2C_FIELD(arg0, s16 *, 0x176);
        if ((u32) temp_r0_2 <= 7U) {
            switch (temp_r0_2) {
            case 0:
                M2C_FIELD(arg0, s16 *, 0x160) = (s16) M2C_FIELD(var_r25, s16 *, 0);
                M2C_FIELD(arg0, s16 *, 0x162) = (s16) M2C_FIELD(var_r25, s16 *, 2);
                M2C_FIELD(arg0, s16 *, 0x164) = (s16) M2C_FIELD(var_r25, s16 *, 4);
                if (temp_f30 > lbl_11_rodata_1398) {
                    M2C_FIELD(arg0, s16 *, 0x176) = 1;
                    M2C_FIELD(arg0, s32 *, 0x16C) = 0x3C00;
                    M2C_FIELD(arg0, s16 *, 0x160) = (s16) (M2C_FIELD(arg0, s16 *, 0x160) + ((fn_80015AFC(0) - 0x80) << 6));
                    M2C_FIELD(arg0, s16 *, 0x162) = (s16) (M2C_FIELD(arg0, s16 *, 0x162) + ((fn_80015AFC(0) - 0x80) << 6));
                }
                goto block_94;
            case 1:
                if ((s32) M2C_FIELD(arg0, s32 *, 0x16C) <= 0) {
                    M2C_FIELD(arg0, s16 *, 0x176) = 2;
                }
                goto block_94;
            case 2:
                if (fn_80015AFC(0) < 4) {
                    M2C_FIELD(arg0, s16 *, 0x160) = (s16) ((fn_80015AFC(0) - 0x80) << 5);
                    M2C_FIELD(arg0, s16 *, 0x162) = (s16) (fn_80015AFC(0) << 8);
                }
                if (fn_80015AFC(3) < 3) {
                    var_r22 = 1;
                }
                if (var_r21_2 != 0) {
                    M2C_FIELD(arg0, s16 *, 0x176) = 5;
                } else if ((s8) M2C_FIELD(arg0, u8 *, 0x167) != 0) {
                    M2C_FIELD(arg0, s16 *, 0x176) = 6;
                } else if (((s8) M2C_FIELD(arg0, u8 *, 0x168) == 0) && ((s32) M2C_FIELD(arg0, s32 *, 0x16C) <= 0) && (temp_r3 != 0) && ((s8) M2C_FIELD(temp_r3, u8 *, 0x1FE) == 0) && (temp_r26 != NULL) && ((s16) M2C_FIELD(temp_r26, s16 *, 0x230) < 3)) {
                    M2C_FIELD(arg0, s16 *, 0x176) = 3;
                    M2C_FIELD(temp_r26, s16 *, 0x230) = (s16) (M2C_FIELD(temp_r26, s16 *, 0x230) + 1);
                    M2C_FIELD(arg0, f32 *, 0x154) = (f32) (lbl_11_rodata_135C * (f32) (fn_80015AFC(0) - 0x80) * lbl_11_rodata_13C4);
                    M2C_FIELD(arg0, f32 *, 0x158) = (f32) (lbl_11_rodata_13C8 * (f32) (fn_80015AFC(0) - 0x80) * lbl_11_rodata_13C4);
                    M2C_FIELD(arg0, f32 *, 0x15C) = (f32) ((lbl_11_rodata_13D0 * (f32) fn_80015AFC(0) * lbl_11_rodata_13D4) + lbl_11_rodata_13CC);
                }
                goto block_94;
            case 3:
                if (temp_r26 != NULL) {
                    M2C_FIELD(temp_r26, s16 *, 0x22E) = (s16) (M2C_FIELD(temp_r26, s16 *, 0x22E) + 1);
                }
                fn_80013454(temp_f1_5, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                temp_f0_5 = sp10 - M2C_FIELD(arg0, f32 *, 0x100);
                sp10 = temp_f0_5;
                sp14 -= M2C_FIELD(arg0, f32 *, 0x104);
                temp_f3_3 = sp18 - M2C_FIELD(arg0, f32 *, 0x108);
                sp18 = temp_f3_3;
                temp_f1_6 = (temp_f0_5 * temp_f0_5) + (temp_f3_3 * temp_f3_3);
                if (lbl_11_rodata_1368 == temp_f1_6) {
                    var_f1_3 = lbl_11_rodata_1360;
                } else {
                    var_f1_3 = (f64) temp_f1_6 * __frsqrte(temp_f1_6);
                }
                M2C_FIELD(arg0, s16 *, 0x160) = fn_8015F1BC(-sp14, (f32) var_f1_3, temp_f3_3);
                M2C_FIELD(arg0, s16 *, 0x162) = fn_8015F1BC(sp10, sp18, ((s32)0));
                M2C_FIELD(arg0, s16 *, 0x164) = 0;
                if (var_r21_2) {
                    M2C_FIELD(arg0, s16 *, 0x176) = 5;
                } else if ((temp_r3 == 0) || ((s8) M2C_FIELD(temp_r3, u8 *, 0x1FE) != 0)) {
                    M2C_FIELD(arg0, s16 *, 0x176) = 2;
                } else if ((s8) M2C_FIELD(arg0, u8 *, 0x167) != 0) {
                    M2C_FIELD(arg0, s16 *, 0x176) = 6;
                } else if (((sp18 * sp18) + ((sp10 * sp10) + (sp14 * sp14))) < lbl_11_rodata_13D8) {
                    M2C_FIELD(arg0, s16 *, 0x176) = 4;
                    M2C_FIELD(arg0, s32 *, 0x16C) = 0x2800;
                }
                goto block_94;
            case 4:
                if (temp_r26 != NULL) {
                    M2C_FIELD(temp_r26, s16 *, 0x22E) = (s16) (M2C_FIELD(temp_r26, s16 *, 0x22E) + 1);
                }
                if (fn_80015AFC(3) < 8) {
                    var_r22 = 1;
                }
                if ((s32) M2C_FIELD(arg0, s32 *, 0x16C) <= 0) {
                    M2C_FIELD(arg0, s16 *, 0x176) = 2;
                    M2C_FIELD(arg0, s32 *, 0x16C) = 0x7800;
                }
                goto block_94;
            case 5:
                if (var_r21_2 == 0) {
                    M2C_FIELD(arg0, s16 *, 0x176) = 2;
                } else {
                    temp_r4 = M2C_FIELD(arg0, void **, 0x14);
                    temp_f0_6 = M2C_FIELD(temp_r4, f32 *, 0x100) - M2C_FIELD(arg0, f32 *, 0x100);
                    sp10 = temp_f0_6;
                    sp14 = M2C_FIELD(temp_r4, f32 *, 0x104) - M2C_FIELD(arg0, f32 *, 0x104);
                    temp_f3_4 = M2C_FIELD(temp_r4, f32 *, 0x108) - M2C_FIELD(arg0, f32 *, 0x108);
                    sp18 = temp_f3_4;
                    temp_f1_7 = (temp_f0_6 * temp_f0_6) + (temp_f3_4 * temp_f3_4);
                    if (lbl_11_rodata_1368 == temp_f1_7) {
                        var_f1_4 = lbl_11_rodata_1360;
                    } else {
                        var_f1_4 = (f64) temp_f1_7 * __frsqrte(temp_f1_7);
                    }
                    M2C_FIELD(arg0, s16 *, 0x160) = fn_8015F1BC(-sp14, (f32) var_f1_4, temp_f3_4);
                    M2C_FIELD(arg0, s16 *, 0x162) = fn_8015F1BC(sp10, sp18, ((s32)0));
                    M2C_FIELD(arg0, s16 *, 0x164) = 0;
                    M2C_FIELD(arg0, s16 *, 0x160) = (s16) ((lbl_11_rodata_13DC * fn_8015EFD0((s32) M2C_FIELD(arg0, s32 *, 0x170) >> 1)) + (f32) M2C_FIELD(arg0, s16 *, 0x160));
                    M2C_FIELD(arg0, s16 *, 0x162) = (s16) ((lbl_11_rodata_13DC * fn_8015F068(M2C_FIELD(arg0, s32 *, 0x170))) + (f32) M2C_FIELD(arg0, s16 *, 0x162));
                    if (!var_r23) {
                        M2C_FIELD(arg0, s16 *, 0x176) = 2;
                    }
                }
                goto block_94;
            case 6:
                M2C_FIELD(arg0, s16 *, 0x160) = temp_r30;
                M2C_FIELD(arg0, s16 *, 0x162) = temp_r29;
                M2C_FIELD(arg0, s16 *, 0x164) = 0;
                M2C_FIELD(arg0, s16 *, 0x160) = (s16) ((lbl_11_rodata_13DC * fn_8015EFD0((s32) M2C_FIELD(arg0, s32 *, 0x170) >> 1)) + (f32) M2C_FIELD(arg0, s16 *, 0x160));
                M2C_FIELD(arg0, s16 *, 0x162) = (s16) ((lbl_11_rodata_13DC * fn_8015F068(M2C_FIELD(arg0, s32 *, 0x170))) + (f32) M2C_FIELD(arg0, s16 *, 0x162));
                if ((s8) M2C_FIELD(arg0, u8 *, 0x167) == 0) {
                    M2C_FIELD(arg0, s16 *, 0x176) = 2;
                }
                goto block_94;
            case 7:
                temp_r3_2 = M2C_FIELD(arg0, s32 *, 0x16C);
                if (temp_r3_2 > 0) {
                    if ((u32) (temp_r3_2 + 0xFFFF0000) == 0x2C00U) {
                        fn_800D335C((u32) &sp8, 0U, 0U, 0x230U, (u32) (arg0 + 0x100), 0U, 0U, 1U, lbl_11_rodata_13E0);
                        fn_8009145C(0x38U, (u32) (arg0 + 0x100), 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_11_rodata_1378, lbl_11_rodata_1368);
                        if (!(M2C_FIELD(arg0, s16 *, 0x17A) & 7)) {
                            fn_80022DC4((s32) (arg0 + 0x100), 0x12);
                        }
                    }
                    goto block_94;
                }
                fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
                fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
                return;
            }
        } else {
block_94:
            fn_800139B8((s32) &sp1C, (s32) (arg0 + 0x160), 4, 0);
            temp_f2 = lbl_11_rodata_1388 * temp_f29;
            M2C_FIELD(arg0, f32 *, 0x10C) = (f32) ((sp34 * temp_f2) + M2C_FIELD(arg0, f32 *, 0x10C));
            M2C_FIELD((u32) arg0, f32 *, 0x110) = (f32) (((u32) sp38 * temp_f2) + M2C_FIELD(arg0, f32 *, 0x110));
            M2C_FIELD((u32) arg0, f32 *, 0x114) = (f32) (((u32) sp3C * temp_f2) + M2C_FIELD(arg0, f32 *, 0x114));
            temp_r0_3 = M2C_FIELD(arg0, s16 *, 0x176);
            if ((temp_r0_3 == 3) || (temp_r0_3 == 4)) {
                var_f5 = lbl_11_rodata_13E4 * temp_f29;
                var_r6 = temp_r28 - M2C_FIELD(arg0, s16 *, 0x118);
                var_r5 = temp_r27 - M2C_FIELD(arg0, s16 *, 0x11A);
                var_r8 = -M2C_FIELD(arg0, s16 *, 0x11C);
            } else {
                var_r6 = M2C_FIELD(arg0, s16 *, 0x160) - M2C_FIELD(arg0, s16 *, 0x118);
                var_f5 = lbl_11_rodata_13E8 * temp_f29;
                var_r5 = M2C_FIELD(arg0, s16 *, 0x162) - M2C_FIELD(arg0, s16 *, 0x11A);
                var_r8 = M2C_FIELD(arg0, s16 *, 0x164) - M2C_FIELD(arg0, s16 *, 0x11C);
            }
            M2C_FIELD(arg0, s16 *, 0x11E) = (s16) (((f32) var_r6 * var_f5) + (f32) M2C_FIELD(arg0, s16 *, 0x11E));
            M2C_FIELD(arg0, s16 *, 0x120) = (s16) (((f32) var_r5 * var_f5) + (f32) M2C_FIELD(arg0, s16 *, 0x120));
            M2C_FIELD(arg0, s16 *, 0x122) = (s16) (((f32) var_r8 * var_f5) + (f32) M2C_FIELD(arg0, s16 *, 0x122));
            temp_f7 = M2C_FIELD(arg0, f32 *, 0x100) - M2C_FIELD(&lbl_8029B2F0, f32 *, 0);
            sp10 = temp_f7;
            temp_f6 = M2C_FIELD(arg0, f32 *, 0x104) - M2C_FIELD(&lbl_8029B2F0, f32 *, 4);
            sp14 = temp_f6;
            temp_f5 = M2C_FIELD(arg0, f32 *, 0x108) - M2C_FIELD(&lbl_8029B2F0, f32 *, 8);
            sp18 = temp_f5;
            temp_f2_2 = (temp_f5 * temp_f5) + ((temp_f7 * temp_f7) + (temp_f6 * temp_f6));
            if ((temp_f2_2 < lbl_11_rodata_13EC) && (temp_f2_2 > lbl_11_rodata_1368)) {
                temp_f8 = (f32) __frsqrte(temp_f2_2);
                temp_f4 = temp_f7 * temp_f8;
                sp10 = temp_f4;
                sp14 = temp_f6 * temp_f8;
                sp18 = temp_f5 * temp_f8;
                temp_f2_3 = lbl_11_rodata_1388 * (lbl_11_rodata_13F0 - (temp_f2_2 * temp_f8)) * temp_f29;
                M2C_FIELD(arg0, f32 *, 0x10C) = (f32) ((temp_f4 * temp_f2_3) + M2C_FIELD(arg0, f32 *, 0x10C));
                M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((sp14 * temp_f2_3) + M2C_FIELD(arg0, f32 *, 0x110));
                M2C_FIELD(arg0, f32 *, 0x114) = (f32) ((sp18 * temp_f2_3) + M2C_FIELD(arg0, f32 *, 0x114));
            }
            temp_f1_8 = M2C_FIELD(arg0, f32 *, 0x10C);
            temp_f4_2 = lbl_11_rodata_1388 * temp_f31;
            temp_f3_5 = lbl_11_rodata_13F4 * temp_f31;
            M2C_FIELD(arg0, f32 *, 0x10C) = (f32) -((temp_f1_8 * temp_f4_2) - temp_f1_8);
            temp_f0_7 = M2C_FIELD(arg0, f32 *, 0x110);
            M2C_FIELD(arg0, f32 *, 0x110) = (f32) -((temp_f0_7 * temp_f4_2) - temp_f0_7);
            temp_f0_8 = M2C_FIELD(arg0, f32 *, 0x114);
            M2C_FIELD(arg0, f32 *, 0x114) = (f32) -((temp_f0_8 * temp_f4_2) - temp_f0_8);
            temp_r0_4 = M2C_FIELD(arg0, s16 *, 0x11E);
            M2C_FIELD(arg0, s16 *, 0x11E) = (s16) -(((f32) temp_r0_4 * temp_f3_5) - (f32) temp_r0_4);
            temp_r0_5 = M2C_FIELD(arg0, s16 *, 0x120);
            M2C_FIELD(arg0, s16 *, 0x120) = (s16) -(((f32) temp_r0_5 * temp_f3_5) - (f32) temp_r0_5);
            temp_r0_6 = M2C_FIELD(arg0, s16 *, 0x122);
            M2C_FIELD(arg0, s16 *, 0x122) = (s16) -(((f32) temp_r0_6 * temp_f3_5) - (f32) temp_r0_6);
            M2C_FIELD(arg0, f32 *, 0x100) = (f32) (M2C_FIELD(arg0, f32 *, 0x100) + M2C_FIELD(arg0, f32 *, 0x10C));
            M2C_FIELD(arg0, f32 *, 0x104) = (f32) (M2C_FIELD(arg0, f32 *, 0x104) + M2C_FIELD(arg0, f32 *, 0x110));
            M2C_FIELD(arg0, f32 *, 0x108) = (f32) (M2C_FIELD(arg0, f32 *, 0x108) + M2C_FIELD(arg0, f32 *, 0x114));
            M2C_FIELD(arg0, s16 *, 0x118) = (s16) (M2C_FIELD(arg0, s16 *, 0x118) + M2C_FIELD(arg0, s16 *, 0x11E));
            M2C_FIELD(arg0, s16 *, 0x11A) = (s16) (M2C_FIELD(arg0, s16 *, 0x11A) + M2C_FIELD(arg0, s16 *, 0x120));
            M2C_FIELD(arg0, s16 *, 0x11C) = (s16) (M2C_FIELD(arg0, s16 *, 0x11C) + M2C_FIELD(arg0, s16 *, 0x122));
            fn_800139B8((s32) (arg0 + 0x124), (s32) (arg0 + 0x118), 4, (s32) (arg0 + 0x100));
            M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x100);
            M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x104);
            M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x108);
            M2C_FIELD(arg0, s32 *, 0x90) = (s32) M2C_FIELD(arg0, s16 *, 0x118);
            M2C_FIELD(arg0, s32 *, 0x94) = (s32) M2C_FIELD(arg0, s16 *, 0x11A);
            M2C_FIELD(arg0, s32 *, 0x98) = (s32) M2C_FIELD(arg0, s16 *, 0x11C);
            fn_80011CCC(arg0 + 0x40, arg0 + 0x124);
            temp_f1_9 = M2C_BITWISE(f32, fn_80065284((u32) (arg0 + 0x100), (u32) &sp4C, 0U, 0x20U, lbl_11_rodata_13F8));
            if (temp_f1_9 > lbl_11_rodata_1368) {
                M2C_FIELD((u32) arg0, f32 *, 0x100) = (f32) (((u32) sp54 * temp_f1_9) + M2C_FIELD(arg0, f32 *, 0x100));
                M2C_FIELD((u32) arg0, f32 *, 0x104) = (f32) (((u32) sp58 * temp_f1_9) + M2C_FIELD(arg0, f32 *, 0x104));
                M2C_FIELD((u32) arg0, f32 *, 0x108) = (f32) (((u32) sp5C * temp_f1_9) + M2C_FIELD(arg0, f32 *, 0x108));
                temp_f5_2 = M2C_FIELD(arg0, f32 *, 0x10C);
                temp_f2_4 = (M2C_FIELD((u32) arg0, f32 *, 0x114) * (u32) sp5C) + ((temp_f5_2 * (u32) sp54) + (M2C_FIELD((u32) arg0, f32 *, 0x110) * (u32) sp58));
                if (temp_f2_4 < lbl_11_rodata_1368) {
                    temp_f2_5 = temp_f2_4 * lbl_11_rodata_13FC;
                    M2C_FIELD((u32) arg0, f32 *, 0x10C) = (f32) (((u32) sp54 * temp_f2_5) + temp_f5_2);
                    M2C_FIELD((u32) arg0, f32 *, 0x110) = (f32) (((u32) sp58 * temp_f2_5) + M2C_FIELD(arg0, f32 *, 0x110));
                    M2C_FIELD((u32) arg0, f32 *, 0x114) = (f32) (((u32) sp5C * temp_f2_5) + M2C_FIELD(arg0, f32 *, 0x114));
                }
                M2C_FIELD((u32) arg0, s16 *, 0x120) = (s16) ((lbl_11_rodata_1400 * (((u32) sp5C * M2C_FIELD((u32) arg0, f32 *, 0x12C)) + (((u32) sp54 * M2C_FIELD((u32) arg0, f32 *, 0x124)) + ((u32) sp58 * M2C_FIELD(arg0, f32 *, 0x128))))) + (f32) M2C_FIELD(arg0, s16 *, 0x120));
                M2C_FIELD((u32) arg0, s16 *, 0x11E) = (s16) -((lbl_11_rodata_1400 * (((u32) sp5C * M2C_FIELD((u32) arg0, f32 *, 0x138)) + (((u32) sp54 * M2C_FIELD((u32) arg0, f32 *, 0x130)) + ((u32) sp58 * M2C_FIELD(arg0, f32 *, 0x134))))) - (f32) M2C_FIELD(arg0, s16 *, 0x11E));
            }
            if (var_r22 != 0) {
                fn_800139B8((s32) &sp1C, (s32) (arg0 + 0x118), 4, 0);
                fn_800284DC((u32) arg0, (u32) (arg0 + 0x100), (u32) &sp34, 0xA7U);
            }
            temp_r4_2 = M2C_FIELD(arg0, s16 *, 0x178);
            if (temp_r4_2 > 0) {
                M2C_FIELD(arg0, s16 *, 0x178) = (s16) (temp_r4_2 - ((s32) lbl_80385AFC >> 8));
                if ((s16) M2C_FIELD(arg0, s16 *, 0x178) <= 0) {
                    M2C_FIELD(arg0, s16 *, 0x178) = 0;
                }
            }
            if ((s16) M2C_FIELD(arg0, s16 *, 0x176) != 7) {
                fn_800FE83C((s32) M2C_FIELD(arg0, s16 *, 0x11A), 2, ((s32)0), ((s32)0), ((s32)0));
            }
            temp_r4_3 = M2C_FIELD(arg0, s16 *, 0x176);
            temp_r7 = ((M2C_FIELD(arg0, s16 *, 0x17A) * 2) & 2) - 1;
            if ((temp_r4_3 == 3) || (temp_r4_3 == 4)) {
                M2C_FIELD(arg0, s16 *, 0x17C) = (s16) (M2C_FIELD(arg0, s16 *, 0x17C) + (lbl_80385B04 * temp_r7));
                temp_r0_7 = M2C_FIELD(arg0, s16 *, 0x17E);
                M2C_FIELD(arg0, s16 *, 0x17E) = (s16) ((lbl_11_rodata_1388 * (f32) (s16) (0x3000 - temp_r0_7) * temp_f31) + (f32) temp_r0_7);
            } else {
                M2C_FIELD(arg0, s16 *, 0x17C) = (s16) (M2C_FIELD(arg0, s16 *, 0x17C) + (((s32) lbl_80385B04 >> 1) * temp_r7));
                temp_r0_8 = M2C_FIELD(arg0, s16 *, 0x17E);
                M2C_FIELD(arg0, s16 *, 0x17E) = (s16) ((lbl_11_rodata_1388 * (f32) (s16) (0x1800 - temp_r0_8) * temp_f31) + (f32) temp_r0_8);
            }
            temp_r4_4 = M2C_FIELD(arg0, s32 *, 0x16C);
            if (temp_r4_4 > 0) {
                M2C_FIELD(arg0, s32 *, 0x16C) = (s32) (temp_r4_4 - lbl_80385AFC);
                if ((s32) M2C_FIELD(arg0, s32 *, 0x16C) <= 0) {
                    M2C_FIELD(arg0, s32 *, 0x16C) = 0;
                }
            }
            M2C_FIELD(arg0, s32 *, 0x170) = (s32) (M2C_FIELD(arg0, s32 *, 0x170) + lbl_80385AFC);
        }
    }
}
