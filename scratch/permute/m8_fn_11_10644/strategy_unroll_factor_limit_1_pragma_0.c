#pragma ppc_unroll_factor_limit 1
#include "types.h"

s32 fn_11_3D880(s32, M2C_UNK);                      /* extern */
M2C_UNK fn_11_3E3F8(f32);                           /* extern */
M2C_UNK fn_11_3E51C(void *);                        /* extern */
M2C_UNK fn_11_3E554(void *);                        /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_ADC;
__declspec(section ".data") extern f32 lbl_11_rodata_AE0;
__declspec(section ".data") extern f32 lbl_11_rodata_B18;
__declspec(section ".data") extern f32 lbl_11_rodata_B1C;
__declspec(section ".data") extern f32 lbl_11_rodata_B20;
extern M2C_UNK lbl_802A2B50;

void fn_11_10644(u8 * __restrict arg0, void * __restrict arg_sp0, f32 arg_sp10, f32 arg_sp14) {
    u8 *self = arg0;
    f32 temp_f1;
    s32 temp_ret;
    u32 temp_r3;
    u8 var_r0;

    u8 *sp;
    u32 saved_reg_r31;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0x40 - ((s32) sp & ~0xFFFFFFF0))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, s32 *, -0x14) = (s32) saved_reg_r31;
    fn_80070C78(self + 0x80, (s32) &lbl_11_rodata_AE0, (s32) &lbl_11_rodata_B18);
    temp_f1 = M2C_BITWISE(f32, fn_80070B80(((s32)0)));
    ((s32)0);
    if (temp_f1 != lbl_11_rodata_ADC) {
        fn_8015D214(self + 0x40);
        temp_r3 = fn_8001DBB8(0U);
        if ((temp_r3) && ((s8) M2C_FIELD(temp_r3, u8 *, 0x3A0) == 0)) {
            fn_8015CD34();
            fn_8015CDF8();
            fn_8015CE2C();
            fn_8015EA1C(&arg_sp10, &lbl_802A2B50, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            var_r0 = 0;
            ((s32)0);
            if (lbl_11_rodata_ADC == arg_sp10) {
                ((s32)0);
                if (arg_sp10 == lbl_11_rodata_B1C) {
                    ((s32)0);
                    if (lbl_11_rodata_ADC == arg_sp14) {
                        ((s32)0);
                        if (arg_sp14 == lbl_11_rodata_B20) {
                            var_r0 = 1;
                        }
                    }
                }
            }
            M2C_FIELD(self, s32 *, 0x150) = (s32) (var_r0 != 0);
            fn_8015CD98();
        } else {
            M2C_FIELD(self, s32 *, 0x150) = 0;
        }
        fn_11_3E3F8(M2C_FIELD(self, f32 *, 0x104));
        fn_11_3E554(self);
        ((s32)0);
        if (temp_f1 == lbl_11_rodata_AE0) {
            fn_80162108();
            fn_80162108();
            fn_80162108();
            fn_8016213C(0x6BD, 0x6BE, ((s32)0));
        } else {
            temp_ret = fn_11_3D880(M2C_FIELD(self, s32 *, 0x100), 1);
            fn_801621B0(temp_ret, (s32) (u32) (u64) temp_ret);
        }
        fn_11_3E51C(self);
    }
}
