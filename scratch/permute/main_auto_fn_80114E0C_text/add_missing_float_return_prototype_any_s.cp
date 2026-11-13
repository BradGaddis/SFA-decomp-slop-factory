#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8001DC88(M2C_UNK);
extern "C" M2C_UNK fn_8003CE84(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8003CFD0(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80106FBC(void *);
extern "C" M2C_UNK fn_8010E1E4(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80115634(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015E8DC(void *, void *, M2C_UNK);
extern "C" M2C_UNK fn_8015E904(void *, void *);

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern "C" void *lbl_80386424;
extern "C" s32 lbl_80386428;
extern "C" const f32 lbl_8038A570;

extern "C" u32 fn_80114E0C(u32 arg0, void *arg_sp0, u8 arg_sp10, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp84, s32 arg_sp8C, f32 arg_sp90) {
    s16 temp_r0_2;
    s16 temp_r0_5;
    s16 temp_r0_6;
    s16 temp_r3_4;
    s32 var_r29;
    s32 var_r30_2;
    s32 var_r31;
    u16 temp_r0_4;
    u16 temp_r4_2;
    u32 *temp_r4;
    u32 temp_r28;
    u32 var_r27_2;
    u32 var_r3;
    u8 temp_r0;
    u8 temp_r0_3;
    u8 temp_r3_5;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r4_3;
    void *temp_r4_4;
    void *temp_r4_5;
    u8 *var_r27;
    u8 *var_r30;

    u8 *sp;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    var_r3 = arg0;
    *(sp + (-0xE0 - ((s32) sp & ~0xFFFFFFF0))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    temp_r28 = var_r3;
    var_r27 = (unsigned char *) (lbl_80386424);
    if ((temp_r28 != 0) && (var_r27 != NULL)) {
        if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 0x100) {
            return (u32) &lbl_802A2B60;
        }
        fn_80106FBC(&arg_sp20);
        temp_r3 = (void *) (temp_r28 + 0x2B0);
        M2C_FIELD(temp_r28, f32 *, 0x2B0) = (f32) (arg_sp20 - M2C_FIELD(temp_r28, f32 *, 0x2A0));
        M2C_FIELD(temp_r28, f32 *, 0x2B4) = (f32) (arg_sp24 - M2C_FIELD(temp_r28, f32 *, 0x2A4));
        M2C_FIELD(temp_r28, f32 *, 0x2B8) = (f32) (arg_sp28 - M2C_FIELD(temp_r28, f32 *, 0x2A8));
        fn_8015E904( (void *)(M2C_UNK)(temp_r3) , (void *)(M2C_UNK)(temp_r3) );
        temp_r3_2 = (void *) (temp_r28 + 0x2B0);
        fn_8015E8DC( (void *)(M2C_UNK)(temp_r3_2) , (void *)(M2C_UNK)(temp_r3_2) , ((s32)0));
        M2C_FIELD(temp_r28, f32 *, 0x2A0) = arg_sp20;
        M2C_FIELD(temp_r28, f32 *, 0x2A4) = arg_sp24;
        M2C_FIELD(temp_r28, f32 *, 0x2A8) = arg_sp28;
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) == 0x15) {
            ((s32)0);
            if (((f32) arg_sp8C + arg_sp90) == lbl_8038A570) {
                var_r30 = (unsigned char *) (lbl_80386424);
                var_r31 = 0;
loop_13:
                if (var_r31 < (s32) lbl_80386428) {
                    if (M2C_FIELD(var_r30, u16 *, 0) & 0x8000) {
                        temp_r4 = M2C_FIELD(var_r30, u32 **, 4);
                        if (temp_r4 != NULL) {
                            if ((u32) *temp_r4 == (u32) M2C_FIELD(var_r30, u32 *, 8)) {
                                fn_8003CE84((u32) &lbl_802B2900, (u32) temp_r4);
                                fn_8003CFD0((u32) &lbl_802B2900, (M2C_UNK)((u32) M2C_FIELD(var_r30, u32 **, 4)) );
                            }
                            M2C_FIELD(var_r30, u16 *, 0) = (u16) (M2C_FIELD(var_r30, u16 *, 0) | 0x2000);
                        }
                    }
                    var_r31 += 1;
                    var_r30 += 0x40;
                    goto loop_13;
                }
            }
        }
        var_r3 = 0;
        var_r30_2 = 0;
        M2C_FIELD(temp_r28, s16 *, 0x3A) = 0;
        M2C_FIELD(temp_r28, s16 *, 0x38) = 0;
        arg_sp10 = 0U;
        M2C_FIELD(temp_r28, s16 *, 0x4A) = (s16) (s8) M2C_FIELD(temp_r28, u8 *, 0x4C);
        M2C_FIELD(temp_r28, u8 *, 0x4C) = 0U;
        M2C_FIELD(temp_r28, u8 *, 0x290) = (u8) M2C_FIELD(temp_r28, u8 *, 0x4D);
        M2C_FIELD(temp_r28, u8 *, 0x4D) = 0U;
loop_61:
        if (var_r30_2 < (s32) lbl_80386428) {
            if ((M2C_FIELD(var_r27, u16 *, 0) & 0x8000) && ((M2C_FIELD(temp_r28, s16 *, 0x38) = (s16) (M2C_FIELD(temp_r28, s16 *, 0x38) + 1), var_r3 = (u32) M2C_FIELD(var_r27, s16 *, 0xE), (((s16) var_r3 == 0) != 0)) || ((s32) var_r3 == (s16) M2C_FIELD(temp_r28, s16 *, 0x3C)))) {
                temp_r4_2 = M2C_FIELD(var_r27, u16 *, 0);
                if (!(temp_r4_2 & 0x2000)) {
                    if (temp_r4_2 & 0x4000) {
                        if ((u32) M2C_FIELD(M2C_FIELD(var_r27, void **, 4), u32 *, 0) != (u32) M2C_FIELD(var_r27, u32 *, 8)) {
                            var_r3 = 0;
                            M2C_FIELD(var_r27, u16 *, 0) = (u16) (temp_r4_2 | 0x2000);
                            M2C_FIELD(var_r27, void **, 4) = NULL;
                            M2C_FIELD(var_r27, u32 *, 8) = -1U;
                        } else {
                            M2C_FIELD(temp_r28, s16 *, 0x3A) = (s16) (M2C_FIELD(temp_r28, s16 *, 0x3A) + 1);
                            temp_r3_3 = M2C_FIELD(var_r27, void **, 4);
                            temp_r0 = M2C_FIELD(temp_r3_3, u8 *, 0xFE);
                            if ((s8) temp_r0 != 2) {
                                if ((s8) temp_r0 < 2) {
                                    if ((s8) temp_r0 != 0) {

                                    } else {
                                        temp_r0_2 = M2C_FIELD(var_r27, s16 *, 0x38);
                                        if ((arg_sp8C > temp_r0_2) || ((arg_sp8C == temp_r0_2) && (((s32)0), ((arg_sp90 == M2C_FIELD(var_r27, f32 *, 0x34)) != 0)))) {
                                            M2C_FIELD(temp_r3_3, u8 *, 0xFE) = 1U;
                                        }
                                    }
                                }
                            } else {
                                if (!(M2C_FIELD(var_r27, u16 *, 0) & 0xF)) {
                                    M2C_FIELD(temp_r28, s16 *, 0x4A) = (s16) (M2C_FIELD(temp_r28, s16 *, 0x4A) + 1);
                                }
                                temp_r3_4 = M2C_FIELD(var_r27, s16 *, 0xC);
                                if (temp_r3_4 != 0) {
                                    temp_r4_3 = (void *) (temp_r28 + (temp_r3_4 * 2));
                                    temp_r3_5 = M2C_FIELD(temp_r4_3, u8 *, 0x60);
                                    if ((s8) temp_r3_5 >= 0) {
                                        M2C_FIELD(temp_r4_3, u8 *, 0x60) = (u8) (temp_r3_5 + 1);
                                        if ((s8) M2C_FIELD(temp_r4_3, u8 *, 0x60) == (s8) M2C_FIELD(temp_r4_3, u8 *, 0x61)) {
                                            M2C_FIELD(temp_r4_3, u8 *, 0x60) = -2U;
                                            temp_r0_3 = M2C_FIELD(temp_r28, u8 *, 0x290);
                                            if ((s8) temp_r0_3 < 4) {
                                                temp_r4_4 = M2C_FIELD(var_r27, void **, 4);
                                                if ((u8) M2C_FIELD(temp_r4_4, u8 *, 4) == 4) {
                                                    M2C_FIELD(temp_r28 + (((s8) temp_r0_3 * 0xC) + 0x260), M2C_UNK *, 0) = M2C_FIELD(temp_r4_4, f32 *, 0x80);
                                                    M2C_FIELD(temp_r28 + (((s8) M2C_FIELD(temp_r28, u8 ***, 0x290) * 0xC) + 0x264), M2C_UNK *, 0) = (int) (M2C_FIELD(temp_r4_4, u8 ***, 0x84));
                                                    M2C_FIELD(temp_r28 + (((s8) M2C_FIELD(temp_r28, u8 ***, 0x290) * 0xC) + 0x268), M2C_UNK *, 0) = (int) (M2C_FIELD(temp_r4_4, u8 ***, 0x88));
                                                }
                                                M2C_FIELD(temp_r28, u8 *, 0x290) = (u8) (M2C_FIELD(temp_r28, u8 *, 0x290) + 1);
                                            }
                                        }
                                    }
                                }
                                M2C_FIELD(var_r27, s32 *, 0x3C) = 1;
                                M2C_FIELD(M2C_FIELD(var_r27, void **, 4), u8 *, 0xFE) = 1U;
                            }
                            var_r3 = (u32) M2C_FIELD(var_r27, u16 *, 0);
                            if ((var_r3 & 0x1000) && ((s32) (arg_sp8C - M2C_FIELD(var_r27, s16 *, 0x2C)) > 4) && (var_r3 & 0x8000)) {
                                temp_r4_5 = M2C_FIELD(var_r27, void **, 4);
                                if (temp_r4_5 != NULL) {
                                    var_r3 = M2C_FIELD(temp_r4_5, u32 *, 0);
                                    if (var_r3 == (u32) M2C_FIELD(var_r27, u32 *, 8)) {
                                        fn_8003CE84((u32) &lbl_802B2900, (u32) temp_r4_5);
                                        var_r3 = fn_8003CFD0((u32) &lbl_802B2900, (M2C_UNK)((u32) M2C_FIELD(var_r27, void **, 4)) );
                                    }
                                    M2C_FIELD(var_r27, u16 *, 0) = (u16) (M2C_FIELD(var_r27, u16 *, 0) | 0x2000);
                                }
                            }
                        }
                    } else if ((((s8) M2C_FIELD(temp_r28, u8 *, 0x2C8) == 0) || !(temp_r4_2 & 0xC)) && ((s8) arg_sp10 <= 4) && ((temp_r0_4 = M2C_FIELD(var_r27, u16 *, 2), ((temp_r0_4 == 0x1C) != 0)) || (temp_r0_4 == 0x20) || ((var_r3 = (u32) M2C_FIELD(var_r27, s16 *, 0x2C), (((s32) var_r3 > (s32) (arg_sp8C + 4)) == 0)) && ((s32) (arg_sp8C - var_r3) <= 4))) && (!(temp_r4_2 & 0x800) || ((temp_r0_5 = M2C_FIELD(var_r27, s16 *, 0x38), ((temp_r0_5 > arg_sp8C) == 0)) && ((temp_r0_5 != arg_sp8C) || !(M2C_FIELD(var_r27, f32 *, 0x34) > arg_sp90))))) {
                        fn_80115634((s32) temp_r28, (s32) var_r27);
                        var_r3 = (u32) arg_sp10;
                        arg_sp10 = var_r3 + 1;
                    }
                }
            }
            var_r30_2 += 1;
            var_r27 += 0x40;
            goto loop_61;
        }
        temp_r0_6 = M2C_FIELD(temp_r28, s16 *, 0x4A);
        if (temp_r0_6 >= 5) {
            fn_8010E1E4(temp_r28 + 0x50, temp_r0_6 * 2, 0U);
            var_r3 = fn_8001DC88(M2C_FIELD(temp_r28, s16 *, 0x4A) * 2);
        }
        var_r29 = 0;
        var_r27_2 = temp_r28;
        M2C_FIELD(temp_r28, s32 *, 0x5C) = 0;
loop_66:
        if (var_r29 < (s8) M2C_FIELD(temp_r28, u8 *, 0x290)) {
            fn_8010E1E4(var_r27_2 + 0x260, 0xAU, 1U);
            /* add `extern f32 fn_8001DC88(s32);` at file scope if retail shows a bare `bl` with no conversion */
            var_r3 = fn_8001DC88(0xA);
            var_r27_2 += 0xC;
            var_r29 += 1;
            goto loop_66;
        }
        /* Duplicate return node #67. Try simplifying control flow for better match */
        return var_r3;
    }
    return var_r3;
}
