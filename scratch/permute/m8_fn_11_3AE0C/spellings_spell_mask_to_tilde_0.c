#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_11_rodata_15A4;
__declspec(section ".data") extern const f32 lbl_11_rodata_15C8;
__declspec(section ".data") extern f32 lbl_11_rodata_15D4;
__declspec(section ".data") extern f32 lbl_11_rodata_15D8;
__declspec(section ".data") extern f32 lbl_11_rodata_15F0;
__declspec(section ".data") extern f32 lbl_11_rodata_15F4;
__declspec(section ".data") extern f32 lbl_11_rodata_15F8;
__declspec(section ".data") extern f32 lbl_11_rodata_15FC;
__declspec(section ".data") extern f32 lbl_11_rodata_1600;
__declspec(section ".data") extern f32 lbl_11_rodata_1604;

    extern M2C_UNK arg_sp88;
    extern M2C_UNK arg_sp84;
    extern M2C_UNK arg_sp5C;
    extern M2C_UNK arg_sp7C;
    extern M2C_UNK arg_sp78;
    extern M2C_UNK arg_sp1C;
    extern M2C_UNK arg_sp24;
    extern M2C_UNK arg_sp2C;
    extern M2C_UNK arg_sp3C;
    extern M2C_UNK arg_sp44;
void fn_11_3AE0C(u8 * __restrict arg0, void * __restrict arg1, s32 arg2, f32 farg0, void * __restrict arg_sp0, M2C_UNK arg_sp10, u32 * __restrict arg_sp18, u32 * __restrict arg_sp20, u32 * __restrict arg_sp28, u32 * __restrict arg_sp30, u32 arg_sp34, u32 * __restrict arg_sp38, u32 * __restrict arg_sp40, u32 * __restrict arg_sp48, u32 arg_sp4C, u32 * __restrict arg_sp50, u32 arg_sp54, s16 arg_sp58, u32 * __restrict arg_sp60, u32 arg_sp64, f32 arg_sp68, f32 arg_sp6C, f32 arg_sp70, f32 arg_sp74, f32 arg_sp80, M2C_UNK arg_sp90) {
    u8 *self = arg0;
    u32 *var_r5;
    u32 *var_r6;
    u32 var_r29;
    u8 var_r3;
    u8 var_r4;
    u8 var_r4_2;
    u8 var_r8;
    u8 *temp_r3;
    void *temp_r3_2;

    u8 *sp;
    u32 saved_reg_r28;
    u32 saved_reg_r29;
    u32 saved_reg_r30;
    u32 saved_reg_r31;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0xC0 - ((s32) sp & ~0xFFFFFFF0))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, s32 *, -0x14) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -0x18) = (s32) saved_reg_r30;
    M2C_FIELD(sp, s32 *, -0x1C) = (s32) saved_reg_r29;
    M2C_FIELD(sp, s32 *, -0x20) = (s32) saved_reg_r28;
    arg_sp60 = NULL;
    arg_sp64 = -1U;
    var_r29 = 0x22D;
    temp_r3 = (unsigned char *) (fn_8003E944(0));
    if (temp_r3 != NULL) {
        fn_8015E8A8(&arg_sp90, arg1, temp_r3 + 0x40);
        ((s32)0);
        if (M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0))) == lbl_11_rodata_15F0) {
            var_r29 = 0x22E;
        }
    }
    if (arg2 == 0) {
        fn_800D335C((u32) &arg_sp50, 0U, 0U, var_r29, (u32) arg1, 0U, 0U, 1U, farg0);
        arg_sp60 = arg_sp50;
        *((s32 *) &arg_sp64) = arg_sp54;
        arg_sp80 = M2C_FIELD(arg1, f32 *, 0);
        arg_sp84 = M2C_FIELD(arg1, f32 *, 4);
        arg_sp88 = M2C_FIELD(arg1, f32 *, 8);
    } else if ((s16) M2C_FIELD(self, s16 *, 0xF4) == 0x32) {
        *((s32 *) &arg_sp74) = lbl_11_rodata_15D8;
        arg_sp78 = lbl_11_rodata_15F4;
        arg_sp7C = lbl_11_rodata_15D8;
        arg_sp58 = 0;
        arg_sp58 = 0;
        arg_sp5C = -0x8000;
        fn_800D335C((u32) &arg_sp48, 0U, (u32) self, var_r29, (u32) &arg_sp74, (u32) &arg_sp58, 0U, 1U, lbl_11_rodata_15F8);
        arg_sp60 = arg_sp48;
        arg_sp64 = arg_sp4C;
        arg_sp40 = arg_sp48;
        arg_sp44 = arg_sp4C;
        fn_800D2EF8(&arg_sp40, (s32) (self + 0x40));
        if ((s32) var_r29 == 0x22E) {
            arg_sp38 = arg_sp60;
            arg_sp3C = arg_sp64;
            fn_800D245C(&arg_sp38);
        }
        arg_sp80 = M2C_FIELD(arg1, f32 *, 0);
        arg_sp84 = M2C_FIELD(arg1, f32 *, 4);
        arg_sp88 = M2C_FIELD(arg1, f32 *, 8);
    } else {
        arg_sp68 = M2C_FIELD(&lbl_11_rodata_15A4, f32 *, 0);
        arg_sp6C = M2C_FIELD(&lbl_11_rodata_15A4, f32 *, 4);
        arg_sp70 = M2C_FIELD(&lbl_11_rodata_15A4, f32 *, 8);
        arg_sp68 = M2C_FIELD(arg1, f32 *, 0);
        arg_sp6C = lbl_11_rodata_15FC + M2C_FIELD(arg1, f32 *, 4);
        arg_sp70 = M2C_FIELD(arg1, f32 *, 8);
        fn_800D335C((u32) &arg_sp30, (u32) &arg_sp60, 0U, 0x29DU, (u32) &arg_sp68, 0U, 0U, 1U, lbl_11_rodata_15D4);
        var_r3 = 0;
        arg_sp60 = arg_sp30;
        arg_sp64 = arg_sp34;
        if ((arg_sp30 != NULL) && ((u32) *arg_sp30 == arg_sp34)) {
            var_r3 = 1;
        }
        if (var_r3 != 0) {
            arg_sp28 = arg_sp60;
            arg_sp2C = arg_sp64;
            fn_800D2718(&arg_sp28, (s32) &lbl_11_rodata_1600);
            arg_sp20 = arg_sp60;
            arg_sp24 = arg_sp64;
            fn_800D23DC(&arg_sp20);
            arg_sp18 = arg_sp60;
            arg_sp1C = arg_sp64;
            fn_800D1780((u32) &arg_sp18, 0x1EU, 0x32U, 0xFFU, 0x64U, -1U);
            var_r5 = arg_sp60;
            var_r4 = 0;
            if ((var_r5 != NULL) && ((u32) *var_r5 == arg_sp64)) {
                var_r4 = 1;
            }
            if (var_r4 != 0) {

            } else {
                var_r5 = NULL;
            }
            temp_r3_2 = M2C_FIELD(var_r5, void **, 0x1D8);
            M2C_FIELD(temp_r3_2, s32 *, 0x1C) = 1;
            M2C_FIELD(temp_r3_2, s32 *, 0x10) = 1;
        }
        arg_sp6C = lbl_11_rodata_1604 + M2C_FIELD(arg1, f32 *, 4);
        fn_800D335C((u32) &arg_sp10, 0U, 0U, 0x161U, (u32) &arg_sp68, 0U, 0U, 1U, lbl_11_rodata_15C8);
        arg_sp80 = arg_sp68;
        arg_sp84 = arg_sp6C;
        arg_sp88 = arg_sp70;
    }
    var_r6 = arg_sp60;
    var_r4_2 = 0;
    if ((var_r6 != NULL) && ((u32) *var_r6 == arg_sp64)) {
        var_r4_2 = 1;
    }
    if (var_r4_2) {
        var_r8 = 0;
        if ((var_r6 != NULL) && ((u32) *var_r6 == arg_sp64)) {
            var_r8 = 1;
        }
        if (var_r8 != 0) {

        } else {
            var_r6 = NULL;
        }
        fn_8009145C(0x28U, (u32) &arg_sp80, 0U, (u32) var_r6, ((s32)0), (u32) var_r8, ((s32)0), lbl_11_rodata_15C8, lbl_11_rodata_15D8);
    }
}
