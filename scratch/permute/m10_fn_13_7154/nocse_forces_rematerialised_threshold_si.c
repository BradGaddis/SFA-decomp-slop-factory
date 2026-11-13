#include "types.h"

extern M2C_UNK fn_13_2560();            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_13_bss_450;
__declspec(section ".data") extern M2C_UNK lbl_13_bss_460;
__declspec(section ".data") extern M2C_UNK lbl_13_data_160;
__declspec(section ".data") extern M2C_UNK lbl_13_rodata_3FC;
__declspec(section ".data") extern const f32 lbl_13_rodata_6A0;
__declspec(section ".data") extern const f32 lbl_13_rodata_6A4;
__declspec(section ".data") extern f32 lbl_13_rodata_6BC;
__declspec(section ".data") extern f32 lbl_13_rodata_6D0;
__declspec(section ".data") extern f32 lbl_13_rodata_728;
__declspec(section ".data") extern f32 lbl_13_rodata_72C;
__declspec(section ".data") extern f32 lbl_13_rodata_730;
__declspec(section ".data") extern f32 lbl_13_rodata_73C;
extern M2C_UNK lbl_802A2B50;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;
extern M2C_UNK lbl_80386170;

void fn_13_7154(u8 *arg0) {
    u8 sp_frame[144] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(u32* *)(sp_frame - 0x10))
#define arg_sp14 (*(s32 *)(sp_frame - 0xC))
#define arg_sp18 (*(u32* *)(sp_frame - 0x8))
#define arg_sp1C (*(s32 *)(sp_frame - 0x4))
#define arg_sp20 (*(s32 *)(sp_frame + 0x0))
#define arg_sp24 (*(s32 *)(sp_frame + 0x4))
#define arg_sp28 (*(s32 *)(sp_frame + 0x8))
#define arg_sp2C (*(s32 *)(sp_frame + 0xC))
#define arg_sp30 (*(s32 *)(sp_frame + 0x10))
#define arg_sp34 (*(s32 *)(sp_frame + 0x14))
#define arg_sp38 (*(M2C_UNK *)(sp_frame + 0x18))
#define arg_sp40 (*(u32* *)(sp_frame + 0x20))
#define arg_sp44 (*(s32 *)(sp_frame + 0x24))
#define arg_sp48 (*(u32* *)(sp_frame + 0x28))
#define arg_sp4C (*(s32 *)(sp_frame + 0x2C))
#define arg_sp50 (*(u32* *)(sp_frame + 0x30))
#define arg_sp54 (*(s32 *)(sp_frame + 0x34))
#define arg_sp58 (*(u32* *)(sp_frame + 0x38))
#define arg_sp5C (*(s32 *)(sp_frame + 0x3C))
#define arg_sp60 (*(M2C_UNK *)(sp_frame + 0x40))
#define arg_sp68 (*(M2C_UNK *)(sp_frame + 0x48))
#define arg_sp70 (*(f32 *)(sp_frame + 0x50))
#define arg_sp74 (*(f32 *)(sp_frame + 0x54))
#define arg_sp78 (*(f32 *)(sp_frame + 0x58))
#define arg_sp7C (*(f32 *)(sp_frame + 0x5C))
#define arg_sp80 (*(f32 *)(sp_frame + 0x60))
#define arg_sp84 (*(f32 *)(sp_frame + 0x64))
#define arg_sp88 (*(s32 *)(sp_frame + 0x68))
#define arg_sp8C (*(s32 *)(sp_frame + 0x6C))
#define arg_sp90 (*(s32 *)(sp_frame + 0x70))
#define arg_spA0 (*(M2C_UNK *)(sp_frame + 0x80))

    f32 temp_f3;
    s16 temp_r29;
    s32 temp_r0;
    s32 var_r27;
    s32 var_r28;
    u32 *temp_r3;
    u32 *temp_r3_2;
    u32 *temp_r3_3;
    u32 *temp_r5;
    u32 *temp_r6;
    u32 *var_r31;
    u32 *var_r5;
    u32 *var_r5_2;
    u32 var_r0;
    u8 temp_r0_2;
    u8 var_r4;
    u8 var_r4_2;
    u8 var_r4_3;
    u8 var_r7;
    u8 *temp_r29_2;
    u8 *var_r29;
    u8 *var_r31_2;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    var_r28 = 0;
    var_r31 = M2C_FIELD(arg0, u32 **, 0x100);
    if (var_r31 == NULL) {
        goto block_3;
    }
    if ((u32) *var_r31 != (u32) M2C_FIELD(arg0, u32 *, 0x104)) {
        goto block_3;
    }
    goto block_4;
block_3:
    var_r31 = NULL;
block_4:
    if (var_r31 == NULL) {
        goto block_67;
    }
    temp_r29 = M2C_FIELD(arg0, s16 *, 0x16A);
    M2C_FIELD(arg0, f32 *, 0x164) = (f32) (M2C_FIELD(arg0, f32 *, 0x164) - lbl_80385B08);
    M2C_FIELD(arg0, u8 *, 0x19C) = 0U;
    M2C_FIELD(arg0, s8 *, 0x19D) = 0;
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r0 == 2) {
        goto block_24;
    }
    if (temp_r0 >= 2) {
        goto block_10;
    }
    if (temp_r0 == 0) {
        goto block_13;
    }
    if (temp_r0 >= 0) {
        goto block_20;
    }
    goto block_29;
block_10:
    if (temp_r0 == 4) {
        goto block_27;
    }
    keep the source, add -opt nocse so 4 is reloaded per chain {
        goto block_29;
    }
    goto block_25;
block_13:
    temp_r0_2 = M2C_FIELD((var_r31 + temp_r29), u8 *, 0x168);
    if ((s8) temp_r0_2 == 2) {
        goto block_18;
    }
    if ((s8) temp_r0_2 >= 2) {
        goto block_19;
    }
    if ((s8) temp_r0_2 >= 1) {
        goto block_17;
    }
    goto block_19;
block_17:
    M2C_FIELD(arg0, s32 *, 0x34) = 1;
    goto block_19;
block_18:
    M2C_FIELD(arg0, s32 *, 0x34) = 2;
block_19:
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x184) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x188) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
    goto block_29;
block_20:
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x164) != lbl_13_rodata_6A0) {
        goto block_22;
    }
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) (lbl_13_rodata_728 * (f32) fn_80020344(-0x64, 0x64));
    M2C_FIELD(arg0, f32 *, 0x184) = (f32) (lbl_13_rodata_728 * (f32) fn_80020344(-0x64, 0x64));
    M2C_FIELD(arg0, f32 *, 0x188) = (f32) (lbl_13_rodata_728 * (f32) fn_80020344(-0x64, 0x64));
    M2C_FIELD(arg0, f32 *, 0x164) = (f32) ((lbl_13_rodata_730 * (f32) fn_800203E4(0x14)) + lbl_13_rodata_72C);
block_22:
    if ((s32) M2C_FIELD((var_r31 + temp_r29), u8 *, 0x168) == 1) {
        goto block_29;
    }
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
    goto block_29;
block_24:
    M2C_FIELD(arg0, f32 *, 0x164) = (f32) M2C_FIELD(((u8 *)&lbl_13_data_160 + (M2C_FIELD(arg0, s16 *, 0x168) * 0xC)), f32 *, 4);
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
block_25:
    M2C_FIELD(arg0, u8 *, 0x19C) = 1U;
    var_r28 = 0x4000;
    M2C_FIELD(arg0, s8 *, 0x19D) = 1;
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x164) != lbl_13_rodata_6A0) {
        goto block_29;
    }
    fn_13_2560(arg0, arg0 + 0x80, M2C_FIELD(arg0, s16 *, 0xF6));
    fn_800CF3D0((u32) arg0, (u32) M2C_FIELD(arg0, s16 *, 0xF6), (u32) (arg0 + 0x40), (u32) &lbl_802A2B50, 1U, lbl_13_rodata_6BC);
    M2C_FIELD(arg0, s32 *, 0x34) = 4;
    M2C_FIELD(arg0, f32 *, 0x164) = (f32) lbl_13_rodata_6A4;
    goto block_29;
block_27:
    M2C_FIELD(arg0, s8 *, 0x19D) = 1;
    var_r28 = 0x4000;
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x164) != lbl_13_rodata_6A0) {
        goto block_29;
    }
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
block_29:
    M2C_FIELD(arg0, f32 *, 0x140) = (f32) M2C_FIELD(&lbl_13_bss_460, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x144) = (f32) M2C_FIELD(&lbl_13_bss_460, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x148) = (f32) M2C_FIELD(&lbl_13_bss_460, f32 *, 8);
    fn_8015E874(arg0 + 0x120, var_r31 + ((temp_r29 * 0xC) + 0x120), arg0 + 0x180);
    M2C_FIELD(arg0, f32 *, 0x14C) = fn_800317AC(0x1AE, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
    M2C_FIELD(arg0, f32 *, 0x154) = fn_800317AC(0x1AE, (s32) &lbl_13_rodata_6A0, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
    fn_8015E8A8(&arg_sp70, arg0 + 0x120, arg0 + 0x110);
    temp_r29_2 = arg0 + 0x130;
    temp_f3 = M2C_FIELD(arg0, f32 *, 0x14C) * lbl_80385B08;
    arg_sp70 *= temp_f3;
    arg_sp74 *= temp_f3;
    arg_sp78 *= temp_f3;
    fn_8015E8A8(&arg_sp7C, arg0 + 0x140, temp_r29_2);
    fn_8015E874(&arg_sp7C, &arg_sp7C, &arg_sp70);
    __m2c_bw1 = (fn_8015ECE4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
    if (!((*( f32 *)(void *)&__m2c_bw1) > M2C_FIELD(arg0, f32 *, 0x154))) {
        goto block_31;
    }
    fn_8015E8DC(&arg_sp7C, &arg_sp7C, M2C_ERROR(/* Read from unset register $r5 */));
block_31:
    M2C_FIELD(arg0, f32 *, 0x130) = (f32) (M2C_FIELD(arg0, f32 *, 0x130) + arg_sp7C);
    M2C_FIELD(arg0, f32 *, 0x134) = (f32) (M2C_FIELD(arg0, f32 *, 0x134) + arg_sp80);
    M2C_FIELD(arg0, f32 *, 0x138) = (f32) (M2C_FIELD(arg0, f32 *, 0x138) + arg_sp84);
    fn_8015E8DC(&arg_sp7C, temp_r29_2, (s32) &lbl_80385B08);
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) (M2C_FIELD(arg0, f32 *, 0x110) + arg_sp7C);
    M2C_FIELD(arg0, f32 *, 0x114) = (f32) (M2C_FIELD(arg0, f32 *, 0x114) + arg_sp80);
    M2C_FIELD(arg0, f32 *, 0x118) = (f32) (M2C_FIELD(arg0, f32 *, 0x118) + arg_sp84);
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x110);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x114);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x118);
    var_r5 = M2C_FIELD(&lbl_13_bss_450, u32 **, 0);
    if (var_r5 == NULL) {
        goto block_34;
    }
    if ((u32) *var_r5 != (u32) M2C_FIELD(&lbl_13_bss_450, u32 *, 4)) {
        goto block_34;
    }
    goto block_35;
block_34:
    var_r5 = NULL;
block_35:
    if (var_r5 == NULL) {
        goto block_37;
    }
    fn_8015E8A8(&arg_spA0, var_r5 + 0x80, arg0 + 0x110);
    __m2c_bw2 = (fn_8015E904(&arg_spA0, &arg_spA0));
    fn_800319F0((u32) (arg0 + 0x90), (u32) (arg0 + 0x94), (u32) &arg_spA0, (*( f32 *)(void *)&__m2c_bw2), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
block_37:
    var_r29 = arg0;
    var_r31_2 = arg0;
    var_r27 = 0;
loop_38:
    var_r27 += 1;
    M2C_FIELD(var_r31_2, s32 *, 0x16C) = fn_80031848(M2C_FIELD(var_r31_2, s32 *, 0x16C), var_r28, (s32) M2C_FIELD(var_r29, s16 *, 0x178), 0);
    var_r29 += 2;
    var_r31_2 += 4;
    if (var_r27 < 3) {
        goto loop_38;
    }
    if (M2C_FIELD(arg0, s16 *, 0xDE) > 0) {
        goto block_41;
    }
    fn_800D335C((u32) &arg_sp68, 0U, 0U, 0x222U, (u32) (arg0 + 0x80), 0U, 0U, 1U, lbl_13_rodata_6D0);
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    return;
block_41:
    if ((s8) M2C_FIELD(arg0, u8 *, 0x19C) == 0) {
        goto block_58;
    }
    temp_r3 = M2C_FIELD(arg0, u32 **, 0x194);
    var_r4 = 0;
    if (temp_r3 == NULL) {
        goto block_45;
    }
    if ((u32) *temp_r3 != (u32) M2C_FIELD(arg0, u32 *, 0x198)) {
        goto block_45;
    }
    var_r4 = 1;
block_45:
    if (var_r4 != 0) {
        goto block_66;
    }
    if (!(M2C_FIELD(arg0, f32 *, 0x164) > lbl_13_rodata_6A0)) {
        goto block_66;
    }
  arg_sp88 = M2C_FIELD(&lbl_13_rodata_3FC, s32 *, 0);
   arg_sp8C = M2C_FIELD(&lbl_13_rodata_3FC, s32 *, 4);
    arg_sp90 = M2C_FIELD(&lbl_13_rodata_3FC, s32 *, 8);
    fn_800D335C((u32) &arg_sp60, (u32) (arg0 + 0x194), (u32) arg0, 0x49U, (u32) &arg_sp88, 0U, 0U, 1U, lbl_13_rodata_6A0);
    arg_sp58 = M2C_FIELD(arg0, u32 **, 0x194);
    arg_sp5C = M2C_FIELD(arg0, u32 *, 0x198);
    fn_800D2EF8(&arg_sp58, (s32) (arg0 + 0x40));
    arg_sp50 = M2C_FIELD(arg0, u32 **, 0x194);
    arg_sp54 = M2C_FIELD(arg0, u32 *, 0x198);
    fn_800D24DC(&arg_sp50);
    temp_r5 = M2C_FIELD(arg0, u32 **, 0x194);
    arg_sp48 = temp_r5;
    arg_sp4C = M2C_FIELD(arg0, u32 *, 0x198);
    fn_800D22B4(&arg_sp48, (s32) &lbl_13_rodata_6A0, (s32) temp_r5);
    arg_sp40 = M2C_FIELD(arg0, u32 **, 0x194);
    arg_sp44 = M2C_FIELD(arg0, u32 *, 0x198);
    fn_800D1780((u32) &arg_sp40, 0xFFU, 0x64U, 0xDCU, 0xFFU, -1U);
    var_r5_2 = M2C_FIELD(arg0, u32 **, 0x194);
    var_r4_2 = 0;
    if (var_r5_2 == NULL) {
        goto block_50;
    }
    if ((u32) *var_r5_2 != (u32) M2C_FIELD(arg0, u32 *, 0x198)) {
        goto block_50;
    }
    var_r4_2 = 1;
block_50:
    if (var_r4_2 == 0) {
        goto block_66;
    }
    var_r7 = 0;
    if (var_r5_2 == NULL) {
        goto block_54;
    }
    if ((u32) *var_r5_2 != (u32) M2C_FIELD(arg0, u32 *, 0x198)) {
        goto block_54;
    }
    var_r7 = 1;
block_54:
    if (var_r7 == 0) {
        goto block_56;
    }
    goto block_57;
block_56:
    var_r5_2 = NULL;
block_57:
    fn_800D335C((u32) &arg_sp38, (u32) &lbl_80386170, (u32) var_r5_2, 0x260U, (u32) &arg_sp88, 0U, 0U, 1U, lbl_13_rodata_6D0);
    arg_sp30 = M2C_FIELD(&lbl_80386170, s32 *, 0);
    arg_sp34 = M2C_FIELD(&lbl_80386170, s32 *, 4);
    fn_800D2EF8(&arg_sp30, (s32) (arg0 + 0x40));
    arg_sp28 = M2C_FIELD(&lbl_80386170, s32 *, 0);
    arg_sp2C = M2C_FIELD(&lbl_80386170, s32 *, 4);
    fn_800D32DC(&arg_sp28, 1, (s32) &lbl_13_rodata_728, M2C_FIELD(&lbl_80386170, s32 *, 0));
    arg_sp20 = M2C_FIELD(&lbl_80386170, s32 *, 0);
    arg_sp24 = M2C_FIELD(&lbl_80386170, s32 *, 4);
    fn_800D23DC(&arg_sp20);
    goto block_66;
block_58:
    temp_r3_2 = M2C_FIELD(arg0, u32 **, 0x194);
    var_r4_3 = 0;
    if (temp_r3_2 == NULL) {
        goto block_61;
    }
    if ((u32) *temp_r3_2 != (u32) M2C_FIELD(arg0, u32 *, 0x198)) {
        goto block_61;
    }
    var_r4_3 = 1;
block_61:
    if (var_r4_3 == 0) {
        goto block_66;
    }
  arg_sp1C = M2C_FIELD(arg0, u32 *, 0x198);
     arg_sp18 = M2C_FIELD(arg0, u32 **, 0x194);
    fn_800D23DC(&arg_sp18);
    temp_r6 = M2C_FIELD(arg0, u32 **, 0x194);
    arg_sp10 = temp_r6;
    arg_sp14 = M2C_FIELD(arg0, u32 *, 0x198);
    fn_800D32DC(&arg_sp10, 0, (s32) &lbl_13_rodata_73C, (s32) temp_r6);
    M2C_FIELD(arg0, u32 **, 0x194) = NULL;
    temp_r3_3 = M2C_FIELD(arg0, u32 **, 0x194);
    if (temp_r3_3 == NULL) {
        goto block_64;
    }
    var_r0 = *temp_r3_3;
    goto block_65;
block_64:
    var_r0 = -1U;
block_65:
    M2C_FIELD(arg0, u32 *, 0x198) = var_r0;
block_66:
    fn_800FE83C(M2C_FIELD(arg0, s32 *, 0x94), 2, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
block_67:
    return;
}
