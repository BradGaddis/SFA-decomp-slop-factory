#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_12_data_920;
__declspec(section ".data") extern M2C_UNK lbl_12_data_930;
__declspec(section ".data") extern f32 lbl_12_rodata_A78;
__declspec(section ".data") extern const f32 lbl_12_rodata_A80;
__declspec(section ".data") extern f32 lbl_12_rodata_A98;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

    extern M2C_UNK arg_sp18;
    extern M2C_UNK arg_sp14;
    extern M2C_UNK arg_sp38;
    extern M2C_UNK arg_sp34;
void fn_12_197A0(u8 *arg0, void *arg_sp0, s32 arg_sp10, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, s32 arg_sp30, M2C_UNK arg_sp40, f32 arg_sp50, f32 arg_sp54, f32 arg_sp58, M2C_UNK arg_sp60, f32 arg_sp70, f32 arg_sp74, f32 arg_sp78, f32 arg_sp80, f32 arg_sp84, f32 arg_sp88) {
    f32 temp_f1;
    f32 temp_f31;
    f32 var_f1;
    s32 temp_r3;
    s32 temp_r4;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r0_4;
    u32 b0;

    u8 *sp;
    u32 saved_reg_r31;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0xB0 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, s32 *, -0x14) = (s32) saved_reg_r31;
    if ((u32) *M2C_FIELD(arg0, u32 **, 0x10) != (u32) M2C_FIELD(arg0, u32 *, 0x15C)) {
        fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
        return;
    }
    fn_801243BC(arg0 + 0x1F8);
    fn_8015D214(M2C_FIELD(arg0, s32 *, 0x150));
    fn_8015EA1C(&arg_sp70, &lbl_12_data_930, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8001DA20(0U, (u32) &arg_sp80);
    fn_80106CA8(&arg_sp50);
    arg_sp80 += arg_sp50;
    arg_sp84 += arg_sp54;
    arg_sp88 += arg_sp58;
    fn_8015E904(&arg_sp50, &arg_sp50);
    fn_8015E8A8(&arg_sp60, &arg_sp80, &arg_sp70);
    temp_f31 = M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
    fn_8015E904(&arg_sp60, &arg_sp60);
    fn_8015D214(M2C_FIELD(arg0, s32 *, 0x150));
    fn_8015E050(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015EAE8(&arg_sp60, &arg_sp60);
    fn_80123F20((s32) &arg_sp30, (s32) &arg_sp60);
    arg_sp34 = 0;
    var_r0 = -0x100;
    arg_sp38 = 0;
    temp_r4 = arg_sp30 - M2C_FIELD(arg0, s32 *, 0x1A0);
    if (temp_r4 >= -0x100) {
        *((s32 *) &var_r0) = temp_r4;
    }
    if (var_r0 > 0x100) {
        var_r0_2 = 0x100;
    } else {
        var_r0_2 = -0x100;
        if (temp_r4 >= -0x100) {
            *((s32 *) &var_r0_2) = temp_r4;
        }
    }
    var_r0_3 = -0x7FFF;
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) (M2C_FIELD(arg0, s32 *, 0x90) + var_r0_2);
    temp_r3 = M2C_FIELD(arg0, s32 *, 0x90);
    if (temp_r3 >= -0x7FFF) {
        *((s32 *) &var_r0_3) = temp_r3;
    }
    if (var_r0_3 > 0) {
        var_r0_4 = 0;
    } else {
        var_r0_4 = -0x7FFF;
        if (temp_r3 >= -0x7FFF) {
            *((s32 *) &var_r0_4) = temp_r3;
        }
    }
    M2C_FIELD(arg0, s32 *, 0x90) = var_r0_4;
    M2C_FIELD(arg0, f32 *, 0x80) = arg_sp70;
    M2C_FIELD(arg0, f32 *, 0x84) = arg_sp74;
    M2C_FIELD(arg0, f32 *, 0x88) = arg_sp78;
    M2C_FIELD(arg0, s32 *, 0x1A0) = (s32) M2C_FIELD(arg0, s32 *, 0x90);
    M2C_FIELD(arg0, s32 *, 0x1A4) = (s32) M2C_FIELD(arg0, s32 *, 0x94);
    M2C_FIELD(arg0, s32 *, 0x1A8) = (s32) M2C_FIELD(arg0, s32 *, 0x98);
    fn_8015D1C4();
    fn_8015D840((s32) &lbl_12_data_930, ((s32)0), ((s32)0));
    arg_sp10 = M2C_FIELD(arg0, s32 *, 0x90);
    arg_sp14 = M2C_FIELD(arg0, s32 *, 0x94);
    arg_sp18 = M2C_FIELD(arg0, s32 *, 0x98);
    fn_800FB880(&arg_sp10);
    fn_8015D25C(arg0 + 0x40);
    fn_8015D214(M2C_FIELD(arg0, s32 *, 0x150));
    fn_8015D974(((s32)0), ((s32)0));
    fn_8015D25C(arg0 + 0x40);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x11C);
    if (temp_f1 > lbl_12_rodata_A78) {
        M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (temp_f1 - lbl_80385B08);
    }
    fn_8015D214((s32) (arg0 + 0x40));
    fn_8015EAE8(&arg_sp40, &lbl_12_data_920);
    fn_8015E904(&arg_sp40, &arg_sp40);
    var_f1 = fn_8015ECBC(&arg_sp40, &arg_sp50);
    if (var_f1 < lbl_12_rodata_A78) {
        ((s32)0);
        if (temp_f31 == lbl_12_rodata_A98) {
            ((s32)0);
            if (M2C_FIELD(arg0, f32 *, 0x11C) == lbl_12_rodata_A78) {
                fn_8015D214((s32) (arg0 + 0x40));
                fn_8015EAE8(&arg_sp20, &lbl_12_data_920);
                arg_sp20 += arg_sp70;
                arg_sp24 += arg_sp74;
                arg_sp28 += arg_sp78;
                M2C_FIELD(arg0, f32 *, 0x11C) = fn_80028700((s32) arg0, (s32) &arg_sp20, (s32) &arg_sp40, 0x31);
                var_f1 = M2C_BITWISE(f32, fn_800CF3D0((u32) arg0, 0x31U, 0U, (u32) &arg_sp20, 1U, lbl_12_rodata_A80));
            }
        }
    }
    fn_8008C92C((u32) (arg0 + 0x80), (u32) (arg0 + 0x1D0), (u32) (arg0 + 0x1E8), (u32) (arg0 + 0x1C0), 0U, 6U, 0U, var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8001DA20(0U, (u32) (arg0 + 0x1B0));
}
