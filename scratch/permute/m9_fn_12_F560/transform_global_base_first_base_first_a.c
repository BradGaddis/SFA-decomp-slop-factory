#include "types.h"
extern u32 jumptable_12_data_4E0[7];
extern f64 lbl_12_data_420[2];
extern u32 lbl_12_rodata_73C;
extern u32 lbl_12_rodata_74C;
extern u32 lbl_12_rodata_758;
extern u32 lbl_12_rodata_75C;
extern u32 lbl_12_rodata_760;
extern u32 lbl_12_rodata_764;
extern u32 lbl_12_rodata_768;
extern u32 lbl_12_rodata_76C;
extern u32 lbl_12_rodata_770;
extern u32 lbl_12_rodata_774;
extern u32 lbl_12_rodata_778;
extern u32 lbl_12_rodata_77C;
extern u32 lbl_12_rodata_780;
extern u32 lbl_12_rodata_784;
extern u32 lbl_12_rodata_788;
extern u32 lbl_12_rodata_78C;
extern f64 lbl_802B2900[16];
extern u32 lbl_80385B08;

extern s8 fn_80114918();                                   /* extern */
u8 *fn_8011497C();                                /* extern */

void fn_12_F560(u8 *arg0) {
    f32 __m2c_bw1;
    arg_sp14 = lbl_12_rodata_73C;
    u8 sp_frame[416] __attribute__((aligned(16)));
#define arg_sp0 (*(u8* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(u32 *)(sp_frame - 0xC))
#define arg_sp18 (*(s8 *)(sp_frame - 0x8))
#define arg_sp1C (*(s16 *)(sp_frame - 0x4))
#define arg_sp20 (*(u16 *)(sp_frame + 0x0))
#define arg_sp24 (*(M2C_UNK *)(sp_frame + 0x4))
#define arg_sp2C (*(u32* *)(sp_frame + 0xC))
#define arg_sp30 (*(s32 *)(sp_frame + 0x10))
#define arg_sp34 (*(u32* *)(sp_frame + 0x14))
#define arg_sp38 (*(s32 *)(sp_frame + 0x18))
#define arg_sp3C (*(u32* *)(sp_frame + 0x1C))
#define arg_sp40 (*(s32 *)(sp_frame + 0x20))
#define arg_sp44 (*(u32* *)(sp_frame + 0x24))
#define arg_sp48 (*(s32 *)(sp_frame + 0x28))
#define arg_sp4C (*(M2C_UNK *)(sp_frame + 0x2C))
#define arg_sp54 (*(M2C_UNK *)(sp_frame + 0x34))
#define arg_sp60 (*(M2C_UNK *)(sp_frame + 0x40))
#define arg_sp6C (*(M2C_UNK *)(sp_frame + 0x4C))
#define arg_sp78 (*(f32 *)(sp_frame + 0x58))
#define arg_sp7C (*(f32 *)(sp_frame + 0x5C))
#define arg_sp80 (*(f32 *)(sp_frame + 0x60))
#define arg_sp90 (*(f32 *)(sp_frame + 0x70))
#define arg_sp94 (*(f32 *)(sp_frame + 0x74))
#define arg_sp98 (*(f32 *)(sp_frame + 0x78))
#define arg_spA0 (*(f32 *)(sp_frame + 0x80))
#define arg_spA4 (*(f32 *)(sp_frame + 0x84))
#define arg_spA8 (*(f32 *)(sp_frame + 0x88))
#define arg_spB0 (*(M2C_UNK *)(sp_frame + 0x90))
#define arg_spE0 (*(f32 *)(sp_frame + 0xC0))
#define arg_spE4 (*(f32 *)(sp_frame + 0xC4))
#define arg_spE8 (*(f32 *)(sp_frame + 0xC8))
#define arg_sp14C (*(s32 *)(sp_frame + 0x12C))

    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 var_f2;
    f32 var_f2_2;
    f32 var_f2_3;
    f32 var_f3;
    f32 var_f3_2;
    f32 var_f3_3;
    f64 *temp_r3_10;
    f64 *temp_r5_2;
    f64 *temp_r6;
    f64 *var_r22;
    s32 temp_r0_4;
    s32 var_r28;
    s32 var_r29;
    s8 temp_r3_5;
    u16 temp_r3;
    u32 *temp_r3_13;
    u32 *temp_r3_8;
    u32 *temp_r4;
    u32 *temp_r4_2;
    u32 temp_r0_3;
    u32 temp_r3_12;
    u32 temp_r3_6;
    u32 temp_r3_9;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r3_7;
    u8 var_r4;
    u8 var_r4_2;
    u8 *temp_r3_11;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    u8 *temp_r5;
    u8 *var_r23;
    u8 *var_r24;
    u8 *var_r27;

    temp_r4 = M2C_FIELD(arg0, u32 **, 0x10);
    if ((u32) M2C_FIELD(arg0, u32 *, 0x2E8) != (u32)((unsigned char *)(temp_r4))) {
        goto block_2;
    }
    if ((u32) M2C_FIELD(arg0, u32 *, 0x2EC) == (u32) *temp_r4) {
        goto block_3;
    }
block_2:
    fn_8003CFD0((u32) lbl_802B2900, (u32) arg0);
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
    fn_80106FBC(&arg_spE0);
    if (M2C_FIELD(arg0, u16 *, 0x100) & 0x100) {
        goto block_14;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x2E4) >= arg_sp14C) {
        goto block_14;
    }
    temp_r0 = M2C_FIELD(arg0, u8 *, 0x200);
    if (temp_r0 < 2U) {
        goto block_13;
    }
    if (temp_r0 <= 4U) {
        goto block_14;
    }
block_13:
    M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) | 0x4000);
    M2C_FIELD(arg0, u8 *, 0x200) = 6U;
    goto block_78;
block_14:
    fn_801243BC(arg0 + 0xE8);
    if ((u8) M2C_FIELD(arg0, u8 *, 0x201) != 0) {
        goto block_16;
    }
    M2C_FIELD(arg0, s32 *, 0x2DC) = (s32) (((*( f32 *)(u8 *)&(lbl_80385B08)) * (f32) fn_80015AB8(3)) + (f32) M2C_FIELD(arg0, s32 *, 0x2DC));
    M2C_FIELD(arg0, s32 *, 0x2E0) = (s32) (((*( f32 *)(u8 *)&(lbl_80385B08)) * (f32) fn_80015AB8(3)) + (f32) M2C_FIELD(arg0, s32 *, 0x2E0));
block_16:
    M2C_FIELD(arg0, f32 *, 0x2D4) = (f32) ((*( f32 *)(u8 *)&(lbl_12_rodata_760)) * ((*( f32 *)(u8 *)&(lbl_12_rodata_74C)) + fn_8015EFD0(M2C_FIELD(arg0, s32 *, 0x2DC))));
    var_r24 = arg0;
    temp_f31 = (*( f32 *)(u8 *)&(lbl_12_rodata_758));
    temp_f29 = (*( f32 *)(u8 *)&(lbl_12_rodata_75C));
    var_r23 = arg0;
    temp_f30 = (*( f32 *)(u8 *)&(lbl_12_rodata_764));
    var_r22 = lbl_12_data_420 + 0x10;
    var_r28 = 0;
    M2C_FIELD(arg0, f32 *, 0x2D8) = (f32) ((*( f32 *)(u8 *)&(lbl_12_rodata_760)) * ((*( f32 *)(u8 *)&(lbl_12_rodata_74C)) + fn_8015EFD0(M2C_FIELD(arg0, s32 *, 0x2E0))));
loop_17:
    var_r27 = var_r23;
    var_r29 = 0;
    temp_f28 = temp_f29 * (M2C_FIELD(var_r24, f32 *, 0x2D4) / temp_f30);
loop_18:
    arg_sp1C = 0;
    arg_sp20 = 0;
    arg_sp1C = (s16) (-0x4000 / (s32) (4 - var_r29));
    fn_8001295C((s32) &arg_spB0, (s32) &arg_sp1C, 2);
    arg_sp7C = temp_f28;
    arg_sp78 = M2C_FIELD(var_r22, f32 *, 0);
    arg_sp80 = temp_f31;
    fn_800131C4(&arg_sp78, &arg_sp78, &arg_spB0);
    if (var_r29 == 0) {
        goto block_20;
    }
    M2C_FIELD(var_r27, f32 *, 0x214) = (f32) (M2C_FIELD(var_r27, f32 *, 0x208) + arg_sp78);
    M2C_FIELD(var_r27, f32 *, 0x218) = (f32) (M2C_FIELD(var_r27, f32 *, 0x20C) + arg_sp7C);
    M2C_FIELD(var_r27, f32 *, 0x21C) = (f32) (M2C_FIELD(var_r27, f32 *, 0x210) + arg_sp80);
    goto block_21;
block_20:
    M2C_FIELD(var_r27, f32 *, 0x214) = (f32) M2C_FIELD(var_r22, f32 *, 0);
    M2C_FIELD(var_r27, f32 *, 0x218) = (f32) M2C_FIELD(var_r22, f32 *, 4);
    M2C_FIELD(var_r27, f32 *, 0x21C) = (f32) M2C_FIELD(var_r22, f32 *, 8);
block_21:
    var_r29 += 1;
    var_r27 += 0xC;
    if (var_r29 < 4) {
        goto loop_18;
    }
    var_r28 += 1;
    var_r23 += 0x60;
    var_r22 += 0xC;
    var_r24 += 4;
    if (var_r28 < 2) {
        goto loop_17;
    }
    if ((s32) M2C_FIELD(arg0, u8 *, 0xFE) != 1) {
        goto block_77;
    }
    if (!(M2C_FIELD(arg0, u16 *, 0x100) & 0x4000)) {
        goto block_26;
    }
    M2C_FIELD(arg0, u8 *, 0x200) = 6U;
block_26:
    temp_r0_2 = M2C_FIELD(arg0, u8 *, 0x200);
    if (temp_r0_2 > 6U) {
        goto block_66;
    }
    switch (jumptable_12_data_4E0[temp_r0_2]) {  /* unable to parse jump table */
case 0:
    fn_8001DA20(0U, (u32) &arg_sp6C);
    fn_8015E8A8(&arg_sp6C, &arg_sp6C, arg0 + 0x80);
    __m2c_bw1 = (fn_8015ECE4());
    temp_f31_2 = (*( f32 *)(u8 *)&__m2c_bw1);
    fn_8015E904(arg0 + 0x1F0, &arg_sp6C);
    var_f2 = M2C_FIELD(arg0, f32 *, 0x110);
    temp_f4 = M2C_FIELD(arg0, f32 *, 0x118);
    var_f3 = M2C_FIELD(arg0, f32 *, 0x1F8);
    if (!(((temp_f4 * var_f3) + ((var_f2 * M2C_FIELD(arg0, f32 *, 0x1F0)) + (M2C_FIELD(arg0, f32 *, 0x114) * M2C_FIELD(arg0, f32 *, 0x1F4)))) < (*( f32 *)(u8 *)&(lbl_12_rodata_768)))) {
        goto block_31;
    }
    var_f2 = (*( f32 *)(u8 *)&(lbl_80385B08));
    var_f3 = (*( f32 *)(u8 *)&(lbl_12_rodata_76C)) * M2C_FIELD(arg0, f32 *, 0x1FC);
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) -((var_f3 * var_f2) - M2C_FIELD(arg0, f32 *, 0x180));
    if (!(M2C_FIELD(arg0, f32 *, 0x180) <= (*( f32 *)(u8 *)&(lbl_12_rodata_758)))) {
        goto block_31;
    }
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) (M2C_FIELD(arg0, f32 *, 0x1FC) * (*( f32 *)(u8 *)&(lbl_80385B08)));
block_31:
    fn_800315D8((u32) (arg0 + 0x110), (u32) (arg0 + 0x1F0), 0x1AEU, (*( f32 *)(u8 *)&(lbl_12_rodata_770)), var_f2, var_f3, temp_f4);
    temp_r3_2 = arg0 + 0x110;
    fn_8015E904(temp_r3_2, temp_r3_2);
    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (M2C_FIELD(arg0, f32 *, 0x11C) + (*( f32 *)(u8 *)&(lbl_80385B08)));
    if (!(M2C_FIELD(arg0, f32 *, 0x11C) >= (*( f32 *)(u8 *)&(lbl_12_rodata_74C)))) {
        goto block_33;
    }
    M2C_FIELD(arg0, f32 *, 0x11C) = (*( f32 *)(u8 *)&(lbl_12_rodata_758));
    M2C_FIELD(arg0, f32 *, 0x15C) = arg_spE0;
    M2C_FIELD(arg0, f32 *, 0x160) = arg_spE4;
    M2C_FIELD(arg0, f32 *, 0x164) = arg_spE8;
    M2C_FIELD(arg0, u8 *, 0x200) = 1U;
    goto block_66;
block_33:
    if (!(temp_f31_2 < (*( f32 *)(u8 *)&(lbl_12_rodata_774)))) {
        goto block_66;
    }
    M2C_FIELD(arg0, f32 *, 0x11C) = (*( f32 *)(u8 *)&(lbl_12_rodata_758));
    M2C_FIELD(arg0, u8 *, 0x201) = (u8) (M2C_FIELD(arg0, u8 *, 0x201) + 1);
    M2C_FIELD(arg0, u8 *, 0x200) = 2U;
    goto block_66;
case 1:
    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (M2C_FIELD(arg0, f32 *, 0x11C) + (*( f32 *)(u8 *)&(lbl_80385B08)));
    if (!(M2C_FIELD(arg0, f32 *, 0x11C) >= (*( f32 *)(u8 *)&(lbl_12_rodata_74C)))) {
        goto block_66;
    }
    M2C_FIELD(arg0, f32 *, 0x11C) = (*( f32 *)(u8 *)&(lbl_12_rodata_758));
    M2C_FIELD(arg0, f32 *, 0x15C) = arg_spE0;
    M2C_FIELD(arg0, f32 *, 0x160) = arg_spE4;
    M2C_FIELD(arg0, f32 *, 0x164) = arg_spE8;
    M2C_FIELD(arg0, u8 *, 0x200) = 0U;
    goto block_66;
case 2:
    fn_8001DA20(0U, (u32) &arg_sp60);
    fn_8015E8A8(&arg_sp60, &arg_sp60, arg0 + 0x80);
    fn_8015ECE4();
    fn_8015E904(arg0 + 0x1F0, &arg_sp60);
    var_f2_2 = M2C_FIELD(arg0, f32 *, 0x110);
    temp_f4_2 = M2C_FIELD(arg0, f32 *, 0x118);
    var_f3_2 = M2C_FIELD(arg0, f32 *, 0x1F8);
    if (!(((temp_f4_2 * var_f3_2) + ((var_f2_2 * M2C_FIELD(arg0, f32 *, 0x1F0)) + (M2C_FIELD(arg0, f32 *, 0x114) * M2C_FIELD(arg0, f32 *, 0x1F4)))) < (*( f32 *)(u8 *)&(lbl_12_rodata_768)))) {
        goto block_40;
    }
    var_f2_2 = (*( f32 *)(u8 *)&(lbl_80385B08));
    var_f3_2 = (*( f32 *)(u8 *)&(lbl_12_rodata_76C)) * M2C_FIELD(arg0, f32 *, 0x1FC);
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) -((var_f3_2 * var_f2_2) - M2C_FIELD(arg0, f32 *, 0x180));
    if (!(M2C_FIELD(arg0, f32 *, 0x180) <= (*( f32 *)(u8 *)&(lbl_12_rodata_758)))) {
        goto block_40;
    }
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) (M2C_FIELD(arg0, f32 *, 0x1FC) * (*( f32 *)(u8 *)&(lbl_80385B08)));
block_40:
    fn_800315D8((u32) (arg0 + 0x110), (u32) (arg0 + 0x1F0), 0x1AEU, (*( f32 *)(u8 *)&(lbl_12_rodata_770)), var_f2_2, var_f3_2, temp_f4_2);
    temp_r3_3 = arg0 + 0x110;
    fn_8015E904(temp_r3_3, temp_r3_3);
    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (M2C_FIELD(arg0, f32 *, 0x11C) + (*( f32 *)(u8 *)&(lbl_80385B08)));
    M2C_FIELD(arg0, s32 *, 0x2DC) = fn_80031934((u32) M2C_FIELD(arg0, s32 *, 0x2DC), 0x8000U, 0x1AEU, 0x100U);
    M2C_FIELD(arg0, s32 *, 0x2E0) = fn_80031934((u32) M2C_FIELD(arg0, s32 *, 0x2E0), 0x8000U, 0x1AEU, 0x100U);
    if (!(M2C_FIELD(arg0, f32 *, 0x11C) >= (*( f32 *)(u8 *)&(lbl_12_rodata_74C)))) {
        goto block_66;
    }
    M2C_FIELD(arg0, f32 *, 0x11C) = (*( f32 *)(u8 *)&(lbl_12_rodata_758));
    M2C_FIELD(arg0, u8 *, 0x200) = 3U;
    goto block_66;
case 3:
    fn_8001DA20(0U, (u32) &arg_sp54);
    fn_8015E8A8(&arg_sp54, &arg_sp54, arg0 + 0x80);
    fn_8015ECE4();
    fn_8015E904(arg0 + 0x1F0, &arg_sp54);
    var_f2_3 = M2C_FIELD(arg0, f32 *, 0x110);
    temp_f4_3 = M2C_FIELD(arg0, f32 *, 0x118);
    var_f3_3 = M2C_FIELD(arg0, f32 *, 0x1F8);
    if (!(((temp_f4_3 * var_f3_3) + ((var_f2_3 * M2C_FIELD(arg0, f32 *, 0x1F0)) + (M2C_FIELD(arg0, f32 *, 0x114) * M2C_FIELD(arg0, f32 *, 0x1F4)))) < (*( f32 *)(u8 *)&(lbl_12_rodata_768)))) {
        goto block_45;
    }
    var_f2_3 = (*( f32 *)(u8 *)&(lbl_80385B08));
    var_f3_3 = (*( f32 *)(u8 *)&(lbl_12_rodata_76C)) * M2C_FIELD(arg0, f32 *, 0x1FC);
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) -((var_f3_3 * var_f2_3) - M2C_FIELD(arg0, f32 *, 0x180));
    if (!(M2C_FIELD(arg0, f32 *, 0x180) <= (*( f32 *)(u8 *)&(lbl_12_rodata_758)))) {
        goto block_45;
    }
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) (M2C_FIELD(arg0, f32 *, 0x1FC) * (*( f32 *)(u8 *)&(lbl_80385B08)));
block_45:
    fn_800315D8((u32) (arg0 + 0x110), (u32) (arg0 + 0x1F0), 0x1AEU, (*( f32 *)(u8 *)&(lbl_12_rodata_770)), var_f2_3, var_f3_3, temp_f4_3);
    temp_r3_4 = arg0 + 0x110;
    fn_8015E904(temp_r3_4, temp_r3_4);
    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (M2C_FIELD(arg0, f32 *, 0x11C) + (*( f32 *)(u8 *)&(lbl_80385B08)));
    if (!(M2C_FIELD(arg0, f32 *, 0x11C) >= (*( f32 *)(u8 *)&(lbl_12_rodata_764)))) {
        goto block_47;
    }
    M2C_FIELD(arg0, f32 *, 0x11C) = (*( f32 *)(u8 *)&(lbl_12_rodata_758));
    M2C_FIELD(arg0, u8 *, 0x200) = 5U;
    goto block_66;
block_47:
    if (fn_80124060((s32) arg0, (s32) (arg0 + 0x80), 0x3F) == 0) {
        goto block_66;
    }
    temp_r3_5 = fn_80114918();
    temp_r3_6 = (u32) temp_r3_5 >> 0x1FU;
    temp_r0_3 = (temp_r3_5 << 0x1E) - temp_r3_6;
    M2C_FIELD(arg0, u8 *, 0x203) = (u8) (((temp_r0_3 << 2) | (temp_r0_3 >> 0x1EU)) + temp_r3_6);
    temp_r3_7 = M2C_FIELD(arg0, u8 *, 0x203);
    if ((s8) temp_r3_7 >= 0) {
        goto block_50;
    }
    M2C_FIELD(arg0, f32 *, 0x11C) = (*( f32 *)(u8 *)&(lbl_12_rodata_758));
    M2C_FIELD(arg0, u8 *, 0x200) = 5U;
    goto block_66;
block_50:
    fn_801148EC((u32) (s8) temp_r3_7);
    M2C_FIELD(arg0, u8 *, 0x200) = 4U;
    temp_f2 = (*( f32 *)(u8 *)&(lbl_12_rodata_758));
    M2C_FIELD(arg0, f32 *, 0x180) = temp_f2;
    M2C_FIELD(arg0, f32 *, 0x11C) = (*( f32 *)(u8 *)&(lbl_12_rodata_778));
    M2C_FIELD(arg0, u32 *, 0x204) = fn_800911D4(0xB5U, (u32) (arg0 + 0x80), 0U, 0U, (*( f32 *)(u8 *)&(lbl_12_rodata_74C)), temp_f2);
    var_r4 = 0;
    temp_r3_8 = M2C_FIELD(arg0, u32 **, 0x20C);
    if (temp_r3_8 == 0) {
        goto block_53;
    }
    if ((u32) *temp_r3_8 != (u32) M2C_FIELD(arg0, u32 *, 0x210)) {
        goto block_53;
    }
    var_r4 = 1;
block_53:
    if (var_r4 != 0) {
        goto block_66;
    }
    fn_800D335C((u32) &arg_sp4C, (u32) (arg0 + 0x20C), (u32) arg0, 0xBAU, 0U, 0U, 0U, 1U, (*( f32 *)(u8 *)&(lbl_12_rodata_74C)));
    arg_sp44 = M2C_FIELD(arg0, u32 **, 0x20C);
    arg_sp48 = M2C_FIELD(arg0, u32 *, 0x210);
    fn_800D2D78(&arg_sp44, (s32) (arg0 + 0x80));
    temp_r4_2 = M2C_FIELD(arg0, u32 **, 0x20C);
    arg_sp3C = temp_r4_2;
    arg_sp40 = M2C_FIELD(arg0, u32 *, 0x210);
    fn_800D2250(&arg_sp3C, (s32) temp_r4_2);
    arg_sp34 = M2C_FIELD(arg0, u32 **, 0x20C);
    arg_sp38 = M2C_FIELD(arg0, u32 *, 0x210);
    fn_800D1834(&arg_sp34, &arg_sp14, 0xFF);
    goto block_66;
case 4:
    fn_8001DA20(0U, (u32) &arg_spA0);
    temp_r3_9 = fn_8001DB04(0U);
    if (temp_r3_9 == 0) {
        goto block_58;
    }
    if ((u8) M2C_FIELD(temp_r3_9, u8 *, 4) != 6) {
        goto block_58;
    }
    fn_8015D214(temp_r3_9 + 0x40);
    temp_r6 = lbl_12_data_420 + 0x28;
    temp_r0_4 = (s8) M2C_FIELD(arg0, u8 *, 0x203) * 0xC;
    temp_r5 = (unsigned char *)(temp_r6 + temp_r0_4);
    arg_spA0 = *(temp_r6 + temp_r0_4);
    arg_spA4 = M2C_FIELD(temp_r5, f32 *, 4);
    arg_spA8 = M2C_FIELD(temp_r5, f32 *, 8);
    fn_8015EAE8(&arg_spA0, &arg_spA0);
    arg_spA0 += M2C_FIELD(temp_r3_9, f32 *, 0x70);
    arg_spA4 += M2C_FIELD(temp_r3_9, f32 *, 0x74);
    arg_spA8 += M2C_FIELD(temp_r3_9, f32 *, 0x78);
block_58:
    fn_800315D8((u32) (arg0 + 0x80), (u32) &arg_spA0, 0x898U, (*( f32 *)(u8 *)&(lbl_12_rodata_77C)));
    if (!(fn_80123AE4(0) & 1)) {
        goto block_60;
    }
    M2C_FIELD(arg0, f32 *, 0x11C) = (*( f32 *)(u8 *)&(lbl_12_rodata_758));
block_60:
    temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x11C);
    temp_f1 = (*( f32 *)(u8 *)&(lbl_12_rodata_758));
    if (!(temp_f2_2 > temp_f1)) {
        goto block_62;
    }
    temp_r3_10 = lbl_12_data_420 + 0x90;
    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (temp_f2_2 - (*( f32 *)(u8 *)&(lbl_80385B08)));
    fn_8015EF74(temp_r3_10, temp_r3_10 + 0x10, temp_r3_10 + 0x20, (s32) &lbl_12_rodata_780);
    temp_r5_2 = lbl_12_data_420 + 0x90;
    temp_f4_4 = (*( f32 *)(u8 *)&(lbl_12_rodata_784));
    arg_sp18 = (s8) (temp_f4_4 * M2C_FIELD(lbl_12_data_420, f32 *, 0x90));
    arg_sp18 = (s8) (temp_f4_4 * M2C_FIELD(temp_r5_2, f32 *, 4));
    arg_sp18 = (s8) (temp_f4_4 * M2C_FIELD(temp_r5_2, f32 *, 8));
    arg_sp18 = (s8) (temp_f4_4 * M2C_FIELD(temp_r5_2, f32 *, 0xC));
    arg_sp10 = (s32) arg_sp18;
    arg_sp2C = M2C_FIELD(arg0, u32 **, 0x20C);
    arg_sp30 = M2C_FIELD(arg0, u32 *, 0x210);
    fn_800D1834(&arg_sp2C, &arg_sp10, 0xFF);
    goto block_78;
block_62:
    M2C_FIELD(arg0, f32 *, 0x11C) = temp_f1;
    M2C_FIELD(arg0, u8 *, 0x200) = 5U;
    fn_80091020(M2C_FIELD(arg0, u32 *, 0x204), temp_f1);
    M2C_FIELD(arg0, u32 *, 0x204) = -1U;
    fn_801148EC((u32) (s8) M2C_FIELD(arg0, u8 *, 0x203));
    goto block_78;
case 5:
    temp_f0 = (*( f32 *)(u8 *)&(lbl_12_rodata_758));
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) -((M2C_FIELD(arg0, f32 *, 0x1FC) * (*( f32 *)(u8 *)&(lbl_80385B08))) - M2C_FIELD(arg0, f32 *, 0x180));
    if (!(M2C_FIELD(arg0, f32 *, 0x180) <= temp_f0)) {
        goto block_65;
    }
    M2C_FIELD(arg0, f32 *, 0x180) = temp_f0;
block_65:
    M2C_FIELD(arg0, s16 *, 0x1DC) = (s16) -(((*( f32 *)(u8 *)&(lbl_12_rodata_788)) * (*( f32 *)(u8 *)&(lbl_80385B08))) - (f32) M2C_FIELD(arg0, s16 *, 0x1DC));
    M2C_FIELD(arg0, s16 *, 0x1E0) = (s16) (((*( f32 *)(u8 *)&(lbl_12_rodata_78C)) * (*( f32 *)(u8 *)&(lbl_80385B08))) + (f32) M2C_FIELD(arg0, s16 *, 0x1E0));
case 6:
block_66:
    if (M2C_FIELD(arg0, u16 *, 0x100) & 0x4000) {
        goto block_77;
    }
    if ((u8) M2C_FIELD(arg0, u8 *, 0x200) == 1) {
        goto block_70;
    }
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) ((M2C_FIELD(arg0, f32 *, 0x1FC) * (*( f32 *)(u8 *)&(lbl_80385B08))) + M2C_FIELD(arg0, f32 *, 0x180));
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x1FC);
    if (!(M2C_FIELD(arg0, f32 *, 0x180) > temp_f1_2)) {
        goto block_72;
    }
    M2C_FIELD(arg0, f32 *, 0x180) = temp_f1_2;
    goto block_72;
block_70:
    temp_f0_2 = (*( f32 *)(u8 *)&(lbl_12_rodata_758));
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) -((M2C_FIELD(arg0, f32 *, 0x1FC) * (*( f32 *)(u8 *)&(lbl_80385B08))) - M2C_FIELD(arg0, f32 *, 0x180));
    if (!(M2C_FIELD(arg0, f32 *, 0x180) <= temp_f0_2)) {
        goto block_72;
    }
    M2C_FIELD(arg0, f32 *, 0x180) = temp_f0_2;
block_72:
    if (!(M2C_FIELD(arg0, f32 *, 0x180) > (*( f32 *)(u8 *)&(lbl_12_rodata_758)))) {
        goto block_74;
    }
    fn_8015E8DC(&arg_sp90, arg0 + 0x110, (s32) &lbl_80385B08);
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg_sp90);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp94);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_sp98);
block_74:
    if ((u8) M2C_FIELD(arg0, u8 *, 0x200) >= 5U) {
        goto block_77;
    }
    temp_r3_11 = fn_8011497C();
    if (temp_r3_11 == 0) {
        goto block_77;
    }
    fn_8015E8DC(&arg_sp90, temp_r3_11, (s32) &lbl_80385B08);
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg_sp90);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp94);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_sp98);
block_77:
    fn_80123F20((s32) (arg0 + 0x90), (s32) (arg0 + 0x110));
block_78:
    fn_8008C92C((u32) (arg0 + 0x80), (u32) (arg0 + 0x1A0), (u32) (arg0 + 0x1B8), (u32) (arg0 + 0x190), (u32) arg0, 6U, 0U);
    if (!(M2C_FIELD(arg0, u16 *, 0x100) & 0x4000)) {
        goto block_89;
    }
    temp_r3_12 = M2C_FIELD(arg0, u32 *, 0x204);
    if ((s32) temp_r3_12 < 0) {
        goto block_81;
    }
    fn_80091020(temp_r3_12, (*( f32 *)(u8 *)&(lbl_12_rodata_758)));
    M2C_FIELD(arg0, u32 *, 0x204) = -1U;
block_81:
    temp_r3_13 = M2C_FIELD(arg0, u32 **, 0x20C);
    var_r4_2 = 0;
    if (temp_r3_13 == 0) {
        goto block_84;
    }
    if ((u32) *temp_r3_13 != (u32) M2C_FIELD(arg0, u32 *, 0x210)) {
        goto block_84;
    }
    var_r4_2 = 1;
block_84:
    if (var_r4_2 == 0) {
        goto block_86;
    }
    fn_800D31D8(arg0 + 0x20C, 1, (s32) &lbl_12_rodata_75C);
block_86:
    if (!(M2C_FIELD(arg0, u16 *, 0x100) & 0x2000)) {
        goto block_88;
    }
    fn_8009145C(0x38U, (u32) (arg0 + 0x80), 0U, 0U, (*( f32 *)(u8 *)&(lbl_12_rodata_74C)), (*( f32 *)(u8 *)&(lbl_12_rodata_758)));
    fn_800D335C((u32) &arg_sp24, 0U, 0U, 0x22FU, (u32) (arg0 + 0x80), 0U, 0U, 1U, (*( f32 *)(u8 *)&(lbl_12_rodata_74C)));
    M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) & 0xFFFFDFFF);
    return;
block_88:
    fn_8003CFD0((u32) lbl_802B2900, (u32) arg0);
block_89:
    return;
    }
}
