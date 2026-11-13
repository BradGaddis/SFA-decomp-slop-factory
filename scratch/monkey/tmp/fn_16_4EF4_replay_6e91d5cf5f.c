#include "types.h"

f32 fn_16_55B8(void *, f32 *, f32);                 /* extern */
__declspec(section ".data") extern f32 lbl_16_rodata_340;
__declspec(section ".data") extern f32 lbl_16_rodata_344;
__declspec(section ".data") extern f32 lbl_16_rodata_348;
__declspec(section ".data") extern f32 lbl_16_rodata_34C;
__declspec(section ".data") extern f32 lbl_16_rodata_350;
__declspec(section ".data") extern f32 lbl_16_rodata_354;
extern f32 lbl_80385B08;

    extern M2C_UNK arg_sp28;
    extern M2C_UNK arg_sp24;
    extern M2C_UNK arg_sp34;
    extern M2C_UNK arg_sp30;
void fn_16_4EF4(u8 * __restrict arg0, void * __restrict arg1, f32 farg0, f32 farg1, void * __restrict arg_sp0, s32 arg_sp10, M2C_UNK arg_sp14, f32 arg_sp20, f32 arg_sp2C, f32 arg_sp40, f32 arg_sp44, f32 arg_sp48, f32 arg_sp50, f32 arg_sp54, f32 arg_sp58, M2C_UNK arg_sp60, s16 arg_sp64) {
    u8 *self = arg0;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f31;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    s32 temp_r23;
    s32 var_r28;
    s32 var_r31;
    u16 var_r3;
    u16 var_r4;
    u8 temp_r0;
    void *temp_r3;
    void *temp_r3_2;
    u8 *var_r29;
    u8 *var_r30;

    u8 *sp;
    u32 saved_reg_f29;
    u32 saved_reg_f30;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0x100 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(sp, f64 *, -0x30) = (f64) saved_reg_f29;
    temp_r0 = M2C_FIELD(self, u8 *, 0x1E4);
    temp_f5 = M2C_FIELD(self, f32 *, 0x1D0) + M2C_FIELD(self, f32 *, 0x1D4);
    temp_f7 = M2C_FIELD(self, f32 *, 0x1D8);
    temp_f6 = M2C_FIELD(self, f32 *, 0x1DC);
    temp_f31 = (lbl_16_rodata_340 + ((temp_f6 + (temp_f7 + temp_f5)) / lbl_16_rodata_344)) * farg1;
    if ((s8) temp_r0 != 1) {
        if ((s8) temp_r0 < 1) {
            if ((s8) temp_r0 < 0) {

            } else {
                temp_f0 = temp_f7 + temp_f6;
                if ((temp_f5 > farg0) || (temp_f0 > farg0)) {
                    if (temp_f5 > temp_f0) {
                        M2C_FIELD(self, u8 *, 0x1E5) = 0U;
                    } else {
                        M2C_FIELD(self, u8 *, 0x1E5) = 2U;
                    }
                    temp_r3 = self + (((s8) M2C_FIELD(self, u8 *, 0x1E5) * 0x70) + 0x10);
                    M2C_FIELD(temp_r3, f32 *, 0x34) = (f32) lbl_16_rodata_348;
                    M2C_FIELD(temp_r3, f32 *, 0x40) = (f32) M2C_FIELD(temp_r3, f32 *, 0x20);
                    M2C_FIELD(temp_r3, f32 *, 0x44) = (f32) M2C_FIELD(temp_r3, f32 *, 0x24);
                    M2C_FIELD(temp_r3, f32 *, 0x48) = (f32) M2C_FIELD(temp_r3, f32 *, 0x28);
                    M2C_FIELD((self + (s8) M2C_FIELD(self, u8 *, 0x1E5)), s8 *, 0x1E0) = 0;
                    M2C_FIELD(self, f32 *, 0x1E8) = (f32) (lbl_16_rodata_34C * farg1);
                    M2C_FIELD(self, u8 *, 0x1E4) = (u8) (M2C_FIELD(self, u8 *, 0x1E4) + 1);
                }
            }
        } else if ((s8) temp_r0 < 3) {
            if ((s8) M2C_FIELD((self + (s8) M2C_FIELD(self, u8 *, 0x1E5)), u8 *, 0x1E0) != 0) {
                M2C_FIELD(self, u8 *, 0x1E4) = 0U;
            }
        }
    } else {
        M2C_FIELD(self, f32 *, 0x1E8) = (f32) -((lbl_80385B08 * temp_f31) - M2C_FIELD(self, f32 *, 0x1E8));
        ((s32)0);
        if (M2C_FIELD(self, f32 *, 0x1E8) == lbl_16_rodata_348) {
            M2C_FIELD(self, u8 *, 0x1E5) = (u8) ((M2C_FIELD(self, u8 *, 0x1E5) + 1) & 3);
            temp_r3_2 = self + (((s8) M2C_FIELD(self, u8 *, 0x1E5) * 0x70) + 0x10);
            M2C_FIELD(temp_r3_2, f32 *, 0x34) = (f32) lbl_16_rodata_348;
            M2C_FIELD(temp_r3_2, f32 *, 0x40) = (f32) M2C_FIELD(temp_r3_2, f32 *, 0x20);
            M2C_FIELD(temp_r3_2, f32 *, 0x44) = (f32) M2C_FIELD(temp_r3_2, f32 *, 0x24);
            M2C_FIELD(temp_r3_2, f32 *, 0x48) = (f32) M2C_FIELD(temp_r3_2, f32 *, 0x28);
            M2C_FIELD((self + (s8) M2C_FIELD(self, u8 *, 0x1E5)), s8 *, 0x1E0) = 0;
            M2C_FIELD(self, u8 *, 0x1E4) = (u8) (M2C_FIELD(self, u8 *, 0x1E4) + 1);
        }
    }
    fn_8015D214(M2C_FIELD(self, s32 *, 0));
    var_r30 = self;
    var_r29 = self;
    var_r28 = 0;
    var_r31 = 0;
    do {
        fn_8015EA1C(var_r30 + 0x20, M2C_FIELD(self, s32 *, 4) + var_r31, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        fn_8015EA1C(&arg_sp50, M2C_FIELD(self, s32 *, 4) + (var_r31 + 0x10), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        fn_8015E8DC(&arg_sp40, arg1, ((s32)0));
        temp_r23 = var_r28 + 0x1E0;
        temp_f1 = arg_sp58;
        arg_sp50 += arg_sp40;
        arg_sp54 += arg_sp44;
        arg_sp58 = temp_f1 + arg_sp48;
        if ((s8) *(self + temp_r23) == 0) {
            *(self + temp_r23) = (s8) fn_16_55B8(var_r30 + 0x10, &arg_sp50, temp_f31);
            if ((s8) *(self + temp_r23) != 0) {
                arg_sp2C = M2C_FIELD(var_r30, f32 *, 0x60);
                arg_sp30 = M2C_FIELD(var_r30, f32 *, 0x64) - lbl_16_rodata_350;
                arg_sp34 = M2C_FIELD(var_r30, f32 *, 0x68);
                fn_800CC16C((u32) &arg_sp2C, M2C_FIELD(var_r30, u32 *, 0x7C), 0U, 1U, ((s32)0), lbl_16_rodata_354);
                fn_8009145C(0x5EU, (u32) (var_r30 + 0x60), 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_16_rodata_340, lbl_16_rodata_348);
            }
        } else {
            arg_sp20 = M2C_FIELD(var_r30, f32 *, 0x30);
            arg_sp24 = M2C_FIELD(var_r30, f32 *, 0x34);
            arg_sp28 = M2C_FIELD(var_r30, f32 *, 0x38);
            arg_sp24 = lbl_16_rodata_350 + M2C_BITWISE(f32, fn_80066520((u32) &arg_sp20, (u32) &arg_sp60, M2C_FIELD(var_r30, u32 *, 0x10), 1U, temp_f1));
            M2C_FIELD(var_r30, f32 *, 0x34) = fn_800317AC(0x2F8, (s32) &lbl_16_rodata_348, (s32) &lbl_16_rodata_350, ((s32)0));
            M2C_FIELD(var_r30, u32 *, 0x7C) = (u32) arg_sp64;
        }
        fn_8015E8A8(&arg_sp14, var_r30 + 0x30, var_r30 + 0x20);
        temp_f1_2 = M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
        fn_800319F0((u32) &arg_sp10, (u32) (var_r30 + 0x74), (u32) &arg_sp14, temp_f1_2, ((s32)0), ((s32)0), ((s32)0));
        fn_80031490((u32) (var_r30 + 0x6C), (u32) (var_r30 + 0x70), M2C_FIELD(var_r30, f32 *, 0x3C), M2C_FIELD(var_r30, f32 *, 0x40), temp_f1_2);
        M2C_FIELD(var_r30, s32 *, 0x6C) = (s32) (u16) (arg_sp10 - M2C_FIELD(var_r30, s32 *, 0x6C));
        M2C_FIELD(var_r30, s32 *, 0x70) = (s32) -M2C_FIELD(var_r30, s32 *, 0x70);
        fn_8015E8A8(&arg_sp50, &arg_sp50, var_r30 + 0x20);
        var_r4 = fn_80031F94(arg_sp50, arg_sp58) - M2C_FIELD(var_r30, s32 *, 0x74);
        if ((s32) var_r4 >= 0x8000) {
            var_r4 = 0x10000 - var_r4;
        }
        var_r3 = M2C_FIELD(var_r30, s32 *, 0x70) - 0x4000;
        if ((s32) var_r3 >= 0x8000) {
            var_r3 = 0x10000 - var_r3;
        }
        var_r28 += 1;
        var_r31 += 0x30;
        var_r30 += 0x70;
        M2C_FIELD(var_r29, f32 *, 0x1D0) = (f32) (var_r4 + var_r3);
        var_r29 += 4;
    } while (var_r28 < 4);
}
