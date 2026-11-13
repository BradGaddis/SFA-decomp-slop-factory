#include "types.h"

extern void fn_16_640();
__declspec(section ".data") extern f32 lbl_16_rodata_23C;
__declspec(section ".data") extern f64 lbl_16_rodata_250;
__declspec(section ".data") extern f32 lbl_16_rodata_270;
__declspec(section ".data") extern f32 lbl_16_rodata_274;
__declspec(section ".data") extern f32 lbl_16_rodata_278;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_16_6EC(u8 const *arg0, void *arg_sp0, M2C_UNK arg_sp10) {
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f31;
    u32 *var_r5;
    u32 temp_r3_2;
    u32 temp_ret;
    void *temp_r31;
    void *temp_r3;
    u8 *temp_r31_2;
    u32 b0;

    u8 *sp;
    u32 saved_reg_r29;
    u32 saved_reg_r30;
    u32 saved_reg_r31;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0x60 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, s32 *, -0x14) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -0x18) = (s32) saved_reg_r30;
    M2C_FIELD(sp, s32 *, -0x1C) = (s32) saved_reg_r29;
    var_r5 = M2C_FIELD(arg0, u32 **, 0xC8);
    if ((var_r5 != NULL) && ((u32) *var_r5 == (u32) M2C_FIELD(arg0, u32 *, 0xCC))) {

    } else {
        var_r5 = NULL;
    }
    if ((var_r5 == NULL) || !(M2C_FIELD(var_r5, u8 *, 5) & 1) || (temp_f2 = M2C_FIELD(arg0, f32 *, 0xC0), ((s32)0), ((temp_f2 == M2C_FIELD(arg0, f32 *, 0xC4)) != 0))) {
        fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
        return;
    }
    M2C_FIELD(arg0, f32 *, 0xC0) = (f32) (temp_f2 - lbl_80385B08);
    M2C_FIELD(arg0, f32 *, 0xC4) = (f32) (M2C_FIELD(arg0, f32 *, 0xC4) - lbl_80385B08);
    ((s32)0);
    if (M2C_FIELD(arg0, f32 *, 0xC4) == lbl_16_rodata_23C) {
        fn_8015E8A8(&arg_sp10, var_r5 + 0x80, arg0 + 0x70);
        temp_r3 = (void *) (fn_8001F194(0x66U, (u32) (u64) fn_8015E904(&arg_sp10, &arg_sp10)));
        temp_r31 = temp_r3;
        temp_f31 = (f32) M2C_FIELD(temp_r3, s16 *, 0x20) / lbl_16_rodata_270;
        temp_r3_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x400);
        if (temp_r3_2 != 0) {
            M2C_FIELD(temp_r3_2, M2C_UNK **, 0x20) = (int *) (&fn_16_640);
            M2C_FIELD(temp_r3_2, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x70);
            M2C_FIELD(temp_r3_2, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x74);
            M2C_FIELD(temp_r3_2, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x78);
            fn_8015E8DC(temp_r3_2 + 0xC0, &arg_sp10, (s32) &lbl_80385B08);
            temp_f1 = (f32) M2C_FIELD(temp_r31, s16 *, 2);
            M2C_FIELD(temp_r3_2, f32 *, 0xCC) = (f32) (temp_f1 / ((f32) M2C_FIELD(temp_r31, s16 *, 0) / lbl_16_rodata_274));
            fn_800319F0(temp_r3_2 + 0x90, temp_r3_2 + 0x94, temp_r3_2 + 0xC0, temp_f1, (f32) lbl_16_rodata_250, ((s32)0), ((s32)0));
            temp_r31_2 = (unsigned char *) (temp_r3_2 + 0x40);
            fn_8015D1C4();
            fn_80020318(temp_r31_2 + 0x40);
            temp_ret = fn_8015D484(M2C_FIELD(temp_r31_2, u32 *, 0x54), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            fn_8015D2A4(M2C_FIELD(temp_r31_2, u32 *, 0x50), (u32) (u64) temp_ret, ((s32)0), M2C_BITWISE(f32, temp_ret), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            fn_8015D25C(temp_r31_2);
            fn_800D12C0((s32) temp_r3_2, 0x66, (s32) temp_r31_2, temp_r3_2 + 0x80, 1);
            M2C_FIELD(temp_r3_2, f32 *, 0xD0) = (f32) (lbl_16_rodata_278 * lbl_80385B08);
        }
        M2C_FIELD(arg0, f32 *, 0xC4) = temp_f31;
    }
}
