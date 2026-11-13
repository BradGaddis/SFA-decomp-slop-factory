#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern f32 lbl_11_rodata_E90;
__declspec(section ".data") extern f32 lbl_11_rodata_E98;
__declspec(section ".data") extern f32 lbl_11_rodata_F34;
extern M2C_UNK lbl_80223480;
extern M2C_UNK lbl_802A2B50;
extern M2C_UNK lbl_802A65A0;

s32 fn_11_1A580(u8 * __restrict arg0, void * __restrict arg1, s32 arg2, void * __restrict arg3, void * __restrict arg_sp0, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, M2C_UNK arg_sp20) {
    u8 *self = arg0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f2;
    f32 temp_f31;
    f32 temp_f4;
    s32 var_r25;
    s32 var_r26;
    s32 var_r27;
    u8 temp_r0;
    void *temp_r29;
    u8 *var_r28;

    u8 *sp;
    u32 saved_reg_f29;
    u32 saved_reg_f30;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0x90 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(sp, f64 *, -0x30) = (f64) saved_reg_f29;
    M2C_FIELD(arg3, f32 *, 0) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
    var_r26 = 0;
    M2C_FIELD(arg3, f32 *, 4) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
    var_r25 = -1;
    M2C_FIELD(arg3, f32 *, 8) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
    fn_8015E8A8(&arg_sp20, self + 0x10, self + 4);
    temp_f1 = M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
    ((s32)0);
    if (temp_f1 == lbl_11_rodata_F34) {
        return -1;
    }
    temp_f31 = fn_8015EFD0(arg2);
    var_r28 = M2C_FIELD(&lbl_802A65A0, void **, 0);
    var_r27 = 0;
loop_14:
    if (var_r27 < (s16) M2C_FIELD(&lbl_802A65A0, s16 *, 8)) {
        temp_r29 = M2C_FIELD(var_r28, void **, 0);
        if (((u32) temp_r29 != 0) && ((u32) M2C_FIELD((u32) temp_r29, u32 *, 0) == (u32) M2C_FIELD((u32) var_r28, u32 *, 4)) && ((u32) M2C_FIELD((u32) self, u32 *, 0) != (u32) temp_r29) && (M2C_FIELD((u32) self, s32 *, 0x24) & M2C_FIELD((u32) temp_r29, u16 *, 0xC8))) {
            arg_sp10 = M2C_FIELD(var_r28, f32 *, 0x40);
            arg_sp14 = M2C_FIELD(var_r28, f32 *, 0x44);
            arg_sp18 = M2C_FIELD(var_r28, f32 *, 0x48);
            fn_8015E8A8(&arg_sp10, &arg_sp10, self + 4);
            temp_f1_2 = M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
            temp_f1_3 = temp_f1_2 - M2C_FIELD(M2C_FIELD(temp_r29, void **, 0xC0), f32 *, 0x18);
            if ((lbl_11_rodata_E98 != temp_f1_3) && (temp_f1_3 < temp_f1)) {
                ((s32)0);
                if ((fn_8015ECBC(&arg_sp20, &arg_sp10) / (temp_f1 * temp_f1_2)) == temp_f31) {
                    M2C_FIELD(arg1, void **, 0) = (void *) M2C_FIELD(var_r28, void **, 0);
                    M2C_FIELD(arg1, f32 *, 8) = (f32) M2C_FIELD(var_r28, f32 *, 0x40);
                    M2C_FIELD(arg1, f32 *, 0xC) = (f32) M2C_FIELD(var_r28, f32 *, 0x44);
                    M2C_FIELD(arg1, f32 *, 0x10) = (f32) M2C_FIELD(var_r28, f32 *, 0x48);
                    M2C_FIELD(arg1, f32 *, 0x14) = (f32) M2C_FIELD(&lbl_80223480, f32 *, 0);
                    M2C_FIELD(arg1, f32 *, 0x18) = (f32) M2C_FIELD(&lbl_80223480, f32 *, 4);
                    M2C_FIELD(arg1, f32 *, 0x1C) = (f32) M2C_FIELD(&lbl_80223480, f32 *, 8);
                    M2C_FIELD(arg1, f32 *, 4) = (f32) lbl_11_rodata_E90;
                    M2C_FIELD(arg1, u8 *, 0x20) = (u8) M2C_FIELD(temp_r29, u8 *, 0xCC);
                    fn_80025960((s32) self, (s32) arg1);
                    temp_f4 = lbl_11_rodata_E90 / temp_f1_2;
                    temp_f2 = arg_sp10 * temp_f4;
                    arg_sp10 = temp_f2;
                    arg_sp14 *= temp_f4;
                    arg_sp18 *= temp_f4;
                    M2C_FIELD(arg3, f32 *, 0) = (f32) (M2C_FIELD(arg3, f32 *, 0) + temp_f2);
                    M2C_FIELD(arg3, f32 *, 4) = (f32) (M2C_FIELD(arg3, f32 *, 4) + arg_sp14);
                    M2C_FIELD(arg3, f32 *, 8) = (f32) (M2C_FIELD(arg3, f32 *, 8) + arg_sp18);
                    temp_r0 = M2C_FIELD(M2C_FIELD(temp_r29, void **, 0xC0), u8 *, 0x1E);
                    if (var_r25 < (s32) temp_r0) {
                        var_r25 = (s32) temp_r0;
                    }
                    var_r26 += 1;
                }
            }
        }
        var_r27 += 1;
        var_r28 += 0xA0;
        goto loop_14;
    }
    return var_r26;
}
