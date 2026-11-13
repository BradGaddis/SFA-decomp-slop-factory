#include "types.h"

typedef struct S_fn_8_9C20_0 {
    u8 pad_000[0x4];
    s32 f_004;
    u8 * f_008;
    u8 pad_00C[0x4];
    s32 f_010;
    u8 * f_014;
    u8 pad_018[0x4];
    s32 f_01C;
    u8 * f_020;
} S_fn_8_9C20_0;
extern s32 fn_8_2648(s32, s32);
extern s32 fn_8_3CBB0(s32, s32, s32, s32);
extern s32 fn_8_3D864(s32, s32);
extern s32 fn_8_3DE78(s32, s32, s32, s32);
extern s32 fn_8_3E9E0(s32, s32, s32);
extern s32 fn_8_3FC8(s32, s32);
extern s32 fn_8_409F4(s32);
extern void fn_8_2734(s32, s32, s32, s32);
extern void fn_8_40A6C(s32);
extern u8 lbl_8_data_994[];
extern u8 lbl_8_data_9A0[];

s32 fn_8_9C20(arg0 * S_fn_8_9C20_0, s32 arg1, s32 arg2) {
    u32 sp18;
    u32 sp54;
    u32 sp50;
    u8 *sp48;
    M2C_UNK sp40;
    u32 sp14;
    M2C_UNK sp8;
    var_r29 * s32;
    s32 temp_r5;
    s32 temp_r6_2;
    u32 temp_r25_2;
    u32 temp_r31;
    u32 var_r30;
    u32 var_r3;
    u32 var_r3_2;
    u8 *temp_r25;
    u8 *temp_r29;
    u8 *temp_r6;

    arg0->f_004 = arg1;
    arg0->f_008 = (u8 *) arg2;
    temp_r25 = arg0->f_008;
    fn_8_409F4((s32) arg0->pad_00C);
    fn_8_3D864((s32) arg0->pad_00C, (s32) (M2C_FIELD(temp_r25, u32 *, 0x3C) - M2C_FIELD(temp_r25, s32 **, 0x38)) / 4);
    var_r29 = M2C_FIELD(temp_r25, s32 **, 0x38);
    temp_r31 = M2C_FIELD(temp_r25, u32 *, 0x3C);
loop_6:
    if (var_r29 != temp_r31) {
        temp_r6 = arg0->f_008;
        temp_r5 = M2C_FIELD(temp_r6, s32 *, 0x20);
        temp_r6_2 = M2C_FIELD(temp_r6, s32 *, 0);
        fn_8_2734((s32) &sp40, temp_r6_2 + *(temp_r5 + ((*var_r29 * 8) + 4)), temp_r5, temp_r6_2);
        fn_8_3CBB0((s32) arg0->pad_00C, (s32) (arg0->f_014 + (arg0->f_010 * 0x30)), 1, (s32) &sp40);
        sp48 = lbl_8_data_994;
        if (&sp50 != NULL) {
            var_r3 = sp50;
loop_4:
            if (var_r3 != sp54) {
                var_r3 += 8;
                goto loop_4;
            }
        }
        sp48 = lbl_8_data_9A0;
        var_r29 += 4;
        goto loop_6;
    }
    temp_r29 = arg0->f_008;
    fn_8_40A6C((s32) arg0->pad_018);
    fn_8_3E9E0((s32) arg0->pad_018, (s32) ((M2C_FIELD(temp_r29, u32 *, 0x30) - M2C_FIELD(temp_r29, u32 *, 0x2C)) / 12), 0x2AAAAAAB);
    var_r30 = M2C_FIELD(temp_r29, u32 *, 0x2C);
    temp_r25_2 = M2C_FIELD(temp_r29, u32 *, 0x30);
loop_13:
    if (var_r30 != temp_r25_2) {
        fn_8_3FC8((s32) &sp8, (s32) arg0);
        fn_8_3DE78((s32) arg0->pad_018, (s32) (arg0->f_020 + (arg0->f_01C * 0x38)), 1, (s32) &sp8);
        if (&sp14 != NULL) {
            var_r3_2 = sp14;
loop_11:
            if (var_r3_2 != sp18) {
                var_r3_2 += 0x24;
                goto loop_11;
            }
        }
        var_r30 += 0xC;
        goto loop_13;
    }
    return fn_8_2648((s32) (arg0 + 0x30), arg1);
}
