#include "types.h"

extern f32 lbl_80385AF8;
extern f32 lbl_80385CF0;
extern f32 lbl_80385CF4;
extern f32 lbl_80385CF8;
extern f32 lbl_80385CFC;
extern const f32 lbl_8038736C;
extern f32 lbl_80387370;

u32 fn_8003536C(u32 arg0, u32 arg1, u32 arg2, f32 farg0, void *arg_sp0, M2C_UNK arg_sp10, M2C_UNK arg_sp20, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, M2C_UNK arg_sp40, u32 arg_sp70) {
    u16 s0;
    f32 temp_f1;
    u32 temp_r3;
    u32 var_r0;
    u8 temp_r0;
    void *temp_r28;
    void *temp_r4;
    void *temp_r4_2;
    void *var_r6;

    u8 *sp;
    u32 saved_reg_r28;
    u32 saved_reg_r29;
    u32 saved_reg_r30;
    u32 saved_reg_r31;
    u32 saved_reg_f30;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0xC0 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(sp, s32 *, -0x24) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -0x28) = (s32) saved_reg_r30;
    M2C_FIELD(sp, s32 *, -0x2C) = (s32) saved_reg_r29;
    M2C_FIELD(sp, s32 *, -0x30) = (s32) saved_reg_r28;
    temp_r4 = M2C_FIELD(arg1, void **, 0);
    if (((u32) M2C_FIELD(temp_r4, u32 *, 0) == (u32) M2C_FIELD(arg1, u32 *, 4)) && (M2C_FIELD(temp_r4, u16 *, 0xC8) & 0x8000)) {
        temp_r3 = fn_80025BE4((s32) temp_r4, (s32) temp_r4, (s32) arg2);
        if (temp_r3 != 0) {
            var_r6 = (void *) (temp_r3 + 0x40);
        } else {
            var_r6 = NULL;
        }
        if (var_r6 != NULL) {
            arg_sp30 = M2C_FIELD(var_r6, f32 *, 0);
            arg_sp34 = M2C_FIELD(var_r6, f32 *, 4);
            arg_sp38 = M2C_FIELD(var_r6, f32 *, 8);
            fn_8015E8A8(&arg_sp20, &arg_sp30, (void *) arg2);
            temp_f1 = M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
            if (!(temp_f1 > farg0)) {
                temp_r4_2 = M2C_FIELD(arg1, void **, 0);
                temp_r0 = M2C_FIELD(temp_r4_2, u8 *, 4);
                if ((s32) temp_r0 != 5) {
                    if (((s32) temp_r0 >= 5) && ((s32) temp_r0 < 8)) {
                        if ((u32) M2C_FIELD(temp_r4_2, u32 *, 0xF0) != 0U) {
                            goto block_14;
                        }
                        goto block_25;
                    }
                    goto block_14;
                }
                if (((u8) M2C_FIELD(M2C_FIELD(temp_r4_2, void **, 0x10), u8 *, 4) != 0) || ((u32) M2C_FIELD(temp_r4_2, u32 *, 0xF0) == 0U)) {
block_14:
                    fn_8002045C((s32) &arg_sp30, (s32) &arg_sp30);
                    if (!(arg_sp30 < lbl_80385CF0)) {
                        ((s32)0);
                        if ((arg_sp30 != (lbl_80385CF0 + lbl_80385CF8)) && !(arg_sp34 < lbl_80385CF4)) {
                            ((s32)0);
                            if ((arg_sp34 != (lbl_80385CF4 + lbl_80385CFC)) && !(arg_sp38 < lbl_80387370)) {
                                M2C_FIELD(arg1, s16 *, 0xA) = (s16) arg_sp30;
                                M2C_FIELD(arg1, s16 *, 0xC) = (s16) arg_sp34;
                                fn_8015E904(&arg_sp20, &arg_sp20);
                                temp_r28 = M2C_FIELD(arg1, void **, 0);
                                fn_8015E904(&arg_sp10, &arg_sp20);
                                if ((M2C_BITWISE(f32, fn_80061F84(arg2, (u32) &arg_sp10, (u32) &arg_sp40, arg0, 0x40U, lbl_8038736C, temp_f1, ((s32)0), ((s32)0), ((s32)0))) > lbl_80387370) && (arg_sp70 != (u32) temp_r28)) {
                                    var_r0 = 0U;
                                } else {
                                    var_r0 = 1U;
                                }
                                if (var_r0 != 0U) {
                                    return 1U;
                                }
                                goto block_25;
                            }
                        }
                    }
                    goto block_25;
                }
                goto block_25;
            }
        }
        goto block_25;
    }
block_25:
    M2C_FIELD(arg1, void **, 0) = NULL;
    M2C_FIELD(arg1, u32 *, 4) = 0U;
    M2C_FIELD(arg1, s16 *, 8) = (s16) (lbl_8038736C * -lbl_80385AF8);
    M2C_FIELD(arg1, s16 *, 0xC) = 0;
    M2C_FIELD(arg1, s16 *, 0xA) = 0;
    M2C_FIELD(arg1, s8 *, 0x12) = 0xFF;
    M2C_FIELD(arg1, s8 *, 0x13) = 0;
    return 0U;
}
