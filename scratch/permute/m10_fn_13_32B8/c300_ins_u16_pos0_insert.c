#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_13_bss_450;
__declspec(section ".data") extern const f32 lbl_13_rodata_204;
__declspec(section ".data") extern f32 lbl_13_rodata_218;
__declspec(section ".data") extern f32 lbl_13_rodata_21C;
__declspec(section ".data") extern f32 lbl_13_rodata_220;
__declspec(section ".data") extern f32 lbl_13_rodata_224;
__declspec(section ".data") extern f32 lbl_13_rodata_228;
__declspec(section ".data") extern f32 lbl_13_rodata_22C;
extern M2C_UNK lbl_802A2B50;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_13_32B8(u32 arg0, void *arg_sp0, M2C_UNK arg_sp10, M2C_UNK arg_sp20, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38) {
    u16 s0;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f31;
    s32 temp_r29;
    u32 *var_r31;
    u32 temp_ret;
    void *temp_r3;
    void *temp_r3_2;
    u32 b0;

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
    var_r31 = M2C_FIELD(&lbl_13_bss_450, u32 **, 0);
    if ((var_r31 != NULL) && ((u32) *var_r31 == (u32) M2C_FIELD(&lbl_13_bss_450, u32 *, 4))) {

    } else {
        var_r31 = NULL;
    }
    if (var_r31 == NULL) {
        fn_8003CFD0((u32) &lbl_802B2900, arg0);
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x98) = (s32) (M2C_FIELD(arg0, s32 *, 0x98) + 0x789);
    if ((M2C_FIELD(arg0, f32 *, 0x11C) > lbl_13_rodata_204) && (var_r31 != NULL)) {
        fn_8015E8A8(&arg_sp30, var_r31 + 0x80, arg0 + 0x130);
        temp_f2 = M2C_FIELD(arg0, f32 *, 0x1B0);
        ((s32)0);
        if (M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0))) == temp_f2) {
            ((s32)0);
            if (temp_f2 == lbl_13_rodata_218) {
                M2C_FIELD(arg0, f32 *, 0x100) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
                M2C_FIELD(arg0, f32 *, 0x104) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
                M2C_FIELD(arg0, f32 *, 0x108) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
            } else {
                M2C_FIELD(arg0, f32 *, 0x1B0) = (f32) (temp_f2 - lbl_13_rodata_218);
                temp_f30 = -M2C_FIELD(arg0, f32 *, 0x1B0);
                temp_r29 = fn_800203E4(0xFFF) * 0x10;
                temp_f31 = (lbl_13_rodata_21C * temp_f30 * (f32) fn_800203E4(0x3E8)) / lbl_13_rodata_220;
                M2C_FIELD(arg0, f32 *, 0x100) = (f32) (temp_f31 * fn_8015EFD0(temp_r29));
                M2C_FIELD(arg0, f32 *, 0x104) = (f32) (lbl_13_rodata_224 * (temp_f31 * fn_8015F068(temp_r29)));
                M2C_FIELD(arg0, f32 *, 0x108) = temp_f30;
            }
        }
        fn_8015D214((s32) (var_r31 + 0x40));
        fn_8015EA1C(&arg_sp30, arg0 + 0x100, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        M2C_FIELD(arg0, f32 *, 0x110) = arg_sp30;
        M2C_FIELD(arg0, f32 *, 0x114) = arg_sp34;
        M2C_FIELD(arg0, f32 *, 0x118) = arg_sp38;
        fn_8015E8A8(&arg_sp30, &arg_sp30, arg0 + 0x130);
        ((s32)0);
        if (M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0))) == lbl_13_rodata_228) {
            fn_8015E904(&arg_sp30, &arg_sp30);
            fn_8015E8A8(&arg_sp20, &arg_sp30, arg0 + 0x140);
            if (M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0))) < lbl_13_rodata_22C) {
                M2C_FIELD(arg0, f32 *, 0x140) = arg_sp30;
                M2C_FIELD(arg0, f32 *, 0x144) = arg_sp34;
                M2C_FIELD(arg0, f32 *, 0x148) = arg_sp38;
            } else {
                fn_8015E8DC(&arg_sp20, &arg_sp20, ((s32)0));
                temp_r3 = (void *) (arg0 + 0x140);
                fn_8015E874(temp_r3, temp_r3, &arg_sp20);
                temp_r3_2 = (void *) (arg0 + 0x140);
                fn_8015E904(temp_r3_2, temp_r3_2);
            }
        }
        M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (M2C_FIELD(arg0, f32 *, 0x11C) - lbl_80385B08);
    } else {
        M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_13_rodata_204;
    }
    temp_ret = fn_8002731C(arg0 + 0x130, 0U);
    if ((temp_ret > 0) != 0) {
        fn_8003CE84((u32) &lbl_802B2900, arg0);
        fn_8003CFD0((u32) &lbl_802B2900, arg0);
        return;
    }
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x130);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x134);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x138);
    fn_800319F0(arg0 + 0x90, arg0 + 0x94, arg0 + 0x140, M2C_BITWISE(f32, temp_ret), ((s32)0), ((s32)0), ((s32)0));
    if ((u16) M2C_FIELD(arg0, u16 *, 0xE2) != 0) {
        if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) <= 0) {
            fn_800D335C((u32) &arg_sp10, 0U, 0U, 0x18U, arg0 + 0x80, 0U, 0U, 1U, lbl_13_rodata_228);
            fn_8009145C(0x38U, arg0 + 0x80, 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_13_rodata_228, lbl_13_rodata_204);
            fn_8003CE84((u32) &lbl_802B2900, arg0);
            fn_8003CFD0((u32) &lbl_802B2900, arg0);
            return;
        }
        fn_8009145C(0x36U, arg0 + 0x80, 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_13_rodata_228, lbl_13_rodata_204);
        M2C_FIELD(arg0, u16 *, 0xE2) = 0U;
        goto block_24;
    }
block_24:
    fn_800FE83C(0, 2, ((s32)0), ((s32)0), ((s32)0));
}
