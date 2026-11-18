#include "types.h"

extern M2C_UNK fn_13_4CE0();     /* extern */
__declspec(section ".data") extern M2C_UNK lbl_13_bss_450;
__declspec(section ".data") extern M2C_UNK lbl_13_bss_460;
__declspec(section ".data") extern f32 lbl_13_rodata_6B0;
__declspec(section ".data") extern f32 lbl_13_rodata_6BC;
__declspec(section ".data") extern f32 lbl_13_rodata_6D0;
__declspec(section ".data") extern f32 lbl_13_rodata_728;
__declspec(section ".data") extern f32 lbl_13_rodata_72C;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_13_88E8(u32 arg0) {
    f32 __m2c_bw1;
    f32 __m2c_bw2;
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp18 (*(M2C_UNK *)(sp_frame - 0x8))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x0))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))

    f32 temp_f1;
    u32 *var_r30;
    u8 *temp_r3;
    u8 *temp_r3_2;

    var_r30 = M2C_FIELD(&lbl_13_bss_450, u32 **, 0);
    if (var_r30 == NULL) {
        goto block_3;
    }
    if ((u32) *var_r30 != (u32) M2C_FIELD(&lbl_13_bss_450, u32 *, 4)) {
        goto block_3;
    }
    goto block_4;
block_3:
    var_r30 = NULL;
block_4:
    if (var_r30 != NULL) {
        goto block_6;
    }
    fn_8003CFD0((u32) &lbl_802B2900, arg0);
    return;
block_6:
    M2C_FIELD(arg0, f32 *, 0x1A8) = (f32) (M2C_FIELD(arg0, f32 *, 0x1A8) + lbl_80385B08);
    fn_8001FDE0((void *) arg0);
    fn_8015E8A8(&arg_sp40, var_r30 + 0x80, arg0 + 0x120);
    __m2c_bw1 = (fn_80020510());
    if (!((*( f32 *)(void *)&__m2c_bw1) >= lbl_13_rodata_6BC)) {
        goto block_10;
    }
    fn_8015E8A8(&arg_sp30, &arg_sp40, arg0 + 0x130);
    __m2c_bw2 = (fn_8015ECE4());
    if (!((*( f32 *)(void *)&__m2c_bw2) < lbl_13_rodata_728)) {
        goto block_9;
    }
    M2C_FIELD(arg0, f32 *, 0x130) = arg_sp40;
    M2C_FIELD(arg0, f32 *, 0x134) = arg_sp44;
    if (M2C_FIELD(arg0, f32 *, 0x134)) M2C_FIELD(arg0, f32 *, 0x138) = arg_sp48;
    goto block_10;
block_9:
    fn_8015E8DC(&arg_sp30, &arg_sp30);
    temp_r3 = (unsigned char *) (arg0 + 0x130);
    fn_8015E874(temp_r3, temp_r3, &arg_sp30);
    temp_r3_2 = (unsigned char *) (arg0 + 0x130);
    fn_8015E904(temp_r3_2, temp_r3_2);
block_10:
    if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) > 0) {
        goto block_15;
    }
    if ((s16) M2C_FIELD(arg0, s16 *, 0xF6) != 0x7C) {
        goto block_13;
    }
    fn_800D335C((u32) &arg_sp20, 0U, 0U, 0x221U, arg0 + 0x80, 0U, 0U, 1U, lbl_13_rodata_6BC);
    goto block_14;
block_13:
    fn_800D335C((u32) &arg_sp18, 0U, 0U, 0x231U, arg0 + 0x80, 0U, 0U, 1U, lbl_13_rodata_6B0);
block_14:
    fn_8003CFD0((u32) &lbl_802B2900, arg0);
    return;
block_15:
    if (fn_8002731C(arg0 + 0x120, 0U) == 0) {
        goto block_17;
    }
    fn_800D335C((u32) &arg_sp10, 0U, 0U, 0xAAU, arg0 + 0x80, 0U, 0U, 1U, lbl_13_rodata_6D0);
    fn_8003CFD0((u32) &lbl_802B2900, arg0);
    return;
block_17:
    fn_13_4CE0(arg0 + 0x100, &lbl_13_bss_460, &lbl_13_rodata_72C, lbl_13_rodata_72C);
    fn_8015E8DC(&arg_sp40, arg0 + 0x100, (s32) &lbl_80385B08);
    M2C_FIELD(arg0, f32 *, 0x120) = (f32) (M2C_FIELD(arg0, f32 *, 0x120) + arg_sp40);
    M2C_FIELD(arg0, f32 *, 0x124) = (f32) (M2C_FIELD(arg0, f32 *, 0x124) + arg_sp44);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x128);
    M2C_FIELD(arg0, f32 *, 0x128) = (f32) (temp_f1 + arg_sp48);
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x120);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x124);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x128);
    fn_800319F0(arg0 + 0x90, arg0 + 0x94, arg0 + 0x130, temp_f1);
    fn_800FE83C(M2C_FIELD(arg0, s32 *, 0x94), 2);
    return;
}
