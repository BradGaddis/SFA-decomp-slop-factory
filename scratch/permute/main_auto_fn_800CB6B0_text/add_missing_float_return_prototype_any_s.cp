#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8003D1D4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800D56C4(M2C_UNK);
extern "C" M2C_UNK fn_800D5810(void *, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800D59A0(void *, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800D5A64(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800D5B34(void *, M2C_UNK);
extern "C" M2C_UNK fn_800D5B5C(void *, M2C_UNK);
extern "C" M2C_UNK fn_800D5B6C(void *, M2C_UNK);
extern "C" M2C_UNK fn_800D624C(void *, M2C_UNK);
extern "C" M2C_UNK fn_800D631C(void *, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800D637C(void *, void *);
extern "C" M2C_UNK fn_800D65BC(M2C_UNK);
extern "C" M2C_UNK fn_800D664C(M2C_UNK, void *, M2C_UNK, M2C_UNK, M2C_UNK, f32);

__declspec(section ".data") extern M2C_UNK lbl_80213B64;
__declspec(section ".data") extern M2C_UNK lbl_8025AC34;
__declspec(section ".data") extern M2C_UNK lbl_8025AC7C;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_802D2700;
__declspec(section ".data") extern M2C_UNK lbl_802D3FE0;
extern "C" s32 *lbl_80386178;
extern "C" u32 lbl_8038617C;
extern "C" u32 lbl_80386180;
extern "C" u8 lbl_803862B4[];
extern "C" const s32 lbl_80389374;
extern "C" const s32 lbl_80389378;
extern "C" const s32 lbl_8038937C;
extern "C" const s32 lbl_80389380;
extern "C" const f32 lbl_8038938C;
extern "C" const f32 lbl_803893A0;
extern "C" const f32 lbl_803893C8;
extern "C" const f32 lbl_803893CC;
extern "C" const f32 lbl_803893D0;
extern "C" s32 lbl_8038B6B0;

extern "C" void *memcpy(...);
extern "C" void fn_800CB6B0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    M2C_UNK sp78;
    f32 sp74;
    f32 sp70;
    f32 sp6C;
    u32 sp68;
    u32 *sp64;
    u32 sp60;
    u32 *sp5C;
    u32 sp58;
    u32 *sp54;
    u32 sp50;
    u32 *sp4C;
    u32 sp48;
    u32 *sp44;
    u32 sp40;
    u32 *sp3C;
    u32 sp38;
    u32 *sp34;
    u32 sp30;
    u32 *sp2C;
    u32 sp28;
    u32 *sp24;
    u32 sp20;
    u8 var_r4_5;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f0;
    f32 temp_f2;
    f32 temp_f6;
    s16 var_r0;
    s16 var_r30;
    s32 *temp_r24;
    s32 *var_r31;
    s32 *var_r3;
    s32 temp_r3;
    s32 var_r0_6;
    u16 temp_r26;
    u32 *temp_r3_2;
    u32 *temp_r3_3;
    u32 *temp_r3_4;
    u32 *temp_r3_6;
    u32 *temp_r3_8;
    u8 var_r3_7;
    u32 *temp_r5_10;
    u32 *temp_r5_2;
    u32 *temp_r5_3;
    u32 *temp_r5_4;
    u32 *temp_r5_5;
    u32 *temp_r5_6;
    u32 *temp_r5_7;
    u32 *temp_r5_8;
    u32 *temp_r5_9;
    u32 *var_r3_10;
    u32 *var_r3_12;
    u32 *var_r3_14;
    u32 *var_r3_16;
    u32 *var_r3_18;
    u32 *var_r3_20;
    u32 *var_r3_22;
    u32 *var_r3_3;
    u32 *var_r3_5;
    u32 *var_r3_6;
    u32 *var_r3_8;
    u32 *var_r5_2;
    u32 *var_r5_3;
    u32 temp_r3_5;
    u32 temp_r3_7;
    u32 temp_r4;
    u32 temp_r4_10;
    u32 temp_r4_2;
    u32 temp_r4_3;
    u32 temp_r4_4;
    u32 temp_r4_5;
    u32 temp_r4_6;
    u32 temp_r4_7;
    u32 temp_r4_8;
    u32 temp_r4_9;
    u32 temp_ret;
    u32 var_r0_2;
    u32 var_r0_3;
    u32 var_r0_4;
    u32 var_r0_5;
    u32 var_r25;
    u32 var_r7;
    u8 var_r3_11;
    u8 var_r3_13;
    u8 var_r3_15;
    u8 var_r3_17;
    u8 var_r3_19;
    u8 var_r3_21;
    u8 var_r3_2;
    u8 var_r3_4;
    u32 *temp_r5;
    u8 var_r3_9;
    u8 var_r4;
    u8 var_r4_10;
    u8 var_r4_11;
    u8 var_r4_12;
    u8 var_r4_13;
    u8 var_r4_14;
    u8 var_r4_15;
    u8 var_r4_16;
    u8 var_r4_17;
    u8 var_r4_2;
    u8 var_r4_3;
    u8 var_r4_4;
    u32 *sp1C;
    u8 var_r4_6;
    u8 var_r4_7;
    u8 var_r4_8;
    u8 var_r4_9;
    u8 var_r5;

    var_r7 = arg4;
    if (((s32) var_r7 < 0) || ((s32) var_r7 >= 0x14)) {
        var_r7 = 0;
    }
    M2C_STRUCT_COPY((s32) &sp74 + 4, (s32) (&lbl_80213B64 - 4) + 4, 0xA0);
    var_r31 = &sp78 + ((arg7 * 0x50) + (var_r7 * 4));
    sp18 = lbl_80389374;
    var_r30 = *var_r31;
    sp14 = lbl_80389378;
    sp10 = lbl_8038937C;
    spC = lbl_80389380;
    sp8 = lbl_8038B6B0;
    if (farg1 < lbl_803893A0) {

    }
    if (var_r30 < 0x1DD) {
        if (var_r30 != 0x1D0) {

        } else if (farg1 > lbl_803893C8) {
            var_r30 = 0x1BF;
        } else {
            var_r0 = 0x1D0;
            if (arg6 != 0) {
                var_r0 = 0x1D1;
            }
            var_r30 = var_r0;
        }
    } else if (var_r30 < 0x1E1) {
        if (farg1 > lbl_803893C8) {
            var_r31 = &sp8;
            var_r30 = (s16) sp8;
        }
    }
    temp_f6 = M2C_FIELD(arg3, f32 *, 8);
    temp_f2 = M2C_FIELD(arg3, f32 *, 4);
    temp_f0 = M2C_FIELD(arg3, f32 *, 0);
    sp70 = temp_f2;
    sp6C = temp_f0;
    sp74 = temp_f6;
    if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 2) && (var_r30 == 0x1BF)) {
        sp6C = (f32) temp_f0 + lbl_8038938C;
        sp70 = (f32) temp_f2 + lbl_803893CC;
        sp74 = (f32) temp_f6 + lbl_803893CC;
    }
    if ((arg5 != 0) || (farg0 < lbl_803893D0)) {
        if (arg5 != 0) {
            var_r3 = &sp8;
        } else {
            temp_r3 = var_r30 - 0x1D0;
            var_r4 = 1;
            var_r5 = 1;
            if (((u32) ((1 | ~temp_r3) - ((u32) (1 - temp_r3) >> 1U)) >> 0x1FU) == 0) {
                var_r5 = 0;
            }
            if ((var_r5 == 0) && (var_r30 != 0x1BF)) {
                var_r4 = 0;
            }
            if (var_r4 != 0) {
                var_r3 = &sp18;
            } else {
                var_r3 = &sp8;
                if (var_r30 == 0x1FA) {
                    var_r3 = &sp14;
                }
            }
        }
        var_r30 = *var_r3;
        var_r31 = var_r3;
    }
    var_r5_2 = M2C_FIELD(arg1, u32 **, 0);
    var_r4_2 = 0;
    if ((var_r5_2 != NULL) && ((u32) *var_r5_2 == (u32) M2C_FIELD(arg1, u32 *, 4))) {
        var_r4_2 = 1;
    }
    if (var_r4_2 != 0) {
        var_r4_3 = 0;
        if ((var_r5_2 != NULL) && ((u32) *var_r5_2 == (u32) M2C_FIELD(arg1, u32 *, 4))) {
            var_r4_3 = 1;
        }
        if (var_r4_3 != 0) {

        } else {
            var_r5_2 = (u32 *) 0;
        }
        if ((u32) *M2C_FIELD(var_r5_2, u32 **, 0x38) == (u32) M2C_FIELD(lbl_803862B4 + (*((u8 *)&lbl_802D3FE0 + (var_r30 * 2)) * 4), M2C_UNK *, 0)) {
            temp_r5 = M2C_FIELD(arg1, u32 **, 0);
            var_r3_2 = 0;
            temp_r4 = M2C_FIELD(arg1, u32 *, 4);
            sp64 = temp_r5;
            sp68 = temp_r4;
            if ((temp_r5 != NULL) && ((u32) *temp_r5 == temp_r4)) {
                var_r3_2 = 1;
            }
            if (var_r3_2 != 0) {
                var_r4_4 = 0;
                if ((sp64 != NULL) && ((u32) *sp64 == sp68)) {
                    var_r4_4 = 1;
                }
                if (var_r4_4 != 0) {
                    var_r3_3 = sp64;
                } else {
                    var_r3_3 = (u32 *) 0;
                }
                fn_800D624C((void *)((void *)(M2C_UNK)(var_r3_3)),(s32) var_r4_4);
            }
            temp_r5_2 = M2C_FIELD(arg1, u32 **, 0);
            var_r3_4 = 0;
            temp_r4_2 = M2C_FIELD(arg1, u32 *, 4);
            sp5C = temp_r5_2;
            sp60 = temp_r4_2;
            if ((temp_r5_2 != NULL) && ((u32) *temp_r5_2 == temp_r4_2)) {
                var_r3_4 = 1;
            }
            if (var_r3_4 != 0) {
                if (&sp6C != NULL) {
                    var_r4_5 = 0;
                    if ((sp5C != NULL) && ((u32) *sp5C == sp60)) {
                        var_r4_5 = 1;
                    }
                    if (var_r4_5 != 0) {
                        var_r3_5 = sp5C;
                    } else {
                        var_r3_5 = (u32 *) 0;
                    }
                    fn_800D637C((void *)((void *)(M2C_UNK)(var_r3_5)),(void *)(&sp6C));
                } else {
                    var_r4_6 = 0;
                    if ((sp5C != NULL) && ((u32) *sp5C == sp60)) {
                        var_r4_6 = 1;
                    }
                    if (var_r4_6 != 0) {
                        var_r3_6 = sp5C;
                    } else {
                        var_r3_6 = (u32 *) 0;
                    }
                    fn_800D637C((void *)((void *)(M2C_UNK)(var_r3_6)),(void *)(&lbl_802D2700));
                }
            }
            temp_r5_3 = M2C_FIELD(arg1, u32 **, 0);
            var_r3_7 = 0;
            temp_r4_3 = M2C_FIELD(arg1, u32 *, 4);
            sp54 = temp_r5_3;
            sp58 = temp_r4_3;
            if ((temp_r5_3 != NULL) && ((u32) *temp_r5_3 == temp_r4_3)) {
                var_r3_7 = 1;
            }
            if (var_r3_7 != 0) {
                var_r4_7 = 0;
                if ((sp54 != NULL) && ((u32) *sp54 == sp58)) {
                    var_r4_7 = 1;
                }
                if (var_r4_7 != 0) {
                    var_r3_8 = sp54;
                } else {
                    var_r3_8 = (u32 *) 0;
                }
                fn_800D5B5C((void *)((void *)(M2C_UNK)(var_r3_8)),(s32) var_r4_7);
            }
        } else {
            temp_r5_4 = M2C_FIELD(arg1, u32 **, 0);
            var_r3_9 = 0;
            temp_r4_4 = M2C_FIELD(arg1, u32 *, 4);
            sp4C = temp_r5_4;
            *((s32 *) &sp50) = temp_r4_4;
            if ((temp_r5_4 != NULL) && ((u32) *temp_r5_4 == temp_r4_4)) {
                var_r3_9 = 1;
            }
            if (var_r3_9 != 0) {
                var_r4_8 = 0;
                if ((sp4C != NULL) && ((u32) *sp4C == sp50)) {
                    var_r4_8 = 1;
                }
                if (var_r4_8 != 0) {
                    var_r3_10 = sp4C;
                } else {
                    var_r3_10 = (u32 *) 0;
                }
                fn_800D59A0((void *)((void *)(M2C_UNK)(var_r3_10)),0,(s32) temp_r5_4,(s32) arg3);
            }
            M2C_FIELD(arg1, u32 **, 0) = (unsigned int *) (NULL);
            temp_r3_2 = M2C_FIELD(arg1, u32 **, 0);
            if (temp_r3_2 != NULL) {
                var_r0_2 = *temp_r3_2;
            } else {
                var_r0_2 = -1U;
            }
            M2C_FIELD(arg1, u32 *, 4) = var_r0_2;
        }
    }
    temp_r3_3 = M2C_FIELD(arg1, u32 **, 0);
    var_r4_9 = 0;
    if ((temp_r3_3 != NULL) && ((u32) *temp_r3_3 == (u32) M2C_FIELD(arg1, u32 *, 4))) {
        var_r4_9 = 1;
    }
    if ((var_r4_9 == 0) && (var_r30 != 0)) {
        if (arg1 != 0) {
            M2C_FIELD(arg1, u32 **, 0) = (unsigned int *) (NULL);
            temp_r3_4 = M2C_FIELD(arg1, u32 **, 0);
            if (temp_r3_4 != NULL) {
                var_r0_3 = *temp_r3_4;
            } else {
                var_r0_3 = -1U;
            }
            M2C_FIELD(arg1, u32 *, 4) = var_r0_3;
        }
        temp_r24 = lbl_80386178;
        if (temp_r24 != NULL) {
            temp_r26 = *((u8 *)&lbl_802D3FE0 + (var_r30 * 2));
            /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r24, -1, 0x400);
            temp_r3_5 = temp_ret;
            var_r25 = temp_r3_5;
            if (var_r25 == 0) {
                var_r25 = 0;
            } else {
                fn_800D664C(temp_r3_5,(void *)(lbl_803862B4 + (temp_r26 * 4)),(u32) (temp_r24 + 0x58),(u32) (temp_r24 + 0x38),1U,M2C_BITWISE(f32, temp_ret));
                if ((u8) M2C_FIELD(var_r25, u8 *, 0x1D6) == 0) {
                    if (var_r25 != 0) {
                        fn_800D65BC(var_r25);
                    }
                    var_r25 = 0;
                }
            }
            if (var_r25 != 0) {
                if (arg1 != 0) {
                    M2C_FIELD(arg1, u32 **, 0) = (u32 *) var_r25;
                    temp_r3_6 = M2C_FIELD(arg1, u32 **, 0);
                    if (temp_r3_6 != NULL) {
                        var_r0_4 = *temp_r3_6;
                    } else {
                        var_r0_4 = -1U;
                    }
                    M2C_FIELD(arg1, u32 *, 4) = var_r0_4;
                }
                fn_800D56C4(var_r25);
                if (arg2 != 0) {
                    var_r0_5 = arg2;
                } else {
                    var_r0_5 = (u32) lbl_80386178;
                }
                M2C_FIELD(var_r25, u32 *, 0x1AC) = var_r0_5;
                temp_r3_7 = M2C_FIELD(var_r25, u32 *, 0x1AC);
                if (temp_r3_7 != 0) {
                    var_r0_6 = M2C_FIELD(temp_r3_7, M2C_UNK *, 0);
                } else {
                    var_r0_6 = -1;
                }
                M2C_FIELD(var_r25, s32 *, 0x1B0) = var_r0_6;
                fn_800D637C((void *)((void *) var_r25),(void *)(&sp6C));
                fn_800D631C((void *)((void *) var_r25),0,0);
                fn_800D624C((void *)((void *) var_r25),((s32)0));
                if ((u32) lbl_8038617C != 0U) {
                    M2C_FIELD(var_r25, u8 *, 0x46) = (u8) (M2C_FIELD(var_r25, u8 *, 0x46) | 1);
                }
                if ((u32) lbl_80386180 != 0U) {
                    fn_800D5B34((void *)((void *) var_r25),0);
                }
                fn_800D59A0((void *)((void *) var_r25),1,((s32)0),((s32)0));
                M2C_FIELD(var_r25, u16 *, 0x44) = (u16) (M2C_FIELD(var_r25, u16 *, 0x44) | 0x100);
            }
        }
        temp_r3_8 = M2C_FIELD(arg1, u32 **, 0);
        var_r4_10 = 0;
        if ((temp_r3_8 != NULL) && ((u32) *temp_r3_8 == (u32) M2C_FIELD(arg1, u32 *, 4))) {
            var_r4_10 = 1;
        }
        if (var_r4_10 != 0) {
            temp_r5_5 = M2C_FIELD(arg1, u32 **, 0);
            var_r3_11 = 0;
            temp_r4_5 = M2C_FIELD(arg1, u32 *, 4);
            sp44 = temp_r5_5;
            sp48 = temp_r4_5;
            if ((temp_r5_5 != NULL) && ((u32) *temp_r5_5 == temp_r4_5)) {
                var_r3_11 = 1;
            }
            if (var_r3_11 != 0) {
                var_r4_11 = 0;
                if ((sp44 != NULL) && ((u32) *sp44 == sp48)) {
                    var_r4_11 = 1;
                }
                if (var_r4_11 != 0) {
                    var_r3_12 = sp44;
                } else {
                    var_r3_12 = (u32 *) 0;
                }
                fn_800D5B5C((void *)((void *)(M2C_UNK)(var_r3_12)),(s32) var_r4_11);
            }
            temp_r5_6 = M2C_FIELD(arg1, u32 **, 0);
            var_r3_13 = 0;
            temp_r4_6 = M2C_FIELD(arg1, u32 *, 4);
            sp3C = temp_r5_6;
            sp40 = temp_r4_6;
            if ((temp_r5_6 != NULL) && ((u32) *temp_r5_6 == temp_r4_6)) {
                var_r3_13 = 1;
            }
            if (var_r3_13 != 0) {
                var_r4_12 = 0;
                if ((sp3C != NULL) && ((u32) *sp3C == sp40)) {
                    var_r4_12 = 1;
                }
                if (var_r4_12 != 0) {
                    var_r3_14 = sp3C;
                } else {
                    var_r3_14 = (u32 *) 0;
                }
                M2C_FIELD(var_r3_14, u16 *, 0x44) = (u16) (M2C_FIELD(var_r3_14, u16 *, 0x44) | 8);
            }
            temp_r5_7 = M2C_FIELD(arg1, u32 **, 0);
            var_r3_15 = 0;
            temp_r4_7 = M2C_FIELD(arg1, u32 *, 4);
            sp34 = temp_r5_7;
            sp38 = temp_r4_7;
            if ((temp_r5_7 != NULL) && ((u32) *temp_r5_7 == temp_r4_7)) {
                var_r3_15 = 1;
            }
            if (var_r3_15 != 0) {
                var_r4_13 = 0;
                if ((sp34 != NULL) && ((u32) *sp34 == sp38)) {
                    var_r4_13 = 1;
                }
                if (var_r4_13 != 0) {
                    var_r3_16 = sp34;
                } else {
                    var_r3_16 = (u32 *) 0;
                }
                fn_800D5810((void *)((void *)(M2C_UNK)(var_r3_16)),-1,(s32) temp_r5_7);
            }
            temp_r5_8 = M2C_FIELD(arg1, u32 **, 0);
            var_r3_17 = 0;
            temp_r4_8 = M2C_FIELD(arg1, u32 *, 4);
            sp2C = temp_r5_8;
            sp30 = temp_r4_8;
            if ((temp_r5_8 != NULL) && ((u32) *temp_r5_8 == temp_r4_8)) {
                var_r3_17 = 1;
            }
            if (var_r3_17 != 0) {
                var_r4_14 = 0;
                if ((sp2C != NULL) && ((u32) *sp2C == sp30)) {
                    var_r4_14 = 1;
                }
                if (var_r4_14 != 0) {
                    var_r3_18 = sp2C;
                } else {
                    var_r3_18 = (u32 *) 0;
                }
                fn_800D5B6C((void *)((void *)(M2C_UNK)(var_r3_18)),(s32) var_r4_14);
            }
            if ((u32) lbl_8038617C == 0U) {
                temp_r5_9 = M2C_FIELD(arg1, u32 **, 0);
                var_r3_19 = 0;
                temp_r4_9 = M2C_FIELD(arg1, u32 *, 4);
                sp24 = temp_r5_9;
                sp28 = temp_r4_9;
                if ((temp_r5_9 != NULL) && ((u32) *temp_r5_9 == temp_r4_9)) {
                    var_r3_19 = 1;
                }
                if (var_r3_19 != 0) {
                    var_r4_15 = 0;
                    if ((sp24 != NULL) && ((u32) *sp24 == sp28)) {
                        var_r4_15 = 1;
                    }
                    if (var_r4_15 != 0) {
                        var_r3_20 = sp24;
                    } else {
                        var_r3_20 = (u32 *) 0;
                    }
                    M2C_FIELD(var_r3_20, s16 *, 0x4A) = 4;
                }
            }
            if ((var_r30 == 0x1D1) || (var_r30 == 0x1BF)) {
                var_r5_3 = M2C_FIELD(arg1, u32 **, 0);
                var_r4_16 = 0;
                if ((var_r5_3 != NULL) && ((u32) *var_r5_3 == (u32) M2C_FIELD(arg1, u32 *, 4))) {
                    var_r4_16 = 1;
                }
                if (var_r4_16 != 0) {

                } else {
                    var_r5_3 = (u32 *) 0;
                }
                M2C_FIELD(var_r5_3, u8 *, 0x47) = (u8) (M2C_FIELD(var_r5_3, u8 *, 0x47) | 0x20);
            }
            if ((var_r31 == &sp10) || (var_r31 == &spC)) {
                temp_r5_10 = M2C_FIELD(arg1, u32 **, 0);
                var_r3_21 = 0;
                temp_r4_10 = M2C_FIELD(arg1, u32 *, 4);
                sp1C = temp_r5_10;
                sp20 = temp_r4_10;
                if ((temp_r5_10 != NULL) && ((u32) *temp_r5_10 == temp_r4_10)) {
                    var_r3_21 = 1;
                }
                if (var_r3_21 != 0) {
                    var_r4_17 = 0;
                    if ((sp1C != NULL) && ((u32) *sp1C == sp20)) {
                        var_r4_17 = 1;
                    }
                    if (var_r4_17 != 0) {
                        var_r3_22 = sp1C;
                    } else {
                        var_r3_22 = (u32 *) 0;
                    }
                    fn_800D5A64((s32) var_r3_22, 6, (s32) &lbl_8025AC34, (s32) &lbl_8025AC7C, 0, 0, 0, 0);
                }
            }
        }
    }
    M2C_FIELD(arg0, u32 **, 0) = (u32 *) M2C_FIELD(arg1, u32 **, 0);
    M2C_FIELD(arg0, u32 *, 4) = (u32) M2C_FIELD(arg1, u32 *, 4);
}
