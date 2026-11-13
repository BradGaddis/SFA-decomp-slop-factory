#pragma ppc_unroll_factor_limit 1
#include "types.h"

M2C_UNK fn_13_4CE0(s32, M2C_UNK *, f32 *, f32);     /* extern */
__declspec(section ".data") extern M2C_UNK lbl_13_bss_450;
__declspec(section ".data") extern M2C_UNK lbl_13_bss_460;
__declspec(section ".data") extern f32 lbl_13_rodata_6B0;
__declspec(section ".data") extern f32 lbl_13_rodata_6BC;
__declspec(section ".data") extern f32 lbl_13_rodata_6D0;
__declspec(section ".data") extern f32 lbl_13_rodata_728;
__declspec(section ".data") extern f32 lbl_13_rodata_72C;
extern M2C_UNK lbl_802B2900;
extern volatile f32 lbl_80385B08;

void fn_13_88E8(u32 arg0, void *arg_sp0, M2C_UNK arg_sp10, M2C_UNK arg_sp18, M2C_UNK arg_sp20, M2C_UNK arg_sp30, f32 arg_sp40, f32 arg_sp44, f32 arg_sp48) {
    f32 temp_f1;
    u32 *var_r30;
    void *temp_r3;
    void *temp_r3_2;

    u8 *sp;
    u32 saved_reg_r30;
    u32 saved_reg_r31;
    u32 saved_reg_lr;
    *(sp + (-0x60 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, s32 *, -4) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -8) = (s32) saved_reg_r30;
    var_r30 = M2C_FIELD(&lbl_13_bss_450, u32 **, 0);
    if ((var_r30 != NULL) && ((u32) *var_r30 == (u32) M2C_FIELD(&lbl_13_bss_450, u32 *, 4))) {

    } else {
        var_r30 = NULL;
    }
    if (var_r30 == NULL) {
        fn_8003CFD0((u32) &lbl_802B2900, arg0);
        return;
    }
    M2C_FIELD(arg0, f32 *, 0x1A8) = (f32) (M2C_FIELD(arg0, f32 *, 0x1A8) + lbl_80385B08);
    fn_8001FDE0((void *) arg0);
    fn_8015E8A8(&arg_sp40, var_r30 + 0x80, arg0 + 0x120);
    ((s32)0);
    if (M2C_BITWISE(f32, fn_80020510(((s32)0), ((s32)0))) == lbl_13_rodata_6BC) {
        fn_8015E8A8(&arg_sp30, &arg_sp40, arg0 + 0x130);
        if (M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0))) < lbl_13_rodata_728) {
            M2C_FIELD(arg0, f32 *, 0x130) = arg_sp40;
            M2C_FIELD(arg0, f32 *, 0x134) = arg_sp44;
            M2C_FIELD(arg0, f32 *, 0x138) = arg_sp48;
        } else {
            fn_8015E8DC(&arg_sp30, &arg_sp30, ((s32)0));
            temp_r3 = (void *) (arg0 + 0x130);
            fn_8015E874(temp_r3, temp_r3, &arg_sp30);
            temp_r3_2 = (void *) (arg0 + 0x130);
            fn_8015E904(temp_r3_2, temp_r3_2);
        }
    }
    if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) <= 0) {
        if ((s16) M2C_FIELD(arg0, s16 *, 0xF6) == 0x7C) {
            fn_800D335C((u32) &arg_sp20, 0U, 0U, 0x221U, arg0 + 0x80, 0U, 0U, 1U, lbl_13_rodata_6BC);
        } else {
            fn_800D335C((u32) &arg_sp18, 0U, 0U, 0x231U, arg0 + 0x80, 0U, 0U, 1U, lbl_13_rodata_6B0);
        }
        fn_8003CFD0((u32) &lbl_802B2900, arg0);
        return;
    }
    if (fn_8002731C(arg0 + 0x120, 0U) != 0) {
        fn_800D335C((u32) &arg_sp10, 0U, 0U, 0xAAU, arg0 + 0x80, 0U, 0U, 1U, lbl_13_rodata_6D0);
        fn_8003CFD0((u32) &lbl_802B2900, arg0);
        return;
    }
    fn_13_4CE0(arg0 + 0x100, &lbl_13_bss_460, &lbl_13_rodata_72C, lbl_13_rodata_72C);
    fn_8015E8DC(&arg_sp40, arg0 + 0x100, (s32) &lbl_80385B08);
    M2C_FIELD(arg0, f32 *, 0x120) = (f32) (M2C_FIELD(arg0, f32 *, 0x120) + arg_sp40);
    M2C_FIELD(arg0, f32 *, 0x124) = (f32) (M2C_FIELD(arg0, f32 *, 0x124) + arg_sp44);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x128);
    M2C_FIELD(arg0, f32 *, 0x128) = (f32) (arg_sp48 + temp_f1);
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x120);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x124);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x128);
    fn_800319F0(arg0 + 0x90, arg0 + 0x94, arg0 + 0x130, temp_f1, ((s32)0), ((s32)0), ((s32)0));
    fn_800FE83C(M2C_FIELD(arg0, s32 *, 0x94), 2, ((s32)0), ((s32)0), ((s32)0));
}
