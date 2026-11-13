#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80227410;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A3050;
extern M2C_UNK lbl_803851E8;
extern const f32 lbl_803876A8;
extern const f32 lbl_803876AC;
extern const f32 lbl_803876E0;

u32 fn_80046ABC(u32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    M2C_UNK spDC;
    M2C_UNK spB8;
    M2C_UNK sp94;
    M2C_UNK sp88;
    M2C_UNK sp7C;
    f32 sp78;
    f32 sp74;
    f32 sp70;
    f32 sp6C;
    f32 sp68;
    f32 sp64;
    f32 sp60;
    f32 sp5C;
    f32 sp58;
    s16 sp54;
    s16 sp52;
    s16 sp50;
    s16 sp4C;
    s16 sp4A;
    s16 sp48;
    s16 sp44;
    s16 sp42;
    s16 sp40;
    M2C_UNK sp38;
    u32 sp34;
    u32 *sp30;
    u32 sp2C;
    u32 *sp28;
    u32 sp24;
    u32 *sp20;
    u32 sp1C;
    u32 *sp18;
    u32 sp14;
    u32 *sp10;
    u32 spC;
    u32 *sp8;
    s32 temp_r3_6;
    s32 var_r30;
    s32 var_r30_2;
    s32 var_r6;
    u16 var_r3;
    u32 *temp_r3_3;
    u32 *temp_r5;
    u32 *temp_r5_2;
    u32 *temp_r5_3;
    u32 temp_r3;
    u32 var_r0;
    u32 var_r30_3;
    u32 var_r30_4;
    u8 temp_r30;
    u8 temp_r3_4;
    u8 var_r4;
    void *temp_r3_2;
    u8 *temp_r3_5;
    void *var_r28;
    void *var_r31;

    __typeof__(fn_80026E48((s32) arg0, (s32) &sp88, arg0 + 0x230, (s32) var_r30_3, M2C_FIELD(arg0, s32 *, 0x20C))) __m2c_bw1;
    if ((s16) M2C_FIELD(arg0, s16 *, 0x264) > 0) {
        if ((s16) M2C_FIELD(arg0, s16 *, 0x266) <= 0) {
            goto block_2;
        }
    } else {
block_2:
        M2C_FIELD(arg0, s32 *, 0x208) = 0;
    }
    if ((u32) M2C_FIELD(arg0, u32 *, 0x128) != 0U) {
        if ((u8) M2C_FIELD(arg0, u8 *, 0xE6) < 4U) {
            if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 0x20)) {
                if (M2C_FIELD(arg0, u8 *, 0x10D) & 1) {
                    temp_r30 = *((u8 *)&lbl_803851E8 + M2C_FIELD(arg0, u8 *, 0xAC));
                    if (M2C_FIELD(arg0, u16 *, 0x132) & 2) {
                        temp_r3_3 = M2C_FIELD(arg0, u32 **, 0x240);
                        var_r4 = 0;
                        if (temp_r3_3 != NULL) {
                            if ((u32) *temp_r3_3 == (u32) M2C_FIELD(arg0, u32 *, 0x244)) {
                                var_r4 = 1;
                            }
                        }
                        if (var_r4 == 0) {
                            fn_800D335C((u32) &sp38, arg0 + 0x240, arg0, 0x48U, (u32) ((u8 *)&lbl_80227410 + 0x8C), 0U, 0U, 1U, lbl_803876AC);
                            sp30 = M2C_FIELD(arg0, u32 **, 0x240);
                            sp34 = M2C_FIELD(arg0, u32 *, 0x244);
                            fn_800D2EF8(&sp30, arg0 + 0x40);
                            sp28 = M2C_FIELD(arg0, u32 **, 0x240);
                            sp2C = M2C_FIELD(arg0, u32 *, 0x244);
                            fn_800D1D54((u32) &sp28, 4U);
                        }
                        temp_r5 = M2C_FIELD(arg0, u32 **, 0x240);
                        sp20 = temp_r5;
                        sp24 = M2C_FIELD(arg0, u32 *, 0x244);
                        fn_800D32DC(&sp20, 0, (s32) temp_r5, ((s32)0));
                        temp_r3_4 = M2C_FIELD(arg0, u8 *, 0xE6);
                        if (temp_r3_4 < 4U) {
                            if ((s32) M2C_FIELD(arg0, s32 *, 0x23C) < 0) {
                                M2C_FIELD(arg0, s32 *, 0x23C) = fn_80091A44((u32) temp_r3_4, 0x10AU, 0U, 0U, 0U, lbl_803876AC, lbl_803876A8, ((s32)0), ((s32)0));
                            }
                        }
                    } else {
                        sp18 = M2C_FIELD(arg0, u32 **, 0x240);
                        sp1C = M2C_FIELD(arg0, u32 *, 0x244);
                        fn_800D23DC(&sp18);
                        temp_r5_2 = M2C_FIELD(arg0, u32 **, 0x240);
                        sp10 = temp_r5_2;
                        sp14 = M2C_FIELD(arg0, u32 *, 0x244);
                        fn_800D32DC(&sp10, 0, (s32) temp_r5_2, ((s32)0));
                        M2C_FIELD(arg0, s32 *, 0x23C) = fn_80091020((u32) M2C_FIELD(arg0, s32 *, 0x23C), lbl_803876A8);
                    }
                    var_r3 = M2C_FIELD(arg0, u16 *, 0x132);
                    if (var_r3 & 0x10) {
                        temp_r3_5 = (u8 *)&lbl_802A2B60 + (M2C_FIELD(arg0, u8 *, 0xE6) * 0x48);
                        var_r3 = (u16) (temp_r3_5 + 0xD);
                        if ((s8) M2C_FIELD(temp_r3_5, u8 *, 0xD) == 0) {
                            if ((u8) M2C_FIELD(arg0, u8 *, 0xE7) != 0) {
                                sp50 = (s16) M2C_FIELD(arg0, s32 *, 0x90);
                                sp52 = (s16) M2C_FIELD(arg0, s32 *, 0x94);
                                sp54 = (s16) M2C_FIELD(arg0, s32 *, 0x98);
                                fn_8001295C((s32) &spDC, (s32) &sp50, (s32) temp_r30);
                                fn_800131C4(&sp88, (u8 *)&lbl_80227410 + 0x8C, &spDC);
                                fn_8015E874(&sp88, arg0 + 0x80, &sp88);
                                if ((u8) M2C_FIELD(arg0, u8 *, 0xE8) == 0) {
                                    var_r30_3 = 0x17;
                                    if ((u8) M2C_FIELD(arg0, u8 *, 0x155) == 1) {
                                        var_r30_3 = 0x20;
                                    }
                                    fn_800CF3D0(arg0, var_r30_3, arg0 + 0x40, (u32) ((u8 *)&lbl_80227410 + 0x8C), 1U, lbl_803876AC);
                                    __m2c_bw1 = (fn_80026E48((s32) arg0, (s32) &sp88, arg0 + 0x230, (s32) var_r30_3, M2C_FIELD(arg0, s32 *, 0x20C)));
                                    M2C_FIELD(arg0, f32 *, 0x148) = (*( f32 *)(void *)&__m2c_bw1);
                                } else {
                                    var_r30_4 = 0x18;
                                    if ((u8) M2C_FIELD(arg0, u8 *, 0x155) == 1) {
                                        var_r30_4 = 0x21;
                                    }
                                    fn_800CF3D0(arg0, var_r30_4, arg0 + 0x40, (u32) ((u8 *)&lbl_80227410 + 0x8C), 1U, lbl_803876AC);
                                    fn_80117154(M2C_FIELD(&lbl_802A2B60, u32 *, 0x18C), (u32) &sp88, arg0 + 0x230, (u32) M2C_FIELD(arg0, u8 *, 0xE6), var_r30_4);
                                    M2C_FIELD(arg0, f32 *, 0x148) = (f32) ((f32) M2C_FIELD(((u8 *)&lbl_802A3050 + (var_r30_4 * 0x28)), s16 *, 0x20) / lbl_803876E0);
                                }
                                M2C_FIELD(arg0, u8 *, 0xE7) = (u8) (M2C_FIELD(arg0, u8 *, 0xE7) - 1);
                                temp_r3_2 = (u8 *)&lbl_802A2B60 + (M2C_FIELD(arg0, u8 *, 0xE6) * 0x48);
                                M2C_FIELD(temp_r3_2, u8 *, 0xB) = (u8) M2C_FIELD(arg0, u8 *, 0xE7);
                                M2C_FIELD(arg0, f32 *, 0x14C) = (f32) lbl_803876A8;
                                return (u32) temp_r3_2;
                            }
                            /* Duplicate return node #53. Try simplifying control flow for better match */
                            return (u32) var_r3;
                        }
                        M2C_FIELD(var_r3, M2C_UNK *, 0) = 0;
                        return (u32) var_r3;
                    }
                    if (var_r3 & 8) {
                        sp48 = (s16) M2C_FIELD(arg0, s32 *, 0x90);
                        sp4A = (s16) M2C_FIELD(arg0, s32 *, 0x94);
                        sp4C = (s16) M2C_FIELD(arg0, s32 *, 0x98);
                        fn_8001295C((s32) &spB8, (s32) &sp48, (s32) temp_r30);
                        fn_800131C4(&sp7C, (u8 *)&lbl_80227410 + 0x8C, &spB8);
                        fn_8015E874(&sp7C, arg0 + 0x80, &sp7C);
                        sp70 = lbl_803876A8;
                        sp74 = lbl_803876A8;
                        sp78 = lbl_803876AC;
                        fn_800131C4(&sp70, &sp70, &spB8);
                        var_r6 = 0x15;
                        if ((u8) M2C_FIELD(arg0, u8 *, 0x155) == 1) {
                            var_r6 = 0x1E;
                        }
                        temp_r3 = fn_80026E48((s32) arg0, (s32) &sp7C, (s32) &sp70, var_r6, M2C_FIELD(arg0, s32 *, 0x20C));
                        M2C_FIELD(arg0, f32 *, 0x14C) = (f32) lbl_803876A8;
                        return temp_r3;
                    }
                    if (var_r3 & 1) {
                        sp40 = (s16) M2C_FIELD(arg0, s32 *, 0x90);
                        sp42 = (s16) M2C_FIELD(arg0, s32 *, 0x94);
                        sp44 = (s16) M2C_FIELD(arg0, s32 *, 0x98);
                        fn_8001295C((s32) &sp94, (s32) &sp40, (s32) temp_r30);
                        temp_r3_6 = M2C_FIELD(arg0, s32 *, 0x208);
                        if (temp_r3_6 == 0) {
                            fn_800131C4(&sp64, (u8 *)&lbl_80227410 + 0x8C, &sp94);
                            var_r30_2 = 0x10;
                            sp64 += M2C_FIELD(arg0, f32 *, 0x80);
                            sp68 += M2C_FIELD(arg0, f32 *, 0x84);
                            sp6C += M2C_FIELD(arg0, f32 *, 0x88);
                            if ((u8) M2C_FIELD(arg0, u8 *, 0x155) == 1) {
                                var_r30_2 = 0x19;
                            }
                            M2C_FIELD(arg0, f32 *, 0x144) = fn_80028700((s32) arg0, (s32) &sp64, arg0 + 0x230, var_r30_2);
                            return fn_800CF3D0(arg0, (u32) var_r30_2, arg0 + 0x40, (u32) ((u8 *)&lbl_80227410 + 0x8C), 1U, lbl_803876AC);
                        }
                        if ((u8) M2C_FIELD(arg0, u8 *, 0x155) == 1) {
                            var_r30 = 0x1C;
                            if (temp_r3_6 == 1) {
                                var_r30 = 0x1A;
                            }
                            var_r28 = (u8 *)&lbl_80227410 + 0xB0;
                            var_r31 = (u8 *)&lbl_80227410 + 0xBC;
                        } else {
                            var_r30 = 0x13;
                            if (temp_r3_6 == 1) {
                                var_r30 = 0x11;
                            }
                            var_r28 = (u8 *)&lbl_80227410 + 0x98;
                            var_r31 = (u8 *)&lbl_80227410 + 0xA4;
                        }
                        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) != 1) {
                            fn_800131C4(&sp64, var_r28, &sp94);
                            sp64 += M2C_FIELD(arg0, f32 *, 0x80);
                            sp68 += M2C_FIELD(arg0, f32 *, 0x84);
                            sp6C += M2C_FIELD(arg0, f32 *, 0x88);
                            sp58 = -M2C_FIELD(var_r28, f32 *, 0);
                            sp5C = M2C_FIELD(var_r28, f32 *, 4);
                            sp60 = lbl_803876A8;
                            fn_800131C4(&sp58, &sp58, &sp94);
                            fn_8015E8DC(&sp58, &sp58, ((s32)0));
                            fn_8015E874(&sp58, &sp58, arg0 + 0x230);
                            fn_80028700((s32) arg0, (s32) &sp64, (s32) &sp58, var_r30);
                            fn_800131C4(&sp64, var_r31, &sp94);
                            sp64 += M2C_FIELD(arg0, f32 *, 0x80);
                            sp68 += M2C_FIELD(arg0, f32 *, 0x84);
                            sp6C += M2C_FIELD(arg0, f32 *, 0x88);
                            sp58 = -M2C_FIELD(var_r31, f32 *, 0);
                            sp5C = M2C_FIELD(var_r31, f32 *, 4);
                            sp60 = lbl_803876A8;
                            fn_800131C4(&sp58, &sp58, &sp94);
                            fn_8015E8DC(&sp58, &sp58, ((s32)0));
                            fn_8015E874(&sp58, &sp58, arg0 + 0x230);
                            M2C_FIELD(arg0, f32 *, 0x144) = fn_80028700((s32) arg0, (s32) &sp64, (s32) &sp58, var_r30 + 1);
                        } else {
                            fn_800131C4(&sp64, var_r28, &sp94);
                            sp64 += M2C_FIELD(arg0, f32 *, 0x80);
                            sp68 += M2C_FIELD(arg0, f32 *, 0x84);
                            sp6C += M2C_FIELD(arg0, f32 *, 0x88);
                            fn_80028700((s32) arg0, (s32) &sp64, arg0 + 0x230, var_r30);
                            fn_800131C4(&sp64, var_r31, &sp94);
                            sp64 += M2C_FIELD(arg0, f32 *, 0x80);
                            sp68 += M2C_FIELD(arg0, f32 *, 0x84);
                            sp6C += M2C_FIELD(arg0, f32 *, 0x88);
                            M2C_FIELD(arg0, f32 *, 0x144) = fn_80028700((s32) arg0, (s32) &sp64, arg0 + 0x230, var_r30 + 1);
                        }
                        fn_800CF3D0(arg0, (u32) var_r30, arg0 + 0x40, (u32) var_r28, 1U, lbl_803876AC);
                        return fn_800CF3D0(arg0, (u32) var_r30, arg0 + 0x40, (u32) var_r31, 1U, lbl_803876AC);
                    }
                    /* Duplicate return node #53. Try simplifying control flow for better match */
                    return (u32) var_r3;
                }
                goto block_49;
            }
            goto block_49;
        }
        goto block_49;
    }
block_49:
    M2C_FIELD(arg0, s32 *, 0x23C) = fn_80091020((u32) M2C_FIELD(arg0, s32 *, 0x23C), lbl_803876A8);
    temp_r5_3 = M2C_FIELD(arg0, u32 **, 0x240);
    sp8 = temp_r5_3;
    spC = M2C_FIELD(arg0, u32 *, 0x244);
    fn_800D32DC(&sp8, 0, (s32) temp_r5_3, ((s32)0));
    M2C_FIELD(arg0, u32 **, 0x240) = NULL;
    var_r3 = (u16) M2C_FIELD(arg0, u32 **, 0x240);
    if (var_r3 != 0) {
        var_r0 = M2C_FIELD(var_r3, M2C_UNK *, 0);
    } else {
        var_r0 = -1U;
    }
    M2C_FIELD(arg0, u32 *, 0x244) = var_r0;
    M2C_FIELD(arg0, f32 *, 0x14C) = (f32) lbl_803876A8;
    return (u32) var_r3;
}
