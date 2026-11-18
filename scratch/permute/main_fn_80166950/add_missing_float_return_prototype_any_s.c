#include "types.h"

M2C_UNK fn_801818A4();                              /* extern */
M2C_UNK memcpy(M2C_UNK *, M2C_UNK *, M2C_UNK);      /* extern */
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
extern const f32 lbl_8038AC80;
extern const f32 lbl_8038AC84;
extern const f32 lbl_8038AC88;
extern const f32 lbl_8038AC8C;
extern const f32 lbl_8038AC90;

void fn_80166950(u32 arg0, u32 arg1, u32 arg2, f32 farg0) {
    f32 sp7C;
    M2C_UNK sp50;
    M2C_UNK sp30;
    u32 sp2C;
    s32 sp28;
    u32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    M2C_UNK sp8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f31;
    f32 temp_f3;
    f32 var_f1;
    s32 temp_r0_2;
    s32 temp_r20;
    s32 var_r0;
    s32 var_r28;
    u16 temp_r26;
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
    void *temp_r4;
    void *temp_r8;
    u8 *var_r21;
    u8 *var_r31;
    u32 b0;

    temp_r0 = M2C_FIELD(arg0, u32 *, 0xC);
    var_r20 = arg0;
    if (temp_r0 != 0) {
        var_r20 = temp_r0;
    }
    if ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0) == lbl_8038AC80) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 4) == lbl_8038AC80) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 8) == lbl_8038AC80) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0xC) == lbl_8038AC80) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10) == lbl_8038AC80) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) == lbl_8038AC80) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18) == lbl_8038AC80) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x1C) == lbl_8038AC80) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20) == lbl_8038AC80) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24) == lbl_8038AC80) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) == lbl_8038AC80) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x2C) == lbl_8038AC80)) {
        var_r0 = -1;
    } else {
        fn_8015CE60(lbl_8038AC80, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        fn_8015CD34();
        fn_8015D214((s32) &lbl_802FA3C0);
        fn_8015DD34(((s32)0), ((s32)0), ((s32)0));
        fn_8015DCC8();
        fn_8015D25C(&lbl_802FA400);
        fn_8015CD98();
        fn_8015CE60(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        var_r0 = 0;
    }
    if (!var_r0) {
        temp_r26 = M2C_FIELD(var_r20, u16 *, 0xA);
        var_r31 = (unsigned char *) (var_r20 + 0x20);
        var_r28 = 0;
loop_106:
        if (var_r28 < (s32) temp_r26) {
            temp_r4 = M2C_FIELD(var_r31, void **, 0x24);
            if (temp_r4 != NULL) {
                temp_f1 = M2C_FIELD(var_r31, f32 *, 4);
                temp_f2 = M2C_FIELD(var_r31, f32 *, 0);
                temp_f3 = M2C_FIELD(var_r31, f32 *, 8);
                temp_f31 = M2C_FIELD(&lbl_802FA3C0, f32 *, 0x38) + ((M2C_FIELD(&lbl_802FA3C0, f32 *, 0x28) * temp_f3) + ((M2C_FIELD(&lbl_802FA3C0, f32 *, 8) * temp_f2) + (M2C_FIELD(&lbl_802FA3C0, f32 *, 0x18) * temp_f1)));
                if ((u32) lbl_80385938 == 1U) {
                    ((s32)0);
                    if ((temp_f31 - M2C_FIELD(var_r31, f32 *, 0xC)) == lbl_8038AC80) {
                        var_r0_2 = 1U;
                    } else {
                        goto block_35;
                    }
                } else if ((u32) lbl_80385938 == 2U) {
                    temp_f0 = M2C_FIELD(var_r31, f32 *, 0xC);
                    ((s32)0);
                    if ((temp_f31 - temp_f0) == lbl_803868F4) {
                        var_r0_2 = 1U;
                    } else {
                        ((s32)0);
                        if ((temp_f31 + temp_f0) == lbl_803868F0) {
                            var_r0_2 = 1U;
                        } else {
                            ((s32)0);
                            if ((M2C_FIELD(&lbl_802FA380, f32 *, 0x30) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0x20) * temp_f3) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0) * temp_f2) + (M2C_FIELD(&lbl_802FA380, f32 *, 0x10) * temp_f1)))) == temp_f0) {
                                var_r0_2 = 1U;
                            } else {
                                ((s32)0);
                                if ((M2C_FIELD(&lbl_802FA380, f32 *, 0x38) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0x28) * temp_f3) + ((M2C_FIELD(&lbl_802FA380, f32 *, 8) * temp_f2) + (M2C_FIELD(&lbl_802FA380, f32 *, 0x18) * temp_f1)))) == temp_f0) {
                                    var_r0_2 = 1U;
                                } else {
                                    ((s32)0);
                                    if ((M2C_FIELD(&lbl_802FA380, f32 *, 0x34) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0x24) * temp_f3) + ((M2C_FIELD(&lbl_802FA380, f32 *, 4) * temp_f2) + (M2C_FIELD(&lbl_802FA380, f32 *, 0x14) * temp_f1)))) == temp_f0) {
                                        var_r0_2 = 1U;
                                    } else {
                                        ((s32)0);
                                        if ((M2C_FIELD(&lbl_802FA380, f32 *, 0x3C) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0x2C) * temp_f3) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0xC) * temp_f2) + (M2C_FIELD(&lbl_802FA380, f32 *, 0x1C) * temp_f1)))) == temp_f0) {
                                            var_r0_2 = 1U;
                                        } else {
                                            goto block_35;
                                        }
                                    }
                                }
                            }
                        }
                    }
                } else {
block_35:
                    var_r0_2 = 0U;
                }
                if (var_r0_2 == 0U) {
                    if ((s8) M2C_FIELD(temp_r4, u8 *, 8) == 0) {
                        fn_8016779C((s32) arg1, var_r31);
                    }
                    var_r20_2 = M2C_FIELD(var_r31, u8 *, 0x1B);
                    var_r21 = M2C_FIELD(var_r31, void **, 0x20);
loop_48:
                    if ((s32) var_r20_2 != 0) {
                        temp_r0_2 = M2C_FIELD(var_r21, s32 *, 0) & 0x0FFFFF00;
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
                            temp_r22 = (void *) (M2C_FIELD(var_r31, s32 *, 0x1C) + (M2C_FIELD(var_r21, u8 *, 0x19) * 8));
                            M2C_FIELD(temp_r22, u16 *, 4) = (u16) M2C_FIELD(var_r31, u16 *, 0x64);
                            M2C_FIELD(temp_r22, s32 *, 0) = fn_8017528C();
                            fn_80175298(M2C_FIELD(temp_r22, s32 *, 0) + (M2C_FIELD(temp_r22, u8 *, 7) * (M2C_FIELD(temp_r22, u16 *, 4) * fn_801656FC(M2C_FIELD(temp_r22, u8 *, 6) & 0xF))));
                            fn_801818A4();
                        }
                        var_r20_2 -= 1;
                        var_r21 += 0x20;
                        goto loop_48;
                    }
                    sp18 = fn_8017528C();
                    if (M2C_FIELD(&lbl_802FA1F0, f32 *, 0x3C) != lbl_8038AC80) {
                        var_f1 = M2C_BITWISE(f32, fn_801884DC((u32) &lbl_802FA1F0, 1U));
                    } else if (M2C_FIELD(var_r31, u32 *, 0x10) & 0xF0000000) {
                        memcpy(&sp50, &lbl_802FA1F0, 0x40);
                        sp7C = -((lbl_8038AC84 * -sp7C * (f32) ((u32) M2C_FIELD(var_r31, u32 *, 0x10) >> 0x1CU)) - sp7C);
                        var_f1 = M2C_BITWISE(f32, fn_801884DC((u32) &sp50, 0U));
                    } else if (arg2 == 2) {
                        memcpy(&sp50, &lbl_802FA1F0, 0x40);
                        sp7C = -((lbl_8038AC88 * (lbl_8038AC84 * -sp7C)) - sp7C);
                        var_f1 = M2C_BITWISE(f32, fn_801884DC((u32) &sp50, 0U));
                    } else {
                        var_f1 = M2C_BITWISE(f32, fn_801884DC((u32) &lbl_802FA1F0, 0U));
                    }
                    /* add `extern f32 fn_801695A4(s32);` at file scope if retail shows a bare `bl` with no conversion */
                    temp_ret = fn_801695A4((u32) var_r31, var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    fn_8016265C(temp_ret, (s32) (u32) (u64) temp_ret, ((s32)0), ((s32)0), ((s32)0));
                    fn_8018898C((s32) &lbl_802FA3C0, 0);
                    fn_80188B60((s32) &lbl_802FA400, 0);
                    if ((u32) lbl_80386A6C != 0U) {
                        fn_8018507C(0, 0, 0);
                    } else {
                        fn_8018507C(1, 3, (s32) (u8) lbl_8038594C);
                    }
                    fn_80189950((s32) (u8) lbl_80385940, (s32) (u8) lbl_80385944, (s32) (u8) lbl_80385948);
                    if ((!arg2) && ((u8) M2C_FIELD((u32) var_r31, u8 *, 0x19) != 0) && (((s32)0), ((farg0 == lbl_8038AC8C) != 0)) && (fn_801624D4((u32) var_r31) != 0)) {
                        if ((s8) M2C_FIELD(M2C_FIELD(var_r31, void **, 0x24), u8 *, 0xA) != 0) {
                            if ((u16) M2C_FIELD(var_r31, u16 *, 0x64) != 0) {
                                fn_80182178(9, M2C_FIELD(M2C_FIELD(var_r31, void **, 0x24), s32 *, 0x220), (M2C_FIELD(var_r31, u8 *, 0x67) * fn_801656FC(M2C_FIELD(var_r31, u8 *, 0x66) & 0xF) * 2) & 0xFE);
                            }
                            if ((u16) M2C_FIELD(var_r31, u16 *, 0x6C) != 0) {
                                temp_r20 = (M2C_FIELD(var_r31, u8 *, 0x67) * fn_801656FC(M2C_FIELD(var_r31, u8 *, 0x66) & 0xF) * 2) & 0xFE;
                                fn_80182178(0xA, M2C_FIELD(M2C_FIELD(var_r31, void **, 0x24), s32 *, 0x220) + (M2C_FIELD(var_r31, u8 *, 0x67) * fn_801656FC(M2C_FIELD(var_r31, u8 *, 0x66) & 0xF)), temp_r20);
                            }
                        } else {
                            if ((u16) M2C_FIELD(var_r31, u16 *, 0x64) != 0) {
                                fn_80182178(9, M2C_FIELD(M2C_FIELD(var_r31, void **, 0x24), s32 *, 0x220), (s32) (u8) (M2C_FIELD(var_r31, u8 *, 0x67) * fn_801656FC(M2C_FIELD(var_r31, u8 *, 0x66) & 0xF)));
                            }
                            if ((u16) M2C_FIELD(var_r31, u16 *, 0x6C) != 0) {
                                fn_80182178(0xA, M2C_FIELD(M2C_FIELD(var_r31, void **, 0x24), s32 *, 0x228), (s32) (u8) (M2C_FIELD(var_r31, u8 *, 0x6F) * fn_801656FC(M2C_FIELD(var_r31, u8 *, 0x6E) & 0xF)));
                            }
                        }
                        fn_801818A4();
                        sp1C = fn_8017528C() - sp18;
                        if (((u8) M2C_FIELD(var_r31, u8 *, 0x7F) == 0) || ((u8) M2C_FIELD(var_r31, u8 *, 0x18) != 4)) {
                            M2C_FIELD(var_r31, u8 *, 0x18) = 4U;
                            fn_80181810(M2C_FIELD(var_r31, s32 *, 0x78), 0x1000);
                            fn_801651D0((u32) var_r31, (u32) &sp30, 0U, 0U, 0U, 0U, ((s32)0));
                            fn_80169C44(var_r31, fn_801EFB1C(lbl_8038AC90 * (farg0 * M2C_FIELD(var_r31, f32 *, 0x4C)), ((s32)0)), (s32) &sp30, 0, NULL);
                            M2C_FIELD(var_r31, u16 *, 0x7C) = fn_80181854();
                            M2C_FIELD(var_r31, u8 *, 0x7F) = 1U;
                            DCFlushRange((void *) M2C_FIELD(var_r31, s32 *, 0x78), (s32) M2C_FIELD(var_r31, u16 *, 0x7C));
                        }
                        var_r20_3 = 3;
                        var_r21_2 = 0;
                        var_r22 = 1;
                        sp20 = M2C_FIELD(var_r31, s32 *, 0x78);
                        sp24 = (u32) M2C_FIELD(var_r31, u16 *, 0x7C);
                        sp28 = M2C_FIELD(var_r31, s32 *, 0x58);
                        sp2C = M2C_FIELD(var_r31, u32 *, 0x5C);
                    } else {
                        M2C_FIELD(var_r31, u8 *, 0x7F) = 0U;
                        temp_r8 = M2C_FIELD(var_r31, void **, 0x24);
                        var_r21_2 = fn_801651D0((u32) var_r31, (u32) &sp30, arg2, (u32) &sp8, (u32) M2C_FIELD(temp_r8, s32 *, 0x220), (u32) M2C_FIELD(temp_r8, s32 *, 0x228), ((s32)0));
                        if (var_r21_2 != 4) {
                            fn_80169C44(var_r31, fn_801EFB1C(lbl_8038AC90 * (farg0 * M2C_FIELD(var_r31, f32 *, 0x4C)), ((s32)0)), (s32) &sp30, (s32) var_r21_2, &sp8);
                        }
                        fn_801818A4();
                        sp1C = fn_8017528C() - sp18;
                        sp20 = M2C_FIELD(var_r31, s32 *, 0x58);
                        sp24 = M2C_FIELD(var_r31, u32 *, 0x5C);
                        temp_r3 = fn_80169BE8(&sp28);
                        *((s32 *) &sp2C) = temp_r3;
                        if (temp_r3 != 0U) {
                            var_r20_3 = 3;
                            var_r22 = 5;
                        } else {
                            var_r20_3 = 2;
                            var_r22 = 1;
                        }
                    }
                    if ((s32) var_r21_2 != 4) {
                        if ((s32) var_r21_2 < 4) {
                            if ((s32) var_r21_2 < 2) {
                                goto block_86;
                            }
                            fn_80176A14((u32) &sp18, var_r20_3, var_r22, -temp_f31);
                        } else {
block_86:
                            if ((u32) lbl_80386A6C != 0U) {
                                fn_80176990(&sp18, (s32) var_r20_3, (s32) var_r22);
                            } else if ((s32) lbl_80386A68 != 1) {
                                if ((s32) lbl_80386A68 < 1) {
                                    if ((s32) lbl_80386A68 < 0) {

                                    } else if (M2C_FIELD(var_r31, u32 *, 0x10) & 8) {
                                        fn_80176990(&sp18, (s32) var_r20_3, (s32) var_r22);
                                    } else if ((fn_801EFB1C(lbl_8038AC90 * (farg0 * M2C_FIELD(var_r31, f32 *, 0x4C)), ((s32)0)) < 0xFFU) || ((u8) M2C_FIELD(M2C_FIELD(var_r31, void **, 0x20), u8 *, 0x1E) <= 0xFU)) {
                                        fn_80176A14((u32) &sp18, var_r20_3, var_r22, -temp_f31);
                                    } else {
                                        fn_80176834((u32) &sp18, var_r20_3, var_r22, -temp_f31);
                                    }
                                } else if ((s32) lbl_80386A68 < 3) {
                                    if ((fn_801EFB1C(lbl_8038AC90 * (farg0 * M2C_FIELD(var_r31, f32 *, 0x4C)), ((s32)0)) < 0xFFU) || ((u8) M2C_FIELD(M2C_FIELD(var_r31, void **, 0x20), u8 *, 0x1E) <= 0xFU)) {
                                        fn_80176B70(&sp18, (s32) var_r20_3, (s32) var_r22);
                                    } else {
                                        fn_80176834((u32) &sp18, var_r20_3, var_r22, lbl_80386944);
                                    }
                                }
                            } else {
                                fn_80176990(&sp18, (s32) var_r20_3, (s32) var_r22);
                            }
                        }
                    }
                }
            }
            var_r28 += 1;
            var_r31 += 0x80;
            goto loop_106;
        }
        if (((u32) lbl_80386A6C == 0U) && ((u32) lbl_80386A68 == 2U)) {
            fn_80176BF0(((s32)0));
        }
    }
}
