#include "types.h"

extern M2C_UNK fn_11_14B8(); /* extern */
extern M2C_UNK fn_11_3607C(); /* extern */
extern u16 fn_11_38B9C();                            /* extern */
extern f32 fn_11_38D38();            /* extern */
extern M2C_UNK fn_11_3A658();                           /* extern */
extern M2C_UNK fn_11_3B74C();                   /* extern */
extern s32 fn_11_3BD3C();                       /* extern */
extern M2C_UNK fn_11_3C120();                   /* extern */
extern M2C_UNK fn_11_3C948();         /* extern */
extern M2C_UNK fn_11_3C9B4();              /* extern */
extern s32 fn_11_3D880(); /* extern */
extern s16 fn_11_3D8E0();                            /* extern */
extern f32 fn_80020650();           /* extern */
extern f32 memset();              /* extern */
extern void fn_11_4028();
__declspec(section ".data") extern f32 lbl_11_rodata_4B8;
__declspec(section ".data") extern f32 lbl_11_rodata_4BC;
__declspec(section ".data") extern f32 lbl_11_rodata_4C0;
__declspec(section ".data") extern f32 lbl_11_rodata_4C4;
__declspec(section ".data") extern f32 lbl_11_rodata_4C8;
__declspec(section ".data") extern f32 lbl_11_rodata_4CC;
__declspec(section ".data") extern f32 lbl_11_rodata_4D0;
__declspec(section ".data") extern f32 lbl_11_rodata_4D4;
__declspec(section ".data") extern f32 lbl_11_rodata_4D8;
__declspec(section ".data") extern f32 lbl_11_rodata_4DC;
__declspec(section ".data") extern f32 lbl_11_rodata_4E0;
__declspec(section ".data") extern f32 lbl_11_rodata_4E4;
__declspec(section ".data") extern f32 lbl_11_rodata_4E8;
__declspec(section ".data") extern f32 lbl_11_rodata_4EC;
__declspec(section ".data") extern f32 lbl_11_rodata_4F0;
__declspec(section ".data") extern f32 lbl_11_rodata_4F4;
__declspec(section ".data") extern f32 lbl_11_rodata_4F8;
__declspec(section ".data") extern f32 lbl_11_rodata_4FC;
__declspec(section ".data") extern f32 lbl_11_rodata_500;
__declspec(section ".data") extern f32 lbl_11_rodata_504;
__declspec(section ".data") extern f32 lbl_11_rodata_508;
__declspec(section ".data") extern f32 lbl_11_rodata_50C;
__declspec(section ".data") extern f32 lbl_11_rodata_518;
__declspec(section ".data") extern f32 lbl_11_rodata_51C;
__declspec(section ".data") extern f32 lbl_11_rodata_520;
__declspec(section ".data") extern f32 lbl_11_rodata_524;
extern M2C_UNK lbl_802A2B50;
extern f32 lbl_802A2B60;
extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AE4;
extern f32 lbl_80385B08;

void fn_11_2D48(u8 *arg0) {
    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    s32 __m2c_bw4;
    s32 __m2c_bw5;
    s32 __m2c_bw6;
    s32 __m2c_bw7;
    s32 __m2c_bw8;
    u8 sp_frame[160] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x0))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp50 (*(void* *)(sp_frame + 0x30))
#define arg_sp60 (*(M2C_UNK *)(sp_frame + 0x40))
#define arg_sp94 (*(void* *)(sp_frame + 0x74))
#define arg_sp98 (*(f32 *)(sp_frame + 0x78))
#define arg_sp9C (*(f32 *)(sp_frame + 0x7C))
#define arg_spA0 (*(f32 *)(sp_frame + 0x80))
#define arg_spA4 (*(f32 *)(sp_frame + 0x84))
#define arg_spB4 (*(u8 *)(sp_frame + 0x94))
#define arg_spB8 (*(s32 *)(sp_frame + 0x98))
#define arg_spBC (*(u16 *)(sp_frame + 0x9C))

    f32 *var_r4_2;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 var_f0;
    f32 var_f1;
    f32 var_f30;
    f32 var_f31;
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r4_2;
    s32 *temp_r3;
    s32 temp_r29;
    s32 temp_r6;
    s32 var_r29;
    s32 var_r5;
    u32 *var_r28;
    u32 *var_r29_2;
    u32 *var_r4;
    u32 *var_r4_3;
    u8 temp_r3_2;
    u8 *temp_r4;

    var_r29 = saved_reg_r29;
    temp_r3 = fn_8001FF80();
    var_r4 = M2C_FIELD(temp_r3, u32 **, 0xC);
    if (var_r4 == NULL) {
        goto block_3;
    }
    if ((u32) *var_r4 != (u32) M2C_FIELD(temp_r3, u32 *, 0x10)) {
        goto block_3;
    }
    goto block_4;
block_3:
    var_r4 = NULL;
block_4:
    var_r28 = var_r4;
    if (var_r4 == NULL) {
        goto block_7;
    }
    if ((u8) M2C_FIELD(var_r4, u8 *, 4) == 6) {
        goto block_7;
    }
    var_r28 = NULL;
block_7:
    if (var_r28 != NULL) {
        goto block_9;
    }
    M2C_FIELD(arg0, s16 *, 0x190) = 0;
    var_f31 = lbl_11_rodata_4B8;
    var_f30 = lbl_11_rodata_4BC;
    memset(&arg_sp50, 0, 0xC);
    var_r29 = 1;
    goto block_15;
block_9:
    fn_8015E8A8(&arg_sp50, temp_r3 + 0x14, arg0 + 0x80);
    __m2c_bw1 = (fn_80020510());
    var_f31 = (*( f32 *)(void *)&__m2c_bw1);
    if (!(var_f31 > lbl_11_rodata_4C4)) {
        goto block_11;
    }
    var_f1 = fn_8015ECBC(&arg_sp50, arg0 + 0x140);
    goto block_12;
block_11:
    var_f1 = lbl_11_rodata_4C0;
block_12:
    var_f30 = var_f1;
    if ((s16) M2C_FIELD(arg0, s16 *, 0x190) == 2) {
        goto block_15;
    }
    fn_8015E8DC(&arg_sp40, temp_r3 + 0x20, (s32) &lbl_11_rodata_4C8);
    temp_f2 = arg_sp44;
    temp_f1 = arg_sp48;
    arg_sp40 += M2C_FIELD(temp_r3, f32 *, 0x14);
    arg_sp44 = temp_f2 + M2C_FIELD(temp_r3, f32 *, 0x18);
    arg_sp48 = temp_f1 + M2C_FIELD(temp_r3, f32 *, 0x1C);
    if (!(fn_80020650(&arg_sp40, arg0 + 0x80, temp_f1, temp_f2) < lbl_11_rodata_4CC)) {
        goto block_15;
    }
    M2C_FIELD(arg0, s16 *, 0x190) = 1;
block_15:
    if (var_r28 == NULL) {
        goto block_20;
    }
    temp_f1_2 = M2C_FIELD(temp_r3, f32 *, 0x24);
    if (temp_f1_2 > lbl_11_rodata_4D0) {
        goto block_18;
    }
    if (!(temp_f1_2 < lbl_11_rodata_4D4)) {
        goto block_19;
    }
block_18:
    var_r29 = 1;
    goto block_20;
block_19:
    var_r29 = 0;
block_20:
    var_r5 = 0x3000;
    var_r4_2 = (f32 *)0x200;
    M2C_FIELD(arg0, f32 *, 0x134) = (f32) M2C_FIELD(arg0, f32 *, 0x184);
    M2C_FIELD(arg0, f32 *, 0x138) = (f32) M2C_FIELD(arg0, f32 *, 0x188);
    temp_r6 = M2C_FIELD(arg0, s32 *, 0x18C);
    M2C_FIELD(arg0, s16 *, 0x160) = (s16) temp_r6;
    M2C_FIELD(arg0, s32 *, 0x14C) = 0x3000;
    M2C_FIELD(arg0, s32 *, 0x150) = 0x200;
    M2C_FIELD(arg0, s32 *, 0x154) = 0x10;
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) (M2C_FIELD(arg0, f32 *, 0x180) - lbl_80385B08);
    temp_r0 = M2C_FIELD(arg0, s16 *, 0x190);
    if ((u32) temp_r0 > 8U) {
        goto block_22;
    }
    switch (temp_r0);                               /* jump table: jumptable_11_data_90 */
case 0:
block_22:
    if (!(M2C_FIELD(arg0, f32 *, 0x180) <= lbl_11_rodata_4D8)) {
        goto block_24;
    }
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) (lbl_11_rodata_4DC + ((f32) fn_800203E4(0xBB8) / lbl_11_rodata_4E0));
    temp_r29 = fn_800203E4(0x1000) * 0x10;
    M2C_FIELD(arg0, f32 *, 0x120) = (f32) (M2C_FIELD(arg0, f32 *, 0x20C) * fn_8015EFD0(temp_r29));
    M2C_FIELD(arg0, f32 *, 0x128) = (f32) (M2C_FIELD(arg0, f32 *, 0x20C) * fn_8015F068(temp_r29));
    M2C_FIELD(arg0, f32 *, 0x124) = (f32) (M2C_FIELD(arg0, f32 *, 0x210) * ((f32) fn_800203E4(0x2710) / lbl_11_rodata_4E4));
    M2C_FIELD(arg0, f32 *, 0x120) = (f32) (M2C_FIELD(arg0, f32 *, 0x120) + M2C_FIELD(arg0, f32 *, 0x200));
    M2C_FIELD(arg0, f32 *, 0x124) = (f32) (M2C_FIELD(arg0, f32 *, 0x124) + M2C_FIELD(arg0, f32 *, 0x204));
    M2C_FIELD(arg0, f32 *, 0x128) = (f32) (M2C_FIELD(arg0, f32 *, 0x128) + M2C_FIELD(arg0, f32 *, 0x208));
block_24:
    if (var_r28 == NULL) {
        goto block_66;
    }
    fn_8015E8A8(&arg_sp30, temp_r3 + 0x14, arg0 + 0x80);
    __m2c_bw2 = (fn_80020510());
    if (!((*( f32 *)(void *)&__m2c_bw2) < M2C_FIELD(arg0, f32 *, 0x194))) {
        goto block_66;
    }
    if (!(fn_8015ECBC(&arg_sp30, arg0 + 0x140) >= M2C_FIELD(arg0, f32 *, 0x198))) {
        goto block_66;
    }
    M2C_FIELD(arg0, s16 *, 0x190) = 3;
    goto block_66;
case 5:
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) lbl_11_rodata_4C0;
    M2C_FIELD(arg0, f32 *, 0x120) = (f32) ((lbl_11_rodata_4E8 * M2C_FIELD(arg0, f32 *, 0x140)) + M2C_FIELD(arg0, f32 *, 0x80));
    M2C_FIELD(arg0, f32 *, 0x124) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
    M2C_FIELD(arg0, f32 *, 0x128) = (f32) ((lbl_11_rodata_4E8 * M2C_FIELD(arg0, f32 *, 0x140)) + M2C_FIELD(arg0, f32 *, 0x88));
    M2C_FIELD(arg0, s16 *, 0x190) = 6;
case 6:
    if (!(M2C_FIELD(arg0, f32 *, 0x180) > lbl_11_rodata_4D8)) {
        goto block_66;
    }
    M2C_FIELD(arg0, s16 *, 0x190) = 0;
    goto block_66;
case 1:
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) lbl_11_rodata_4DC;
    if ((s8) M2C_FIELD(arg0, u8 *, 0x215) == 0) {
        goto block_38;
    }
    var_r29_2 = M2C_FIELD(arg0, u32 **, 0x220);
    if (var_r29_2 == NULL) {
        goto block_35;
    }
    if ((u32) *var_r29_2 != (u32) M2C_FIELD(arg0, u32 *, 0x224)) {
        goto block_35;
    }
    goto block_36;
block_35:
    var_r29_2 = NULL;
block_36:
    if (var_r29_2 == NULL) {
        goto block_38;
    }
    fn_80045AA8((u32) var_r29_2, fn_800203E4(1));
block_38:
    if (fn_800203E4(1) == 0) {
        goto block_40;
    }
    var_f0 = lbl_11_rodata_4EC;
    goto block_41;
block_40:
    var_f0 = lbl_11_rodata_4F0;
block_41:
    M2C_FIELD(arg0, f32 *, 0x1E0) = var_f0;
    M2C_FIELD(arg0, f32 *, 0x1E4) = (f32) lbl_11_rodata_4F4;
    M2C_FIELD(arg0, f32 *, 0x1E8) = (f32) lbl_11_rodata_4D8;
    M2C_FIELD(arg0, s16 *, 0x190) = 2;
case 2:
    M2C_FIELD(arg0, s32 *, 0x14C) = 0x4000;
    M2C_FIELD(arg0, s32 *, 0x150) = 0x400;
    M2C_FIELD(arg0, s16 *, 0x160) = 0x1AE;
    if (!(M2C_FIELD(arg0, f32 *, 0x180) > lbl_11_rodata_4D8)) {
        goto block_44;
    }
    fn_8015D1C4();
    fn_8015D484(M2C_FIELD(arg0, u32 *, 0x94));
    fn_8015EAE8(arg0 + 0x120, arg0 + 0x1E0);
    M2C_FIELD(arg0, f32 *, 0x120) = (f32) (M2C_FIELD(arg0, f32 *, 0x120) + M2C_FIELD(arg0, f32 *, 0x80));
    M2C_FIELD(arg0, f32 *, 0x124) = (f32) (M2C_FIELD(arg0, f32 *, 0x124) + M2C_FIELD(arg0, f32 *, 0x84));
    M2C_FIELD(arg0, f32 *, 0x128) = (f32) (M2C_FIELD(arg0, f32 *, 0x128) + M2C_FIELD(arg0, f32 *, 0x88));
    goto block_66;
block_44:
    M2C_FIELD(arg0, s16 *, 0x190) = 0;
    goto block_66;
case 7:
    M2C_FIELD(arg0, s16 *, 0x190) = 8;
    goto block_66;
case 3:
    var_r5 = 4;
    M2C_FIELD(arg0, f32 *, 0x1F0) = (f32) lbl_11_rodata_4E8;
    var_r4_2 = &lbl_802A2B60;
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) M2C_FIELD(arg0, f32 *, 0x1EC);
    M2C_FIELD(arg0, f32 *, 0x17C) = (f32) lbl_11_rodata_4F8;
    M2C_FIELD(arg0, s16 *, 0x190) = 4;
    M2C_FIELD(arg0, s16 *, 0x23E) = 1;
    M2C_FIELD(&lbl_802A2B60, u8 *, 0x44) = (u8) (M2C_FIELD(&lbl_802A2B60, u8 *, 0x44) + 1);
case 4:
    temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x1F0);
    if (!(temp_f2_2 > lbl_11_rodata_4F4)) {
        goto block_49;
    }
    var_r4_2 = &lbl_80385B08;
    M2C_FIELD(arg0, f32 *, 0x1F0) = (f32) -((lbl_80385B08 * lbl_11_rodata_4FC) - temp_f2_2);
block_49:
    M2C_FIELD(arg0, s32 *, 0x14C) = 0x4000;
    M2C_FIELD(arg0, s32 *, 0x150) = 0x400;
    M2C_FIELD(arg0, s16 *, 0x160) = 0x1AE;
    if (!(var_f30 > lbl_11_rodata_4D8)) {
        goto block_55;
    }
    temp_f2_3 = (lbl_11_rodata_4F8 * (var_f31 - M2C_FIELD(arg0, f32 *, 0x1F0))) + M2C_FIELD(temp_r3, f32 *, 0x2C);
    if (!(temp_f2_3 > M2C_FIELD(arg0, f32 *, 0x184))) {
        goto block_52;
    }
    goto block_54;
block_52:
    if (!(temp_f2_3 < M2C_FIELD(arg0, f32 *, 0x188))) {
        goto block_54;
    }
block_54:
    M2C_FIELD(arg0, f32 *, 0x130) = fn_800317AC(0x1AE, (s32) var_r4_2, var_r5, temp_r6);
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x130);
    M2C_FIELD(arg0, f32 *, 0x138) = temp_f0;
    M2C_FIELD(arg0, f32 *, 0x134) = temp_f0;
    goto block_56;
block_55:
    M2C_FIELD(arg0, f32 *, 0x134) = (f32) M2C_FIELD(arg0, f32 *, 0x184);
    M2C_FIELD(arg0, f32 *, 0x138) = (f32) M2C_FIELD(arg0, f32 *, 0x188);
block_56:
    M2C_FIELD(arg0, f32 *, 0x120) = (f32) M2C_FIELD(temp_r3, f32 *, 0x14);
    M2C_FIELD(arg0, f32 *, 0x124) = (f32) M2C_FIELD(temp_r3, f32 *, 0x18);
    M2C_FIELD(arg0, f32 *, 0x128) = (f32) M2C_FIELD(temp_r3, f32 *, 0x1C);
    if (var_r29 == 0) {
        goto block_58;
    }
    M2C_FIELD(arg0, f32 *, 0x124) = (f32) M2C_FIELD(arg0, u32 *, 0x94);
    M2C_FIELD(arg0, s16 *, 0x190) = 5;
block_58:
    M2C_FIELD(arg0, f32 *, 0x218) = (f32) (M2C_FIELD(arg0, f32 *, 0x218) - lbl_80385B08);
    if (!(M2C_FIELD(arg0, f32 *, 0x218) <= lbl_11_rodata_4D8)) {
        goto block_62;
    }
    temp_f1_3 = memset(&arg_sp94, 0, 0x2C);
    arg_spB4 = 1;
    arg_sp94 = arg0;
    arg_spA4 = lbl_11_rodata_4C8;
    arg_sp98 = M2C_FIELD(arg0, f32 *, 0x80);
    arg_sp9C = M2C_FIELD(arg0, f32 *, 0x84);
    arg_spA0 = M2C_FIELD(arg0, f32 *, 0x88);
    arg_spB8 = 0x100;
    arg_spBC = 0;
    arg_spBC = 5;
    if (fn_8002516C((u32) &arg_sp94, temp_f1_3) == 0) {
        goto block_61;
    }
    M2C_FIELD(arg0, s16 *, 0x190) = 5;
    M2C_FIELD(arg0, s16 *, 0x190) = 1;
block_61:
    M2C_FIELD(arg0, f32 *, 0x218) = (f32) (lbl_11_rodata_4DC + ((f32) fn_800203E4(0x1F4) / lbl_11_rodata_500));
block_62:
    if (!(var_f30 < lbl_11_rodata_4FC)) {
        goto block_65;
    }
    M2C_FIELD(arg0, f32 *, 0x17C) = (f32) (M2C_FIELD(arg0, f32 *, 0x17C) - lbl_80385B08);
    if (!(M2C_FIELD(arg0, f32 *, 0x17C) <= lbl_11_rodata_4D8)) {
        goto block_66;
    }
    M2C_FIELD(arg0, s16 *, 0x190) = 5;
    goto block_66;
block_65:
    M2C_FIELD(arg0, f32 *, 0x17C) = (f32) lbl_11_rodata_4F8;
block_66:
    if ((s16) M2C_FIELD(arg0, s16 *, 0x190) == 4) {
        goto block_69;
    }
    if ((s16) M2C_FIELD(arg0, s16 *, 0x23E) == 0) {
        goto block_69;
    }
    M2C_FIELD(arg0, s16 *, 0x23E) = 0;
    M2C_FIELD(&lbl_802A2B60, u8 *, 0x44) = (u8) (M2C_FIELD(&lbl_802A2B60, u8 *, 0x44) - 1);
block_69:
    if (var_r28 == NULL) {
        goto block_105;
    }
    temp_r3_2 = M2C_FIELD(arg0, u8 *, 0x215);
    if ((s8) temp_r3_2 == 0) {
        goto block_98;
    }
    temp_r0_2 = M2C_FIELD(arg0, s16 *, 0x192);
    if (temp_r0_2 == 2) {
        goto block_89;
    }
    if (temp_r0_2 >= 2) {
        goto block_76;
    }
    if (temp_r0_2 == 0) {
        goto block_79;
    }
    if (temp_r0_2 >= 0) {
        goto block_83;
    }
    goto block_105;
block_76:
    if (temp_r0_2 == 4) {
        goto block_95;
    }
    if (temp_r0_2 >= 4) {
        goto block_105;
    }
    goto block_90;
block_79:
    if ((s8) temp_r3_2 == 0) {
        goto block_82;
    }
    if (!(var_f30 > M2C_FIELD(arg0, f32 *, 0x1A4))) {
        goto block_82;
    }
    M2C_FIELD(arg0, s16 *, 0x192) = 2;
    goto block_105;
block_82:
    M2C_FIELD(arg0, s16 *, 0x192) = 1;
    M2C_FIELD(arg0, s16 *, 0x1C0) = 3;
    goto block_105;
block_83:
    M2C_FIELD(arg0, f32 *, 0x19C) = (f32) (M2C_FIELD(arg0, f32 *, 0x19C) - lbl_80385B08);
    if (!(M2C_FIELD(arg0, f32 *, 0x19C) <= lbl_11_rodata_4D8)) {
        goto block_105;
    }
    if (!(var_f30 > M2C_FIELD(arg0, f32 *, 0x1A8))) {
        goto block_87;
    }
    if (!(var_f31 < M2C_FIELD(arg0, f32 *, 0x1AC))) {
        goto block_87;
    }
    fn_800261E4((u32) arg0, (u32) (arg0 + 0x80), (u32) var_r28, (u32) M2C_FIELD(arg0, s16 *, 0xF6));
    fn_800208A0((s32) arg0, (s32) &arg_sp20, (s32) M2C_FIELD(arg0, s16 *, 0xF6));
    fn_800CF3D0((u32) arg0, (u32) M2C_FIELD(arg0, s16 *, 0xF6), (u32) (arg0 + 0x40), (u32) &arg_sp20, 1U, lbl_11_rodata_4C0);
    M2C_FIELD(arg0, f32 *, 0x19C) = (f32) M2C_FIELD(arg0, f32 *, 0x1A0);
block_87:
    M2C_FIELD(arg0, s16 *, 0x1C0) = (s16) (M2C_FIELD(arg0, s16 *, 0x1C0) - 1);
    if ((s16) M2C_FIELD(arg0, s16 *, 0x1C0) > 0) {
        goto block_105;
    }
    M2C_FIELD(arg0, s16 *, 0x192) = 0;
    goto block_105;
block_89:
    M2C_FIELD(arg0, s16 *, 0x192) = 3;
    fn_8001F520((s32) arg0, 0);
    M2C_FIELD(arg0, s16 *, 0x23C) = (s16) M2C_ERROR(/* Read from unset register $r3 */);
    M2C_FIELD(arg0, f32 *, 0x1BC) = (f32) lbl_11_rodata_4D8;
block_90:
    M2C_FIELD(arg0, s16 *, 0x192) = 4;
    if (!(var_f30 > M2C_FIELD(arg0, f32 *, 0x1B0))) {
        goto block_105;
    }
    if (!(var_f31 < M2C_FIELD(arg0, f32 *, 0x1B4))) {
        goto block_105;
    }
    M2C_FIELD(arg0, f32 *, 0x1BC) = (f32) (M2C_FIELD(arg0, f32 *, 0x1BC) + lbl_80385B08);
    if (!(M2C_FIELD(arg0, f32 *, 0x1BC) > M2C_FIELD(arg0, f32 *, 0x1B8))) {
        goto block_94;
    }
    fn_80026DFC((s32) arg0, (s32) (arg0 + 0x80), (s32) (arg0 + 0x140), (s32) M2C_FIELD(arg0, s16 *, 0xFA), (s32) var_r28);
    goto block_105;
block_94:
    M2C_FIELD(arg0, s16 *, 0x192) = 3;
    goto block_105;
block_95:
    if ((s16) M2C_FIELD(arg0, s16 *, 0x23C) < 0) {
        goto block_97;
    }
    fn_8001F500();
    M2C_FIELD(arg0, s16 *, 0x23C) = -1;
block_97:
    M2C_FIELD(arg0, s16 *, 0x192) = 0;
    goto block_105;
block_98:
    fn_8003B274(1);
    fn_8003B208(0xFF, 0xFF, 0xFF);
    fn_8003B25C(0x14, 0xA);
    M2C_FIELD(arg0, f32 *, 0x19C) = (f32) (M2C_FIELD(arg0, f32 *, 0x19C) - lbl_80385B08);
    if (!(M2C_FIELD(arg0, f32 *, 0x19C) <= lbl_11_rodata_4D8)) {
        goto block_105;
    }
    if (!(var_f30 > lbl_11_rodata_504)) {
        goto block_105;
    }
    if (!(var_f31 < lbl_11_rodata_508)) {
        goto block_105;
    }
    temp_f2_4 = (lbl_11_rodata_500 * ((lbl_11_rodata_4C0 - fn_8015ECBC(arg0 + 0x140, &arg_sp50)) * lbl_11_rodata_4FC)) + lbl_11_rodata_4EC;
    if (!(M2C_FIELD(arg0, f32 *, 0x1D0) > lbl_11_rodata_4D8)) {
        goto block_104;
    }
    if (!(var_f31 > (temp_f2_4 - lbl_11_rodata_4F4))) {
        goto block_104;
    }
    fn_11_14B8(arg0, arg0 + 0x80, arg0 + 0x140, (u32) var_r28, M2C_FIELD(arg0, s16 *, 0xF8));
    M2C_FIELD(arg0, f32 *, 0x19C) = (f32) M2C_FIELD(arg0, f32 *, 0x1D0);
    goto block_105;
block_104:
    fn_800261E4((u32) arg0, (u32) (arg0 + 0x80), (u32) var_r28, (u32) M2C_FIELD(arg0, s16 *, 0xF6));
    fn_800CF3D0((u32) arg0, (u32) M2C_FIELD(arg0, s16 *, 0xF6), (u32) (arg0 + 0x40), (u32) &lbl_802A2B50, 1U, lbl_11_rodata_4C0);
    M2C_FIELD(arg0, f32 *, 0x19C) = (f32) M2C_FIELD(arg0, f32 *, 0x1A0);
block_105:
    temp_r4 = arg0 + 0x120;
    fn_800208FC((u32) arg0, (u32) temp_r4, (u32) temp_r4, (u32) &arg_sp10);
    fn_8001F770((u32) arg0);
    if ((s8) M2C_FIELD(arg0, u8 *, 0x215) == 0) {
        goto block_112;
    }
    var_r4_3 = M2C_FIELD(arg0, u32 **, 0x220);
    if (var_r4_3 == NULL) {
        goto block_109;
    }
    if ((u32) *var_r4_3 != (u32) M2C_FIELD(arg0, u32 *, 0x224)) {
        goto block_109;
    }
    goto block_110;
block_109:
    var_r4_3 = NULL;
block_110:
    if (var_r4_3 == NULL) {
        goto block_112;
    }
    M2C_FIELD(var_r4_3, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
    M2C_FIELD(var_r4_3, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
    M2C_FIELD(var_r4_3, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
    M2C_FIELD(var_r4_3, s32 *, 0x90) = (s32) M2C_FIELD(arg0, s32 *, 0x90);
    M2C_FIELD(var_r4_3, u32 *, 0x94) = (u32) M2C_FIELD(arg0, u32 *, 0x94);
    M2C_FIELD(var_r4_3, s32 *, 0x98) = (s32) M2C_FIELD(arg0, s32 *, 0x98);
block_112:
    if ((s16) M2C_FIELD(arg0, s16 *, 0x190) == 2) {
        goto block_116;
    }
    if ((u32) (lbl_80385AE4 & 3) != (u32) (M2C_FIELD(arg0, s32 *, 0) & 3)) {
        goto block_116;
    }
    __m2c_bw3 = (fn_80061F84((u32) (arg0 + 0x80), (u32) (arg0 + 0x140), (u32) &arg_sp60, (u32) var_r28, 0x10U, lbl_11_rodata_50C, lbl_11_rodata_4EC));
    if (!((*( f32 *)(void *)&__m2c_bw3) >= lbl_11_rodata_4D8)) {
        goto block_116;
    }
    M2C_FIELD(arg0, s16 *, 0x190) = 1;
block_116:
    if (var_r28 == NULL) {
        goto block_119;
    }
    if (!(var_f31 < lbl_11_rodata_50C)) {
        goto block_119;
    }
    fn_8001F548((u32) arg0, 0U);
block_119:
    if ((u16) M2C_FIELD(arg0, u16 *, 0xE2) == 0) {
        goto block_126;
    }
    M2C_FIELD(arg0, f32 *, 0x178) = (f32) lbl_11_rodata_4FC;
    M2C_FIELD(arg0, u16 *, 0xE2) = 0U;
    if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) > 0) {
        goto block_124;
    }
    if ((s16) M2C_FIELD(arg0, s16 *, 0x23E) == 0) {
        goto block_123;
    }
    M2C_FIELD(&lbl_802A2B60, u8 *, 0x44) = (u8) (M2C_FIELD(&lbl_802A2B60, u8 *, 0x44) - 1);
block_123:
    fn_11_3607C(M2C_FIELD(arg0, s32 *, 0x10), M2C_FIELD(arg0, s16 *, 0xF4), arg0 + 0x80, arg0 + 0x90, 0);
    fn_11_3B74C(arg0, M2C_FIELD(arg0, s32 *, 0x108));
    fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    return;
block_124:
    fn_8009145C(0x36U, (u32) (arg0 + 0x80), 0U, 0U, lbl_11_rodata_4C0, lbl_11_rodata_4D8);
    if ((s16) M2C_FIELD(arg0, s16 *, 0x190) == 2) {
        goto block_126;
    }
    M2C_FIELD(arg0, s16 *, 0x190) = 1;
block_126:
    if (fn_11_3BD3C(arg0, M2C_FIELD(arg0, s32 *, 0x108)) >= 0) {
        goto block_130;
    }
    if ((s16) M2C_FIELD(arg0, s16 *, 0x23E) == 0) {
        goto block_129;
    }
    M2C_FIELD(&lbl_802A2B60, u8 *, 0x44) = (u8) (M2C_FIELD(&lbl_802A2B60, u8 *, 0x44) - 1);
block_129:
    fn_11_3B74C(arg0, M2C_FIELD(arg0, s32 *, 0x108));
    fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    return;
block_130:
    fn_8001FDE0(arg0);
    fn_11_3C120(arg0, M2C_FIELD(arg0, s32 *, 0x108));
    temp_r4_2 = M2C_FIELD(arg0, s16 *, 0x21C);
    if (temp_r4_2 < 0) {
        goto block_132;
    }
    fn_8010B150(arg0 + 0x80, (s32) temp_r4_2);
block_132:
    return;
}

u32 fn_11_3B04(s32 arg0, void *arg1, void *arg2) {
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r9;
    s32 temp_cr0_eq;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_ret;
    u32 var_r6;

    if (arg1 != NULL) {
        goto block_2;
    }
    return 0U;
block_2:
    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x240);
    temp_r3 = temp_ret;
    if (temp_r3 == 0) {
        goto block_38;
    }
    fn_8002010C(temp_r3, 4U, (*( f32 *)(void *)&(temp_ret)));
    M2C_FIELD(temp_r3, void **, 0x108) = arg1;
    temp_r0 = M2C_FIELD(M2C_FIELD(temp_r3, void **, 0x108), s16 *, 8);
    if (temp_r0 == 0x59) {
        goto block_14;
    }
    if (temp_r0 >= 0x59) {
        goto block_11;
    }
    if (temp_r0 == 0xE) {
        goto block_15;
    }
    if (temp_r0 >= 0xE) {
        goto block_9;
    }
    if (temp_r0 >= 0xD) {
        goto block_14;
    }
    goto block_17;
block_9:
    if (temp_r0 >= 0x10) {
        goto block_17;
    }
    goto block_16;
block_11:
    if (temp_r0 == 0x5B) {
        goto block_16;
    }
    if (temp_r0 >= 0x5B) {
        goto block_17;
    }
    goto block_15;
block_14:
    M2C_FIELD(temp_r3, s16 *, 0x21C) = 3;
    goto block_18;
block_15:
    M2C_FIELD(temp_r3, s16 *, 0x21C) = 4;
    goto block_18;
block_16:
    M2C_FIELD(temp_r3, s16 *, 0x21C) = 5;
    goto block_18;
block_17:
    M2C_FIELD(temp_r3, s16 *, 0x21C) = -1;
block_18:
    M2C_FIELD(temp_r3, s8 *, 0xAC) = 2;
    M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0xC000);
    fn_8001F4C0((void *) temp_r3, (s32) fn_11_38B9C(M2C_FIELD(temp_r3, void **, 0x108)));
    M2C_FIELD(temp_r3, s16 *, 0xE4) = (s16) fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 0xF);
    M2C_FIELD(temp_r3, u8 *, 0x215) = (u8) M2C_FIELD(arg2, u8 *, 0);
    if ((s8) M2C_FIELD(temp_r3, u8 *, 0x215) == 0) {
        goto block_32;
    }
    temp_r0_2 = M2C_FIELD(temp_r3, s16 *, 0x21C);
    if (temp_r0_2 == 4) {
        goto block_24;
    }
    if (temp_r0_2 >= 4) {
        goto block_22;
    }
    goto block_26;
block_22:
    if (temp_r0_2 >= 6) {
        goto block_26;
    }
    goto block_25;
block_24:
    var_r6 = 6;
    goto block_27;
block_25:
    var_r6 = 7;
    goto block_27;
block_26:
    var_r6 = 5;
block_27:
    temp_r3_2 = fn_800554C8(temp_r3, 1U, 1U, var_r6);
    temp_cr0_eq = temp_r3_2 == 0;
    if (temp_cr0_eq != 0) {
        goto block_31;
    }
    M2C_FIELD(temp_r3, u32 *, 0x220) = temp_r3_2;
    if (temp_cr0_eq != 0) {
        goto block_30;
    }
    M2C_FIELD(temp_r3, s32 *, 0x224) = (s32) M2C_FIELD(temp_r3_2, s32 *, 0);
block_30:
    M2C_FIELD(temp_r3_2, f32 *, 0x19C) = (f32) M2C_FIELD(temp_r3, f32 *, 0xF0);
block_31:
    M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) & 0xFFFE);
    M2C_FIELD(temp_r3, M2C_UNK **, 0xC4) = &fn_11_4028;
block_32:
    M2C_FIELD(temp_r3, void (**)(void *, void *, M2C_UNK, M2C_UNK, M2C_UNK, f32, f32, f32, void *, M2C_UNK, void *), 0x20) = fn_11_2D48;
    M2C_FIELD(temp_r3, f32 *, 0xEC) = (f32) lbl_11_rodata_518;
    M2C_FIELD(temp_r3, f32 *, 0xF0) = (f32) lbl_11_rodata_51C;
    fn_11_3C9B4(M2C_FIELD(temp_r3, void **, 0x108), temp_r3 + 0x80, lbl_11_rodata_518);
    M2C_FIELD(temp_r3, f32 *, 0x110) = (f32) M2C_FIELD(temp_r3, f32 *, 0x80);
    M2C_FIELD(temp_r3, f32 *, 0x114) = (f32) M2C_FIELD(temp_r3, f32 *, 0x84);
    M2C_FIELD(temp_r3, f32 *, 0x118) = (f32) M2C_FIELD(temp_r3, f32 *, 0x88);
    M2C_FIELD(temp_r3, s32 *, 0x100) = 0;
    fn_80020BC4(temp_r3 + 0x120);
    M2C_FIELD(temp_r3, f32 *, 0x130) = (f32) lbl_11_rodata_520;
    M2C_FIELD(temp_r3, f32 *, 0x120) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
    M2C_FIELD(temp_r3, f32 *, 0x124) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
    M2C_FIELD(temp_r3, f32 *, 0x128) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
    M2C_FIELD(temp_r3, f32 *, 0x134) = (f32) (fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 6, &lbl_11_rodata_520) / lbl_11_rodata_524);
    M2C_FIELD(temp_r3, f32 *, 0x138) = (f32) (fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 7) / lbl_11_rodata_524);
    M2C_FIELD(temp_r3, f32 *, 0x194) = fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 4);
    __m2c_bw4 = (fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 5));
    fn_80030DB8((*( s32 *)(void *)&__m2c_bw4));
    M2C_FIELD(temp_r3, f32 *, 0x198) = (f32) M2C_ERROR(/* Read from unset register $f1 */);
    __m2c_bw5 = (fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 3));
    fn_80030DB8((*( s32 *)(void *)&__m2c_bw5));
    M2C_FIELD(temp_r3, f32 *, 0x1C4) = (f32) M2C_ERROR(/* Read from unset register $f1 */);
    M2C_FIELD(temp_r3, f32 *, 0x1A0) = fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 1);
    if ((s8) M2C_FIELD(temp_r3, u8 *, 0x215) == 0) {
        goto block_36;
    }
    __m2c_bw6 = (fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 8));
    fn_80030DB8((*( s32 *)(void *)&__m2c_bw6));
    M2C_FIELD(temp_r3, f32 *, 0x1A4) = (f32) M2C_ERROR(/* Read from unset register $f1 */);
    M2C_FIELD(temp_r3, f32 *, 0x1AC) = fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 9);
    __m2c_bw7 = (fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 0xA));
    fn_80030DB8((*( s32 *)(void *)&__m2c_bw7));
    M2C_FIELD(temp_r3, f32 *, 0x1A8) = (f32) M2C_ERROR(/* Read from unset register $f1 */);
    M2C_FIELD(temp_r3, f32 *, 0x1B4) = fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 0xB);
    __m2c_bw8 = (fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 0xC));
    fn_80030DB8((*( s32 *)(void *)&__m2c_bw8));
    M2C_FIELD(temp_r3, f32 *, 0x1B0) = (f32) M2C_ERROR(/* Read from unset register $f1 */);
    M2C_FIELD(temp_r3, f32 *, 0x1B8) = fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 0xD);
    goto block_37;
block_36:
    M2C_FIELD(temp_r3, f32 *, 0x1D0) = fn_11_38D38(M2C_FIELD(temp_r3, void **, 0x108), 2);
block_37:
    M2C_FIELD(temp_r3, s16 *, 0xF6) = (s16) M2C_FIELD(arg2, s16 *, 2);
    M2C_FIELD(temp_r3, s16 *, 0xF8) = (s16) M2C_FIELD(arg2, s16 *, 4);
    temp_r9 = M2C_FIELD(arg2, s16 *, 8);
    M2C_FIELD(temp_r3, s16 *, 0xFA) = (s16) M2C_FIELD(arg2, s16 *, 6);
    M2C_FIELD(temp_r3, s16 *, 0xFC) = temp_r9;
    M2C_FIELD(temp_r3, s32 *, 0x14C) = 0x3000;
    M2C_FIELD(temp_r3, s32 *, 0x158) = 0x2000;
    M2C_FIELD(temp_r3, s32 *, 0x15C) = -0x2000;
    M2C_FIELD(temp_r3, f32 *, 0x1C8) = (f32) lbl_11_rodata_4E8;
    M2C_FIELD(temp_r3, f32 *, 0x1CC) = (f32) lbl_11_rodata_4EC;
    M2C_FIELD(temp_r3, f32 *, 0x1EC) = (f32) lbl_11_rodata_4F4;
    M2C_FIELD(temp_r3, s16 *, 0x23C) = -1;
    M2C_FIELD(temp_r3, f32 *, 0x184) = (f32) M2C_FIELD(temp_r3, f32 *, 0x134);
    M2C_FIELD(temp_r3, f32 *, 0x188) = (f32) M2C_FIELD(temp_r3, f32 *, 0x138);
    M2C_FIELD(temp_r3, s32 *, 0x18C) = (s32) M2C_FIELD(temp_r3, s16 *, 0x160);
    M2C_FIELD(temp_r3, s32 *, 0xA8) = fn_11_3D880(M2C_FIELD(temp_r3, void **, 0x108), 0, &lbl_11_rodata_4EC, -0x2000, 0x2000, 0x3000, temp_r9, lbl_11_rodata_4EC, lbl_11_rodata_4E8);
    fn_8001F4C0((void *) temp_r3, (s32) fn_11_38B9C(M2C_FIELD(temp_r3, void **, 0x108)));
    M2C_FIELD(temp_r3, s16 *, 0xF4) = fn_11_3D8E0(M2C_FIELD(temp_r3, void **, 0x108));
    fn_11_3C948(M2C_FIELD(temp_r3, void **, 0x108), temp_r3 + 0x200, temp_r3 + 0x20C, temp_r3 + 0x210);
    fn_800572A4(temp_r3);
    fn_11_3A658(temp_r3);
block_38:
    return temp_r3;
}