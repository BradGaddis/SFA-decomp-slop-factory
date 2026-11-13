#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK fn_12_142EC(); /* extern */
__declspec(section ".data") extern M2C_UNK lbl_12_data_538;
__declspec(section ".data") extern f32 lbl_12_rodata_860;
__declspec(section ".data") extern f32 lbl_12_rodata_86C;
__declspec(section ".data") extern f32 lbl_12_rodata_870;
__declspec(section ".data") extern f32 lbl_12_rodata_87C;
__declspec(section ".data") extern f32 lbl_12_rodata_8A4;
__declspec(section ".data") extern f32 lbl_12_rodata_8BC;
__declspec(section ".data") extern f32 lbl_12_rodata_8C8;
__declspec(section ".data") extern f32 lbl_12_rodata_8E0;
__declspec(section ".data") extern f32 lbl_12_rodata_8E4;
extern M2C_UNK lbl_80223CE8;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_12_1455C(u8 *arg0) {
    u8 sp_frame[160] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x0))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))
#define arg_sp40 (*(M2C_UNK *)(sp_frame + 0x20))
#define arg_sp50 (*(M2C_UNK *)(sp_frame + 0x30))
#define arg_spBC (*(s32 *)(sp_frame + 0x9C))

    f32 temp_f2;
    f32 var_f31;
    s32 temp_r3_2;
    s32 temp_r7;
    s32 var_r28;
    u16 temp_r3;
    u16 temp_r3_5;
    u16 temp_r4_2;
    u32 *temp_r4;
    u32 var_r3;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 *temp_r3_3;
    u8 *temp_r3_4;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    temp_r4 = M2C_FIELD(arg0, u32 **, 0x10);
    if ((u32) M2C_FIELD((u32) arg0, u32 *, 0x1C4) != (u32) temp_r4) {
        goto block_2;
    }
    if ((u32) M2C_FIELD(arg0, u32 *, 0x1C8) == (u32) *temp_r4) {
        goto block_3;
    }
block_2:
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    return;
block_3:
    temp_r3 = M2C_FIELD(arg0, u16 *, 0x100);
    if (!(temp_r3 & 0x4000)) {
        goto block_5;
    }
    M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0xFFFFFFFD);
    goto block_9;
block_5:
    if (!(temp_r3 & 0x100)) {
        goto block_8;
    }
    if (!(temp_r3 & 0x1000)) {
        goto block_8;
    }
    M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) | 2);
    goto block_9;
block_8:
    M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0xFFFFFFFD);
block_9:
    fn_80106FBC(&arg_sp50);
    temp_r4_2 = M2C_FIELD(arg0, u16 *, 0x100);
    if (temp_r4_2 & 0x100) {
        goto block_12;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x17C) >= arg_spBC) {
        goto block_12;
    }
    M2C_FIELD(arg0, u16 *, 0x100) = (u16) (temp_r4_2 | 0x4000);
    goto block_26;
block_12:
    fn_8001DA20(0U, (u32) &arg_sp40);
    fn_8015E8A8(&arg_sp40, &arg_sp40, arg0 + 0x80);
    __m2c_bw1 = (fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
    if (!((*( f32 *)(void *)&__m2c_bw1) > lbl_12_rodata_8A4)) {
        goto block_16;
    }
    if (!(M2C_FIELD(arg0, f32 *, 0x178) < lbl_12_rodata_8E0)) {
        goto block_16;
    }
    temp_r3_2 = M2C_FIELD(arg0, s32 *, 0x174);
    if (temp_r3_2 < 0) {
        goto block_18;
    }
    fn_80067B58((u32) temp_r3_2);
    goto block_18;
block_16:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x174) >= 0) {
        goto block_18;
    }
    M2C_FIELD(arg0, s32 *, 0x174) = fn_80067D2C(*((u8 *)&lbl_12_data_538 + 0x88 + ((s8) M2C_FIELD(arg0, u8 *, 0x180) * 4)), (u32) arg0, 0U, (u32) (arg0 + 0x40), 0x1801U);
block_18:
    fn_801243BC(arg0 + 0xE8);
    if (M2C_FIELD(arg0, u16 *, 0x100) & 0x4000) {
        goto block_26;
    }
    if (!(M2C_FIELD(arg0, f32 *, 0x16C) > lbl_12_rodata_870)) {
        goto block_22;
    }
    fn_8015E8DC(&arg_sp30, arg0 + 0x160, ((s32)0));
    temp_r3_3 = arg0 + 0x80;
    fn_8015E874(temp_r3_3, temp_r3_3, &arg_sp30);
    if ((s32) M2C_FIELD(arg0, u8 *, 0x180) == 7) {
        goto block_22;
    }
    M2C_FIELD(arg0, f32 *, 0x16C) = (f32) (M2C_FIELD(arg0, f32 *, 0x16C) - lbl_80385B08);
block_22:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x174) >= 0) {
        goto block_24;
    }
    temp_r7 = (s8) M2C_FIELD(arg0, u8 *, 0x180) * 4;
    fn_80124060((s32) arg0, (s32) (arg0 + 0x80), *((u8 *)&lbl_12_data_538 + 0x38 + temp_r7), (s32) (&lbl_80223CE8 + (*((u8 *)&lbl_12_data_538 + 0x68 + temp_r7) << 5)));
block_24:
    __m2c_bw3 = (fn_80024194((u32) arg0, (u32) &arg_sp20, ((s32)0), ((s32)0), ((s32)0)));
    __m2c_bw2 = (fn_8015ECE4((*( f32 *)(void *)&__m2c_bw3), ((s32)0), ((s32)0), ((s32)0)));
    if (lbl_12_rodata_870 == (*( f32 *)(void *)&__m2c_bw2)) {
        goto block_26;
    }
    temp_r3_4 = arg0 + 0x80;
    fn_8015E874(temp_r3_4, temp_r3_4, &arg_sp20);
    fn_8015E904(arg0 + 0x160, &arg_sp20);
    M2C_FIELD(arg0, f32 *, 0x16C) = (f32) (M2C_FIELD(arg0, f32 *, 0x16C) + lbl_80385B08);
block_26:
    temp_f2 = (lbl_12_rodata_8C8 * M2C_FIELD(arg0, f32 *, 0x170)) / lbl_12_rodata_8E4;
    M2C_FIELD(arg0, s32 *, 0x94) = (s32) ((temp_f2 * lbl_80385B08) + (f32) M2C_FIELD(arg0, s32 *, 0x94));
    fn_8008C92C((u32) (arg0 + 0x80), (u32) (arg0 + 0x1A0), (u32) (arg0 + 0x1B8), (u32) (arg0 + 0x190), 0U, 6U, 0U, lbl_80385B08, temp_f2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_r3_5 = M2C_FIELD(arg0, u16 *, 0x100);
    if (!(temp_r3_5 & 0x4000)) {
        goto block_37;
    }
    if (!(temp_r3_5 & 0x2000)) {
        goto block_36;
    }
    temp_r0 = M2C_FIELD(arg0, u8 *, 0x180);
    var_r3 = 0x45;
    var_f31 = lbl_12_rodata_8BC;
    if ((s8) temp_r0 <= 1) {
        goto block_32;
    }
    if ((s8) temp_r0 <= 3) {
        goto block_31;
    }
    var_r3 = 0x47;
    var_f31 *= lbl_12_rodata_860;
    goto block_32;
block_31:
    var_r3 = 0x46;
    var_f31 *= lbl_12_rodata_86C;
block_32:
    fn_8009145C(var_r3, (u32) (arg0 + 0x80), 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_12_rodata_87C, lbl_12_rodata_870);
    fn_800D335C((u32) &arg_sp10, 0U, 0U, 0x27DU, (u32) (arg0 + 0x80), 0U, 0U, 1U, var_f31);
    M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) & 0xFFFFDFFF);
    temp_r0_2 = M2C_FIELD(arg0, u8 *, 0x180);
    if ((s8) temp_r0_2 <= 1) {
        goto block_37;
    }
    var_r28 = 0;
loop_34:
    fn_12_142EC(M2C_FIELD(arg0, u32 *, 0x1C4), arg0 + 0x80, arg0 + 0x90, arg0 + 0x160, (s8) ((2 & ((((u32) (s8) temp_r0_2 >> 0x1FU) - 0) - !M2C_CARRY)) + (fn_80015AB8(2) & 1)), 0, arg_spBC, lbl_12_rodata_87C);
    var_r28 += 1;
    if (var_r28 < 4) {
        goto loop_34;
    }
    return;
block_36:
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
block_37:
    return;
}
