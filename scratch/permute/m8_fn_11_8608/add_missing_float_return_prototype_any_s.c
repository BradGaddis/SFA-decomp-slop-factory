#include "types.h"

f32 fn_11_3A150(s32 *, M2C_UNK *);                  /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_814;
__declspec(section ".data") extern f32 lbl_11_rodata_818;
__declspec(section ".data") extern f32 lbl_11_rodata_824;
__declspec(section ".data") extern f32 lbl_11_rodata_828;
__declspec(section ".data") extern f32 lbl_11_rodata_82C;
__declspec(section ".data") extern f32 lbl_11_rodata_830;
extern M2C_UNK lbl_80223480;
extern f32 lbl_80385B08;

void fn_11_8608(u8 *arg0, void *arg1, void *arg2, void *arg_sp0, s32 arg_sp10, s32 arg_sp14, M2C_UNK arg_sp20) {
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f3;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 var_f31;
    f32 var_f4;
    s32 temp_r0;
    u16 var_r6;
    u32 temp_ret;

    u8 *sp;
    u32 saved_reg_r30;
    u32 saved_reg_r31;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0x80 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, s32 *, -0x14) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -0x18) = (s32) saved_reg_r30;
    fn_8015E8A8(&arg_sp20, arg2, arg0 + 0x80);
    temp_f1 = fn_11_3A150(&arg_sp10, &arg_sp20);
    if (arg_sp10 > 0x1000) {
        arg_sp10 = 0x1000;
    } else if (arg_sp10 < -0x1000) {
        arg_sp10 = -0x1000;
    }
    temp_f1_2 = M2C_BITWISE(f32, fn_8015ECE4(temp_f1, ((s32)0), ((s32)0), ((s32)0)));
    var_r6 = arg_sp14 - M2C_FIELD(arg0, u32 *, 0x94);
    if ((s32) var_r6 >= 0x8000) {
        var_r6 += 0xFFFF0000;
    }
    temp_f5 = temp_f1_2 / lbl_11_rodata_82C;
    var_f4 = temp_f5;
    temp_f3 = lbl_11_rodata_828 - (f32) fabs((f32) var_r6 / lbl_11_rodata_824);
    if (temp_f5 > lbl_11_rodata_818) {
        var_f4 = lbl_11_rodata_818;
    }
    temp_f5_2 = M2C_FIELD(arg1, f32 *, 0x2C);
    temp_f1_3 = (f32) fabs(temp_f3);
    M2C_FIELD(arg1, f32 *, 0x1C) = (f32) (lbl_80385B08 * (((((temp_f3 * (var_f4 - lbl_11_rodata_828)) + lbl_11_rodata_828) * lbl_11_rodata_814 * (M2C_FIELD(arg1, f32 *, 0x30) - temp_f5_2)) + temp_f5_2) - M2C_FIELD(arg1, f32 *, 0x1C)));
    temp_r0 = M2C_FIELD(arg1, s32 *, 0x28);
    var_f31 = ((f32) -temp_r0 * temp_f1_3) + (f32) temp_r0;
    if ((s32) var_r6 < 0) {
        var_f31 = -var_f31;
    }
    M2C_FIELD(arg0, u32 *, 0x98) = fn_80031934(M2C_FIELD(arg0, u32 *, 0x98), (u32) (s32) (var_f31 / lbl_11_rodata_830), 0x1AEU, 0U);
    M2C_FIELD(arg0, u32 *, 0x94) = (u32) (M2C_FIELD(arg0, u32 *, 0x94) + (s32) var_f31);
    M2C_FIELD(arg0, u32 *, 0x90) = fn_80031934(M2C_FIELD(arg0, u32 *, 0x90), (u32) arg_sp10, 0x80U, 0U);
    fn_8015D1C4();
    /* add `extern f32 fn_8015D484(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_8015D484(M2C_FIELD(arg0, u32 *, 0x94), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015D2A4(M2C_FIELD(arg0, u32 *, 0x90), (u32) (u64) temp_ret, ((s32)0), M2C_BITWISE(f32, temp_ret), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015EAE8(&arg_sp20, &lbl_80223480);
    fn_8015E8DC(arg1, &arg_sp20, ((s32)0));
}
