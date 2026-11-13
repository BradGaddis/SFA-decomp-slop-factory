#pragma ppc_unroll_factor_limit 1
#include "types.h"

u64 memset(void **, M2C_UNK, M2C_UNK);              /* extern */
__declspec(section ".data") extern const f32 lbl_11_rodata_16D0;
__declspec(section ".data") extern const f32 lbl_11_rodata_16D4;
__declspec(section ".data") extern f64 lbl_11_rodata_16E8;
__declspec(section ".data") extern const f32 lbl_11_rodata_16F4;
__declspec(section ".data") extern const f32 lbl_11_rodata_16F8;
__declspec(section ".data") extern const f32 lbl_11_rodata_16FC;
__declspec(section ".data") extern const f32 lbl_11_rodata_170C;
__declspec(section ".data") extern const f32 lbl_11_rodata_1710;
extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AF4;
extern const f32 lbl_80385B08;

    extern M2C_UNK arg_sp34;
    extern M2C_UNK arg_sp50;
    extern M2C_UNK arg_sp54;
    extern M2C_UNK arg_sp58;
    extern M2C_UNK arg_sp1C;
    extern M2C_UNK arg_sp40;
    extern M2C_UNK arg_sp3C;
    extern M2C_UNK arg_sp38;
    extern M2C_UNK arg_sp94;
void fn_11_42CB0(u8 *arg0, void *arg_sp0, M2C_UNK arg_sp10, s16 arg_sp18, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, void *arg_sp30, M2C_UNK arg_sp5C, M2C_UNK arg_sp64, M2C_UNK arg_sp70, s32 arg_sp90) {
    u16 s0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f4;
    f32 var_f1;
    s16 temp_r3_5;
    u16 temp_r29;
    u32 temp_r31;
    u32 temp_r3;
    u32 temp_r3_3;
    u32 temp_r4;
    u32 temp_ret;
    u32 temp_ret_2;
    void *temp_r3_2;
    void *temp_r3_4;
    u32 b0;

    u8 *sp;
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
    temp_ret = fn_8001DB04(0U);
    *((s32 *) &temp_r3) = temp_ret;
    if (temp_r3 != 0) {
        temp_f2 = M2C_FIELD(arg0, f32 *, 0x130);
        if (temp_f2 > lbl_11_rodata_16D0) {
            M2C_FIELD(arg0, f32 *, 0x130) = (f32) (temp_f2 - lbl_80385B08);
            ((s32)0);
            if (M2C_FIELD(arg0, f32 *, 0x130) == lbl_11_rodata_16D0) {
                M2C_FIELD(arg0, f32 *, 0x130) = (f32) lbl_11_rodata_16D0;
                M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) | 2);
                fn_800D12C0((s32) arg0, (s32) M2C_FIELD(arg0, u16 *, 0x108), (s32) (arg0 + 0x40), 0, 1);
                fn_80026310((u32) arg0, 5U, (u32) (arg0 + 0x80), (u32) M2C_FIELD(arg0, u16 *, 0x108), ((s32)0), ((s32)0));
            }
        } else {
            temp_r31 = fn_8001F194((u32) M2C_FIELD(arg0, u16 *, 0x108), (u32) (u64) temp_ret);
            fn_8015E8A8(&arg_sp20, temp_r3 + 0x80, arg0 + 0x80);
            var_f1 = M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
            if (var_f1 < lbl_11_rodata_16FC) {
                var_f1 = lbl_11_rodata_16FC;
            } else if (var_f1 > lbl_11_rodata_170C) {
                var_f1 = lbl_11_rodata_170C;
            }
            arg_sp20 = M2C_FIELD(temp_r3, f32 *, 0x80);
            temp_f31 = (M2C_FIELD(temp_r31, f32 *, 8) * lbl_80385B08) / var_f1;
            temp_f2_2 = M2C_FIELD(temp_r3, f32 *, 0x84);
            arg_sp24 = temp_f2_2;
            arg_sp28 = M2C_FIELD(temp_r3, f32 *, 0x88);
            arg_sp24 = temp_f2_2 + lbl_11_rodata_16F4;
            fn_8015E8A8(&arg_sp20, &arg_sp20, arg0 + 0x80);
            temp_f1 = M2C_FIELD(arg0, f32 *, 0x110);
            temp_r3_2 = arg0 + 0x110;
            M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((temp_f31 * (arg_sp20 - temp_f1)) + temp_f1);
            temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x114);
            M2C_FIELD(arg0, f32 *, 0x114) = (f32) ((temp_f31 * (arg_sp24 - temp_f1_2)) + temp_f1_2);
            temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x118);
            M2C_FIELD(arg0, f32 *, 0x118) = (f32) ((temp_f31 * (arg_sp28 - temp_f1_3)) + temp_f1_3);
            fn_8015E904(temp_r3_2, temp_r3_2);
            temp_f4 = (f32) M2C_FIELD(temp_r31, s16 *, 0);
            temp_f3 = temp_f4 / lbl_11_rodata_1710;
            temp_f1_4 = M2C_BITWISE(f32, fn_80061F84((u32) (arg0 + 0x80), (u32) (arg0 + 0x110), (u32) &arg_sp5C, (u32) arg0, 0x30U, lbl_11_rodata_16FC, (temp_f3 * lbl_80385B08) + lbl_11_rodata_16F4, temp_f3, temp_f4, ((s32)0)));
            ((s32)0);
            if (temp_f1_4 == lbl_11_rodata_16D0) {
                temp_r29 = M2C_FIELD(arg0, u16 *, 0x108);
                temp_r4 = (u32) memset(&arg_sp30, 0, 0x2C);
                arg_sp58 = temp_r29;
                temp_r3_3 = fn_8001F194((u32) temp_r29, temp_r4);
                arg_sp30 = arg0;
                arg_sp54 = 0x670;
                arg_sp50 = 1;
                arg_sp34 = M2C_FIELD(arg0, f32 *, 0x80);
                arg_sp38 = M2C_FIELD(arg0, f32 *, 0x84);
                arg_sp3C = M2C_FIELD(arg0, f32 *, 0x88);
                arg_sp58 = 4;
                temp_f2_3 = (f32) M2C_FIELD(temp_r3_3, s16 *, 6);
                arg_sp40 = temp_f2_3 / lbl_11_rodata_16D4;
                fn_800CDEF4(0U, (u32) temp_r29, 0x1EU, (u32) (arg0 + 0x80), 0U, 1U, lbl_11_rodata_16F8, temp_f2_3, (f32) lbl_11_rodata_16E8, ((s32)0), ((s32)0));
                fn_80025264((u32) &arg_sp30, M2C_BITWISE(f32, fn_8009145C(0x81U, (u32) (arg0 + 0x80), 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_11_rodata_16FC, lbl_11_rodata_16D0)));
                fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
                return;
            }
            fn_800319F0((u32) (arg0 + 0x90), (u32) (arg0 + 0x94), (u32) (arg0 + 0x110), temp_f1_4, ((s32)0), ((s32)0), ((s32)0));
            M2C_FIELD(arg0, s32 *, 0x98) = (s32) (M2C_FIELD(arg0, s32 *, 0x98) + (0x20000 / (s32) lbl_80385AF4));
            fn_8015E8DC(&arg_sp20, arg0 + 0x110, (s32) &lbl_80385B08);
            temp_r3_4 = arg0 + 0x80;
            fn_8015E874(temp_r3_4, temp_r3_4, &arg_sp20);
            fn_80066520((u32) (arg0 + 0x80), (u32) &arg_sp5C, 0U, 0x20U, ((s32)0));
            arg_sp18 = (s16) M2C_FIELD(arg0, s32 *, 0x90);
            arg_sp18 = (s16) M2C_FIELD(arg0, s32 *, 0x94);
            arg_sp1C = (s16) M2C_FIELD(arg0, s32 *, 0x98);
            temp_f1_5 = M2C_BITWISE(f32, fn_8008DFAC(0x2CE, (s32) &arg_sp70, (s32) &arg_sp64, (s32) &arg_sp18, 0));
            M2C_FIELD(arg0, f32 *, 0xE4) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
            M2C_FIELD(arg0, f32 *, 0xE8) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
            M2C_FIELD(arg0, f32 *, 0xEC) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
            temp_ret_2 = fn_80025264((u32) (arg0 + 0xE0), temp_f1_5);
            if (temp_ret_2 != 0) {
                fn_8001F194((u32) M2C_FIELD(arg0, u16 *, 0x108), (u32) (u64) temp_ret_2);
                fn_8009145C(0x81U, (u32) (arg0 + 0x80), 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_11_rodata_16FC, lbl_11_rodata_16D0);
                fn_800CDEF4(0U, (u32) M2C_FIELD(arg0, u16 *, 0x108), 0x1EU, (u32) (arg0 + 0x80), 0U, 1U, lbl_11_rodata_16F8, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
                return;
            }
            arg_sp90 = 0x43300000;
            M2C_FIELD(arg0, f32 *, 0x12C) = (f32) (M2C_FIELD(arg0, f32 *, 0x12C) + lbl_80385B08);
            temp_r3_5 = M2C_FIELD(temp_r31, s16 *, 2);
            arg_sp94 = temp_r3_5 ^ 0x80000000;
            ((s32)0);
            if ((M2C_FIELD(arg0, f32 *, 0x12C) == ((f32) temp_r3_5 / ((f32) M2C_FIELD(temp_r31, s16 *, 0) / lbl_11_rodata_1710))) || ((s32) M2C_FIELD(arg0, s32 *, 0x134) <= 0)) {
                fn_800D335C((u32) &arg_sp10, 0U, 0U, 0x22FU, (u32) (arg0 + 0x80), 0U, 0U, 1U, lbl_11_rodata_16FC);
                fn_8009145C(0x38U, (u32) (arg0 + 0x80), 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_11_rodata_16FC, lbl_11_rodata_16D0);
                fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
            }
        }
    }
}
