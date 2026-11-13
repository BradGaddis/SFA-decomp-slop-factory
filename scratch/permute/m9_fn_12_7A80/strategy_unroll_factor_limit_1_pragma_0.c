#pragma ppc_unroll_factor_limit 1
#include "types.h"

M2C_UNK fn_12_8868(void *, M2C_UNK *, f32 *, f32 *, f32 *, f32 *, f32, f32, f32); /* extern */
__declspec(section ".data") extern f32 lbl_12_rodata_3B8;
__declspec(section ".data") extern const f32 lbl_12_rodata_3C4;
__declspec(section ".data") extern f32 lbl_12_rodata_3E0;
__declspec(section ".data") extern f32 lbl_12_rodata_3E8;
__declspec(section ".data") extern f32 lbl_12_rodata_408;
__declspec(section ".data") extern f32 lbl_12_rodata_40C;
__declspec(section ".data") extern f32 lbl_12_rodata_410;
__declspec(section ".data") extern f32 lbl_12_rodata_414;
extern M2C_UNK lbl_8021D22C;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

    extern M2C_UNK arg_sp38;
    extern M2C_UNK arg_sp34;
void fn_12_7A80(u8 * __restrict arg0, void * __restrict arg_sp0, M2C_UNK arg_sp10, M2C_UNK arg_sp20, f32 arg_sp2C, f32 arg_sp30, M2C_UNK arg_sp40, M2C_UNK arg_sp50) {
    u8 *self = arg0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f31;
    f32 var_f1;
    u16 temp_r3;
    u32 *temp_r30;
    u32 *temp_r4;
    u32 *temp_r9;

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
    temp_r4 = M2C_FIELD(self, u32 **, 0x10);
    if (((u32) M2C_FIELD((u32) self, u32 *, 0x150) != (u32) temp_r4) || ((u32) M2C_FIELD(self, u32 *, 0x154) != (u32) *temp_r4)) {
        fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
        return;
    }
    fn_801243BC(self + 0xE8);
    temp_r30 = M2C_FIELD(self, u32 **, 0x10);
    if ((s32) M2C_FIELD(temp_r30, u8 *, 0xFE) == 1) {
        fn_8001DA20(0U, (u32) &arg_sp40);
        fn_8015E8A8(&arg_sp50, &arg_sp40, self + 0x70);
        temp_f31 = M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
        fn_8015E904(&arg_sp50, &arg_sp50);
        fn_800315D8((u32) (self + 0x110), (u32) &arg_sp50, 0x1AEU, ((s32)0), lbl_12_rodata_3E8, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        fn_80123F20((s32) (self + 0x90), (s32) (self + 0x110));
        M2C_FIELD(self, s32 *, 0x90) = (s32) (M2C_FIELD(self, s32 *, 0x90) - M2C_FIELD(temp_r30, s32 *, 0x90));
        M2C_FIELD(self, s32 *, 0x94) = (s32) (M2C_FIELD(self, s32 *, 0x94) - M2C_FIELD(temp_r30, s32 *, 0x94));
        M2C_FIELD(self, s32 *, 0x98) = (s32) (M2C_FIELD(self, s32 *, 0x98) - M2C_FIELD(temp_r30, s32 *, 0x98));
        temp_f1 = M2C_FIELD(self, f32 *, 0x11C);
        temp_r9 = M2C_FIELD(self, u32 **, 0x10);
        ((s32)0);
        if (temp_f1 == lbl_12_rodata_3B8) {
            temp_f1_2 = M2C_FIELD(temp_r9, f32 *, 0x1C8);
            ((s32)0);
            if (temp_f1_2 == lbl_12_rodata_3B8) {
                M2C_FIELD(temp_r9, f32 *, 0x1C8) = (f32) lbl_12_rodata_3B8;
                arg_sp30 = lbl_12_rodata_408;
                *((s32 *) &arg_sp34) = lbl_12_rodata_40C;
                *((s32 *) &arg_sp38) = lbl_12_rodata_410;
                fn_12_8868(self, &arg_sp50, &arg_sp30, &lbl_12_rodata_414, &lbl_12_rodata_40C, &lbl_12_rodata_408, temp_f31, lbl_12_rodata_414, lbl_12_rodata_40C);
            } else {
                M2C_FIELD(temp_r9, f32 *, 0x1C8) = (f32) (temp_f1_2 - lbl_80385B08);
            }
        } else {
            M2C_FIELD(self, f32 *, 0x11C) = (f32) (temp_f1 - lbl_80385B08);
        }
    }
    fn_80124060((s32) self, (s32) (self + 0x70), 0x40, ((s32)0));
    temp_r3 = M2C_FIELD(self, u16 *, 0x100);
    if (temp_r3 & 0x4000) {
        if (temp_r3 & 0x2000) {
            fn_8009145C(0x46U, (u32) (self + 0x70), 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_12_rodata_3C4, lbl_12_rodata_3B8);
            fn_80160E14(M2C_FIELD(self, u32 *, 0xA8), -1U, (u32) &arg_sp20);
            if (lbl_12_rodata_3B8 != arg_sp2C) {
                var_f1 = lbl_12_rodata_3E0 * arg_sp2C;
            } else {
                var_f1 = lbl_12_rodata_3C4;
            }
            fn_800D335C((u32) &arg_sp10, 0U, 0U, 0x18U, (u32) (self + 0x70), 0U, 0U, 1U, var_f1);
            M2C_FIELD(self, u16 *, 0x100) = (u16) (M2C_FIELD(self, u16 *, 0x100) & 0xFFFFDFFF);
            fn_80121C0C((u32) (self + 0x70), (u32) &lbl_8021D22C, 5U);
            return;
        }
        fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
    }
}
