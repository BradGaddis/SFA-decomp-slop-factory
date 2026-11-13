#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80226960;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B00;
extern const f32 lbl_803875C0;
extern const f32 lbl_803875C4;
extern f32 lbl_803875C8;

    extern M2C_UNK arg_sp34;
    extern M2C_UNK arg_sp14;
    extern M2C_UNK arg_sp38;
u32 fn_80040F80(u32 arg0, void *arg_sp0, s16 arg_sp10, s32 arg_sp20, s32 arg_sp24, s32 arg_sp30, f32 arg_sp3C, f32 arg_sp40, f32 arg_sp44, f32 arg_sp48, f32 arg_sp4C, f32 arg_sp50, M2C_UNK arg_sp54) {
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    f32 var_f3;
    s32 temp_ret;
    s32 var_r3;
    u32 temp_r3;
    void *temp_r29;

    u8 *sp;
    u32 saved_reg_r29;
    u32 saved_reg_r30;
    u32 saved_reg_r31;
    u32 saved_reg_f29;
    u32 saved_reg_f30;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0xC0 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(sp, f64 *, -0x30) = (f64) saved_reg_f29;
    M2C_FIELD(sp, s32 *, -0x34) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -0x38) = (s32) saved_reg_r30;
    M2C_FIELD(sp, s32 *, -0x3C) = (s32) saved_reg_r29;
    temp_ret = fn_80040EE0((void *) arg0);
    var_r3 = temp_ret;
    if ((u32) var_r3 != 0U) {
        temp_r29 = M2C_FIELD(arg0, void **, 0x80);
        fn_80013454(M2C_BITWISE(f32, fn_80013454(M2C_BITWISE(f32, temp_ret), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        if ((u32) M2C_FIELD(arg0, u32 *, 0x74) != 0U) {
            fn_80040C8C(arg0 + 0x110, (u8 *)&lbl_80226960 + 0x2C4, 0, ((s32)0));
            fn_800406C8(arg0 + 0x17C, (u8 *)&lbl_80226960 + 0x2E4, 0, ((s32)0));
            M2C_FIELD(arg0, s16 *, 0x2B8) = 0;
            M2C_FIELD(arg0, f32 *, 0x2BC) = (f32) lbl_803875C0;
            M2C_FIELD(arg0, f32 *, 0x2C0) = arg_sp48;
            M2C_FIELD(arg0, f32 *, 0x2C4) = arg_sp4C;
            M2C_FIELD(arg0, f32 *, 0x2C8) = arg_sp50;
            M2C_FIELD(arg0, u32 *, 0x74) = 0U;
        }
        var_f3 = lbl_803875C8;
        M2C_FIELD(arg0, s16 *, 0x2B8) = (s16) (M2C_FIELD(arg0, s16 *, 0x2B8) + ((s32) (lbl_80385AFC * 0x30) >> 8));
        M2C_FIELD(arg0, f32 *, 0x2BC) = (f32) ((lbl_803875C4 * lbl_80385B00) + M2C_FIELD(arg0, f32 *, 0x2BC));
        temp_f0 = M2C_FIELD(arg0, f32 *, 0x2BC);
        if (temp_f0 > var_f3) {

        } else {
            var_f3 = temp_f0;
        }
        M2C_FIELD(arg0, f32 *, 0x2BC) = var_f3;
        fn_80040BC0(arg0 + 0x110, 0);
        temp_r3 = arg0 + 0x2C0;
        fn_80040898(temp_r3, temp_r3, (u32) &arg_sp48, arg0 + 0x17C, M2C_BITWISE(f32, fn_8004059C(arg0 + 0x17C, 0U)), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        arg_sp10 = 0;
        arg_sp14 = 0;
        arg_sp10 = (M2C_FIELD(M2C_FIELD(arg0, void **, 0x88), s32 *, 4) + 0x10000 + M2C_FIELD(arg0, s16 *, 0x2B8)) - 0x8000;
        fn_8001295C((s32) &arg_sp54, (s32) &arg_sp10, 4);
        fn_800131C4(&arg_sp3C, arg0 + 0x110, &arg_sp54);
        arg_sp30 = arg_sp10 + M2C_FIELD(arg0, s32 *, 0x11C);
        temp_f31 = M2C_FIELD(arg0, f32 *, 0x2C0) + arg_sp3C;
        temp_f30 = M2C_FIELD(arg0, f32 *, 0x2C4) + arg_sp40;
        arg_sp34 = M2C_FIELD(arg0, s32 *, 0x120);
        temp_f29 = M2C_FIELD(arg0, f32 *, 0x2C8) + arg_sp44;
        arg_sp38 = M2C_FIELD(arg0, f32 *, 0x124) + M2C_FIELD(arg0, f32 *, 0x2BC);
        fn_8003C754(&arg_sp3C, &arg_sp30);
        M2C_FIELD(arg0, f32 *, 0x40) = (f32) (temp_f31 + arg_sp3C);
        M2C_FIELD(arg0, f32 *, 0x44) = (f32) (temp_f30 + arg_sp40);
        M2C_FIELD(arg0, f32 *, 0x48) = (f32) (temp_f29 + arg_sp44);
        temp_f1 = M2C_BITWISE(f32, fn_80040D80((u32) &arg_sp20, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
        M2C_FIELD(arg0, s32 *, 0x50) = arg_sp20;
        M2C_FIELD(arg0, s32 *, 0x54) = arg_sp24;
        M2C_FIELD(arg0, s32 *, 0x58) = 0;
        M2C_FIELD(arg0, f32 *, 0x5C) = (f32) M2C_FIELD(arg0, f32 *, 0x128);
        M2C_FIELD(arg0, f32 *, 0x60) = (f32) M2C_FIELD(arg0, f32 *, 0x12C);
        /* add `extern f32 fn_80040028(s32);` at file scope if retail shows a bare `bl` with no conversion */
        var_r3 = fn_80040028(arg0, 0U, temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    }
    return (u32) var_r3;
}
