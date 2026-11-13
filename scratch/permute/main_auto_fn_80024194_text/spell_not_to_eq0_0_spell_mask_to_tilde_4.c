#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B50;
__declspec(section ".data") extern M2C_UNK lbl_802A65A0;
extern const f32 lbl_80387088;
extern f32 lbl_8038708C;

    extern M2C_UNK arg_sp48;
    extern M2C_UNK arg_sp44;
    extern M2C_UNK arg_sp38;
    extern M2C_UNK arg_sp34;
    extern M2C_UNK arg_sp64;
u32 fn_80024194(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, void * __restrict arg_sp0, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, M2C_UNK arg_sp20, f32 arg_sp30, f32 arg_sp40, f32 arg_sp50, f32 arg_sp54, f32 arg_sp58, s32 arg_sp60) {
    void *self = arg_sp0;
    f32 temp_f1;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    s16 temp_r29;
    s32 var_r28;
    s32 var_r30;
    u16 temp_r3;
    u8 temp_r4;
    void *temp_r30;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_4;
    void *temp_r3_5;
    void *temp_r3_6;
    void *temp_r3_7;
    void *temp_r3_8;
    void *temp_r6;
    u8 *var_r31;

    u8 *sp;
    u32 saved_reg_f27;
    u32 saved_reg_f28;
    u32 saved_reg_f29;
    u32 saved_reg_f30;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0xE0 - ((s32) sp & ~0xFFFFFFF0))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(sp, f64 *, -0x30) = (f64) saved_reg_f29;
    M2C_FIELD(sp, f64 *, -0x40) = (f64) saved_reg_f28;
    M2C_FIELD(sp, f64 *, -0x50) = (f64) saved_reg_f27;
    var_r31 = M2C_FIELD(&lbl_802A65A0, void **, 0);
    temp_r29 = M2C_FIELD(&lbl_802A65A0, s16 *, 0xC);
    if (((arg0 == 0)) || !(M2C_FIELD(arg0, u16 *, 6) & 2) || !(M2C_FIELD(arg0, u8 *, 5) & 2)) {
        M2C_FIELD(arg1, f32 *, 0) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
        M2C_FIELD(arg1, f32 *, 4) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
        M2C_FIELD(arg1, f32 *, 8) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
        return 0U;
    }
    temp_r3 = M2C_FIELD(arg0, u16 *, 0xC8);
    if (temp_r3 & 0x10) {
        var_r28 = 0x100;
        goto block_13;
    }
    if (temp_r3 & 0x20) {
        var_r28 = 0x40;
        goto block_13;
    }
    if (temp_r3 & 0x40) {
        var_r28 = 0x160;
        goto block_13;
    }
    if (temp_r3 & 0x100) {
        var_r28 = 0x150;
block_13:
        temp_r30 = M2C_FIELD(arg0, void **, 0xC0);
        fn_8015D214(arg0 + 0x40);
        if (((u8) M2C_FIELD(arg0, u8 *, 0xB0) >> 7U) & 1) {
            fn_8015EA1C(&arg_sp50, temp_r30, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        } else {
            fn_8015EAE8(&arg_sp50, temp_r30);
            arg_sp50 += M2C_FIELD(arg0, f32 *, 0x80);
            arg_sp54 += M2C_FIELD(arg0, f32 *, 0x84);
            arg_sp58 += M2C_FIELD(arg0, f32 *, 0x88);
        }
        arg_sp40 = arg_sp50;
        arg_sp44 = arg_sp54;
        arg_sp48 = arg_sp58;
        temp_r3_2 = M2C_FIELD(arg0, void **, 0xC0);
        temp_f31 = M2C_FIELD(temp_r3_2, f32 *, 0x18);
        temp_f30 = (f32) M2C_FIELD(temp_r3_2, u8 *, 0x1D);
        ((s32)0);
        if (temp_f31 == lbl_80387088) {
            return 0U;
        }
        var_r30 = 0;
loop_34:
        if (var_r30 < temp_r29) {
            temp_r6 = M2C_FIELD(var_r31, void **, 0);
            if ((temp_r6 != NULL) && ((u32) M2C_FIELD(temp_r6, u32 *, 0) == (u32) M2C_FIELD(var_r31, u32 *, 4))) {
                if ((u32) temp_r6 != arg0) {
                    if (M2C_FIELD(temp_r6, u16 *, 0xC8) & var_r28) {
                        temp_r3_3 = M2C_FIELD(temp_r6, void **, 0xC0);
                        arg_sp60 = 0x43300000;
                        temp_f29 = M2C_FIELD(temp_r3_3, f32 *, 0x18);
                        arg_sp64 = (s32) M2C_FIELD(temp_r3_3, u8 *, 0x1D);
                        ((s32)0);
                        if (temp_f29 != lbl_80387088) {
                            arg_sp30 = M2C_FIELD(var_r31, f32 *, 0x40) + M2C_FIELD(temp_r6, f32 *, 0xD0);
                            arg_sp34 = M2C_FIELD(var_r31, f32 *, 0x44) + M2C_FIELD(temp_r6, f32 *, 0xD4);
                            arg_sp38 = M2C_FIELD(var_r31, f32 *, 0x48) + M2C_FIELD(temp_r6, f32 *, 0xD8);
                            fn_8015E8A8(&arg_sp20, &arg_sp30, &arg_sp50);
                            temp_f1 = M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                            ((s32)0);
                            if (temp_f1 == lbl_80387088) {
                                temp_r3_4 = M2C_FIELD(var_r31, void **, 0);
                                M2C_FIELD(temp_r3_4, f32 *, 0xD4) = (f32) (M2C_FIELD(temp_r3_4, f32 *, 0xD4) + lbl_8038708C);
                            } else if (((temp_f29 + temp_f31) - temp_f1) > lbl_80387088) {
                                fn_8015E8DC(&arg_sp10, &arg_sp20, ((s32)0));
                                arg_sp50 -= arg_sp10;
                                arg_sp54 -= arg_sp14;
                                arg_sp58 -= arg_sp18;
                                fn_8015E8DC(&arg_sp10, &arg_sp20, ((s32)0));
                                temp_r3_5 = M2C_FIELD(var_r31, void **, 0);
                                M2C_FIELD(temp_r3_5, f32 *, 0xD0) = (f32) (M2C_FIELD(temp_r3_5, f32 *, 0xD0) + arg_sp10);
                                temp_r3_6 = M2C_FIELD(var_r31, void **, 0);
                                M2C_FIELD(temp_r3_6, f32 *, 0xD4) = (f32) (M2C_FIELD(temp_r3_6, f32 *, 0xD4) + arg_sp14);
                                temp_r3_7 = M2C_FIELD(var_r31, void **, 0);
                                M2C_FIELD(temp_r3_7, f32 *, 0xD8) = (f32) (M2C_FIELD(temp_r3_7, f32 *, 0xD8) + arg_sp18);
                                temp_r3_8 = M2C_FIELD(var_r31, void **, 0);
                                temp_r4 = M2C_FIELD(temp_r3_8, u8 *, 4);
                                if ((temp_r4 == 5) && ((u8) M2C_FIELD(arg0, u8 *, 4) == 4)) {
                                    M2C_FIELD(temp_r3_8, u32 *, 0x394) = arg0;
                                } else if ((temp_r4 == 4) && ((u8) M2C_FIELD(arg0, u8 *, 4) == 5)) {
                                    M2C_FIELD(arg0, void **, 0x394) = temp_r3_8;
                                }
                            }
                        }
                    }
                    goto block_33;
                }
            } else {
block_33:
                var_r30 += 1;
                var_r31 += 0xA0;
                goto loop_34;
            }
        }
        fn_8015E8A8((void *) arg1, &arg_sp50, &arg_sp40);
        return 0U;
    }
    return 0U;
}
