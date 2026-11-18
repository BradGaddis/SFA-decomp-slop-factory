#include "types.h"
extern u32 fn_16_384();

typedef struct S_fn_16_3D4_0 {
    u8 pad_000[0x20];
    s32 f_020;
    s32 f_024;
    u8 pad_028[0x18];
    f32 f_040;
    f32 f_044;
    f32 f_048;
    u8 pad_04C[0x4];
    s32 f_050;
    s32 f_054;
    s32 f_058;
    f32 f_05C;
    f32 f_060;
    u8 pad_064[0x1C];
    s32 f_080;
    u8 * f_084;
    u8 * f_088;
    u8 pad_08C[0x9C];
    f32 f_128;
    f32 f_12C;
} S_fn_16_3D4_0;
extern f32 fn_80061F84();
extern f32 fn_8015EFD0();
extern f32 fn_8015F068();
extern void fn_80020510();
extern void fn_80040C8C();
extern void fn_8015E8A8();
extern const f32 lbl_16_rodata_23C;
extern u8 lbl_16_data_0[];
extern u8 lbl_16_rodata_234[];
extern u8 lbl_16_rodata_264[];
extern u8 lbl_16_rodata_268[];
extern u8 lbl_16_rodata_26C[];

s32 fn_16_3D4(S_fn_16_3D4_0 *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12, f32 arg_sp0, f32 arg_sp4, f32 arg_sp8, f32 arg_spC, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, f32 arg_sp1C, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp2C, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp3C, f32 arg_sp40, f32 arg_sp44) {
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
    f32 sp14;
    f32 sp8;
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
    s32 temp_r27;
    s32 temp_r29;
    s32 temp_r3;
    s32 temp_r4;
    s32 var_r22;
    s32 var_r23;
    s32 var_r24;
    s32 var_r28;
    u8 *temp_r25;
    u8 *temp_r26;
    u8 *var_r21;

    fn_80040C8C(&arg0->pad_08C[0x84], lbl_16_data_0 + 0x4A0, 1, lbl_16_rodata_23C);
    var_r28 = 0;
    arg0->f_020 = (s32) &fn_16_384;
    arg0->f_024 = 0;
    var_r21 = lbl_16_rodata_234;
    temp_r26 = arg0->f_084;
    temp_r25 = arg0->f_088;
    temp_r27 = arg0->f_080;
    temp_f3 = M2C_FIELD(temp_r26, f32 *, 0);
    sp20 = temp_f3;
    temp_f26 = *lbl_16_rodata_268;
    temp_f2 = M2C_FIELD(temp_r26, f32 *, 4);
    temp_f28 = lbl_16_rodata_23C;
    sp24 = temp_f2;
    temp_f1 = M2C_FIELD(temp_r26, f32 *, 8);
    sp30 = temp_f2;
    sp28 = temp_f1;
    sp24 = *lbl_16_rodata_264;
    sp2C = temp_f3;
    sp34 = temp_f1;
    sp30 = temp_f26;
loop_1:
    temp_r4 = M2C_FIELD(temp_r25, s32 *, 4);
    temp_r29 = (M2C_FIELD(lbl_16_data_0, s32 *, 0x4C4) - temp_r4) + (*var_r21 << 0xD);
    temp_f1_2 = fn_8015F068(temp_r29, temp_r4);
    sp3C = temp_f26;
    sp38 = -((M2C_FIELD(lbl_16_data_0, f32 *, 0x4C0) * temp_f1_2) - M2C_FIELD(temp_r26, f32 *, 0));
    sp40 = (M2C_FIELD(lbl_16_data_0, f32 *, 0x4C0) * fn_8015EFD0(temp_r29)) + M2C_FIELD(temp_r26, f32 *, 8);
    fn_8015E8A8(&sp8, &sp38, &sp2C);
    fn_80020510(&sp8, &sp8);
    temp_f27 = fn_80061F84((u32) &sp2C, (u32) &sp8, (u32) &sp44, (u32) temp_r27, 0x10U, *lbl_16_rodata_26C);
    fn_8015E8A8(&sp14, &sp38, &sp20);
    fn_80020510(&sp14, &sp14);
    fn_80061F84((u32) &sp20, (u32) &sp14, (u32) &sp78, (u32) temp_r27, 0x10U, *lbl_16_rodata_26C);
    temp_r3 = ((u32) M2C_ERROR(/* unknown instruction: mfcr $r0 */) >> 0x1EU) & 1;
    if (((temp_r3 + (temp_f27 > temp_f28)) == 0) || (var_r28 == 7)) {
        var_f31 = sp38;
        var_f30 = sp3C;
        var_r23 = M2C_FIELD(lbl_16_data_0, s32 *, 0x4CC) - temp_r29;
        var_f29 = sp40;
        var_r24 = M2C_FIELD(lbl_16_data_0, s32 *, 0x4C8);
        var_r22 = M2C_FIELD(lbl_16_data_0, s32 *, 0x4D0);
    } else {
        var_r28 += 1;
        var_r21 += 1;
        if (var_r28 < 8) {
            goto loop_1;
        }
    }
    arg0->f_040 = var_f31;
    arg0->f_044 = var_f30;
    arg0->f_048 = var_f29;
    arg0->f_050 = var_r24;
    arg0->f_054 = var_r23;
    arg0->f_058 = var_r22;
    arg0->f_05C = arg0->f_128;
    arg0->f_060 = arg0->f_12C;
    return temp_r3;
}
