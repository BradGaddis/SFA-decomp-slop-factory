#include "types.h"

extern void fn_16_384();
__declspec(section ".data") extern M2C_UNK lbl_16_data_0;
__declspec(section ".data") extern u8 lbl_16_rodata_234;
__declspec(section ".data") extern f32 lbl_16_rodata_23C;
__declspec(section ".data") extern const f32 lbl_16_rodata_264;
__declspec(section ".data") extern const f32 lbl_16_rodata_268;
__declspec(section ".data") extern f32 lbl_16_rodata_26C;

void fn_16_3D4(u8 *arg0, s32 arg3) {
    u16 s0;
    M2C_UNK sp78;
    M2C_UNK sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    M2C_UNK sp14;
    M2C_UNK sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f2;
    f32 temp_f3;
    f32 var_f29;
    f32 var_f30;
    f32 var_f31;
    s32 temp_r29;
    s32 var_r22;
    s32 var_r23;
    s32 var_r24;
    s32 var_r28;
    u32 temp_r27;
    u8 *var_r21;
    void *temp_r26;
    void *temp_r25;

    u32 saved_reg_f31;
    u32 saved_reg_f30;
    u32 saved_reg_f29;
    u32 saved_reg_r24;
    u32 saved_reg_r23;

    var_r23 = saved_reg_r23;
    var_r24 = saved_reg_r24;
    var_f29 = saved_reg_f29;
    var_f30 = saved_reg_f30;
    var_f31 = saved_reg_f31;
    fn_80040C8C(arg0 + 0x110, (u8 *)&lbl_16_data_0 + 0x4A0, 1, arg3);
    var_r28 = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0x20) = (int *) (&fn_16_384);
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    var_r21 = &lbl_16_rodata_234;
    temp_r26 = M2C_FIELD(arg0, void **, 0x84);
    temp_r25 = M2C_FIELD(arg0, void **, 0x88);
    temp_r27 = M2C_FIELD(arg0, u32 *, 0x80);
    temp_f3 = M2C_FIELD(temp_r26, f32 *, 0);
    sp20 = temp_f3;
    temp_f26 = lbl_16_rodata_268;
    temp_f2 = M2C_FIELD(temp_r26, f32 *, 4);
    temp_f28 = lbl_16_rodata_23C;
    sp24 = temp_f2;
    temp_f1 = M2C_FIELD(temp_r26, f32 *, 8);
    sp30 = temp_f2;
    sp28 = temp_f1;
    sp24 = lbl_16_rodata_264;
    sp2C = temp_f3;
    sp34 = temp_f1;
    *((s32 *) &sp30) = temp_f26;
loop_1:
    temp_r29 = (M2C_FIELD(&lbl_16_data_0, s32 *, 0x4C4) - M2C_FIELD(temp_r25, s32 *, 4)) + (*var_r21 << 0xD);
    /* add `extern f32 fn_8015F068(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_f1_2 = fn_8015F068(temp_r29);
    sp3C = temp_f26;
    sp38 = -((M2C_FIELD(&lbl_16_data_0, f32 *, 0x4C0) * temp_f1_2) - M2C_FIELD(temp_r26, f32 *, 0));
    sp40 = (M2C_FIELD(&lbl_16_data_0, f32 *, 0x4C0) * fn_8015EFD0(temp_r29)) + M2C_FIELD(temp_r26, f32 *, 8);
    fn_8015E8A8(&sp8, &sp38, &sp2C);
    temp_f27 = M2C_BITWISE(f32, fn_80061F84((u32) &sp2C, (u32) &sp8, (u32) &sp44, temp_r27, 0x10U, lbl_16_rodata_26C, M2C_BITWISE(f32, fn_80020510(((s32)0), ((s32)0))), ((s32)0), ((s32)0), ((s32)0)));
    fn_8015E8A8(&sp14, &sp38, &sp20);
    fn_80061F84((u32) &sp20, (u32) &sp14, (u32) &sp78, temp_r27, 0x10U, lbl_16_rodata_26C, M2C_BITWISE(f32, fn_80020510(((s32)0), ((s32)0))), ((s32)0), ((s32)0), ((s32)0));
    if ((((((u32) ((s32)0) >> 0x1EU) & 1) + (temp_f27 > temp_f28)) == 0) || (var_r28 == 7)) {
        var_f31 = sp38;
        var_f30 = sp3C;
        var_r23 = M2C_FIELD(&lbl_16_data_0, s32 *, 0x4CC) - temp_r29;
        var_f29 = sp40;
        var_r24 = M2C_FIELD(&lbl_16_data_0, s32 *, 0x4C8);
        var_r22 = M2C_FIELD(&lbl_16_data_0, s32 *, 0x4D0);
    } else {
        var_r28 += 1;
        var_r21 += 1;
        if (var_r28 < 8) {
            goto loop_1;
        }
    }
    M2C_FIELD(arg0, f32 *, 0x40) = var_f31;
    M2C_FIELD(arg0, f32 *, 0x44) = var_f30;
    M2C_FIELD(arg0, f32 *, 0x48) = var_f29;
    M2C_FIELD(arg0, s32 *, 0x50) = var_r24;
    M2C_FIELD(arg0, s32 *, 0x54) = var_r23;
    M2C_FIELD(arg0, s32 *, 0x58) = var_r22;
    M2C_FIELD(arg0, f32 *, 0x5C) = (f32) M2C_FIELD(arg0, f32 *, 0x128);
    M2C_FIELD(arg0, f32 *, 0x60) = (f32) M2C_FIELD(arg0, f32 *, 0x12C);
}
