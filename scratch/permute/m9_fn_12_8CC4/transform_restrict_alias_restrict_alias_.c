#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_12_data_3A0;
__declspec(section ".data") extern f32 lbl_12_rodata_3A8;
__declspec(section ".data") extern const f32 lbl_12_rodata_3B8;
__declspec(section ".data") extern f32 lbl_12_rodata_3C4;
__declspec(section ".data") extern f32 lbl_12_rodata_3E0;
__declspec(section ".data") extern f32 lbl_12_rodata_3FC;
__declspec(section ".data") extern f32 lbl_12_rodata_414;
__declspec(section ".data") extern f32 lbl_12_rodata_46C;
__declspec(section ".data") extern f32 lbl_12_rodata_470;
__declspec(section ".data") extern f32 lbl_12_rodata_474;
__declspec(section ".data") extern f32 lbl_12_rodata_478;
__declspec(section ".data") extern f32 lbl_12_rodata_47C;
__declspec(section ".data") extern f32 lbl_12_rodata_480;
__declspec(section ".data") extern f32 lbl_12_rodata_484;
__declspec(section ".data") extern f32 lbl_12_rodata_488;
__declspec(section ".data") extern f32 lbl_12_rodata_48C;
__declspec(section ".data") extern f32 lbl_12_rodata_490;
extern M2C_UNK lbl_8021D22C;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

    extern M2C_UNK arg_sp48;
    extern M2C_UNK arg_sp44;
    extern M2C_UNK arg_sp1C;
    extern M2C_UNK arg_sp38;
    extern M2C_UNK arg_sp34;
void fn_12_8CC4(u8 * __restrict arg0, void * __restrict arg_sp0, M2C_UNK arg_sp10, s16 arg_sp18, M2C_UNK arg_sp20, f32 arg_sp2C, f32 arg_sp30, f32 arg_sp40, f32 arg_sp50, f32 arg_sp54, f32 arg_sp58, M2C_UNK arg_sp60, M2C_UNK arg_sp70, M2C_UNK arg_sp80, M2C_UNK arg_spA4) {
    u8 *self = arg0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f2;
    f32 temp_f31;
    f32 var_f1;
    f32 var_f31;
    f32 var_f31_2;
    s32 temp_r30;
    s32 temp_r8;
    u16 temp_r3;
    u8 temp_r0;
    void *temp_r6;

    u8 *sp;
    u32 saved_reg_r30;
    u32 saved_reg_r31;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0x110 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, s32 *, -0x14) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -0x18) = (s32) saved_reg_r30;
    fn_8001DA20(0U, (u32) &arg_sp70);
    temp_f31 = M2C_FIELD(self, f32 *, 0x84);
    if (fn_80122B14((u32) self) != 0) {
        if (M2C_FIELD(self, u16 *, 0x100) & 0x800) {
            M2C_FIELD(self, f32 *, 0x180) = (f32) -((lbl_12_rodata_3A8 * (M2C_FIELD(self, f32 *, 0x1F0) * lbl_80385B08)) - M2C_FIELD(self, f32 *, 0x180));
            ((s32)0);
            if (M2C_FIELD(self, f32 *, 0x180) == lbl_12_rodata_3B8) {
                M2C_FIELD(self, f32 *, 0x180) = (f32) lbl_12_rodata_3B8;
            }
        }
        fn_80123B4C((s32) self, self + 0x80, (s32) &arg_spA4, ((s32)0));
        temp_r0 = M2C_FIELD(self, u8 *, 0x1FC);
        if ((s8) temp_r0 != 2) {
            if ((s8) temp_r0 < 2) {
                if ((s8) temp_r0 != 0) {
                    if ((s8) temp_r0 < 0) {

                    } else {
                        M2C_FIELD(self, f32 *, 0x180) = (f32) -((lbl_12_rodata_3A8 * (M2C_FIELD(self, f32 *, 0x1F0) * lbl_80385B08)) - M2C_FIELD(self, f32 *, 0x180));
                        ((s32)0);
                        if (M2C_FIELD(self, f32 *, 0x180) == lbl_12_rodata_3B8) {
                            M2C_FIELD(self, f32 *, 0x180) = (f32) lbl_12_rodata_3B8;
                            M2C_FIELD(self, u8 *, 0x1FC) = 2U;
                        }
                    }
                } else {
                    fn_8015E8A8(&arg_sp60, &arg_sp70, self + 0x70);
                    temp_f1 = M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                    if (temp_f1 < lbl_12_rodata_3B8) {
                        var_f31 = -M2C_BITWISE(f32, fn_8015ECE4(temp_f1, ((s32)0), ((s32)0), ((s32)0)));
                    } else {
                        var_f31 = M2C_BITWISE(f32, fn_8015ECE4(temp_f1, ((s32)0), ((s32)0), ((s32)0)));
                    }
                    fn_8015E904(&arg_sp60, &arg_sp60);
                    ((s32)0);
                    if (var_f31 == lbl_12_rodata_46C) {
                        M2C_FIELD(self, u8 *, 0x1FC) = 1U;
                    } else {
                        M2C_FIELD(self, f32 *, 0x180) = (f32) ((lbl_12_rodata_414 * (M2C_FIELD(self, f32 *, 0x1F0) * lbl_80385B08)) + M2C_FIELD(self, f32 *, 0x180));
                        temp_f1_2 = M2C_FIELD(self, f32 *, 0x1F0);
                        if (M2C_FIELD(self, f32 *, 0x180) > temp_f1_2) {
                            M2C_FIELD(self, f32 *, 0x180) = temp_f1_2;
                        }
                    }
                }
            } else if ((s8) temp_r0 < 4) {
                temp_r8 = (M2C_FIELD(self, u8 *, 0x1FD) & 1) * 0xC;
                temp_r6 = (u8 *)&lbl_12_data_3A0 + temp_r8;
                arg_sp50 = *((u8 *)&lbl_12_data_3A0 + temp_r8);
                arg_sp54 = M2C_FIELD(temp_r6, f32 *, 4);
                arg_sp58 = M2C_FIELD(temp_r6, f32 *, 8);
                arg_sp18 = (s16) M2C_FIELD(self, s32 *, 0x1F8);
                arg_sp18 = 0;
                arg_sp1C = 0;
                fn_8001295C((s32) &arg_sp80, (s32) &arg_sp18, 4);
                fn_800131C4(&arg_sp50, &arg_sp50, &arg_sp80);
                arg_sp40 = lbl_12_rodata_3B8;
                arg_sp44 = lbl_12_rodata_478;
                arg_sp48 = lbl_12_rodata_47C;
                arg_sp40 = lbl_12_rodata_3B8 + arg_sp50;
                arg_sp44 = lbl_12_rodata_478 + arg_sp54;
                arg_sp48 = lbl_12_rodata_47C + arg_sp58;
                if (fn_801227AC(self, (s32) &arg_sp40, (s32) &lbl_12_rodata_3FC) != 0U) {
                    M2C_FIELD(self, u8 *, 0x1FD) = (u8) (M2C_FIELD(self, u8 *, 0x1FD) + 1);
                }
                fn_8015E8A8(&arg_sp60, &arg_sp70, self + 0x70);
                temp_f1_3 = M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                if (temp_f1_3 < lbl_12_rodata_3B8) {
                    var_f31_2 = -M2C_BITWISE(f32, fn_8015ECE4(temp_f1_3, ((s32)0), ((s32)0), ((s32)0)));
                } else {
                    var_f31_2 = M2C_BITWISE(f32, fn_8015ECE4(temp_f1_3, ((s32)0), ((s32)0), ((s32)0)));
                }
                fn_8015E904(&arg_sp60, &arg_sp60);
                if ((fn_8015ECBC(self + 0x110, &arg_sp60) < lbl_12_rodata_474) && (var_f31_2 > lbl_12_rodata_46C)) {
                    M2C_FIELD(self, u8 *, 0x1FC) = 0U;
                } else if ((s8) M2C_FIELD(self, u8 *, 0x1FD) >= 4) {
                    M2C_FIELD(self, u8 *, 0x1FC) = 0U;
                }
            }
        } else {
            fn_8015E8A8(&arg_sp60, &arg_sp70, self + 0x70);
            fn_8015E904(&arg_sp60, &arg_sp60);
            fn_800315D8((u32) (self + 0x110), (u32) &arg_sp60, 0x96U, ((s32)0), lbl_12_rodata_470, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            temp_r30 = M2C_FIELD(self, s32 *, 0x90);
            fn_80123F20((s32) (self + 0x90), (s32) (self + 0x110));
            M2C_FIELD(self, s32 *, 0x1F8) = (s32) M2C_FIELD(self, s32 *, 0x90);
            M2C_FIELD(self, s32 *, 0x90) = temp_r30;
            if (fn_8015ECBC(self + 0x110, &arg_sp60) > lbl_12_rodata_474) {
                M2C_FIELD(self, u8 *, 0x1FD) = 0U;
                M2C_FIELD(self, u8 *, 0x1FC) = 3U;
            }
        }
    } else {
        fn_80123B4C((s32) self, self + 0x80, (s32) &arg_spA4, ((s32)0));
    }
    temp_f1_4 = M2C_FIELD(self, f32 *, 0x180);
    if (lbl_12_rodata_3B8 != temp_f1_4) {
        M2C_FIELD(self, s32 *, 0x1F4) = (s32) ((lbl_12_rodata_480 * (((lbl_12_rodata_484 * temp_f1_4) / lbl_12_rodata_488) / lbl_12_rodata_48C) * lbl_80385B08) + (f32) M2C_FIELD(self, s32 *, 0x1F4));
    }
    fn_80124060((s32) self, (s32) (self + 0x80), 0x3F, ((s32)0));
    temp_r3 = M2C_FIELD(self, u16 *, 0x100);
    if (temp_r3 & 0x4000) {
        if (temp_r3 & 0x2000) {
            arg_sp30 = M2C_FIELD(self, f32 *, 0x80);
            temp_f2 = M2C_FIELD(self, f32 *, 0x84);
  arg_sp38 = M2C_FIELD(self, f32 *, 0x88);
             arg_sp34 = temp_f2;
            arg_sp34 = temp_f2 + lbl_12_rodata_490;
            fn_8009145C(0x46U, (u32) &arg_sp30, 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_12_rodata_3C4, lbl_12_rodata_3B8);
            fn_80160E14(M2C_FIELD(self, u32 *, 0xA8), -1U, (u32) &arg_sp20);
            if (lbl_12_rodata_3B8 != arg_sp2C) {
                var_f1 = lbl_12_rodata_3E0 * arg_sp2C;
            } else {
                *((s32 *) &var_f1) = lbl_12_rodata_3C4;
            }
            fn_800D335C((u32) &arg_sp10, 0U, 0U, 0x18U, (u32) &arg_sp30, 0U, 0U, 1U, var_f1);
            fn_80121C0C((u32) &arg_sp30, (u32) &lbl_8021D22C, 3U);
            M2C_FIELD(self, u16 *, 0x100) = (u16) (M2C_FIELD(self, u16 *, 0x100) & 0xFFFFDFFF);
            if ((s8) M2C_FIELD(self, u8 *, 0x1FE) != 0) {
                fn_80121A08((s32) (self + 0x80), 0x18);
            }
        } else {
            fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
        }
    }
}
