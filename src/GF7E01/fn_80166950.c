#include "types.h"

typedef struct { u8 pad0[0x2C]; f32 m; u8 pad1[0x10]; } Mtx40;
typedef struct { f32 f[8]; } Blk20;
typedef struct { s32 t0; s32 t1; s32 p; u32 n; s32 a; u32 b; } Rec18;
typedef struct { u8 b[0x10]; } Blk16;

extern f64 lbl_802FA0B0[8];
extern f64 lbl_802FA1F0[8];
extern f64 lbl_802FA380[8];
extern f64 lbl_802FA3C0[8];
extern f64 lbl_802FA400[8];
extern u8 lbl_802FA0F0[];
extern u8 lbl_802FA2B0[];
extern u32 lbl_80385938;
extern u32 lbl_80385940;
extern u32 lbl_80385944;
extern u32 lbl_80385948;
extern u32 lbl_8038594C;
extern u32 lbl_803868F0;
extern u32 lbl_803868F4;
extern u32 lbl_80386944;
extern u32 lbl_80386A68;
extern u32 lbl_80386A6C;
extern u32 lbl_8038AC80;
extern u32 lbl_8038AC84;
extern u32 lbl_8038AC88;
extern u32 lbl_8038AC8C;
extern u32 lbl_8038AC90;

extern M2C_UNK fn_801818A4();
extern M2C_UNK memcpy();
extern M2C_UNK fn_8015CE60();
extern M2C_UNK fn_8015CD34();
extern M2C_UNK fn_8015D214();
extern M2C_UNK fn_8015DD34();
extern M2C_UNK fn_8015DCC8();
extern M2C_UNK fn_8015D25C();
extern M2C_UNK fn_8015CD98();
extern M2C_UNK fn_8016779C();
extern M2C_UNK fn_8017528C();
extern M2C_UNK fn_80175298();
extern u16 fn_801656FC();
extern f32 fn_801884DC();
extern M2C_UNK fn_801695A4();
extern M2C_UNK fn_8016265C();
extern M2C_UNK fn_8018898C();
extern M2C_UNK fn_80188B60();
extern M2C_UNK fn_8018507C();
extern M2C_UNK fn_80189950();
extern u32 fn_801624D4();
extern M2C_UNK fn_80182178();
extern M2C_UNK fn_80181810();
extern M2C_UNK fn_801651D0();
extern M2C_UNK fn_80169C44();
extern M2C_UNK fn_801EFB1C();
extern M2C_UNK fn_80181854();
extern M2C_UNK DCFlushRange();
extern M2C_UNK fn_80169BE8();
extern M2C_UNK fn_80176A14();
extern M2C_UNK fn_80176990();
extern M2C_UNK fn_80176834();
extern M2C_UNK fn_80176B70();
extern M2C_UNK fn_80176BF0();

void fn_80166950(u32 arg0, u32 arg1, u32 arg2, f32 farg0) {
    Mtx40 cam;
    Blk20 b20;
    Rec18 rec;
    Blk16 b16;
    f32 temp_f31;
    f32 v0;
    f32 v4;
    f32 v8;
    u8 *p1f0;
    u8 *p3c0;
    u8 *p380;
    s32 *preca;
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
    s32 var_r20_2;
    u8 *temp_r22;
    u8 *temp_r4;
    u8 *temp_r8;
    u8 *var_r21;
    u8 *var_r31;

    temp_r0 = M2C_FIELD(arg0, u32 *, 0xC);
    var_r20 = arg0;
    if (temp_r0 != 0) {
        var_r20 = temp_r0;
    }
    if ((M2C_FIELD(lbl_802FA0B0, f32 *, 0) == (*( f32 *)(u8 *)&(lbl_8038AC80))) && (M2C_FIELD(lbl_802FA0B0, f32 *, 4) == (*( f32 *)(u8 *)&(lbl_8038AC80))) && (M2C_FIELD(lbl_802FA0B0, f32 *, 8) == (*( f32 *)(u8 *)&(lbl_8038AC80))) && (M2C_FIELD(lbl_802FA0B0, f32 *, 0xC) == (*( f32 *)(u8 *)&(lbl_8038AC80))) && (M2C_FIELD(lbl_802FA0B0, f32 *, 0x10) == (*( f32 *)(u8 *)&(lbl_8038AC80))) && (M2C_FIELD(lbl_802FA0B0, f32 *, 0x14) == (*( f32 *)(u8 *)&(lbl_8038AC80))) && (M2C_FIELD(lbl_802FA0B0, f32 *, 0x18) == (*( f32 *)(u8 *)&(lbl_8038AC80))) && (M2C_FIELD(lbl_802FA0B0, f32 *, 0x1C) == (*( f32 *)(u8 *)&(lbl_8038AC80))) && (M2C_FIELD(lbl_802FA0B0, f32 *, 0x20) == (*( f32 *)(u8 *)&(lbl_8038AC80))) && (M2C_FIELD(lbl_802FA0B0, f32 *, 0x24) == (*( f32 *)(u8 *)&(lbl_8038AC80))) && (M2C_FIELD(lbl_802FA0B0, f32 *, 0x28) == (*( f32 *)(u8 *)&(lbl_8038AC80))) && (M2C_FIELD(lbl_802FA0B0, f32 *, 0x2C) == (*( f32 *)(u8 *)&(lbl_8038AC80)))) {
        var_r0 = -1;
    } else {
        fn_8015CE60(lbl_802FA2B0, lbl_802FA0B0, lbl_802FA3C0);
        fn_8015CD34();
        fn_8015D214(lbl_802FA3C0);
        fn_8015DD34();
        fn_8015DCC8();
        fn_8015D25C(lbl_802FA400);
        fn_8015CD98();
        fn_8015CE60(lbl_802FA0F0, lbl_802FA3C0, lbl_802FA380);
        var_r0 = 0;
    }
    if (var_r0 == 0) {
        temp_r26 = M2C_FIELD(var_r20, u16 *, 0xA);
        var_r31 = (unsigned char *)(var_r20 + 0x20);
        p3c0 = (u8 *)lbl_802FA3C0;
        p380 = (u8 *)lbl_802FA380;
        p1f0 = (u8 *)lbl_802FA1F0;
        preca = &rec.a;
        for (var_r28 = 0; var_r28 < (s32) temp_r26; var_r28++, var_r31 += 0x80) {
            temp_r4 = M2C_FIELD(var_r31, u8 **, 0x24);
            if (temp_r4 != 0) {
                v4 = M2C_FIELD(var_r31, f32 *, 4);
                v0 = M2C_FIELD(var_r31, f32 *, 0);
                v8 = M2C_FIELD(var_r31, f32 *, 8);
                M2C_FIELD(var_r31, f32 *, 4) = M2C_FIELD(var_r31, f32 *, 4);
                M2C_FIELD(var_r31, f32 *, 0) = M2C_FIELD(var_r31, f32 *, 0);
                M2C_FIELD(var_r31, f32 *, 8) = M2C_FIELD(var_r31, f32 *, 8);
                temp_f31 = M2C_FIELD(p3c0, f32 *, 0x38) + ((M2C_FIELD(p3c0, f32 *, 0x28) * v8) + ((M2C_FIELD(p3c0, f32 *, 8) * v0) + (M2C_FIELD(p3c0, f32 *, 0x18) * v4)));
                if ((u32) lbl_80385938 == 1) {
                    if ((temp_f31 - M2C_FIELD(var_r31, f32 *, 0xC)) >= (*( f32 *)(u8 *)&(lbl_8038AC80))) {
                        var_r0_2 = 1U;
                    } else {
                        goto block_35;
                    }
                } else if ((u32) lbl_80385938 == 2) {
                    M2C_FIELD(var_r31, f32 *, 0xC) = M2C_FIELD(var_r31, f32 *, 0xC);
                    if ((temp_f31 - M2C_FIELD(var_r31, f32 *, 0xC)) >= (*( f32 *)(u8 *)&(lbl_803868F4))) {
                        var_r0_2 = 1U;
                    } else if ((temp_f31 + M2C_FIELD(var_r31, f32 *, 0xC)) <= (*( f32 *)(u8 *)&(lbl_803868F0))) {
                        var_r0_2 = 1U;
                    } else if ((M2C_FIELD(p380, f32 *, 0x30) + ((M2C_FIELD(p380, f32 *, 0x20) * v8) + ((M2C_FIELD(lbl_802FA380, f32 *, 0) * v0) + (M2C_FIELD(p380, f32 *, 0x10) * v4)))) >= M2C_FIELD(var_r31, f32 *, 0xC)) {
                        var_r0_2 = 1U;
                    } else if ((M2C_FIELD(p380, f32 *, 0x38) + ((M2C_FIELD(p380, f32 *, 0x28) * v8) + ((M2C_FIELD(p380, f32 *, 8) * v0) + (M2C_FIELD(p380, f32 *, 0x18) * v4)))) >= M2C_FIELD(var_r31, f32 *, 0xC)) {
                        var_r0_2 = 1U;
                    } else if ((M2C_FIELD(p380, f32 *, 0x34) + ((M2C_FIELD(p380, f32 *, 0x24) * v8) + ((M2C_FIELD(p380, f32 *, 4) * v0) + (M2C_FIELD(p380, f32 *, 0x14) * v4)))) >= M2C_FIELD(var_r31, f32 *, 0xC)) {
                        var_r0_2 = 1U;
                    } else if ((M2C_FIELD(p380, f32 *, 0x3C) + ((M2C_FIELD(p380, f32 *, 0x2C) * v8) + ((M2C_FIELD(p380, f32 *, 0xC) * v0) + (M2C_FIELD(p380, f32 *, 0x1C) * v4)))) >= M2C_FIELD(var_r31, f32 *, 0xC)) {
                        var_r0_2 = 1U;
                    } else {
                        goto block_35;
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
                    var_r21 = M2C_FIELD(var_r31, u8 **, 0x20);
                    for (; (s32) var_r20_2 != 0; var_r20_2 -= 1, var_r21 += 0x20) {
                        temp_r0_2 = M2C_FIELD(var_r21, s32 *, 0) & 0x0FFFFF00;
                        if (temp_r0_2 == 0x300) {
                            goto block_46;
                        } else if (temp_r0_2 < 0x300) {
                            if (temp_r0_2 == 0x200) {
                                goto block_46;
                            }
                        } else {
                            if (temp_r0_2 == 0x500) {
                                goto block_46;
                            }
                        }
                        goto block_46_end;
block_46:
                        {
                            temp_r22 = (u8 *)(M2C_FIELD(var_r31, s32 *, 0x1C) + (M2C_FIELD(var_r21, u8 *, 0x19) * 8));
                            M2C_FIELD(temp_r22, u16 *, 4) = (u16) M2C_FIELD(var_r31, u16 *, 0x64);
                            M2C_FIELD(temp_r22, s32 *, 0) = fn_8017528C();
                            fn_80175298(M2C_FIELD(temp_r22, s32 *, 0) + (M2C_FIELD(temp_r22, u8 *, 7) * (M2C_FIELD(temp_r22, u16 *, 4) * fn_801656FC(M2C_FIELD(temp_r22, u8 *, 6) & 0xF))));
                            fn_801818A4();
                        }
block_46_end: ;
                    }
                    rec.t0 = fn_8017528C();
                    if (M2C_FIELD(p1f0, f32 *, 0x3C) != (*( f32 *)(u8 *)&(lbl_8038AC80))) {
                        var_f1 = fn_801884DC((u32) lbl_802FA1F0, 1U);
                    } else if (M2C_FIELD(var_r31, u32 *, 0x10) & 0xF0000000) {
                        memcpy(&cam, lbl_802FA1F0, 0x40);
                        cam.m = -(((*( f32 *)(u8 *)&(lbl_8038AC84)) * -cam.m * (f32) ((u32) M2C_FIELD(var_r31, u32 *, 0x10) >> 0x1CU)) - cam.m);
                        var_f1 = fn_801884DC((u32) &cam, 0U);
                    } else if (arg2 == 2) {
                        memcpy(&cam, lbl_802FA1F0, 0x40);
                        cam.m = -(((*( f32 *)(u8 *)&(lbl_8038AC88)) * ((*( f32 *)(u8 *)&(lbl_8038AC84)) * -cam.m)) - cam.m);
                        var_f1 = fn_801884DC((u32) &cam, 0U);
                    } else {
                        var_f1 = fn_801884DC((u32) lbl_802FA1F0, 0U);
                    }
                    fn_8016265C(fn_801695A4((u32) var_r31, var_f1));
                    fn_8018898C((s32) lbl_802FA3C0, 0);
                    fn_80188B60((s32) lbl_802FA400, 0);
                    if ((u32) lbl_80386A6C != 0) {
                        fn_8018507C(0, 0, 0);
                    } else {
                        fn_8018507C(1, 3, (s32) (u8) lbl_8038594C);
                    }
                    fn_80189950((s32) (u8) lbl_80385940, (s32) (u8) lbl_80385944, (s32) (u8) lbl_80385948);
                    if ((arg2 == 0) && ((u8) M2C_FIELD(var_r31, u8 *, 0x19) != 0) && (farg0 >= (*( f32 *)(u8 *)&(lbl_8038AC8C))) && (fn_801624D4(var_r31) != 0U)) {
                        if ((s8) M2C_FIELD(M2C_FIELD(var_r31, u8 **, 0x24), u8 *, 0xA) != 0) {
                            if ((u16) M2C_FIELD(var_r31, u16 *, 0x64) != 0) {
                                fn_80182178(9, M2C_FIELD(M2C_FIELD(var_r31, u8 **, 0x24), s32 *, 0x220), (M2C_FIELD(var_r31, u8 *, 0x67) * fn_801656FC(M2C_FIELD(var_r31, u8 *, 0x66) & 0xF) * 2) & 0xFE);
                            }
                            if ((u16) M2C_FIELD(var_r31, u16 *, 0x6C) != 0) {
                                temp_r20 = (M2C_FIELD(var_r31, u8 *, 0x67) * fn_801656FC(M2C_FIELD(var_r31, u8 *, 0x66) & 0xF) * 2) & 0xFE;
                                fn_80182178(0xA, M2C_FIELD(M2C_FIELD(var_r31, u8 **, 0x24), s32 *, 0x220) + (M2C_FIELD(var_r31, u8 *, 0x67) * fn_801656FC(M2C_FIELD(var_r31, u8 *, 0x66) & 0xF)), temp_r20);
                            }
                        } else {
                            if ((u16) M2C_FIELD(var_r31, u16 *, 0x64) != 0) {
                                fn_80182178(9, M2C_FIELD(M2C_FIELD(var_r31, u8 **, 0x24), s32 *, 0x220), (s32) (u8) (M2C_FIELD(var_r31, u8 *, 0x67) * fn_801656FC(M2C_FIELD(var_r31, u8 *, 0x66) & 0xF)));
                            }
                            if ((u16) M2C_FIELD(var_r31, u16 *, 0x6C) != 0) {
                                fn_80182178(0xA, M2C_FIELD(M2C_FIELD(var_r31, u8 **, 0x24), s32 *, 0x228), (s32) (u8) (M2C_FIELD(var_r31, u8 *, 0x6F) * fn_801656FC(M2C_FIELD(var_r31, u8 *, 0x6E) & 0xF)));
                            }
                        }
                        fn_801818A4();
                        rec.t1 = fn_8017528C() - rec.t0;
                        if (((u8) M2C_FIELD(var_r31, u8 *, 0x7F) == 0) || ((u8) M2C_FIELD(var_r31, u8 *, 0x18) != 4)) {
                            M2C_FIELD(var_r31, u8 *, 0x18) = 4U;
                            fn_80181810(M2C_FIELD(var_r31, s32 *, 0x78), 0x1000);
                            fn_801651D0((u32) var_r31, (u32) &b20, 0U, 0U, 0U, 0U);
                            fn_80169C44(var_r31, fn_801EFB1C((*( f32 *)(u8 *)&(lbl_8038AC90)) * (farg0 * M2C_FIELD(var_r31, f32 *, 0x4C))), (s32) &b20, 0, 0);
                            M2C_FIELD(var_r31, u16 *, 0x7C) = fn_80181854();
                            M2C_FIELD(var_r31, u8 *, 0x7F) = 1U;
                            DCFlushRange((u8 *) M2C_FIELD(var_r31, s32 *, 0x78), (s32) M2C_FIELD(var_r31, u16 *, 0x7C));
                        }
                        var_r20_3 = 3;
                        var_r21_2 = 0;
                        var_r22 = 1;
                        rec.p = M2C_FIELD(var_r31, s32 *, 0x78);
                        rec.n = (u32) M2C_FIELD(var_r31, u16 *, 0x7C);
                        rec.a = M2C_FIELD(var_r31, s32 *, 0x58);
                        rec.b = M2C_FIELD(var_r31, u32 *, 0x5C);
                    } else {
                        M2C_FIELD(var_r31, u8 *, 0x7F) = 0U;
                        temp_r8 = M2C_FIELD(var_r31, u8 **, 0x24);
                        var_r21_2 = fn_801651D0((u32) var_r31, (u32) &b20, arg2, (u32) &b16, (u32) M2C_FIELD(temp_r8, s32 *, 0x220), (u32) M2C_FIELD(temp_r8, s32 *, 0x228));
                        if (var_r21_2 != 4) {
                            fn_80169C44(var_r31, fn_801EFB1C((*( f32 *)(u8 *)&(lbl_8038AC90)) * (farg0 * M2C_FIELD(var_r31, f32 *, 0x4C))), (s32) &b20, (s32) var_r21_2, &b16);
                        }
                        fn_801818A4();
                        rec.t1 = fn_8017528C() - rec.t0;
                        rec.p = M2C_FIELD(var_r31, s32 *, 0x58);
                        rec.n = M2C_FIELD(var_r31, u32 *, 0x5C);
                        temp_r3 = fn_80169BE8(preca);
                        rec.b = temp_r3;
                        if (temp_r3 != 0U) {
                            var_r20_3 = 3;
                            var_r22 = 5;
                        } else {
                            var_r20_3 = 2;
                            var_r22 = 1;
                        }
                    }
                    if ((s32) var_r21_2 == 4) {
                        goto blk_done;
                    }
                    if ((s32) var_r21_2 >= 4) {
                        goto block_86;
                    }
                    if ((s32) var_r21_2 >= 2) {
                        goto L_76A14;
                    }
                    goto block_86;
L_76A14:
                    fn_80176A14((u32) &rec, var_r20_3, var_r22, -temp_f31);
                    goto blk_done;
block_86:
                    if ((u32) lbl_80386A6C != 0) {
                        fn_80176990(&rec, (s32) var_r20_3, (s32) var_r22);
                        goto blk_done;
                    }
                    if ((s32) lbl_80386A68 == 1) {
                        goto L_76990;
                    }
                    if ((s32) lbl_80386A68 >= 1) {
                        goto L_6A68ge1;
                    }
                    if ((s32) lbl_80386A68 >= 0) {
                        goto L_A0;
                    }
                    goto blk_done;
L_6A68ge1:
                    if ((s32) lbl_80386A68 >= 3) {
                        goto blk_done;
                    }
                    goto L_230;
L_A0:
                    if ((M2C_FIELD(var_r31, u32 *, 0x10) & 8) == 0) {
                        goto L_C0;
                    }
                    fn_80176990(&rec, (s32) var_r20_3, (s32) var_r22);
                    goto blk_done;
L_C0:
                    if ((fn_801EFB1C((*( f32 *)(u8 *)&(lbl_8038AC90)) * (farg0 * M2C_FIELD(var_r31, f32 *, 0x4C))) < 0xFFU) || ((u8) M2C_FIELD(M2C_FIELD(var_r31, u8 **, 0x20), u8 *, 0x1E) <= 0xFU)) {
                        goto L_EC;
                    }
                    goto L_204;
L_EC:
                    fn_80176A14((u32) &rec, var_r20_3, var_r22, -temp_f31);
                    goto blk_done;
L_204:
                    fn_80176834((u32) &rec, var_r20_3, var_r22, -temp_f31);
                    goto blk_done;
L_76990:
                    fn_80176990(&rec, (s32) var_r20_3, (s32) var_r22);
                    goto blk_done;
L_230:
                    if ((fn_801EFB1C((*( f32 *)(u8 *)&(lbl_8038AC90)) * (farg0 * M2C_FIELD(var_r31, f32 *, 0x4C))) < 0xFFU) || ((u8) M2C_FIELD(M2C_FIELD(var_r31, u8 **, 0x20), u8 *, 0x1E) <= 0xFU)) {
                        goto L_25C;
                    }
                    goto L_270;
L_25C:
                    fn_80176B70(&rec, (s32) var_r20_3, (s32) var_r22);
                    goto blk_done;
L_270:
                    fn_80176834((u32) &rec, var_r20_3, var_r22, (*( f32 *)(u8 *)&(lbl_80386944)));
                    goto blk_done;
blk_done: ;
                }
            }
        }
        if (((u32) lbl_80386A6C == 0) && ((u32) lbl_80386A68 == 2)) {
            fn_80176BF0((*( f32 *)(u8 *)&(lbl_80386944)));
        }
    }
}