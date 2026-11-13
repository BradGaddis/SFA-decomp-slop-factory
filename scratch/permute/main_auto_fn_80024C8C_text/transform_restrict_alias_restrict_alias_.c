#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B50;
__declspec(section ".data") extern M2C_UNK lbl_802A65A0;
extern const f32 lbl_80387088;
extern const f32 lbl_8038709C;
extern const f32 lbl_803870A0;

u32 fn_80024C8C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, void * __restrict arg_sp0, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, M2C_UNK arg_sp20) {
    void *self = arg_sp0;
    u16 s0;
    f32 temp_f31;
    u32 saved_reg_f29;
    u32 saved_reg_f30;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    M2C_UNK (*temp_r12)(u32, u32);
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f2;
    u8 *sp;
    f32 temp_f3;
    u8 *var_r29;
    s32 var_r27;
    s32 var_r28;
    u32 temp_r4;
    u8 temp_r0;
    void *temp_r30;
    void *temp_r3;
    s32 var_r26;

    *(sp + (-0xA0 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(sp, f64 *, -0x30) = (f64) saved_reg_f29;
    M2C_FIELD(arg3, f32 *, 0) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
    var_r27 = 0;
    M2C_FIELD(arg3, f32 *, 4) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
    var_r26 = -1;
    M2C_FIELD(arg3, f32 *, 8) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
    fn_8015E8A8(&arg_sp20, arg0 + 0x10, arg0 + 4);
    temp_f1 = M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
    ((s32)0);
    if (temp_f1 == lbl_8038709C) {
        return -1U;
    }
    temp_f31 = fn_8015EFD0((s32) arg2);
    var_r28 = 0;
    var_r29 = M2C_FIELD(&lbl_802A65A0, void **, 0);
loop_24:
    if (var_r28 < (s16) M2C_FIELD(&lbl_802A65A0, s16 *, 8)) {
        temp_r30 = M2C_FIELD(var_r29, void **, 0);
        if ((temp_r30 != NULL) && ((u32) M2C_FIELD(temp_r30, u32 *, 0) == (u32) M2C_FIELD(var_r29, u32 *, 4))) {
            temp_r4 = M2C_FIELD(arg0, u32 *, 0);
            if ((temp_r4 != (u32) temp_r30) && (M2C_FIELD(arg0, s32 *, 0x24) & M2C_FIELD(temp_r30, u16 *, 0xC8)) && ((u8) M2C_FIELD(M2C_FIELD(temp_r30, void **, 0xC0), u8 *, 0x1E) < 3U) && (((u8) M2C_FIELD(temp_r30, u8 *, 4) != 5) || ((s8) M2C_FIELD(temp_r30, u8 *, 0x1FC) == 0) || ((u32) M2C_FIELD(temp_r30, u32 *, 0x19C) != temp_r4))) {
                arg_sp10 = M2C_FIELD(var_r29, f32 *, 0x40);
                arg_sp14 = M2C_FIELD(var_r29, f32 *, 0x44);
                arg_sp18 = M2C_FIELD(var_r29, f32 *, 0x48);
                fn_8015E8A8(&arg_sp10, &arg_sp10, arg0 + 4);
                temp_f1_2 = M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                temp_f1_3 = temp_f1_2 - M2C_FIELD(M2C_FIELD(temp_r30, void **, 0xC0), f32 *, 0x18);
                if ((lbl_80387088 != temp_f1_3) && (temp_f1_3 < temp_f1)) {
                    ((s32)0);
                    if ((fn_8015ECBC(&arg_sp20, &arg_sp10) / (temp_f1 * temp_f1_2)) == temp_f31) {
                        M2C_FIELD(arg1, void **, 0) = (void *) M2C_FIELD(var_r29, void **, 0);
                        M2C_FIELD(arg1, f32 *, 8) = (f32) M2C_FIELD(var_r29, f32 *, 0x40);
                        M2C_FIELD(arg1, f32 *, 0xC) = (f32) M2C_FIELD(var_r29, f32 *, 0x44);
                        M2C_FIELD(arg1, f32 *, 0x10) = (f32) M2C_FIELD(var_r29, f32 *, 0x48);
                        M2C_FIELD(arg1, f32 *, 0x14) = (f32) (arg_sp10 / temp_f1_2);
                        M2C_FIELD(arg1, f32 *, 0x18) = (f32) (arg_sp14 / temp_f1_2);
                        M2C_FIELD(arg1, f32 *, 0x1C) = (f32) (arg_sp18 / temp_f1_2);
                        M2C_FIELD(arg1, f32 *, 4) = (f32) lbl_803870A0;
                        M2C_FIELD(arg1, u8 *, 0x20) = (u8) M2C_FIELD(temp_r30, u8 *, 0xCC);
                        temp_r3 = M2C_FIELD(arg1, void **, 0);
                        if ((temp_r3 != NULL) && (M2C_FIELD(temp_r3, u8 *, 5) & 2) && ((u32) (M2C_FIELD(temp_r3, s32 *, 0) + 0x10000) != -1U)) {
                            temp_r12 = M2C_FIELD(temp_r3, M2C_UNK (**)(u32, u32), 0xC4);
                            if ((temp_r12 != NULL) && ((u16) M2C_FIELD(arg0, u16 *, 0x28) < 0xA8U)) {
                                temp_r12(arg0, arg1);
                            }
                        }
                        temp_f3 = lbl_803870A0 / temp_f1_2;
                        temp_f2 = arg_sp10 * temp_f3;
                        arg_sp10 = temp_f2;
                        arg_sp14 *= temp_f3;
                        arg_sp18 *= temp_f3;
                        M2C_FIELD(arg3, f32 *, 0) = (f32) (M2C_FIELD(arg3, f32 *, 0) + temp_f2);
                        M2C_FIELD(arg3, f32 *, 4) = (f32) (M2C_FIELD(arg3, f32 *, 4) + arg_sp14);
                        M2C_FIELD(arg3, f32 *, 8) = (f32) (M2C_FIELD(arg3, f32 *, 8) + arg_sp18);
                        temp_r0 = M2C_FIELD(M2C_FIELD(temp_r30, void **, 0xC0), u8 *, 0x1E);
                        if (var_r26 < (s32) temp_r0) {
                            var_r26 = (s32) temp_r0;
                        }
                        var_r27 += 1;
                    }
                }
            }
        }
        var_r28 += 1;
        var_r29 += 0xA0;
        goto loop_24;
    }
    if (var_r27 >= 2) {
        temp_f1_4 = lbl_803870A0 / (f32) var_r27;
        M2C_FIELD(arg3, f32 *, 0) = (f32) (M2C_FIELD(arg3, f32 *, 0) * temp_f1_4);
        M2C_FIELD(arg3, f32 *, 4) = (f32) (M2C_FIELD(arg3, f32 *, 4) * temp_f1_4);
        M2C_FIELD(arg3, f32 *, 8) = (f32) (M2C_FIELD(arg3, f32 *, 8) * temp_f1_4);
    }
    return (u32) var_r26;
}
