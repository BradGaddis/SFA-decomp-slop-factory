#pragma ppc_unroll_factor_limit 1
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

extern f32 fn_8015ECBC();
extern f64 fn_8015ECE4();
void fn_12_8CC4(u8 *arg0) {
    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    f32 __m2c_bw4;
    f32 __m2c_bw5;
    f32 __m2c_bw6;
    u8 sp_frame[176] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x30))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x20))
#define arg_sp18 (*(s16 *)(sp_frame - 0x18))
#define arg_sp1C (*(u16 *)(sp_frame - 0x14))
#define arg_sp20 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp2C (*(f32 *)(sp_frame - 0x4))
#define arg_sp30 (*(f32 *)(sp_frame + 0x0))
#define arg_sp34 (*(f32 *)(sp_frame + 0x4))
#define arg_sp38 (*(f32 *)(sp_frame + 0x8))
#define arg_sp40 (*(f32 *)(sp_frame + 0x10))
#define arg_sp44 (*(f32 *)(sp_frame + 0x14))
#define arg_sp48 (*(f32 *)(sp_frame + 0x18))
#define arg_sp50 (*(f32 *)(sp_frame + 0x20))
#define arg_sp54 (*(f32 *)(sp_frame + 0x24))
#define arg_sp58 (*(f32 *)(sp_frame + 0x28))
#define arg_sp60 (*(M2C_UNK *)(sp_frame + 0x30))
#define arg_sp70 (*(M2C_UNK *)(sp_frame + 0x40))
#define arg_sp80 (*(M2C_UNK *)(sp_frame + 0x50))
#define arg_spA4 (*(M2C_UNK *)(sp_frame + 0x74))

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
    u8 *temp_r6;

    fn_8001DA20(0U, (u32) &arg_sp70);
    temp_f31 = M2C_FIELD(arg0, f32 *, 0x84);
    if (fn_80122B14((u32) arg0) == 0) {
        goto block_32;
    }
    if (!(M2C_FIELD(arg0, u16 *, 0x100) & 0x800)) {
        goto block_4;
    }
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) -((lbl_12_rodata_3A8 * (M2C_FIELD(arg0, f32 *, 0x1F0) * lbl_80385B08)) - M2C_FIELD(arg0, f32 *, 0x180));
    if (!(M2C_FIELD(arg0, f32 *, 0x180) <= lbl_12_rodata_3B8)) {
        goto block_4;
    }
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) lbl_12_rodata_3B8;
block_4:
    fn_80123B4C((s32) arg0, arg0 + 0x80, (s32) &arg_spA4);
    temp_r0 = M2C_FIELD(arg0, u8 *, 0x1FC);
    if ((s8) temp_r0 == 2) {
        goto block_20;
    }
    if ((s8) temp_r0 >= 2) {
        goto block_9;
    }
    if ((s8) temp_r0 == 0) {
        goto block_11;
    }
    if ((s8) temp_r0 >= 0) {
        goto block_18;
    }
    goto block_33;
block_9:
    if ((s8) temp_r0 >= 4) {
        goto block_33;
    }
    goto block_22;
block_11:
    fn_8015E8A8(&arg_sp60, &arg_sp70, arg0 + 0x70);
    __m2c_bw1 = (fn_8015ECE4());
    temp_f1 = (*( f32 *)(void *)&__m2c_bw1);
    if (!(temp_f1 < lbl_12_rodata_3B8)) {
        goto block_13;
    }
    __m2c_bw2 = (fn_8015ECE4(temp_f1));
    var_f31 = -(*( f32 *)(void *)&__m2c_bw2);
    goto block_14;
block_13:
    __m2c_bw3 = (fn_8015ECE4(temp_f1));
    var_f31 = (*( f32 *)(void *)&__m2c_bw3);
block_14:
    fn_8015E904(&arg_sp60, &arg_sp60);
    if (!(var_f31 <= lbl_12_rodata_46C)) {
        goto block_16;
    }
    M2C_FIELD(arg0, u8 *, 0x1FC) = 1U;
    goto block_33;
block_16:
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) ((lbl_12_rodata_414 * (M2C_FIELD(arg0, f32 *, 0x1F0) * lbl_80385B08)) + M2C_FIELD(arg0, f32 *, 0x180));
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x1F0);
    if (!(M2C_FIELD(arg0, f32 *, 0x180) > temp_f1_2)) {
        goto block_33;
    }
    M2C_FIELD(arg0, f32 *, 0x180) = temp_f1_2;
    goto block_33;
block_18:
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) -((lbl_12_rodata_3A8 * (M2C_FIELD(arg0, f32 *, 0x1F0) * lbl_80385B08)) - M2C_FIELD(arg0, f32 *, 0x180));
    if (!(M2C_FIELD(arg0, f32 *, 0x180) <= lbl_12_rodata_3B8)) {
        goto block_33;
    }
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) lbl_12_rodata_3B8;
    M2C_FIELD(arg0, u8 *, 0x1FC) = 2U;
    goto block_33;
block_20:
    fn_8015E8A8(&arg_sp60, &arg_sp70, arg0 + 0x70);
    fn_8015E904(&arg_sp60, &arg_sp60);
    fn_800315D8((u32) (arg0 + 0x110), (u32) &arg_sp60, 0x96U, lbl_12_rodata_470);
    temp_r30 = M2C_FIELD(arg0, s32 *, 0x90);
    fn_80123F20((s32) (arg0 + 0x90), (s32) (arg0 + 0x110));
    M2C_FIELD(arg0, s32 *, 0x1F8) = (s32) M2C_FIELD(arg0, s32 *, 0x90);
    if (M2C_FIELD(arg0, s32 *, 0x1F8)) M2C_FIELD(arg0, s32 *, 0x90) = temp_r30;
    if (!(fn_8015ECBC(arg0 + 0x110, &arg_sp60) > lbl_12_rodata_474)) {
        goto block_33;
    }
    M2C_FIELD(arg0, u8 *, 0x1FD) = 0U;
    M2C_FIELD(arg0, u8 *, 0x1FC) = 3U;
    goto block_33;
block_22:
    temp_r8 = (M2C_FIELD(arg0, u8 *, 0x1FD) & 1) * 0xC;
    temp_r6 = (u8 *)&lbl_12_data_3A0 + temp_r8;
    arg_sp50 = *((u8 *)&lbl_12_data_3A0 + temp_r8);
    arg_sp54 = M2C_FIELD(temp_r6, f32 *, 4);
    arg_sp58 = M2C_FIELD(temp_r6, f32 *, 8);
    arg_sp18 = (s16) M2C_FIELD(arg0, s32 *, 0x1F8);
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
    if (fn_801227AC(arg0, (s32) &arg_sp40, (s32) &lbl_12_rodata_3FC) == 0U) {
        goto block_24;
    }
    M2C_FIELD(arg0, u8 *, 0x1FD) = (u8) (M2C_FIELD(arg0, u8 *, 0x1FD) + 1);
block_24:
    fn_8015E8A8(&arg_sp60, &arg_sp70, arg0 + 0x70);
    __m2c_bw4 = (fn_8015ECE4());
    temp_f1_3 = (*( f32 *)(void *)&__m2c_bw4);
    if (!(temp_f1_3 < lbl_12_rodata_3B8)) {
        goto block_26;
    }
    __m2c_bw5 = (fn_8015ECE4(temp_f1_3));
    var_f31_2 = -(*( f32 *)(void *)&__m2c_bw5);
    goto block_27;
block_26:
    __m2c_bw6 = (fn_8015ECE4(temp_f1_3));
    var_f31_2 = (*( f32 *)(void *)&__m2c_bw6);
block_27:
    fn_8015E904(&arg_sp60, &arg_sp60);
    if (!(fn_8015ECBC(arg0 + 0x110, &arg_sp60) < lbl_12_rodata_474)) {
        goto block_30;
    }
    if (!(var_f31_2 > lbl_12_rodata_46C)) {
        goto block_30;
    }
    M2C_FIELD(arg0, u8 *, 0x1FC) = 0U;
    goto block_33;
block_30:
    if ((s8) M2C_FIELD(arg0, u8 *, 0x1FD) < 4) {
        goto block_33;
    }
    M2C_FIELD(arg0, u8 *, 0x1FC) = 0U;
    goto block_33;
block_32:
    fn_80123B4C((s32) arg0, arg0 + 0x80, (s32) &arg_spA4);
block_33:
    temp_f1_4 = M2C_FIELD(arg0, f32 *, 0x180);
    if (lbl_12_rodata_3B8 == temp_f1_4) {
        goto block_35;
    }
    M2C_FIELD(arg0, s32 *, 0x1F4) = (s32) ((lbl_12_rodata_480 * (((lbl_12_rodata_484 * temp_f1_4) / lbl_12_rodata_488) / lbl_12_rodata_48C) * lbl_80385B08) + (f32) M2C_FIELD(arg0, s32 *, 0x1F4));
block_35:
    fn_80124060((s32) arg0, (s32) (arg0 + 0x80), 0x3F);
    temp_r3 = M2C_FIELD(arg0, u16 *, 0x100);
    if (!(temp_r3 & 0x4000)) {
        goto block_43;
    }
    if (!(temp_r3 & 0x2000)) {
        goto block_42;
    }
    arg_sp30 = M2C_FIELD(arg0, f32 *, 0x80);
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x84);
    arg_sp34 = temp_f2;
    arg_sp38 = M2C_FIELD(arg0, f32 *, 0x88);
    arg_sp34 = temp_f2 + lbl_12_rodata_490;
    fn_8009145C(0x46U, (u32) &arg_sp30, 0U, 0U, lbl_12_rodata_3C4, lbl_12_rodata_3B8);
    fn_80160E14(M2C_FIELD(arg0, u32 *, 0xA8), -1U, (u32) &arg_sp20);
    if (lbl_12_rodata_3B8 == arg_sp2C) {
        goto block_39;
    }
    var_f1 = lbl_12_rodata_3E0 * arg_sp2C;
    goto block_40;
block_39:
    var_f1 = lbl_12_rodata_3C4;
block_40:
    fn_800D335C((u32) &arg_sp10, 0U, 0U, 0x18U, (u32) &arg_sp30, 0U, 0U, 1U, var_f1);
    fn_80121C0C((u32) &arg_sp30, (u32) &lbl_8021D22C, 3U);
    M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) & 0xFFFFDFFF);
    if ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) == 0) {
        goto block_43;
    }
    fn_80121A08((s32) (arg0 + 0x80), 0x18);
    return;
block_42:
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
block_43:
    return;
}
