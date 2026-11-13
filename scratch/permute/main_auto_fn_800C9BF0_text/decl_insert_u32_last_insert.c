#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80213C10;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_802D27E0;
__declspec(section ".data") extern M2C_UNK lbl_802D3FE0;
extern M2C_UNK lbl_80386170;
extern u32 lbl_80386174;
extern s32 *lbl_80386178;
extern u32 lbl_8038617C;
extern u32 lbl_80386180;
extern u8 lbl_80386195;
extern s32 lbl_803862B4;
extern const f32 lbl_80389394;

extern void *memcpy(...);
    extern M2C_UNK fn_800CA318;
u32 fn_800C9BF0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, f32 farg0) {
    M2C_UNK sp38;
    u32 sp34;
    u32 *sp30;
    u32 sp2C;
    u32 *sp28;
    u32 sp24;
    u32 *sp20;
    u32 sp1C;
    u32 *sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    M2C_UNK *var_r29;
    M2C_UNK *var_r3;
    f32 temp_f29;
    f32 temp_f31;
    s32 *temp_r22;
    s32 *temp_r22_2;
    s32 *temp_r3_4;
    s32 var_r0_4;
    s32 var_r0_5;
    s32 var_r0_7;
    s32 var_r22;
    s32 var_r3_3;
    u16 temp_r21;
    u16 temp_r21_2;
    u16 temp_r4_2;
    u32 *temp_r3;
    u32 *temp_r3_3;
    u32 *var_r3_2;
    u32 *var_r3_4;
    u32 *var_r3_6;
    u32 *var_r3_8;
    u32 *var_r3_9;
    u32 temp_r3_2;
    u32 temp_r3_5;
    u32 temp_r3_6;
    u32 temp_r5_2;
    u32 temp_r5_4;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 var_r0;
    u32 var_r0_2;
    u32 var_r0_3;
    u32 var_r0_6;
    u32 var_r23;
    u32 var_r23_2;
    u32 var_r3_5;
    u32 var_r4;
    u8 var_r3_7;
    u8 var_r4_2;
    u8 var_r4_3;
    u8 var_r4_4;
    u8 var_r5;
    u8 var_r5_2;
    u8 var_r5_3;
    u8 var_r5_4;
    u8 var_r5_5;
    void *temp_r24;
    void *temp_r24_2;
    u8 *temp_r4;
    void *temp_r5;
    void *temp_r5_3;
    u32 b0;

    if ((s8) lbl_80386195 == 0) {
        fn_801EF254((u32) &lbl_802D27E0, (u32) fn_800CA318, 0U, 8U, 3U);
        lbl_80386195 = 1;
    }
    temp_r4 = (unsigned char *) (&lbl_80213C10 - 4);
    M2C_STRUCT_COPY((s32) &sp34 + 4, (s32) temp_r4 + 4, 0x50);
    var_r3 = &sp38;
    var_r29 = NULL;
    var_r4 = 0U;
    M2C_FIELD((&sp34 + 0x50), s32 *, 4) = (s32) M2C_FIELD((temp_r4 + 0x50), s32 *, 4);
loop_6:
    if ((var_r4 < 7U) && (var_r29 == NULL)) {
        if ((s32) arg1 == (s32) M2C_FIELD(var_r3, u16 *, 4)) {
            var_r29 = var_r3;
        }
        var_r3 += 0xC;
        var_r4 += 1;
        goto loop_6;
    }
    if (var_r29 != NULL) {
        var_r22 = 1;
        temp_f31 = lbl_80389394;
loop_62:
        temp_r5 = M2C_FIELD(var_r29, void **, 0);
        var_r4_2 = 0;
        var_r3_2 = M2C_FIELD(temp_r5, u32 **, 0);
        temp_r5_2 = M2C_FIELD(temp_r5, u32 *, 4);
        sp28 = var_r3_2;
        sp2C = temp_r5_2;
        sp14 = M2C_FIELD(arg5, M2C_UNK *, 0);
        if ((var_r3_2 != NULL) && ((u32) *var_r3_2 == temp_r5_2)) {
            var_r4_2 = 1;
        }
        if (var_r4_2 == 0) {
            var_r3_3 = -1;
        } else {
            var_r5 = 0;
            spC = sp14;
            if ((var_r3_2 != NULL) && ((u32) *var_r3_2 == sp2C)) {
                var_r5 = 1;
            }
            if (var_r5 != 0) {

            } else {
                var_r3_2 = NULL;
            }
            var_r3_3 = fn_800D3944(var_r3_2, (s32) arg2, (s32) arg3, (s32) arg4, &spC);
        }
        var_r3 = (M2C_UNK *) CLZ(-1 - var_r3_3);
        var_r0 = (u32) var_r3 >> 5U;
        if ((u8) ((u32) var_r3 >> 5U) != 0) {
            var_r0 = var_r22 != 0;
        }
        if ((u8) var_r0 != 0) {
            temp_r24 = M2C_FIELD(var_r29, void **, 0);
            temp_f29 = (f32) M2C_FIELD(var_r29, u8 *, 0xA) / temp_f31;
            if (temp_r24 != NULL) {
                M2C_FIELD(temp_r24, u32 **, 0) = NULL;
                temp_r3 = M2C_FIELD(temp_r24, u32 **, 0);
                if (temp_r3 != NULL) {
                    var_r0_2 = *temp_r3;
                } else {
                    var_r0_2 = -1U;
                }
                M2C_FIELD(temp_r24, u32 *, 4) = var_r0_2;
            }
            temp_r22 = lbl_80386178;
            if (temp_r22 != NULL) {
                temp_r21 = *((u8 *)&lbl_802D3FE0 + (M2C_FIELD(var_r29, u16 *, 6) * 2));
                temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r22, -1, 0x400);
                temp_r3_2 = temp_ret;
                var_r23 = temp_r3_2;
                if (var_r23 == 0) {
                    var_r23 = 0;
                } else {
                    fn_800D664C(temp_r3_2, lbl_803862B4 + (temp_r21 * 4), (u32) (temp_r22 + 0x58), (u32) (temp_r22 + 0x38), 1U, M2C_BITWISE(f32, temp_ret));
                    if ((u8) M2C_FIELD(var_r23, u8 *, 0x1D6) == 0) {
                        if (var_r23 != 0) {
                            fn_800D65BC(var_r23);
                        }
                        var_r23 = 0;
                    }
                }
                if (var_r23 != 0) {
                    if (temp_r24 != NULL) {
                        M2C_FIELD(temp_r24, u32 **, 0) = (u32 *) var_r23;
                        temp_r3_3 = M2C_FIELD(temp_r24, u32 **, 0);
                        if (temp_r3_3 != NULL) {
                            var_r0_3 = *temp_r3_3;
                        } else {
                            var_r0_3 = -1U;
                        }
                        M2C_FIELD(temp_r24, u32 *, 4) = var_r0_3;
                    }
                    fn_800D56C4(var_r23);
                    M2C_FIELD(var_r23, s32 **, 0x1AC) = (s32 *) lbl_80386178;
                    temp_r3_4 = M2C_FIELD(var_r23, s32 **, 0x1AC);
                    if (temp_r3_4 != NULL) {
                        var_r0_4 = *temp_r3_4;
                    } else {
                        var_r0_4 = -1;
                    }
                    M2C_FIELD(var_r23, s32 *, 0x1B0) = var_r0_4;
                    fn_800D637C((void *) var_r23, NULL);
                    fn_800D631C((void *) var_r23, 0, 0);
                    fn_800D624C((void *) var_r23, ((s32)0));
                    if ((u32) lbl_8038617C != 0U) {
                        M2C_FIELD(var_r23, u8 *, 0x46) = (u8) (M2C_FIELD(var_r23, u8 *, 0x46) | 1);
                    }
                    if ((u32) lbl_80386180 != 0U) {
                        fn_800D5B34((void *) var_r23, 0);
                    }
                    fn_800D59A0((void *) var_r23, 1, ((s32)0), ((s32)0));
                    M2C_FIELD(var_r23, u16 *, 0x44) = (u16) (M2C_FIELD(var_r23, u16 *, 0x44) | 0x100);
                }
            }
            temp_r5_3 = M2C_FIELD(var_r29, void **, 0);
            var_r4_3 = 0;
            var_r3_4 = M2C_FIELD(temp_r5_3, u32 **, 0);
            temp_r5_4 = M2C_FIELD(temp_r5_3, u32 *, 4);
            sp30 = var_r3_4;
            sp34 = temp_r5_4;
            if ((var_r3_4 != NULL) && ((u32) *var_r3_4 == temp_r5_4)) {
                var_r4_3 = 1;
            }
            if (var_r4_3 != 0) {
                var_r5_2 = 0;
                if ((var_r3_4 != NULL) && ((u32) *var_r3_4 == sp34)) {
                    var_r5_2 = 1;
                }
                if (var_r5_2 != 0) {

                } else {
                    var_r3_4 = NULL;
                }
                var_r3_5 = fn_800D3B44(var_r3_4, 0x3F00);
            } else {
                var_r3_5 = 0;
            }
            if ((s32) !var_r3_5) {
                temp_r24_2 = M2C_FIELD(var_r29, void **, 0);
                var_r5_3 = 0;
                var_r3_6 = M2C_FIELD(temp_r24_2, u32 **, 0);
                if ((var_r3_6 != NULL) && ((u32) *var_r3_6 == (u32) M2C_FIELD(temp_r24_2, u32 *, 4))) {
                    var_r5_3 = 1;
                }
                if (var_r5_3 != 0) {
                    var_r5_4 = 0;
                    if ((var_r3_6 != NULL) && ((u32) *var_r3_6 == (u32) M2C_FIELD(temp_r24_2, u32 *, 4))) {
                        var_r5_4 = 1;
                    }
                    if (var_r5_4 != 0) {

                    } else {
                        var_r3_6 = NULL;
                    }
                    fn_800D65BC((u32) var_r3_6);
                }
                M2C_FIELD(temp_r24_2, u32 **, 0) = NULL;
            }
            var_r22 = 0;
            goto loop_62;
        }
        temp_r4_2 = M2C_FIELD(var_r29, u16 *, 8);
        if (temp_r4_2 != 0) {
            if (&lbl_80386170 != NULL) {
                M2C_FIELD(&lbl_80386170, u32 *, 0) = 0U;
                M2C_FIELD(&lbl_80386170, s32 *, 4) = -1;
            }
            temp_r22_2 = lbl_80386178;
            if (temp_r22_2 != NULL) {
                temp_r21_2 = *((u8 *)&lbl_802D3FE0 + (temp_r4_2 * 2));
                temp_ret_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r22_2, -1, 0x400);
                temp_r3_5 = temp_ret_2;
                var_r23_2 = temp_r3_5;
                if (var_r23_2 == 0) {
                    var_r23_2 = 0;
                } else {
                    fn_800D664C(temp_r3_5, lbl_803862B4 + (temp_r21_2 * 4), (u32) (temp_r22_2 + 0x58), (u32) (temp_r22_2 + 0x38), 1U, M2C_BITWISE(f32, temp_ret_2));
                    if ((u8) M2C_FIELD(var_r23_2, u8 *, 0x1D6) == 0) {
                        if (var_r23_2 != 0) {
                            fn_800D65BC(var_r23_2);
                        }
                        var_r23_2 = 0;
                    }
                }
                if (var_r23_2 != 0) {
                    if (&lbl_80386170 != NULL) {
                        M2C_FIELD(&lbl_80386170, u32 *, 0) = var_r23_2;
                        if (var_r23_2 != 0) {
                            var_r0_5 = M2C_FIELD(var_r23_2, s32 *, 0);
                        } else {
                            var_r0_5 = -1;
                        }
                        M2C_FIELD(&lbl_80386170, s32 *, 4) = var_r0_5;
                    }
                    fn_800D56C4(var_r23_2);
                    if (arg0 != 0) {
                        var_r0_6 = arg0;
                    } else {
                        var_r0_6 = (u32) lbl_80386178;
                    }
                    M2C_FIELD(var_r23_2, u32 *, 0x1AC) = var_r0_6;
                    temp_r3_6 = M2C_FIELD(var_r23_2, u32 *, 0x1AC);
                    if (temp_r3_6 != 0) {
                        var_r0_7 = M2C_FIELD(temp_r3_6, M2C_UNK *, 0);
                    } else {
                        var_r0_7 = -1;
                    }
                    M2C_FIELD(var_r23_2, s32 *, 0x1B0) = var_r0_7;
                    fn_800D637C((void *) var_r23_2, (void *) arg2);
                    fn_800D631C((void *) var_r23_2, (s32) arg3, 0);
                    fn_800D624C((void *) var_r23_2, ((s32)0));
                    if ((u32) lbl_8038617C != 0U) {
                        M2C_FIELD(var_r23_2, u8 *, 0x46) = (u8) (M2C_FIELD(var_r23_2, u8 *, 0x46) | 1);
                    }
                    if ((u32) lbl_80386180 != 0U) {
                        fn_800D5B34((void *) var_r23_2, 0);
                    }
                    fn_800D59A0((void *) var_r23_2, 1, ((s32)0), ((s32)0));
                    M2C_FIELD(var_r23_2, u16 *, 0x44) = (u16) (M2C_FIELD(var_r23_2, u16 *, 0x44) | 0x100);
                }
            }
            var_r3_7 = 0;
            sp20 = (u32 *) M2C_FIELD(&lbl_80386170, u32 *, 0);
            sp24 = lbl_80386174;
            if (((u32) M2C_FIELD(&lbl_80386170, u8 ***, 0) != 0) && ((u32) *M2C_FIELD(&lbl_80386170, u8 ***, 0) == (u32) lbl_80386174)) {
                var_r3_7 = 1;
            }
            if (var_r3_7 != 0) {
                var_r4_4 = 0;
                if ((sp20 != NULL) && ((u32) *sp20 == sp24)) {
                    var_r4_4 = 1;
                }
                if (var_r4_4 != 0) {
                    var_r3_8 = sp20;
                } else {
                    var_r3_8 = NULL;
                }
                fn_800D6560(var_r3_8, (void *) arg4);
            }
            var_r3 = NULL;
            sp10 = M2C_FIELD(arg5, M2C_UNK *, 0);
            sp18 = (u32 *) M2C_FIELD(&lbl_80386170, u32 *, 0);
            sp1C = lbl_80386174;
            if (((u32) M2C_FIELD(&lbl_80386170, u8 ***, 0) != 0) && ((u32) *M2C_FIELD(&lbl_80386170, u8 ***, 0) == (u32) lbl_80386174)) {
                var_r3 = (M2C_UNK *)1U;
            }
            if ((u8) var_r3 != 0) {
                var_r5_5 = 0;
                sp8 = sp10;
                if ((sp18 != NULL) && ((u32) *sp18 == sp1C)) {
                    var_r5_5 = 1;
                }
                if (var_r5_5 != 0) {
                    var_r3_9 = sp18;
                } else {
                    var_r3_9 = NULL;
                }
                var_r3 = (int *) (fn_800D5908((u32) var_r3_9, (u32) &sp8, -1U));
            }
        }
    }
    return (u32) var_r3;
}
