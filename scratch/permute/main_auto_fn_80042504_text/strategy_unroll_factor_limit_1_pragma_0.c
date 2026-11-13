#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern s32 lbl_80385AFC;
extern f32 lbl_80385B00;
extern const f32 lbl_80387620;
extern f32 lbl_80387628;
extern const f32 lbl_8038762C;

    extern M2C_UNK arg_sp88;
    extern M2C_UNK arg_sp84;
    extern M2C_UNK arg_sp14;
u32 fn_80042504(u32 arg0, void *arg_sp0, s16 arg_sp10, M2C_UNK arg_sp18, M2C_UNK arg_sp24, M2C_UNK arg_sp30, M2C_UNK arg_sp3C, f32 arg_sp48, f32 arg_sp4C, f32 arg_sp50, f32 arg_sp54, f32 arg_sp58, f32 arg_sp5C, M2C_UNK arg_sp60, s32 arg_sp70, s32 arg_sp74, f32 arg_sp80, M2C_UNK arg_sp8C, M2C_UNK arg_spB0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 var_f3;
    f32 var_f3_2;
    s32 temp_r6;
    s32 temp_ret;
    s32 var_r3;
    u32 var_r30;
    void *temp_r7;

    u8 *sp;
    u32 saved_reg_r30;
    u32 saved_reg_r31;
    u32 saved_reg_lr;
    *(sp + (-0xF0 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, s32 *, -4) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -8) = (s32) saved_reg_r30;
    temp_ret = fn_80040EE0((void *) arg0);
    var_r3 = temp_ret;
    if ((u32) var_r3 != 0U) {
        if ((s32) M2C_FIELD(arg0, s32 *, 0x7C) == 0) {
            if ((s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x88), s32 *, 0) > 0x900) {
                var_f3 = lbl_8038762C;
                M2C_FIELD(arg0, f32 *, 0x2E4) = (f32) ((lbl_80387628 * lbl_80385B00) + M2C_FIELD(arg0, f32 *, 0x2E4));
                temp_f0 = M2C_FIELD(arg0, f32 *, 0x2E4);
                if (temp_f0 > var_f3) {

                } else {
                    var_f3 = temp_f0;
                }
                M2C_FIELD(arg0, f32 *, 0x2E4) = var_f3;
            } else {
                var_f3_2 = lbl_80387620;
                M2C_FIELD(arg0, f32 *, 0x2E4) = (f32) -((lbl_80387628 * lbl_80385B00) - M2C_FIELD(arg0, f32 *, 0x2E4));
                temp_f0_2 = M2C_FIELD(arg0, f32 *, 0x2E4);
                if (var_f3_2 > temp_f0_2) {

                } else {
                    var_f3_2 = temp_f0_2;
                }
                M2C_FIELD(arg0, f32 *, 0x2E4) = var_f3_2;
            }
            M2C_FIELD(arg0, f32 *, 0x134) = fn_8003C180(1, (s32) (u32) (u64) temp_ret, ((s32)0), ((s32)0));
            M2C_FIELD(arg0, s32 *, 0x140) = fn_8003BF68((s32) M2C_FIELD(arg0, s16 *, 0x2E0), (s32) M2C_FIELD(arg0, s16 *, 0x2E2), 1, ((s32)0));
        }
        fn_80040BC0(arg0 + 0x110, 1);
        fn_8004059C(arg0 + 0x17C, 0U);
        fn_8004059C(M2C_FIELD(arg0, u8 **, 0x2E8) + 0x38, 0U);
        temp_r7 = M2C_FIELD(arg0, void **, 0x88);
        arg_sp10 = (s16) ((s16) -M2C_FIELD(temp_r7, s32 *, 0) >> 1);
        arg_sp14 = 0;
        arg_sp10 = M2C_FIELD(temp_r7, s32 *, 4) + 0x8000;
        fn_8001295C((s32) &arg_spB0, (s32) &arg_sp10, 4);
        fn_80012900((s32) &arg_sp8C, &arg_sp10, 4);
        fn_800131C4(&arg_sp54, arg0 + 0x110, &arg_spB0);
        fn_8003C754(&arg_sp60, arg0 + 0x11C);
        fn_800131C4(&arg_sp48, &arg_sp60, &arg_spB0);
        M2C_FIELD(arg0, f32 *, 0x2C4) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x84), f32 *, 0) + arg_sp54);
        M2C_FIELD(arg0, f32 *, 0x2C8) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x84), f32 *, 4) + arg_sp58);
        M2C_FIELD(arg0, f32 *, 0x2CC) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x84), f32 *, 8) + arg_sp5C);
        arg_sp80 = M2C_FIELD(arg0, f32 *, 0x2C4) + arg_sp48;
        arg_sp84 = M2C_FIELD(arg0, f32 *, 0x2C8) + arg_sp4C;
        arg_sp88 = M2C_FIELD(arg0, f32 *, 0x2CC) + arg_sp50;
        fn_800131C4(&arg_sp3C, arg0 + 0x2B8, &arg_sp8C);
        fn_800131C4(&arg_sp30, arg0 + 0x2C4, &arg_sp8C);
        fn_80040898((u32) &arg_sp30, (u32) &arg_sp3C, (u32) &arg_sp30, arg0 + 0x17C, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        fn_800131C4(arg0 + 0x2B8, &arg_sp30, &arg_spB0);
        var_r30 = 1U;
        if ((u32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x2E8), u32 *, 0x38) != 0U) {
            var_r30 = 0U;
        }
        fn_800131C4(&arg_sp24, arg0 + 0x40, &arg_sp8C);
        fn_800131C4(&arg_sp18, &arg_sp80, &arg_sp8C);
        fn_80040898((u32) &arg_sp18, (u32) &arg_sp24, (u32) &arg_sp18, (u32) (M2C_FIELD(arg0, u8 **, 0x2E8) + 0x38), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        fn_800131C4(arg0 + 0x40, &arg_sp18, &arg_spB0);
        temp_f1 = M2C_BITWISE(f32, fn_80040D80((u32) &arg_sp70, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
        if (var_r30 != 0U) {
            M2C_FIELD(arg0, s32 *, 0x2D4) = (s32) (M2C_FIELD(arg0, s32 *, 0x2D4) + (s16) (M2C_FIELD(arg0, s32 *, 0x2D0) - arg_sp74));
        }
        temp_r6 = M2C_FIELD(arg0, s32 *, 0x2D4);
        M2C_FIELD(arg0, s32 *, 0x2D4) = (s32) (temp_r6 - ((s32) ((temp_r6 >> 6) * lbl_80385AFC) >> 8));
        M2C_FIELD(arg0, s32 *, 0x2D0) = arg_sp74;
        M2C_FIELD(arg0, s32 *, 0x50) = arg_sp70;
        M2C_FIELD(arg0, s32 *, 0x54) = arg_sp74;
        M2C_FIELD(arg0, s32 *, 0x58) = (s32) ((s32) -M2C_FIELD(arg0, s32 *, 0x2D4) >> 2);
        M2C_FIELD(arg0, f32 *, 0x5C) = (f32) M2C_FIELD(arg0, f32 *, 0x128);
        M2C_FIELD(arg0, f32 *, 0x60) = (f32) M2C_FIELD(arg0, f32 *, 0x12C);
        var_r3 = fn_80040028(arg0, 0U, temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    }
    return (u32) var_r3;
}
