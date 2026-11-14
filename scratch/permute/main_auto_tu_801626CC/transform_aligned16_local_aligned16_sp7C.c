#include "types.h"

M2C_UNK fn_801818A4();                              /* extern */
M2C_UNK memcpy(M2C_UNK *, M2C_UNK *, M2C_UNK);      /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80215D18;
__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;
__declspec(section ".data") extern M2C_UNK lbl_802FA1F0;
__declspec(section ".data") extern M2C_UNK lbl_802FA380;
__declspec(section ".data") extern M2C_UNK lbl_802FA3C0;
__declspec(section ".data") extern M2C_UNK lbl_802FA400;
extern u32 lbl_80385938;
extern s32 lbl_80385940;
extern s32 lbl_80385944;
extern s32 lbl_80385948;
extern s32 lbl_8038594C;
extern f32 lbl_803868F0;
extern f32 lbl_803868F4;
extern f32 lbl_80386944;
extern s32 lbl_80386A68;
extern u32 lbl_80386A6C;
extern const f32 lbl_8038AC60;
extern const f32 lbl_8038AC64;
extern const f32 lbl_8038AC68;
extern const f32 lbl_8038AC6C;
extern const f32 lbl_8038AC70;

void fn_801626CC(u32 arg0, u32 arg1, f32 farg0) {
    f32 __attribute__((aligned(16))) sp7C;
    M2C_UNK __attribute__((aligned(16))) sp50;
    s32 sp48;
    u32 sp4C;
    u32 sp44;
    s32 sp40;
    s32 sp3C;
    s32 sp38;
    M2C_UNK sp18;
    M2C_UNK sp8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f31;
    f32 temp_f3;
    f32 var_f1;
    s32 temp_r0_2;
    s32 temp_ret_2;
    s32 var_r0;
    s32 var_r28;
    u16 temp_r27;
    u32 temp_r0;
    u32 temp_r3;
    u32 temp_ret;
    u32 var_r0_2;
    u32 var_r21;
    u32 var_r21_3;
    u32 var_r22_2;
    u32 var_r23;
    u8 var_r21_2;
    void *temp_r23;
    u8 *var_r22;
    u8 *var_r26;

    var_r21 = arg0;
    if ((u8) M2C_FIELD(arg0, u8 *, 8) < 4U) {
        temp_r0 = M2C_FIELD(var_r21, u32 *, 0xC);
        if (temp_r0 != 0) {
            var_r21 = temp_r0;
        }
    }
    if ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 4) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 8) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0xC) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x1C) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x2C) == lbl_8038AC60)) {
        var_r0 = -1;
    } else {
        fn_8015CE60(lbl_8038AC60);
        fn_8015CD34();
        fn_8015D214((s32) &lbl_802FA3C0);
        fn_8015DD34();
        fn_8015DCC8();
        fn_8015D25C(&lbl_802FA400);
        fn_8015CD98();
        fn_8015CE60();
        var_r0 = 0;
    }
    if (var_r0 == 0) {
        temp_r27 = M2C_FIELD(var_r21, u16 *, 0xA);
        var_r26 = (unsigned char *) (var_r21 + 0x20);
        var_r28 = 0;
loop_98:
        if (var_r28 >= (s32) temp_r27) {
            if (((u32) lbl_80386A6C == 0U) && ((u32) lbl_80386A68 == 2U)) {
                fn_80176BF0();
            }
        } else {
            temp_f1 = M2C_FIELD(var_r26, f32 *, 4);
            temp_f2 = M2C_FIELD(var_r26, f32 *, 0);
            temp_f3 = M2C_FIELD(var_r26, f32 *, 8);
            temp_f31 = M2C_FIELD(&lbl_802FA3C0, f32 *, 0x38) + ((M2C_FIELD(&lbl_802FA3C0, f32 *, 0x28) * temp_f3) + ((M2C_FIELD(&lbl_802FA3C0, f32 *, 8) * temp_f2) + (M2C_FIELD(&lbl_802FA3C0, f32 *, 0x18) * temp_f1)));
            if ((u32) lbl_80385938 == 1U) {
                if ((temp_f31 - M2C_FIELD(var_r26, f32 *, 0xC)) >= lbl_8038AC60) {
                    var_r0_2 = 1U;
                } else {
                    goto block_35;
                }
            } else if ((u32) lbl_80385938 == 2U) {
                temp_f0 = M2C_FIELD(var_r26, f32 *, 0xC);
                if ((temp_f31 - temp_f0) >= lbl_803868F4) {
                    var_r0_2 = 1U;
                } else if ((temp_f31 + temp_f0) <= lbl_803868F0) {
                    var_r0_2 = 1U;
                } else if ((M2C_FIELD(&lbl_802FA380, f32 *, 0x30) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0x20) * temp_f3) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0) * temp_f2) + (M2C_FIELD(&lbl_802FA380, f32 *, 0x10) * temp_f1)))) >= temp_f0) {
                    var_r0_2 = 1U;
                } else if ((M2C_FIELD(&lbl_802FA380, f32 *, 0x38) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0x28) * temp_f3) + ((M2C_FIELD(&lbl_802FA380, f32 *, 8) * temp_f2) + (M2C_FIELD(&lbl_802FA380, f32 *, 0x18) * temp_f1)))) >= temp_f0) {
                    var_r0_2 = 1U;
                } else if ((M2C_FIELD(&lbl_802FA380, f32 *, 0x34) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0x24) * temp_f3) + ((M2C_FIELD(&lbl_802FA380, f32 *, 4) * temp_f2) + (M2C_FIELD(&lbl_802FA380, f32 *, 0x14) * temp_f1)))) >= temp_f0) {
                    var_r0_2 = 1U;
                } else if ((M2C_FIELD(&lbl_802FA380, f32 *, 0x3C) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0x2C) * temp_f3) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0xC) * temp_f2) + (M2C_FIELD(&lbl_802FA380, f32 *, 0x1C) * temp_f1)))) >= temp_f0) {
                    var_r0_2 = 1U;
                } else {
                    goto block_35;
                }
            } else {
block_35:
                var_r0_2 = 0U;
            }
            if (var_r0_2 == 0U) {
                var_r21_2 = M2C_FIELD(var_r26, u8 *, 0x1B);
                var_r22 = M2C_FIELD(var_r26, void **, 0x20);
loop_46:
                if ((s32) var_r21_2 != 0) {
                    temp_r0_2 = M2C_FIELD(var_r22, s32 *, 0) & 0x0FFFFF00;
                    if (temp_r0_2 != 0x300) {
                        if (temp_r0_2 < 0x300) {
                            if (temp_r0_2 != 0x200) {

                            } else {
                                goto block_44;
                            }
                        } else if (temp_r0_2 != 0x500) {

                        } else {
                            goto block_44;
                        }
                    } else {
block_44:
                        temp_r23 = (void *) (M2C_FIELD(var_r26, s32 *, 0x1C) + (M2C_FIELD(var_r22, u8 *, 0x19) * 8));
                        M2C_FIELD(temp_r23, u16 *, 4) = (u16) M2C_FIELD(var_r26, u16 *, 0x64);
                        M2C_FIELD(temp_r23, s32 *, 0) = fn_8017528C();
                        fn_80175298(M2C_FIELD(temp_r23, s32 *, 0) + (M2C_FIELD(temp_r23, u8 *, 7) * (M2C_FIELD(temp_r23, u16 *, 4) * fn_801656FC(M2C_FIELD(temp_r23, u8 *, 6) & 0xF))));
                        fn_801818A4();
                    }
                    var_r21_2 -= 1;
                    var_r22 += 0x20;
                    goto loop_46;
                }
                sp38 = fn_8017528C();
                if (M2C_FIELD(&lbl_802FA1F0, f32 *, 0x3C) != lbl_8038AC60) {
                    var_f1 = M2C_BITWISE(f32, fn_801884DC((u32) &lbl_802FA1F0, 1U));
                } else if (M2C_FIELD(var_r26, u32 *, 0x10) & 0xF0000000) {
                    memcpy(&sp50, &lbl_802FA1F0, 0x40);
                    sp7C = -((lbl_8038AC64 * -sp7C * (f32) ((u32) M2C_FIELD(var_r26, u32 *, 0x10) >> 0x1CU)) - sp7C);
                    var_f1 = M2C_BITWISE(f32, fn_801884DC((u32) &sp50, 0U));
                } else if (arg1 == 2) {
                    memcpy(&sp50, &lbl_802FA1F0, 0x40);
                    sp7C = -((lbl_8038AC68 * (lbl_8038AC64 * -sp7C)) - sp7C);
                    var_f1 = M2C_BITWISE(f32, fn_801884DC((u32) &sp50, 0U));
                } else {
                    var_f1 = M2C_BITWISE(f32, fn_801884DC((u32) &lbl_802FA1F0, 0U));
                }
                temp_ret = fn_801695A4((u32) var_r26, var_f1);
                fn_8016265C(temp_ret, (s32) (u32) (u64) temp_ret);
                fn_8018898C((s32) &lbl_802FA3C0, 0);
                fn_80188B60((s32) &lbl_802FA400, 0);
                if ((u32) lbl_80386A6C != 0U) {
                    fn_8018507C(0, 0, 0);
                } else {
                    fn_8018507C(1, 3, (s32) (u8) lbl_8038594C);
                }
                fn_80189950((s32) (u8) lbl_80385940, (s32) (u8) lbl_80385944, (s32) (u8) lbl_80385948);
                fn_80189934();
                if ((arg1 == 0) && ((u8) M2C_FIELD((u32) var_r26, u8 *, 0x19) != 0) && (farg0 >= lbl_8038AC6C) && (fn_801624D4((u32) var_r26) != 0)) {
                    fn_801818A4();
                    temp_ret_2 = fn_8017528C();
                    sp3C = temp_ret_2 - sp38;
                    if (((u8) M2C_FIELD(var_r26, u8 *, 0x7F) == 0) || ((u8) M2C_FIELD(var_r26, u8 *, 0x18) != 1)) {
                        if ((u8) M2C_FIELD(var_r26, u8 *, 0x1B) > 8U) {
                            fn_801F75F0((u32) &lbl_80215D18, M2C_BITWISE(f32, temp_ret_2));
loop_65:
                            goto loop_65;
                        }
                        M2C_FIELD(var_r26, u8 *, 0x18) = 1U;
                        fn_80181810(M2C_FIELD(var_r26, s32 *, 0x78), 0x1000);
                        fn_801651D0((u32) var_r26, (u32) &sp18, 0U, 0U, M2C_FIELD(var_r26, u32 *, 0x60), M2C_FIELD(var_r26, u32 *, 0x68));
                        fn_80169C44(var_r26, fn_801EFB1C(lbl_8038AC70 * (farg0 * M2C_FIELD(var_r26, f32 *, 0x4C))), (s32) &sp18, 0, NULL);
                        M2C_FIELD(var_r26, u16 *, 0x7C) = fn_80181854();
                        M2C_FIELD(var_r26, u8 *, 0x7F) = 1U;
                        DCFlushRange((void *) M2C_FIELD(var_r26, s32 *, 0x78), (s32) M2C_FIELD(var_r26, u16 *, 0x7C));
                        goto block_67;
                    }
block_67:
                    var_r21_3 = 3;
                    var_r23 = 1;
                    var_r22_2 = 0;
                    sp40 = M2C_FIELD(var_r26, s32 *, 0x78);
                    sp44 = (u32) M2C_FIELD(var_r26, u16 *, 0x7C);
                    sp48 = M2C_FIELD(var_r26, s32 *, 0x58);
                    sp4C = M2C_FIELD(var_r26, u32 *, 0x5C);
                    goto block_73;
                }
                M2C_FIELD(var_r26, u8 *, 0x7F) = 0U;
                var_r22_2 = fn_801651D0((u32) var_r26, (u32) &sp18, arg1, (u32) &sp8, M2C_FIELD(var_r26, u32 *, 0x60), M2C_FIELD(var_r26, u32 *, 0x68));
                if (var_r22_2 != 4) {
                    fn_80169C44(var_r26, fn_801EFB1C(lbl_8038AC70 * (farg0 * M2C_FIELD(var_r26, f32 *, 0x4C))), (s32) &sp18, (s32) var_r22_2, &sp8);
                }
                fn_801818A4();
                sp3C = fn_8017528C() - sp38;
                sp40 = M2C_FIELD(var_r26, s32 *, 0x58);
                sp44 = M2C_FIELD(var_r26, u32 *, 0x5C);
                temp_r3 = fn_80169BE8(&sp48);
                sp4C = temp_r3;
                if (temp_r3 != 0U) {
                    var_r21_3 = 3;
                    var_r23 = 5;
                } else {
                    var_r21_3 = 2;
                    var_r23 = 1;
                }
block_73:
                if ((s32) var_r22_2 != 4) {
                    if ((s32) var_r22_2 < 4) {
                        if ((s32) var_r22_2 < 2) {
                            goto block_78;
                        }
                        fn_80176A14((u32) &sp38, var_r21_3, var_r23, -temp_f31);
                    } else {
block_78:
                        if ((u32) lbl_80386A6C != 0U) {
                            fn_80176990(&sp38, (s32) var_r21_3, (s32) var_r23);
                        } else {
                            switch ((s32) lbl_80386A68) { /* irregular */
                            case 0:
                                if (M2C_FIELD(var_r26, u32 *, 0x10) & 8) {
                                    fn_80176990(&sp38, (s32) var_r21_3, (s32) var_r23);
                                } else if ((fn_801EFB1C(lbl_8038AC70 * (farg0 * M2C_FIELD(var_r26, f32 *, 0x4C))) < 0xFFU) || ((u8) M2C_FIELD(M2C_FIELD(var_r26, void **, 0x20), u8 *, 0x1E) <= 0xFU)) {
                                    fn_80176A14((u32) &sp38, var_r21_3, var_r23, -temp_f31);
                                } else {
                                    fn_80176834((u32) &sp38, var_r21_3, var_r23, -temp_f31);
                                }
                                break;
                            case 1:
                                fn_80176990(&sp38, (s32) var_r21_3, (s32) var_r23);
                                break;
                            case 2:
                                if ((fn_801EFB1C(lbl_8038AC70 * (farg0 * M2C_FIELD(var_r26, f32 *, 0x4C))) < 0xFFU) || ((u8) M2C_FIELD(M2C_FIELD(var_r26, void **, 0x20), u8 *, 0x1E) <= 0xFU)) {
                                    fn_80176B70(&sp38, (s32) var_r21_3, (s32) var_r23);
                                } else {
                                    fn_80176834((u32) &sp38, var_r21_3, var_r23, lbl_80386944);
                                }
                                break;
                            }
                        }
                    }
                }
                goto block_97;
            }
block_97:
            var_r28 += 1;
            var_r26 += 0x80;
            goto loop_98;
        }
    }
}

void fn_80162F4C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0) {
    f32 sp84;
    M2C_UNK sp58;
    u32 sp54;
    s32 sp50;
    u32 sp4C;
    s32 sp48;
    s32 sp44;
    s32 sp40;
    M2C_UNK sp20;
    M2C_UNK sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f31;
    f32 temp_f3;
    f32 var_f1;
    s32 temp_r0_2;
    s32 temp_ret_2;
    s32 var_r0;
    s32 var_r26;
    u16 temp_r24;
    u16 temp_r4;
    u32 temp_r0;
    u32 temp_r3;
    u32 temp_ret;
    u32 var_r0_2;
    u32 var_r19;
    u32 var_r19_3;
    u32 var_r20_2;
    u32 var_r21;
    u32 var_r27;
    u32 var_r28;
    u8 var_r19_2;
    void *temp_r21;
    u8 *var_r20;
    u8 *var_r30;

    var_r19 = arg0;
    if ((u8) M2C_FIELD(arg0, u8 *, 8) < 4U) {
        temp_r0 = M2C_FIELD(var_r19, u32 *, 0xC);
        if (temp_r0 != 0) {
            var_r19 = temp_r0;
        }
    }
    if ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 4) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 8) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0xC) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x1C) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x2C) == lbl_8038AC60)) {
        var_r0 = -1;
    } else {
        fn_8015CE60(lbl_8038AC60);
        fn_8015CD34();
        fn_8015D214((s32) &lbl_802FA3C0);
        fn_8015DD34();
        fn_8015DCC8();
        fn_8015D25C(&lbl_802FA400);
        fn_8015CD98();
        fn_8015CE60();
        var_r0 = 0;
    }
    if (var_r0 == 0) {
        temp_r24 = M2C_FIELD(var_r19, u16 *, 0xA);
        var_r27 = arg2;
        var_r28 = arg3;
        var_r30 = (unsigned char *) (var_r19 + 0x20);
        var_r26 = 0;
loop_102:
        if (var_r26 >= (s32) temp_r24) {
            if (((u32) lbl_80386A6C == 0U) && ((u32) lbl_80386A68 == 2U)) {
                fn_80176BF0();
            }
        } else {
            temp_f1 = M2C_FIELD(var_r30, f32 *, 4);
            temp_f2 = M2C_FIELD(var_r30, f32 *, 0);
            temp_f3 = M2C_FIELD(var_r30, f32 *, 8);
            temp_f31 = M2C_FIELD(&lbl_802FA3C0, f32 *, 0x38) + ((M2C_FIELD(&lbl_802FA3C0, f32 *, 0x28) * temp_f3) + ((M2C_FIELD(&lbl_802FA3C0, f32 *, 8) * temp_f2) + (M2C_FIELD(&lbl_802FA3C0, f32 *, 0x18) * temp_f1)));
            if ((u32) lbl_80385938 == 1U) {
                if ((temp_f31 - M2C_FIELD(var_r30, f32 *, 0xC)) >= lbl_8038AC60) {
                    var_r0_2 = 1U;
                } else {
                    goto block_35;
                }
            } else if ((u32) lbl_80385938 == 2U) {
                temp_f0 = M2C_FIELD(var_r30, f32 *, 0xC);
                if ((temp_f31 - temp_f0) >= lbl_803868F4) {
                    var_r0_2 = 1U;
                } else if ((temp_f31 + temp_f0) <= lbl_803868F0) {
                    var_r0_2 = 1U;
                } else if ((M2C_FIELD(&lbl_802FA380, f32 *, 0x30) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0x20) * temp_f3) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0) * temp_f2) + (M2C_FIELD(&lbl_802FA380, f32 *, 0x10) * temp_f1)))) >= temp_f0) {
                    var_r0_2 = 1U;
                } else if ((M2C_FIELD(&lbl_802FA380, f32 *, 0x38) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0x28) * temp_f3) + ((M2C_FIELD(&lbl_802FA380, f32 *, 8) * temp_f2) + (M2C_FIELD(&lbl_802FA380, f32 *, 0x18) * temp_f1)))) >= temp_f0) {
                    var_r0_2 = 1U;
                } else if ((M2C_FIELD(&lbl_802FA380, f32 *, 0x34) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0x24) * temp_f3) + ((M2C_FIELD(&lbl_802FA380, f32 *, 4) * temp_f2) + (M2C_FIELD(&lbl_802FA380, f32 *, 0x14) * temp_f1)))) >= temp_f0) {
                    var_r0_2 = 1U;
                } else if ((M2C_FIELD(&lbl_802FA380, f32 *, 0x3C) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0x2C) * temp_f3) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0xC) * temp_f2) + (M2C_FIELD(&lbl_802FA380, f32 *, 0x1C) * temp_f1)))) >= temp_f0) {
                    var_r0_2 = 1U;
                } else {
                    goto block_35;
                }
            } else {
block_35:
                var_r0_2 = 0U;
            }
            if (var_r0_2 == 0U) {
                fn_80166168(var_r30, (void *) var_r27, (void *) var_r28, &spC, &sp8);
                temp_r4 = M2C_FIELD(var_r30, u16 *, 0x6C);
                var_r27 += M2C_FIELD(var_r30, u16 *, 0x64) * M2C_FIELD(var_r30, u8 *, 0x67) * 4;
                if (temp_r4 != 0) {
                    var_r28 += temp_r4 * M2C_FIELD(var_r30, u8 *, 0x6F) * 4;
                }
                var_r19_2 = M2C_FIELD(var_r30, u8 *, 0x1B);
                var_r20 = M2C_FIELD(var_r30, void **, 0x20);
loop_48:
                if ((s32) var_r19_2 != 0) {
                    temp_r0_2 = M2C_FIELD(var_r20, s32 *, 0) & 0x0FFFFF00;
                    if (temp_r0_2 != 0x300) {
                        if (temp_r0_2 < 0x300) {
                            if (temp_r0_2 != 0x200) {

                            } else {
                                goto block_46;
                            }
                        } else if (temp_r0_2 != 0x500) {

                        } else {
                            goto block_46;
                        }
                    } else {
block_46:
                        temp_r21 = (void *) (M2C_FIELD(var_r30, s32 *, 0x1C) + (M2C_FIELD(var_r20, u8 *, 0x19) * 8));
                        M2C_FIELD(temp_r21, u16 *, 4) = (u16) M2C_FIELD(var_r30, u16 *, 0x64);
                        M2C_FIELD(temp_r21, s32 *, 0) = fn_8017528C();
                        fn_80175298(M2C_FIELD(temp_r21, s32 *, 0) + (M2C_FIELD(temp_r21, u8 *, 7) * (M2C_FIELD(temp_r21, u16 *, 4) * fn_801656FC(M2C_FIELD(temp_r21, u8 *, 6) & 0xF))));
                        fn_801818A4();
                    }
                    var_r19_2 -= 1;
                    var_r20 += 0x20;
                    goto loop_48;
                }
                sp40 = fn_8017528C();
                fn_80189934();
                if (M2C_FIELD(&lbl_802FA1F0, f32 *, 0x3C) != lbl_8038AC60) {
                    var_f1 = M2C_BITWISE(f32, fn_801884DC((u32) &lbl_802FA1F0, 1U));
                } else if (M2C_FIELD(var_r30, u32 *, 0x10) & 0xF0000000) {
                    memcpy(&sp58, &lbl_802FA1F0, 0x40);
                    sp84 = -((lbl_8038AC64 * -sp84 * (f32) ((u32) M2C_FIELD(var_r30, u32 *, 0x10) >> 0x1CU)) - sp84);
                    var_f1 = M2C_BITWISE(f32, fn_801884DC((u32) &sp58, 0U));
                } else if (arg1 == 2) {
                    memcpy(&sp58, &lbl_802FA1F0, 0x40);
                    sp84 = -((lbl_8038AC68 * (lbl_8038AC64 * -sp84)) - sp84);
                    var_f1 = M2C_BITWISE(f32, fn_801884DC((u32) &sp58, 0U));
                } else {
                    var_f1 = M2C_BITWISE(f32, fn_801884DC((u32) &lbl_802FA1F0, 0U));
                }
                temp_ret = fn_801695A4((u32) var_r30, var_f1);
                fn_8016265C(temp_ret, (s32) (u32) (u64) temp_ret);
                fn_8018898C((s32) &lbl_802FA3C0, 0);
                fn_80188B60((s32) &lbl_802FA400, 0);
                if ((u32) lbl_80386A6C != 0U) {
                    fn_8018507C(0, 0, 0);
                } else {
                    fn_8018507C(1, 3, (s32) (u8) lbl_8038594C);
                }
                fn_80189950((s32) (u8) lbl_80385940, (s32) (u8) lbl_80385944, (s32) (u8) lbl_80385948);
                if ((arg1 == 0) && ((u8) M2C_FIELD((u32) var_r30, u8 *, 0x19) != 0) && (farg0 >= lbl_8038AC6C) && (fn_801624D4((u32) var_r30) != 0)) {
                    fn_80182178(9, spC, (s32) (u8) (M2C_FIELD(var_r30, u8 *, 0x67) * fn_801656FC(M2C_FIELD(var_r30, u8 *, 0x66) & 0xF)));
                    if ((u16) M2C_FIELD(var_r30, u16 *, 0x6C) != 0) {
                        fn_80182178(0xA, sp8, (s32) (u8) (M2C_FIELD(var_r30, u8 *, 0x6F) * fn_801656FC(M2C_FIELD(var_r30, u8 *, 0x6E) & 0xF)));
                    }
                    fn_801818A4();
                    temp_ret_2 = fn_8017528C();
                    sp44 = temp_ret_2 - sp40;
                    if (((u8) M2C_FIELD(var_r30, u8 *, 0x7F) == 0) || ((u8) M2C_FIELD(var_r30, u8 *, 0x18) != 2)) {
                        if ((u8) M2C_FIELD(var_r30, u8 *, 0x1B) > 8U) {
                            fn_801F75F0((u32) &lbl_80215D18, M2C_BITWISE(f32, temp_ret_2));
loop_69:
                            goto loop_69;
                        }
                        M2C_FIELD(var_r30, u8 *, 0x18) = 2U;
                        fn_80181810(M2C_FIELD(var_r30, s32 *, 0x78), 0x1000);
                        fn_801651D0((u32) var_r30, (u32) &sp20, 0U, 0U, 0U, 0U);
                        fn_80169C44(var_r30, fn_801EFB1C(lbl_8038AC70 * (farg0 * M2C_FIELD(var_r30, f32 *, 0x4C))), (s32) &sp20, 0, NULL);
                        M2C_FIELD(var_r30, u16 *, 0x7C) = fn_80181854();
                        M2C_FIELD(var_r30, u8 *, 0x7F) = 1U;
                        DCFlushRange((void *) M2C_FIELD(var_r30, s32 *, 0x78), (s32) M2C_FIELD(var_r30, u16 *, 0x7C));
                        goto block_71;
                    }
block_71:
                    var_r19_3 = 3;
                    var_r20_2 = 0;
                    var_r21 = 1;
                    sp48 = M2C_FIELD(var_r30, s32 *, 0x78);
                    sp4C = (u32) M2C_FIELD(var_r30, u16 *, 0x7C);
                    sp50 = M2C_FIELD(var_r30, s32 *, 0x58);
                    sp54 = M2C_FIELD(var_r30, u32 *, 0x5C);
                    goto block_77;
                }
                M2C_FIELD(var_r30, u8 *, 0x7F) = 0U;
                var_r20_2 = fn_801651D0((u32) var_r30, (u32) &sp20, arg1, (u32) &sp10, (u32) spC, (u32) sp8);
                if (var_r20_2 != 4) {
                    fn_80169C44(var_r30, fn_801EFB1C(lbl_8038AC70 * (farg0 * M2C_FIELD(var_r30, f32 *, 0x4C))), (s32) &sp20, (s32) var_r20_2, &sp10);
                }
                fn_801818A4();
                sp44 = fn_8017528C() - sp40;
                sp48 = M2C_FIELD(var_r30, s32 *, 0x58);
                sp4C = M2C_FIELD(var_r30, u32 *, 0x5C);
                temp_r3 = fn_80169BE8(&sp50);
                sp54 = temp_r3;
                if (temp_r3 != 0U) {
                    var_r19_3 = 3;
                    var_r21 = 5;
                } else {
                    var_r19_3 = 2;
                    var_r21 = 1;
                }
block_77:
                if ((s32) var_r20_2 != 4) {
                    if ((s32) var_r20_2 < 4) {
                        if ((s32) var_r20_2 < 2) {
                            goto block_82;
                        }
                        fn_80176A14((u32) &sp40, var_r19_3, var_r21, -temp_f31);
                    } else {
block_82:
                        if ((u32) lbl_80386A6C != 0U) {
                            fn_80176990(&sp40, (s32) var_r19_3, (s32) var_r21);
                        } else {
                            switch ((s32) lbl_80386A68) { /* irregular */
                            case 0:
                                if (M2C_FIELD(var_r30, u32 *, 0x10) & 8) {
                                    fn_80176990(&sp40, (s32) var_r19_3, (s32) var_r21);
                                } else if ((fn_801EFB1C(lbl_8038AC70 * (farg0 * M2C_FIELD(var_r30, f32 *, 0x4C))) < 0xFFU) || ((u8) M2C_FIELD(M2C_FIELD(var_r30, void **, 0x20), u8 *, 0x1E) <= 0xFU)) {
                                    fn_80176A14((u32) &sp40, var_r19_3, var_r21, -temp_f31);
                                } else {
                                    fn_80176834((u32) &sp40, var_r19_3, var_r21, -temp_f31);
                                }
                                break;
                            case 1:
                                fn_80176990(&sp40, (s32) var_r19_3, (s32) var_r21);
                                break;
                            case 2:
                                if ((fn_801EFB1C(lbl_8038AC70 * (farg0 * M2C_FIELD(var_r30, f32 *, 0x4C))) < 0xFFU) || ((u8) M2C_FIELD(M2C_FIELD(var_r30, void **, 0x20), u8 *, 0x1E) <= 0xFU)) {
                                    fn_80176B70(&sp40, (s32) var_r19_3, (s32) var_r21);
                                } else {
                                    fn_80176834((u32) &sp40, var_r19_3, var_r21, lbl_80386944);
                                }
                                break;
                            }
                        }
                    }
                }
                goto block_101;
            }
block_101:
            var_r26 += 1;
            var_r30 += 0x80;
            goto loop_102;
        }
    }
}

void fn_80163878(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1) {
    f32 sp84;
    M2C_UNK sp58;
    u32 sp54;
    s32 sp50;
    u32 sp4C;
    s32 sp48;
    s32 sp44;
    s32 sp40;
    M2C_UNK sp20;
    M2C_UNK sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f31;
    f32 temp_f3;
    f32 var_f1;
    s32 temp_r0_2;
    s32 temp_ret_2;
    s32 var_r0;
    s32 var_r27;
    u16 temp_r25;
    u32 temp_r0;
    u32 temp_r3;
    u32 temp_ret;
    u32 var_r0_2;
    u32 var_r20;
    u32 var_r20_3;
    u32 var_r21_2;
    u32 var_r22;
    u8 var_r20_2;
    void *temp_r22;
    u8 *var_r21;
    u8 *var_r28;
    u8 *var_r30;

    var_r20 = arg0;
    if ((u8) M2C_FIELD(arg0, u8 *, 8) < 4U) {
        temp_r0 = M2C_FIELD(var_r20, u32 *, 0xC);
        if (temp_r0 != 0) {
            var_r20 = temp_r0;
        }
    }
    if ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 4) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 8) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0xC) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x1C) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x2C) == lbl_8038AC60)) {
        var_r0 = -1;
    } else {
        fn_8015CE60(lbl_8038AC60, farg1);
        fn_8015CD34();
        fn_8015D214((s32) &lbl_802FA3C0);
        fn_8015DD34();
        fn_8015DCC8();
        fn_8015D25C(&lbl_802FA400);
        fn_8015CD98();
        fn_8015CE60();
        var_r0 = 0;
    }
    if (var_r0 == 0) {
        temp_r25 = M2C_FIELD(var_r20, u16 *, 0xA);
        var_r30 = (unsigned char *) (var_r20 + 0x20);
        var_r28 = (unsigned char *) (arg1 + 0x20);
        var_r27 = 0;
loop_100:
        if (var_r27 >= (s32) temp_r25) {
            if (((u32) lbl_80386A6C == 0U) && ((u32) lbl_80386A68 == 2U)) {
                fn_80176BF0();
            }
        } else {
            temp_f1 = M2C_FIELD(var_r30, f32 *, 4);
            temp_f2 = M2C_FIELD(var_r30, f32 *, 0);
            temp_f3 = M2C_FIELD(var_r30, f32 *, 8);
            temp_f31 = M2C_FIELD(&lbl_802FA3C0, f32 *, 0x38) + ((M2C_FIELD(&lbl_802FA3C0, f32 *, 0x28) * temp_f3) + ((M2C_FIELD(&lbl_802FA3C0, f32 *, 8) * temp_f2) + (M2C_FIELD(&lbl_802FA3C0, f32 *, 0x18) * temp_f1)));
            if ((u32) lbl_80385938 == 1U) {
                if ((temp_f31 - M2C_FIELD(var_r30, f32 *, 0xC)) >= lbl_8038AC60) {
                    var_r0_2 = 1U;
                } else {
                    goto block_35;
                }
            } else if ((u32) lbl_80385938 == 2U) {
                temp_f0 = M2C_FIELD(var_r30, f32 *, 0xC);
                if ((temp_f31 - temp_f0) >= lbl_803868F4) {
                    var_r0_2 = 1U;
                } else if ((temp_f31 + temp_f0) <= lbl_803868F0) {
                    var_r0_2 = 1U;
                } else if ((M2C_FIELD(&lbl_802FA380, f32 *, 0x30) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0x20) * temp_f3) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0) * temp_f2) + (M2C_FIELD(&lbl_802FA380, f32 *, 0x10) * temp_f1)))) >= temp_f0) {
                    var_r0_2 = 1U;
                } else if ((M2C_FIELD(&lbl_802FA380, f32 *, 0x38) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0x28) * temp_f3) + ((M2C_FIELD(&lbl_802FA380, f32 *, 8) * temp_f2) + (M2C_FIELD(&lbl_802FA380, f32 *, 0x18) * temp_f1)))) >= temp_f0) {
                    var_r0_2 = 1U;
                } else if ((M2C_FIELD(&lbl_802FA380, f32 *, 0x34) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0x24) * temp_f3) + ((M2C_FIELD(&lbl_802FA380, f32 *, 4) * temp_f2) + (M2C_FIELD(&lbl_802FA380, f32 *, 0x14) * temp_f1)))) >= temp_f0) {
                    var_r0_2 = 1U;
                } else if ((M2C_FIELD(&lbl_802FA380, f32 *, 0x3C) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0x2C) * temp_f3) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0xC) * temp_f2) + (M2C_FIELD(&lbl_802FA380, f32 *, 0x1C) * temp_f1)))) >= temp_f0) {
                    var_r0_2 = 1U;
                } else {
                    goto block_35;
                }
            } else {
block_35:
                var_r0_2 = 0U;
            }
            if (var_r0_2 == 0U) {
                fn_80165798(var_r30, var_r28, &spC, &sp8);
                var_r20_2 = M2C_FIELD(var_r30, u8 *, 0x1B);
                var_r21 = M2C_FIELD(var_r30, void **, 0x20);
loop_46:
                if ((s32) var_r20_2 != 0) {
                    temp_r0_2 = M2C_FIELD(var_r21, s32 *, 0) & 0x0FFFFF00;
                    if (temp_r0_2 != 0x300) {
                        if (temp_r0_2 < 0x300) {
                            if (temp_r0_2 != 0x200) {

                            } else {
                                goto block_44;
                            }
                        } else if (temp_r0_2 != 0x500) {

                        } else {
                            goto block_44;
                        }
                    } else {
block_44:
                        temp_r22 = (void *) (M2C_FIELD(var_r30, s32 *, 0x1C) + (M2C_FIELD(var_r21, u8 *, 0x19) * 8));
                        M2C_FIELD(temp_r22, u16 *, 4) = (u16) M2C_FIELD(var_r30, u16 *, 0x64);
                        M2C_FIELD(temp_r22, s32 *, 0) = fn_8017528C();
                        fn_80175298(M2C_FIELD(temp_r22, s32 *, 0) + (M2C_FIELD(temp_r22, u8 *, 7) * (M2C_FIELD(temp_r22, u16 *, 4) * fn_801656FC(M2C_FIELD(temp_r22, u8 *, 6) & 0xF))));
                        fn_801818A4();
                    }
                    var_r20_2 -= 1;
                    var_r21 += 0x20;
                    goto loop_46;
                }
                sp40 = fn_8017528C();
                fn_80189934();
                if (M2C_FIELD(&lbl_802FA1F0, f32 *, 0x3C) != lbl_8038AC60) {
                    var_f1 = M2C_BITWISE(f32, fn_801884DC((u32) &lbl_802FA1F0, 1U));
                } else if (M2C_FIELD(var_r30, u32 *, 0x10) & 0xF0000000) {
                    memcpy(&sp58, &lbl_802FA1F0, 0x40);
                    sp84 = -((lbl_8038AC64 * -sp84 * (f32) ((u32) M2C_FIELD(var_r30, u32 *, 0x10) >> 0x1CU)) - sp84);
                    var_f1 = M2C_BITWISE(f32, fn_801884DC((u32) &sp58, 0U));
                } else if (arg2 == 2) {
                    memcpy(&sp58, &lbl_802FA1F0, 0x40);
                    sp84 = -((lbl_8038AC68 * (lbl_8038AC64 * -sp84)) - sp84);
                    var_f1 = M2C_BITWISE(f32, fn_801884DC((u32) &sp58, 0U));
                } else {
                    var_f1 = M2C_BITWISE(f32, fn_801884DC((u32) &lbl_802FA1F0, 0U));
                }
                temp_ret = fn_801695A4((u32) var_r30, var_f1);
                fn_8016265C(temp_ret, (s32) (u32) (u64) temp_ret);
                fn_8018898C((s32) &lbl_802FA3C0, 0);
                fn_80188B60((s32) &lbl_802FA400, 0);
                if ((u32) lbl_80386A6C != 0U) {
                    fn_8018507C(0, 0, 0);
                } else {
                    fn_8018507C(1, 3, (s32) (u8) lbl_8038594C);
                }
                fn_80189950((s32) (u8) lbl_80385940, (s32) (u8) lbl_80385944, (s32) (u8) lbl_80385948);
                if ((arg2 == 0) && ((u8) M2C_FIELD((u32) var_r30, u8 *, 0x19) != 0) && (farg1 >= lbl_8038AC6C) && (fn_801624D4((u32) var_r30) != 0)) {
                    fn_80182178(9, spC, (s32) (u8) (M2C_FIELD(var_r30, u8 *, 0x67) * fn_801656FC(M2C_FIELD(var_r30, u8 *, 0x66) & 0xF)));
                    if ((u16) M2C_FIELD(var_r30, u16 *, 0x6C) != 0) {
                        fn_80182178(0xA, sp8, (s32) (u8) (M2C_FIELD(var_r30, u8 *, 0x6F) * fn_801656FC(M2C_FIELD(var_r30, u8 *, 0x6E) & 0xF)));
                    }
                    fn_801818A4();
                    temp_ret_2 = fn_8017528C();
                    sp44 = temp_ret_2 - sp40;
                    if (((u8) M2C_FIELD(var_r30, u8 *, 0x7F) == 0) || ((u8) M2C_FIELD(var_r30, u8 *, 0x18) != 2)) {
                        if ((u8) M2C_FIELD(var_r30, u8 *, 0x1B) > 8U) {
                            fn_801F75F0((u32) &lbl_80215D18, M2C_BITWISE(f32, temp_ret_2));
loop_67:
                            goto loop_67;
                        }
                        M2C_FIELD(var_r30, u8 *, 0x18) = 2U;
                        fn_80181810(M2C_FIELD(var_r30, s32 *, 0x78), 0x1000);
                        fn_801651D0((u32) var_r30, (u32) &sp20, 0U, 0U, 0U, 0U);
                        fn_80169C44(var_r30, fn_801EFB1C(lbl_8038AC70 * (farg1 * M2C_FIELD(var_r30, f32 *, 0x4C))), (s32) &sp20, 0, NULL);
                        M2C_FIELD(var_r30, u16 *, 0x7C) = fn_80181854();
                        M2C_FIELD(var_r30, u8 *, 0x7F) = 1U;
                        DCFlushRange((void *) M2C_FIELD(var_r30, s32 *, 0x78), (s32) M2C_FIELD(var_r30, u16 *, 0x7C));
                        goto block_69;
                    }
block_69:
                    var_r20_3 = 3;
                    var_r21_2 = 0;
                    var_r22 = 1;
                    sp48 = M2C_FIELD(var_r30, s32 *, 0x78);
                    sp4C = (u32) M2C_FIELD(var_r30, u16 *, 0x7C);
                    sp50 = M2C_FIELD(var_r30, s32 *, 0x58);
                    sp54 = M2C_FIELD(var_r30, u32 *, 0x5C);
                    goto block_75;
                }
                M2C_FIELD(var_r30, u8 *, 0x7F) = 0U;
                var_r21_2 = fn_801651D0((u32) var_r30, (u32) &sp20, arg2, (u32) &sp10, (u32) spC, (u32) sp8);
                if (var_r21_2 != 4) {
                    fn_80169C44(var_r30, fn_801EFB1C(lbl_8038AC70 * (farg1 * M2C_FIELD(var_r30, f32 *, 0x4C))), (s32) &sp20, (s32) var_r21_2, &sp10);
                }
                fn_801818A4();
                sp44 = fn_8017528C() - sp40;
                sp48 = M2C_FIELD(var_r30, s32 *, 0x58);
                sp4C = M2C_FIELD(var_r30, u32 *, 0x5C);
                temp_r3 = fn_80169BE8(&sp50);
                sp54 = temp_r3;
                if (temp_r3 != 0U) {
                    var_r20_3 = 3;
                    var_r22 = 5;
                } else {
                    var_r20_3 = 2;
                    var_r22 = 1;
                }
block_75:
                if ((s32) var_r21_2 != 4) {
                    if ((s32) var_r21_2 < 4) {
                        if ((s32) var_r21_2 < 2) {
                            goto block_80;
                        }
                        fn_80176A14((u32) &sp40, var_r20_3, var_r22, -temp_f31);
                    } else {
block_80:
                        if ((u32) lbl_80386A6C != 0U) {
                            fn_80176990(&sp40, (s32) var_r20_3, (s32) var_r22);
                        } else {
                            switch ((s32) lbl_80386A68) { /* irregular */
                            case 0:
                                if (M2C_FIELD(var_r30, u32 *, 0x10) & 8) {
                                    fn_80176990(&sp40, (s32) var_r20_3, (s32) var_r22);
                                } else if ((fn_801EFB1C(lbl_8038AC70 * (farg1 * M2C_FIELD(var_r30, f32 *, 0x4C))) < 0xFFU) || ((u8) M2C_FIELD(M2C_FIELD(var_r30, void **, 0x20), u8 *, 0x1E) <= 0xFU)) {
                                    fn_80176A14((u32) &sp40, var_r20_3, var_r22, -temp_f31);
                                } else {
                                    fn_80176834((u32) &sp40, var_r20_3, var_r22, -temp_f31);
                                }
                                break;
                            case 1:
                                fn_80176990(&sp40, (s32) var_r20_3, (s32) var_r22);
                                break;
                            case 2:
                                if ((fn_801EFB1C(lbl_8038AC70 * (farg1 * M2C_FIELD(var_r30, f32 *, 0x4C))) < 0xFFU) || ((u8) M2C_FIELD(M2C_FIELD(var_r30, void **, 0x20), u8 *, 0x1E) <= 0xFU)) {
                                    fn_80176B70(&sp40, (s32) var_r20_3, (s32) var_r22);
                                } else {
                                    fn_80176834((u32) &sp40, var_r20_3, var_r22, lbl_80386944);
                                }
                                break;
                            }
                        }
                    }
                }
                goto block_99;
            }
block_99:
            var_r27 += 1;
            var_r30 += 0x80;
            var_r28 += 0x80;
            goto loop_100;
        }
    }
}

void fn_80164184(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, f32 farg0) {
    f32 sp84;
    M2C_UNK sp58;
    u32 sp54;
    s32 sp50;
    u32 sp4C;
    s32 sp48;
    s32 sp44;
    s32 sp40;
    M2C_UNK sp20;
    M2C_UNK sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f0;
    f32 temp_f2;
    f32 temp_f31;
    f32 temp_f3;
    f32 var_f1;
    f32 var_f1_2;
    s32 *var_r5;
    s32 temp_r0;
    s32 var_ctr_2;
    s32 var_r0;
    s32 var_r24;
    u16 temp_r22;
    u16 temp_r4;
    u32 temp_r3;
    u32 temp_r5;
    u32 temp_ret;
    u32 var_ctr;
    u32 var_r0_2;
    u32 var_r16_2;
    u32 var_r17_2;
    u32 var_r18;
    u32 var_r25;
    u32 var_r27;
    u32 var_r3;
    u32 var_r4;
    u8 var_r16;
    void *temp_r18;
    u8 *var_r17;
    u8 *var_r29;

    if ((u8) M2C_FIELD(arg0, u8 *, 8) >= 4U) {
        if ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 4) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 8) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0xC) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x1C) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x2C) == lbl_8038AC60)) {
            var_r0 = -1;
        } else {
            fn_8015CE60(lbl_8038AC60);
            fn_8015CD34();
            fn_8015D214((s32) &lbl_802FA3C0);
            fn_8015DD34();
            fn_8015DCC8();
            fn_8015D25C(&lbl_802FA400);
            fn_8015CD98();
            fn_8015CE60();
            var_r0 = 0;
        }
        if (var_r0 == 0) {
            temp_r22 = M2C_FIELD(arg0, u16 *, 0xA);
            var_r27 = arg5;
            var_r25 = arg6;
            var_r29 = (unsigned char *) (arg0 + 0x20);
            var_r24 = 0;
loop_104:
            if (var_r24 < (s32) temp_r22) {
                var_f1 = M2C_FIELD(var_r29, f32 *, 4);
                temp_f2 = M2C_FIELD(var_r29, f32 *, 0);
                temp_f3 = M2C_FIELD(var_r29, f32 *, 8);
                temp_f31 = M2C_FIELD(&lbl_802FA3C0, f32 *, 0x38) + ((M2C_FIELD(&lbl_802FA3C0, f32 *, 0x28) * temp_f3) + ((M2C_FIELD(&lbl_802FA3C0, f32 *, 8) * temp_f2) + (M2C_FIELD(&lbl_802FA3C0, f32 *, 0x18) * var_f1)));
                if ((u32) lbl_80385938 == 1U) {
                    var_f1 = temp_f31 - M2C_FIELD(var_r29, f32 *, 0xC);
                    if (var_f1 >= lbl_8038AC60) {
                        var_r0_2 = 1U;
                    } else {
                        goto block_33;
                    }
                } else if ((u32) lbl_80385938 == 2U) {
                    temp_f0 = M2C_FIELD(var_r29, f32 *, 0xC);
                    if ((temp_f31 - temp_f0) >= lbl_803868F4) {
                        var_r0_2 = 1U;
                    } else if ((temp_f31 + temp_f0) <= lbl_803868F0) {
                        var_r0_2 = 1U;
                    } else if ((M2C_FIELD(&lbl_802FA380, f32 *, 0x30) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0x20) * temp_f3) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0) * temp_f2) + (M2C_FIELD(&lbl_802FA380, f32 *, 0x10) * var_f1)))) >= temp_f0) {
                        var_r0_2 = 1U;
                    } else if ((M2C_FIELD(&lbl_802FA380, f32 *, 0x38) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0x28) * temp_f3) + ((M2C_FIELD(&lbl_802FA380, f32 *, 8) * temp_f2) + (M2C_FIELD(&lbl_802FA380, f32 *, 0x18) * var_f1)))) >= temp_f0) {
                        var_r0_2 = 1U;
                    } else if ((M2C_FIELD(&lbl_802FA380, f32 *, 0x34) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0x24) * temp_f3) + ((M2C_FIELD(&lbl_802FA380, f32 *, 4) * temp_f2) + (M2C_FIELD(&lbl_802FA380, f32 *, 0x14) * var_f1)))) >= temp_f0) {
                        var_r0_2 = 1U;
                    } else {
                        var_f1 = M2C_FIELD(&lbl_802FA380, f32 *, 0x3C) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0x2C) * temp_f3) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0xC) * temp_f2) + (M2C_FIELD(&lbl_802FA380, f32 *, 0x1C) * var_f1)));
                        if (var_f1 >= temp_f0) {
                            var_r0_2 = 1U;
                        } else {
                            goto block_33;
                        }
                    }
                } else {
block_33:
                    var_r0_2 = 0U;
                }
                if (var_r0_2 == 0U) {
                    fn_801658B0((u32) var_r29, arg1, arg2, arg3, (u32) &spC, (u32) &sp8, var_r27, var_r25, var_f1);
                    var_r4 = 0;
                    if (arg1 > 0U) {
                        temp_r5 = arg1 - 8;
                        if (arg1 > 8U) {
                            var_r3 = arg2;
                            var_ctr = (u32) (temp_r5 + 7) >> 3U;
                            if (temp_r5 > 0U) {
                                do {
                                    var_r4 += 8;
                                    M2C_FIELD(var_r3, s32 *, 0) = (s32) (M2C_FIELD(var_r3, s32 *, 0) + 0x80);
                                    M2C_FIELD(var_r3, s32 *, 4) = (s32) (M2C_FIELD(var_r3, s32 *, 4) + 0x80);
                                    M2C_FIELD(var_r3, s32 *, 8) = (s32) (M2C_FIELD(var_r3, s32 *, 8) + 0x80);
                                    M2C_FIELD(var_r3, s32 *, 0xC) = (s32) (M2C_FIELD(var_r3, s32 *, 0xC) + 0x80);
                                    M2C_FIELD(var_r3, s32 *, 0x10) = (s32) (M2C_FIELD(var_r3, s32 *, 0x10) + 0x80);
                                    M2C_FIELD(var_r3, s32 *, 0x14) = (s32) (M2C_FIELD(var_r3, s32 *, 0x14) + 0x80);
                                    M2C_FIELD(var_r3, s32 *, 0x18) = (s32) (M2C_FIELD(var_r3, s32 *, 0x18) + 0x80);
                                    M2C_FIELD(var_r3, s32 *, 0x1C) = (s32) (M2C_FIELD(var_r3, s32 *, 0x1C) + 0x80);
                                    var_r3 += 0x20;
                                    var_ctr -= 1;
                                } while (var_ctr != 0);
                            }
                        }
                        var_r5 = (int *) (arg2 + (var_r4 * 4));
                        var_ctr_2 = arg1 - var_r4;
                        if (var_r4 < arg1) {
                            do {
                                *var_r5 += 0x80;
                                var_r5 += 4;
                                var_ctr_2 -= 1;
                            } while (var_ctr_2 != 0);
                        }
                    }
                    if (var_r27 != 0) {
                        temp_r4 = M2C_FIELD(var_r29, u16 *, 0x6C);
                        var_r27 += M2C_FIELD(var_r29, u16 *, 0x64) * M2C_FIELD(var_r29, u8 *, 0x67) * 4;
                        if (temp_r4 != 0) {
                            var_r25 += temp_r4 * M2C_FIELD(var_r29, u8 *, 0x6F) * 4;
                        }
                    }
                    var_r16 = M2C_FIELD(var_r29, u8 *, 0x1B);
                    var_r17 = M2C_FIELD(var_r29, void **, 0x20);
loop_53:
                    if ((s32) var_r16 != 0) {
                        temp_r0 = M2C_FIELD(var_r17, s32 *, 0) & 0x0FFFFF00;
                        if (temp_r0 != 0x300) {
                            if (temp_r0 < 0x300) {
                                if (temp_r0 != 0x200) {

                                } else {
                                    goto block_51;
                                }
                            } else if (temp_r0 != 0x500) {

                            } else {
                                goto block_51;
                            }
                        } else {
block_51:
                            temp_r18 = (void *) (M2C_FIELD(var_r29, s32 *, 0x1C) + (M2C_FIELD(var_r17, u8 *, 0x19) * 8));
                            M2C_FIELD(temp_r18, u16 *, 4) = (u16) M2C_FIELD(var_r29, u16 *, 0x64);
                            M2C_FIELD(temp_r18, s32 *, 0) = fn_8017528C();
                            fn_80175298(M2C_FIELD(temp_r18, s32 *, 0) + (M2C_FIELD(temp_r18, u8 *, 7) * (M2C_FIELD(temp_r18, u16 *, 4) * fn_801656FC(M2C_FIELD(temp_r18, u8 *, 6) & 0xF))));
                            fn_801818A4();
                        }
                        var_r16 -= 1;
                        var_r17 += 0x20;
                        goto loop_53;
                    }
                    sp40 = fn_8017528C();
                    fn_80189934();
                    if (M2C_FIELD(&lbl_802FA1F0, f32 *, 0x3C) != lbl_8038AC60) {
                        var_f1_2 = M2C_BITWISE(f32, fn_801884DC((u32) &lbl_802FA1F0, 1U));
                    } else if (M2C_FIELD(var_r29, u32 *, 0x10) & 0xF0000000) {
                        memcpy(&sp58, &lbl_802FA1F0, 0x40);
                        sp84 = -((lbl_8038AC64 * -sp84 * (f32) ((u32) M2C_FIELD(var_r29, u32 *, 0x10) >> 0x1CU)) - sp84);
                        var_f1_2 = M2C_BITWISE(f32, fn_801884DC((u32) &sp58, 0U));
                    } else if (arg4 == 2) {
                        memcpy(&sp58, &lbl_802FA1F0, 0x40);
                        sp84 = -((lbl_8038AC68 * (lbl_8038AC64 * -sp84)) - sp84);
                        var_f1_2 = M2C_BITWISE(f32, fn_801884DC((u32) &sp58, 0U));
                    } else {
                        var_f1_2 = M2C_BITWISE(f32, fn_801884DC((u32) &lbl_802FA1F0, 0U));
                    }
                    temp_ret = fn_801695A4((u32) var_r29, var_f1_2);
                    fn_8016265C(temp_ret, (s32) (u32) (u64) temp_ret);
                    fn_8018898C((s32) &lbl_802FA3C0, 0);
                    fn_80188B60((s32) &lbl_802FA400, 0);
                    if ((u32) lbl_80386A6C != 0U) {
                        fn_8018507C(0, 0, 0);
                    } else {
                        fn_8018507C(1, 3, (s32) (u8) lbl_8038594C);
                    }
                    fn_80189950((s32) (u8) lbl_80385940, (s32) (u8) lbl_80385944, (s32) (u8) lbl_80385948);
                    if ((arg4 == 0) && ((u8) M2C_FIELD((u32) var_r29, u8 *, 0x19) != 0) && (farg0 >= lbl_8038AC6C) && (fn_801624D4((u32) var_r29) != 0)) {
                        fn_80182178(9, spC, (s32) (u8) (M2C_FIELD(var_r29, u8 *, 0x67) * fn_801656FC(M2C_FIELD(var_r29, u8 *, 0x66) & 0xF)));
                        if ((u16) M2C_FIELD(var_r29, u16 *, 0x6C) != 0) {
                            fn_80182178(0xA, sp8, (s32) (u8) (M2C_FIELD(var_r29, u8 *, 0x6F) * fn_801656FC(M2C_FIELD(var_r29, u8 *, 0x6E) & 0xF)));
                        }
                        fn_801818A4();
                        sp44 = fn_8017528C() - sp40;
                        if (((u8) M2C_FIELD(var_r29, u8 *, 0x7F) == 0) || ((u8) M2C_FIELD(var_r29, u8 *, 0x18) != 1)) {
                            M2C_FIELD(var_r29, u8 *, 0x18) = 3U;
                            fn_80181810(M2C_FIELD(var_r29, s32 *, 0x78), 0x1000);
                            fn_801651D0((u32) var_r29, (u32) &sp20, 0U, 0U, 0U, 0U);
                            fn_80169C44(var_r29, fn_801EFB1C(lbl_8038AC70 * (farg0 * M2C_FIELD(var_r29, f32 *, 0x4C))), (s32) &sp20, 0, NULL);
                            M2C_FIELD(var_r29, u16 *, 0x7C) = fn_80181854();
                            M2C_FIELD(var_r29, u8 *, 0x7F) = 1U;
                            DCFlushRange((void *) M2C_FIELD(var_r29, s32 *, 0x78), (s32) M2C_FIELD(var_r29, u16 *, 0x7C));
                        }
                        var_r16_2 = 3;
                        var_r17_2 = 0;
                        var_r18 = 1;
                        sp48 = M2C_FIELD(var_r29, s32 *, 0x78);
                        sp4C = (u32) M2C_FIELD(var_r29, u16 *, 0x7C);
                        sp50 = M2C_FIELD(var_r29, s32 *, 0x58);
                        sp54 = M2C_FIELD(var_r29, u32 *, 0x5C);
                    } else {
                        M2C_FIELD(var_r29, u8 *, 0x7F) = 0U;
                        var_r17_2 = fn_801651D0((u32) var_r29, (u32) &sp20, arg4, (u32) &sp10, (u32) spC, (u32) sp8);
                        if (var_r17_2 != 4) {
                            fn_80169C44(var_r29, fn_801EFB1C(lbl_8038AC70 * (farg0 * M2C_FIELD(var_r29, f32 *, 0x4C))), (s32) &sp20, (s32) var_r17_2, &sp10);
                        }
                        fn_801818A4();
                        sp44 = fn_8017528C() - sp40;
                        sp48 = M2C_FIELD(var_r29, s32 *, 0x58);
                        sp4C = M2C_FIELD(var_r29, u32 *, 0x5C);
                        temp_r3 = fn_80169BE8(&sp50);
                        sp54 = temp_r3;
                        if (temp_r3 != 0U) {
                            var_r16_2 = 3;
                            var_r18 = 5;
                        } else {
                            var_r16_2 = 2;
                            var_r18 = 1;
                        }
                    }
                    if ((s32) var_r17_2 != 4) {
                        if ((s32) var_r17_2 < 4) {
                            if ((s32) var_r17_2 < 2) {
                                goto block_84;
                            }
                            fn_80176A14((u32) &sp40, var_r16_2, var_r18, -temp_f31);
                        } else {
block_84:
                            if ((u32) lbl_80386A6C != 0U) {
                                fn_80176990(&sp40, (s32) var_r16_2, (s32) var_r18);
                            } else {
                                switch ((s32) lbl_80386A68) { /* irregular */
                                case 0:
                                    if (M2C_FIELD(var_r29, u32 *, 0x10) & 8) {
                                        fn_80176990(&sp40, (s32) var_r16_2, (s32) var_r18);
                                    } else if ((fn_801EFB1C(lbl_8038AC70 * (farg0 * M2C_FIELD(var_r29, f32 *, 0x4C))) < 0xFFU) || ((u8) M2C_FIELD(M2C_FIELD(var_r29, void **, 0x20), u8 *, 0x1E) <= 0xFU)) {
                                        fn_80176A14((u32) &sp40, var_r16_2, var_r18, -temp_f31);
                                    } else {
                                        fn_80176834((u32) &sp40, var_r16_2, var_r18, -temp_f31);
                                    }
                                    break;
                                case 1:
                                    fn_80176990(&sp40, (s32) var_r16_2, (s32) var_r18);
                                    break;
                                case 2:
                                    if ((fn_801EFB1C(lbl_8038AC70 * (farg0 * M2C_FIELD(var_r29, f32 *, 0x4C))) < 0xFFU) || ((u8) M2C_FIELD(M2C_FIELD(var_r29, void **, 0x20), u8 *, 0x1E) <= 0xFU)) {
                                        fn_80176B70(&sp40, (s32) var_r16_2, (s32) var_r18);
                                    } else {
                                        fn_80176834((u32) &sp40, var_r16_2, var_r18, lbl_80386944);
                                    }
                                    break;
                                }
                            }
                        }
                    }
                }
                var_r24 += 1;
                var_r29 += 0x80;
                goto loop_104;
            }
            if (((u32) lbl_80386A6C == 0U) && ((u32) lbl_80386A68 == 2U)) {
                fn_80176BF0();
            }
        }
    }
}

void fn_80164B70(u32 arg0, u32 arg1) {
    s32 sp64;
    s32 sp60;
    s32 sp5C;
    s32 sp58;
    f32 sp44;
    M2C_UNK sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f31;
    f32 temp_f3;
    s32 temp_r0_2;
    s32 var_r0;
    s32 var_r25_2;
    u16 temp_r24;
    u32 temp_r0;
    u32 var_r0_2;
    u32 var_r25;
    u8 var_r26;
    void *temp_r22;
    u8 *var_r23;
    u8 *var_r27;

    var_r25 = arg0;
    if ((u8) M2C_FIELD(arg0, u8 *, 8) < 4U) {
        temp_r0 = M2C_FIELD(var_r25, u32 *, 0xC);
        if (temp_r0 != 0) {
            var_r25 = temp_r0;
        }
    }
    if ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 4) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 8) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0xC) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x1C) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x2C) == lbl_8038AC60)) {
        var_r0 = -1;
    } else {
        fn_8015CE60();
        fn_8015CD34();
        fn_8015D214((s32) &lbl_802FA3C0);
        fn_8015DD34();
        fn_8015DCC8();
        fn_8015D25C(&lbl_802FA400);
        fn_8015CD98();
        fn_8015CE60();
        var_r0 = 0;
    }
    if (var_r0 == 0) {
        temp_r24 = M2C_FIELD(var_r25, u16 *, 0xA);
        var_r23 = (unsigned char *) (var_r25 + 0x20);
        var_r25_2 = 0;
loop_75:
        if (var_r25_2 < (s32) temp_r24) {
            temp_f1 = M2C_FIELD(var_r23, f32 *, 4);
            temp_f2 = M2C_FIELD(var_r23, f32 *, 0);
            temp_f3 = M2C_FIELD(var_r23, f32 *, 8);
            temp_f31 = M2C_FIELD(&lbl_802FA3C0, f32 *, 0x38) + ((M2C_FIELD(&lbl_802FA3C0, f32 *, 0x28) * temp_f3) + ((M2C_FIELD(&lbl_802FA3C0, f32 *, 8) * temp_f2) + (M2C_FIELD(&lbl_802FA3C0, f32 *, 0x18) * temp_f1)));
            if ((u32) lbl_80385938 == 1U) {
                if ((temp_f31 - M2C_FIELD(var_r23, f32 *, 0xC)) >= lbl_8038AC60) {
                    var_r0_2 = 1U;
                } else {
                    goto block_35;
                }
            } else if ((u32) lbl_80385938 == 2U) {
                temp_f0 = M2C_FIELD(var_r23, f32 *, 0xC);
                if ((temp_f31 - temp_f0) >= lbl_803868F4) {
                    var_r0_2 = 1U;
                } else if ((temp_f31 + temp_f0) <= lbl_803868F0) {
                    var_r0_2 = 1U;
                } else if ((M2C_FIELD(&lbl_802FA380, f32 *, 0x30) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0x20) * temp_f3) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0) * temp_f2) + (M2C_FIELD(&lbl_802FA380, f32 *, 0x10) * temp_f1)))) >= temp_f0) {
                    var_r0_2 = 1U;
                } else if ((M2C_FIELD(&lbl_802FA380, f32 *, 0x38) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0x28) * temp_f3) + ((M2C_FIELD(&lbl_802FA380, f32 *, 8) * temp_f2) + (M2C_FIELD(&lbl_802FA380, f32 *, 0x18) * temp_f1)))) >= temp_f0) {
                    var_r0_2 = 1U;
                } else if ((M2C_FIELD(&lbl_802FA380, f32 *, 0x34) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0x24) * temp_f3) + ((M2C_FIELD(&lbl_802FA380, f32 *, 4) * temp_f2) + (M2C_FIELD(&lbl_802FA380, f32 *, 0x14) * temp_f1)))) >= temp_f0) {
                    var_r0_2 = 1U;
                } else if ((M2C_FIELD(&lbl_802FA380, f32 *, 0x3C) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0x2C) * temp_f3) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0xC) * temp_f2) + (M2C_FIELD(&lbl_802FA380, f32 *, 0x1C) * temp_f1)))) >= temp_f0) {
                    var_r0_2 = 1U;
                } else {
                    goto block_35;
                }
            } else {
block_35:
                var_r0_2 = 0U;
            }
            if (var_r0_2 == 0U) {
                var_r26 = M2C_FIELD(var_r23, u8 *, 0x1B);
                var_r27 = M2C_FIELD(var_r23, void **, 0x20);
loop_46:
                if ((s32) var_r26 != 0) {
                    temp_r0_2 = M2C_FIELD(var_r27, s32 *, 0) & 0x0FFFFF00;
                    if (temp_r0_2 != 0x300) {
                        if (temp_r0_2 < 0x300) {
                            if (temp_r0_2 != 0x200) {

                            } else {
                                goto block_44;
                            }
                        } else if (temp_r0_2 != 0x500) {

                        } else {
                            goto block_44;
                        }
                    } else {
block_44:
                        temp_r22 = (void *) (M2C_FIELD(var_r23, s32 *, 0x1C) + (M2C_FIELD(var_r27, u8 *, 0x19) * 8));
                        M2C_FIELD(temp_r22, u16 *, 4) = (u16) M2C_FIELD(var_r23, u16 *, 0x64);
                        M2C_FIELD(temp_r22, s32 *, 0) = fn_8017528C();
                        fn_80175298(M2C_FIELD(temp_r22, s32 *, 0) + (M2C_FIELD(temp_r22, u8 *, 7) * (M2C_FIELD(temp_r22, u16 *, 4) * fn_801656FC(M2C_FIELD(temp_r22, u8 *, 6) & 0xF))));
                        fn_801818A4();
                    }
                    var_r26 -= 1;
                    var_r27 += 0x20;
                    goto loop_46;
                }
                sp58 = fn_8017528C();
                if (M2C_FIELD(&lbl_802FA1F0, f32 *, 0x3C) != lbl_8038AC60) {
                    fn_801884DC((u32) &lbl_802FA1F0, 1U);
                } else if (M2C_FIELD(var_r23, u32 *, 0x10) & 0xF0000000) {
                    memcpy(&sp18, &lbl_802FA1F0, 0x40);
                    sp44 = -((lbl_8038AC64 * -sp44 * (f32) ((u32) M2C_FIELD(var_r23, u32 *, 0x10) >> 0x1CU)) - sp44);
                    fn_801884DC((u32) &sp18, 0U);
                } else {
                    fn_801884DC((u32) &lbl_802FA1F0, 0U);
                }
                fn_8018898C((s32) &lbl_802FA3C0, 0);
                fn_80188B60((s32) &lbl_802FA400, 0);
                if ((u32) lbl_80386A6C != 0U) {
                    fn_8018507C(0, 0, 0);
                } else {
                    fn_8018507C(1, 3, (s32) (u8) lbl_8038594C);
                }
                fn_80189950((s32) (u8) lbl_80385940, (s32) (u8) lbl_80385944, (s32) (u8) lbl_80385948);
                fn_801651D0((u32) var_r23, 0U, -1U, 0U, M2C_FIELD(var_r23, u32 *, 0x60), M2C_FIELD(var_r23, u32 *, 0x68));
                sp8 = M2C_FIELD(arg1, s32 *, 0);
                spC = M2C_FIELD(arg1, s32 *, 4);
                sp10 = M2C_FIELD(arg1, s32 *, 8);
                sp14 = M2C_FIELD(arg1, s32 *, 0xC);
                fn_8016EBDC(&sp8);
                fn_801818A4();
                sp5C = fn_8017528C() - sp58;
                sp60 = M2C_FIELD(var_r23, s32 *, 0x58);
                sp64 = M2C_FIELD(var_r23, s32 *, 0x5C);
                if ((u32) lbl_80386A6C != 0U) {
                    fn_80176990(&sp58, 2, 1);
                } else {
                    switch ((s32) lbl_80386A68) {   /* irregular */
                    case 0:
                        if (M2C_FIELD(var_r23, u32 *, 0x10) & 8) {
                            fn_80176990(&sp58, 2, 1);
                        } else if ((fn_801EFB1C(lbl_8038AC70 * (lbl_8038AC6C * M2C_FIELD(var_r23, f32 *, 0x4C)), lbl_8038AC70) < 0xFFU) || ((u8) M2C_FIELD(M2C_FIELD(var_r23, void **, 0x20), u8 *, 0x1E) <= 0xFU)) {
                            fn_80176A14((u32) &sp58, 2U, 1U, -temp_f31);
                        } else {
                            fn_80176834((u32) &sp58, 2U, 1U, -temp_f31);
                        }
                        break;
                    case 1:
                        fn_80176990(&sp58, 2, 1);
                        break;
                    case 2:
                        if ((fn_801EFB1C(lbl_8038AC70 * (lbl_8038AC6C * M2C_FIELD(var_r23, f32 *, 0x4C)), lbl_8038AC70) < 0xFFU) || ((u8) M2C_FIELD(M2C_FIELD(var_r23, void **, 0x20), u8 *, 0x1E) <= 0xFU)) {
                            fn_80176B70(&sp58, 2, 1);
                        } else {
                            fn_80176834((u32) &sp58, 2U, 1U, lbl_80386944);
                        }
                        break;
                    }
                }
            }
            var_r25_2 += 1;
            var_r23 += 0x80;
            goto loop_75;
        }
    }
}
