#include "types.h"

u32 fn_8011497C();                                  /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A3050;
extern f32 lbl_8038A7F4;
extern const f32 lbl_8038A80C;
extern f64 lbl_8038A828;
extern f32 lbl_8038A830;
extern const f32 lbl_8038A834;

    extern M2C_UNK arg_sp38;
    extern M2C_UNK arg_sp34;
u32 fn_80122848(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, void *arg_sp0, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp30) {
    f32 temp_f30;
    s32 temp_r29;
    u32 temp_r3;
    u8 temp_r0;

    u8 *sp;
    u32 saved_reg_r29;
    u32 saved_reg_r30;
    u32 saved_reg_r31;
    u32 saved_reg_f30;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0x80 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(sp, s32 *, -0x24) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -0x28) = (s32) saved_reg_r30;
    M2C_FIELD(sp, s32 *, -0x2C) = (s32) saved_reg_r29;
    fn_8001DA20(0U, (u32) &arg_sp20);
    arg_sp30 = arg_sp20 - M2C_FIELD(arg0, f32 *, 0x70);
    arg_sp34 = arg_sp24 - M2C_FIELD(arg0, f32 *, 0x74);
    arg_sp38 = arg_sp28 - M2C_FIELD(arg0, f32 *, 0x78);
    temp_f30 = M2C_BITWISE(f32, fn_8015ECE4(arg_sp28, arg_sp24, ((s32)0), ((s32)0)));
    fn_8015E904(&arg_sp30, &arg_sp30);
    if (fn_8015ECBC(arg0 + 0x110, &arg_sp30) > M2C_FIELD(arg0, f32 *, 0x1CC)) {
        ((s32)0);
        if (((f32) M2C_FIELD(((u8 *)&lbl_802A3050 + (M2C_FIELD(arg0, s16 *, 0x1C4) * 0x28)), s16 *, 2) == temp_f30) && (temp_f30 > M2C_FIELD(arg0, f32 *, 0x1D0))) {
            temp_r29 = arg0 + 0x40;
            fn_8015D214(temp_r29);
            fn_8015EAE8(&arg_sp10, (void *) arg1);
            arg_sp10 += M2C_FIELD(temp_r29, f32 *, 0x30);
            arg_sp14 += M2C_FIELD(temp_r29, f32 *, 0x34);
            arg_sp18 += M2C_FIELD(temp_r29, f32 *, 0x38);
            if (M2C_FIELD(arg0, u16 *, 0x100) & 2) {
                /* add `extern f32 fn_8011497C(s32);` at file scope if retail shows a bare `bl` with no conversion */
                temp_r3 = fn_8011497C();
                if (temp_r3 != 0) {
                    fn_80030E34((u32) &arg_sp30, (u32) &arg_sp10, temp_r3, (u32) &arg_sp20, (f32) *((u8 *)&lbl_802A3050 + (M2C_FIELD(arg0, s16 *, 0x1C4) * 0x28)) / lbl_8038A830, (f32) lbl_8038A828, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                } else {
                    arg_sp30 = M2C_FIELD(arg0, f32 *, 0x110);
                    arg_sp34 = M2C_FIELD(arg0, f32 *, 0x114);
                    arg_sp38 = M2C_FIELD(arg0, f32 *, 0x118);
                }
            } else {
                arg_sp30 = M2C_FIELD(arg0, f32 *, 0x110);
                arg_sp34 = M2C_FIELD(arg0, f32 *, 0x114);
                arg_sp38 = M2C_FIELD(arg0, f32 *, 0x118);
            }
            temp_r0 = M2C_FIELD(arg0, u8 *, 0x1C6);
            if ((s8) temp_r0 > 1) {
                fn_80115770((u32) &arg_sp30, (u32) &arg_sp30, lbl_8038A834 * (f32) (s8) temp_r0);
            }
            M2C_FIELD(arg0, f32 *, 0x11C) = M2C_BITWISE(f32, fn_800284DC(arg0, (u32) &arg_sp10, (u32) &arg_sp30, (u32) M2C_FIELD(arg0, s16 *, 0x1C4)));
            fn_800CF3D0(arg0, (u32) M2C_FIELD(arg0, s16 *, 0x1C4), arg0 + 0x40, arg1, 1U, lbl_8038A7F4);
            if ((s8) M2C_FIELD(arg0, u8 *, 0x1C6) > 1) {
                M2C_FIELD(arg0, u8 *, 0x1C7) = (u8) (M2C_FIELD(arg0, u8 *, 0x1C7) - 1);
                if ((s8) M2C_FIELD(arg0, u8 *, 0x1C7) > 0) {
                    M2C_FIELD(arg0, f32 *, 0x1C8) = farg0;
                    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_8038A80C;
                } else {
                    M2C_FIELD(arg0, u8 *, 0x1C7) = (u8) M2C_FIELD(arg0, u8 *, 0x1C6);
                }
            }
            return 1U;
        }
    }
    return 0U;
}
