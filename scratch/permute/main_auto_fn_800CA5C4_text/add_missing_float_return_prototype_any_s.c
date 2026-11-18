#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80213C04;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_802D3FE0;
extern M2C_UNK lbl_80386170;
extern volatile u32 lbl_80386174;
extern s32 *lbl_80386178;
extern u32 lbl_8038617C;
extern u32 lbl_80386180;
extern s32 lbl_803862B4;
extern const s32 lbl_80389384;
extern const u16 lbl_80389388;
extern const f32 lbl_80389394;
extern const f32 lbl_803893A0;

void fn_800CA5C4(u32 arg0, u32 arg1) {
    u32 var_r29;
    f32 sp2C;
    s32 __attribute__((aligned(16))) sp28;
    u16 sp24;
    s32 sp20;
    u32 sp1C;
    u32 *sp18;
    u8 var_r4_2;
    u32 *sp10;
    u32 spC;
    u32 *sp8;
    f32 temp_f31;
    s32 *temp_r28;
    s32 var_r0;
    s32 var_r0_3;
    u16 temp_r30;
    u32 *var_r3_2;
    u32 *var_r3_4;
    u32 *var_r3_5;
    u32 *var_r3_6;
    u32 *var_r3_8;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_ret;
    u32 var_r0_2;
    s32 sp30;
    u8 var_r3;
    u8 var_r3_3;
    u8 var_r3_7;
    u8 var_r4;
    u32 sp14;
    u8 var_r4_3;
    u8 var_r4_4;
    void *temp_r8;
    u8 var_r4_5;

    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x14D) == 0) {
        if (!(M2C_FIELD(arg0, u8 *, 5) & 0x10)) {
            return;
        }
        sp20 = lbl_80389384;
        sp24 = lbl_80389388;
        temp_r8 = &sp20 + (arg1 * 2);
        temp_f31 = (f32) M2C_FIELD(temp_r8, u8 *, 0) / lbl_80389394;
        sp2C = M2C_FIELD(&lbl_80213C04, f32 *, 4);
        sp28 = M2C_FIELD(&lbl_80213C04, s32 *, 0);
        sp30 = M2C_FIELD(&lbl_80213C04, s32 *, 8);
        sp2C = lbl_803893A0 * (f32) M2C_FIELD(temp_r8, u8 *, 1);
        if (&lbl_80386170 != NULL) {
            M2C_FIELD(&lbl_80386170, u32 *, 0) = 0U;
            M2C_FIELD(&lbl_80386170, s32 *, 4) = -1;
        }
        temp_r28 = lbl_80386178;
        if (temp_r28 != NULL) {
            temp_r30 = M2C_FIELD(&lbl_802D3FE0, u16 *, 0x50A);
            /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r28, -1, 0x400);
            temp_r3 = temp_ret;
            var_r29 = temp_r3;
            if (var_r29 == 0) {
                var_r29 = 0;
            } else {
                fn_800D664C(temp_r3, lbl_803862B4 + (temp_r30 * 4), (u32) (temp_r28 + 0x58), (u32) (temp_r28 + 0x38), 1U, (*( f32 *)(void *)&(temp_ret)));
                if ((u8) M2C_FIELD(var_r29, u8 *, 0x1D6) == 0) {
                    if (var_r29 != 0) {
                        fn_800D65BC(var_r29);
                    }
                    var_r29 = 0;
                }
            }
            if (var_r29 != 0) {
                if (&lbl_80386170 != NULL) {
                    M2C_FIELD(&lbl_80386170, u32 *, 0) = var_r29;
                    if (var_r29 != 0) {
                        var_r0 = M2C_FIELD(var_r29, s32 *, 0);
                    } else {
                        var_r0 = -1;
                    }
                    M2C_FIELD(&lbl_80386170, s32 *, 4) = var_r0;
                }
                fn_800D56C4(var_r29);
                if (arg0 != 0) {
                    var_r0_2 = arg0;
                } else {
                    var_r0_2 = (u32) lbl_80386178;
                }
                M2C_FIELD(var_r29, u32 *, 0x1AC) = var_r0_2;
                temp_r3_2 = M2C_FIELD(var_r29, u32 *, 0x1AC);
                if (temp_r3_2) {
                    var_r0_3 = M2C_FIELD(temp_r3_2, M2C_UNK *, 0);
                } else {
                    var_r0_3 = -1;
                }
                M2C_FIELD(var_r29, s32 *, 0x1B0) = var_r0_3;
                fn_800D637C((void *) var_r29, &sp28);
                fn_800D631C((void *) var_r29, 0, 0);
                fn_800D624C((void *) var_r29, ((s32)0));
                if ((u32) lbl_8038617C != 0U) {
                    M2C_FIELD(var_r29, u8 *, 0x46) = (u8) (M2C_FIELD(var_r29, u8 *, 0x46) | 1);
                }
                if ((u32) lbl_80386180 != 0U) {
                    fn_800D5B34((void *) var_r29, 0);
                }
                fn_800D59A0((void *) var_r29, 1, ((s32)0), ((s32)0));
                M2C_FIELD(var_r29, u16 *, 0x44) = (u16) (M2C_FIELD(var_r29, u16 *, 0x44) | 0x100);
            }
        }
        var_r3 = 0;
        sp18 = (u32 *) M2C_FIELD(&lbl_80386170, u32 *, 0);
        sp1C = lbl_80386174;
        if (((u32) M2C_FIELD(&lbl_80386170, u8 ***, 0) != 0) && ((u32) M2C_FIELD(M2C_FIELD(&lbl_80386170, u32 *, 0), M2C_UNK *, 0) == (u32) lbl_80386174)) {
            var_r3 = 1;
        }
        if (var_r3 != 0) {
            var_r4 = 0;
            if ((sp18 != NULL) && ((u32) *sp18 == sp1C)) {
                var_r4 = 1;
            }
            if (var_r4 != 0) {
                var_r3_2 = sp18;
            } else {
                var_r3_2 = NULL;
            }
            fn_800D6470((s32) var_r3_2, arg0 + 0x80);
        }
        var_r3_3 = 0;
        sp10 = (u32 *) M2C_FIELD(&lbl_80386170, u32 *, 0);
        *((s32 *) &sp14) = lbl_80386174;
        if (((u32) M2C_FIELD(&lbl_80386170, u8 ***, 0) != 0) && ((u32) M2C_FIELD(M2C_FIELD(&lbl_80386170, u32 *, 0), M2C_UNK *, 0) == (u32) lbl_80386174)) {
            var_r3_3 = 1;
        }
        if (var_r3_3 != 0) {
            var_r4_2 = 0;
            if ((sp10 != NULL) && ((u32) *sp10 == sp14)) {
                var_r4_2 = 1;
            }
            if (var_r4_2 != 0) {
                var_r3_4 = sp10;
            } else {
                var_r3_4 = NULL;
            }
            if ((u16) **M2C_FIELD(var_r3_4, u16 ***, 0x38) == 0x2A5) {
                var_r4_3 = 0;
                if ((sp10 != NULL) && ((u32) *sp10 == sp14)) {
                    var_r4_3 = 1;
                }
                if (var_r4_3 != 0) {
                    var_r3_5 = sp10;
                } else {
                    var_r3_5 = NULL;
                }
                if ((s32) M2C_FIELD(var_r3_5, u8 *, 0x1D6) > 0) {
                    var_r4_4 = 0;
                    if ((sp10 != NULL) && ((u32) *sp10 == sp14)) {
                        var_r4_4 = 1;
                    }
                    if (var_r4_4 != 0) {
                        var_r3_6 = sp10;
                    } else {
                        var_r3_6 = NULL;
                    }
                    fn_800D8FC8(M2C_FIELD(var_r3_6, void **, 0x1D8), 0x1FBC, (s32) M2C_FIELD(&lbl_80386170, u32 *, 0));
                }
            }
        }
        if ((u32) lbl_8038617C == 0U) {
            var_r3_7 = 0;
            sp8 = (u32 *) M2C_FIELD(&lbl_80386170, u32 *, 0);
            *((s32 *) &spC) = lbl_80386174;
            if (((u32) M2C_FIELD(&lbl_80386170, u8 ***, 0) != 0) && ((u32) M2C_FIELD(M2C_FIELD(&lbl_80386170, u32 *, 0), M2C_UNK *, 0) == (u32) lbl_80386174)) {
                var_r3_7 = 1;
            }
            if (var_r3_7 != 0) {
                var_r4_5 = 0;
                if ((sp8 != NULL) && ((u32) *sp8 == spC)) {
                    var_r4_5 = 1;
                }
                if (var_r4_5) {
                    var_r3_8 = sp8;
                } else {
                    var_r3_8 = NULL;
                }
                M2C_FIELD(var_r3_8, s16 *, 0x4A) = 4;
            }
        }
    }
}
