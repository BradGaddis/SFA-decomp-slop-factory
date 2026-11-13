#include "types.h"

extern f32 lbl_80385B08;
extern const f64 lbl_8038A710;
extern f32 lbl_8038A720;
extern const f32 lbl_8038A72C;
extern f32 lbl_8038A730;
extern const f32 lbl_8038A734;
extern f32 lbl_8038A738;
extern const f32 lbl_8038A73C;
extern const f32 lbl_8038A740;
extern const f32 lbl_8038A744;
extern f32 lbl_8038A748;
extern f32 lbl_8038A74C;

u32 fn_8011C034(u32 arg0, f32 farg0, void *arg_sp0, M2C_UNK arg_sp10) {
    f32 temp_f31;
    f32 var_f1;
    f32 var_f2;
    f64 var_f3;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 var_r29;
    s32 var_r29_2;
    s32 var_r3;
    u32 var_r30;
    u32 var_r30_2;
    u8 var_r0;
    void *temp_r3_3;

    u8 *sp;
    u32 saved_reg_r29;
    u32 saved_reg_r30;
    u32 saved_reg_r31;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0x50 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, s32 *, -0x14) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -0x18) = (s32) saved_reg_r30;
    M2C_FIELD(sp, s32 *, -0x1C) = (s32) saved_reg_r29;
    if ((s8) M2C_FIELD(arg0, u8 *, 0xE2) != 0) {
        temp_r3 = M2C_FIELD(arg0, s32 *, 0x34);
        if (temp_r3 >= 0) {
            fn_800679D4((u32) temp_r3, ((s32)0), ((s32)0));
        }
        var_r30 = arg0;
        var_r29 = 0;
loop_7:
        if (var_r29 < (s8) M2C_FIELD(arg0, u8 *, 0xE3)) {
            temp_r3_2 = M2C_FIELD(var_r30, s32 *, 0x1C0);
            if (temp_r3_2 >= 0) {
                fn_800679D4((u32) temp_r3_2, ((s32)0), ((s32)0));
            }
            var_r30 += 4;
            var_r29 += 1;
            goto loop_7;
        }
        fn_8001DA20(0U, (u32) &arg_sp10);
        fn_8015E8A8(&arg_sp10, &arg_sp10, arg0 + 0x80);
        temp_f31 = M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
        fn_800315D8(arg0 + 0xC0, (u32) &arg_sp10, 0x96U, ((s32)0), lbl_8038A72C, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        temp_r3_3 = (void *) (arg0 + 0xC0);
        fn_8015E904(temp_r3_3, temp_r3_3);
        fn_80123F20(arg0 + 0xD0, arg0 + 0xC0);
        M2C_FIELD(arg0, s32 *, 0xD4) = (s32) (M2C_FIELD(arg0, s32 *, 0xD4) + 0x8000);
        if (temp_f31 < M2C_FIELD(arg0, f32 *, 0xDC)) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        M2C_FIELD(arg0, u8 *, 0xE0) = var_r0;
        if ((u8) M2C_FIELD(arg0, u8 *, 0xE0) != 0) {
            M2C_FIELD(arg0, s32 *, 0xE4) = (s32) ((lbl_8038A720 * (lbl_8038A730 * lbl_80385B08)) + (f32) M2C_FIELD(arg0, s32 *, 0xE4));
            if ((s32) M2C_FIELD(arg0, s32 *, 0xE4) > 0x18E3) {
                M2C_FIELD(arg0, s32 *, 0xE4) = 0x18E3;
            }
        } else {
            M2C_FIELD(arg0, s32 *, 0xE4) = (s32) -((lbl_8038A734 * (lbl_8038A730 * lbl_80385B08)) - (f32) M2C_FIELD(arg0, s32 *, 0xE4));
            if (M2C_FIELD(arg0, s32 *, 0xE4) & 0x8000) {
                M2C_FIELD(arg0, s32 *, 0xE4) = 0;
            }
        }
        if ((u8) M2C_FIELD(arg0, u8 *, 0xE0) != 0) {
            var_f3 = lbl_8038A710;
            var_f1 = lbl_8038A73C * lbl_80385B08;
            var_f2 = lbl_8038A738;
            M2C_FIELD(arg0, s32 *, 0xE8) = (s32) ((var_f2 * var_f1) + (f32) M2C_FIELD(arg0, s32 *, 0xE8));
            if ((s32) M2C_FIELD(arg0, s32 *, 0xE8) >= 0x8000) {
                M2C_FIELD(arg0, s32 *, 0xE8) = 0x8000;
                M2C_FIELD(arg0, s32 *, 0xEC) = (s32) ((lbl_8038A740 * (lbl_8038A744 * lbl_80385B08)) + (f32) M2C_FIELD(arg0, s32 *, 0xEC));
                if ((s32) M2C_FIELD(arg0, s32 *, 0xEC) > 0x11C7) {
                    M2C_FIELD(arg0, s32 *, 0xEC) = 0x11C7;
                }
                var_f1 = (f32) lbl_8038A710;
                var_f2 = lbl_8038A748 * lbl_80385B08;
                var_f3 = (f64) lbl_8038A740;
                M2C_FIELD(arg0, s32 *, 0xF0) = (s32) (((f32) var_f3 * var_f2) + (f32) M2C_FIELD(arg0, s32 *, 0xF0));
                if ((s32) M2C_FIELD(arg0, s32 *, 0xF0) > 0x71C) {
                    M2C_FIELD(arg0, s32 *, 0xF0) = 0x71C;
                }
            }
        } else {
            var_f3 = lbl_8038A710;
            var_f1 = lbl_8038A73C * lbl_80385B08;
            var_f2 = lbl_8038A738;
            M2C_FIELD(arg0, s32 *, 0xE8) = (s32) -((var_f2 * var_f1) - (f32) M2C_FIELD(arg0, s32 *, 0xE8));
            if (M2C_FIELD(arg0, s32 *, 0xE8) & 0x8000) {
                M2C_FIELD(arg0, s32 *, 0xE8) = 0;
                M2C_FIELD(arg0, s32 *, 0xEC) = (s32) -((lbl_8038A74C * (lbl_8038A744 * lbl_80385B08)) - (f32) M2C_FIELD(arg0, s32 *, 0xEC));
                if (M2C_FIELD(arg0, s32 *, 0xEC) & 0x8000) {
                    M2C_FIELD(arg0, s32 *, 0xEC) = 0;
                }
                var_f1 = (f32) lbl_8038A710;
                var_f2 = lbl_8038A748 * lbl_80385B08;
                var_f3 = (f64) lbl_8038A74C;
                M2C_FIELD(arg0, s32 *, 0xF0) = (s32) -(((f32) var_f3 * var_f2) - (f32) M2C_FIELD(arg0, s32 *, 0xF0));
                if (M2C_FIELD(arg0, s32 *, 0xF0) & 0x8000) {
                    M2C_FIELD(arg0, s32 *, 0xF0) = 0;
                }
            }
        }
        return fn_8008C92C(arg0 + 0x80, arg0 + 0x1E0, arg0 + 0x1F8, arg0 + 0x1D0, arg0, 6U, 0U, var_f1, var_f2, (f32) var_f3, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    }
    var_r3 = M2C_FIELD(arg0, s32 *, 0x34);
    if (var_r3 >= 0) {
        var_r3 = fn_80067A14((u32) var_r3, ((s32)0), ((s32)0));
    }
    var_r30_2 = arg0;
    var_r29_2 = 0;
loop_15:
    if (var_r29_2 < (s8) M2C_FIELD(arg0, u8 *, 0xE3)) {
        var_r3 = M2C_FIELD(var_r30_2, s32 *, 0x1C0);
        keep the source, add -opt nocse so 0 is reloaded per chain {
            var_r3 = fn_80067A14((u32) var_r3, ((s32)0), ((s32)0));
        }
        var_r30_2 += 4;
        var_r29_2 += 1;
        goto loop_15;
    }
    return (u32) var_r3;
}
