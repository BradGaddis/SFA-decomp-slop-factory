#include "types.h"

extern void *lbl_80385DD0;
extern volatile f32 lbl_80385DD4;
extern f32 lbl_80385DD8;
extern f32 lbl_80385DDC;
extern s16 lbl_80385E2C;
extern s32 lbl_80385E38;
extern s16 lbl_80385E68;
extern s16 lbl_80385E6A;
extern f32 lbl_80387DE8;
extern f32 lbl_80387DEC;
extern f32 lbl_80387DF4;
extern f32 lbl_80387E0C;
extern f32 lbl_80387E14;
extern f32 lbl_80387E18;
extern const f32 lbl_80387E40;
extern const f32 lbl_80387E44;
extern const f32 lbl_80387EE4;

void fn_8007017C(u32 arg0, u32 arg1, u32 arg2, f32 farg0) {
    u8 sp_frame[96] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp1C (*(f32 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))

    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f2;
    f32 var_f2_2;
    f32 var_f2_3;
    f32 var_f30;
    s16 temp_r28;
    s16 temp_r3;
    s16 var_r28;
    s32 var_r27;
    s32 var_r31;
    u8 *temp_r30;

    __typeof__(fn_80068C7C((u32) &arg_sp20, 0U, arg_sp1C, var_f30)) __m2c_bw1;
    __typeof__(fn_80068C7C((u32) &arg_sp20, 0U, arg_sp1C, var_f30)) __m2c_bw2;
    __typeof__(fn_80068C7C((u32) &arg_sp20, 0U, arg_sp1C, var_f30)) __m2c_bw3;
    if ((void *) lbl_80385DD0 == NULL) {
        goto block_138;
    }
    temp_r30 = (unsigned char *) (M2C_FIELD(lbl_80385DD0, s32 *, 4) + (arg1 * 0x18));
    temp_r3 = M2C_FIELD(temp_r30, s16 *, 6);
    if (lbl_80385E2C & temp_r3) {
        goto block_138;
    }
    if (a = (s32) lbl_80385E38;   /* once, before the first call that uses it */ != 0) {
        goto block_7;
    }
    if (M2C_FIELD(temp_r30, s16 *, 4) == 0) {
        goto block_7;
    }
    if (!(temp_r3 & 0x20)) {
        goto block_6;
    }
    var_r31 = 2;
    goto block_8;
block_6:
    var_r31 = 1;
    goto block_8;
block_7:
    var_r31 = 0;
block_8:
    fn_80162610((((u32) temp_r3 >> 1U) & 1) ^ 1);
    temp_f29 = farg0 * fn_80068774((s32) (s8) M2C_FIELD(temp_r30, u8 *, 0x14), (s32) (s8) M2C_FIELD(temp_r30, u8 *, 0x15), (s32) M2C_FIELD(temp_r30, s16 *, 0x16), 0);
    if (arg2 == 0) {
        goto block_10;
    }
    fn_8015D214((s32) arg2);
    goto block_11;
block_10:
    fn_80015A30(&arg_sp30);
    fn_8015D214((s32) &arg_sp30);
block_11:
  var_f30 = lbl_80385DD4 * temp_f2;
     temp_f2 = M2C_FIELD(temp_r30, f32 *, 8);
    if (!(temp_f2 > lbl_80387DE8)) {
        goto block_13;
    }
    var_f30 += lbl_80385DD8;
block_13:
    if (var_r31 != 1) {
        goto block_53;
    }
    temp_r28 = M2C_FIELD(temp_r30, s16 *, 4);
    if (fn_80160E14((u32) temp_r28, -1U, (u32) &arg_sp10) == 0) {
        goto block_53;
    }
    if (arg2 == 0) {
        goto block_17;
    }
    fn_80015884(&arg_sp20, &arg_sp10, (void *) arg2);
    goto block_18;
block_17:
    arg_sp20 = arg_sp10;
    arg_sp24 = arg_sp14;
    arg_sp28 = arg_sp18;
block_18:
    __m2c_bw1 = (fn_80068C7C((u32) &arg_sp20, 0U, arg_sp1C, var_f30));
    temp_f1 = (*( f32 *)(void *)&__m2c_bw1);
    ((s32)0);
    if ((temp_f1 >= lbl_80387DEC) != 0) {
        goto block_53;
    }
    ((s32)0);
    if (temp_f1 == M2C_FIELD(temp_r30, f32 *, 0xC)) {
        goto block_21;
    }
    if ((s16) !lbl_80385E6A) {
        goto block_53;
    }
block_21:
    if (!(M2C_FIELD(temp_r30, s16 *, 6) & 8)) {
        goto block_23;
    }
    fn_8016106C((s32) temp_r28, 3);
block_23:
    var_f0 = lbl_80387DEC;
    temp_f2_2 = M2C_FIELD(temp_r30, f32 *, 0x10);
    ((s32)0);
    if (var_f30 != var_f0) {
        goto block_34;
    }
    ((s32)0);
    if (temp_f2_2 != var_f0) {
        goto block_26;
    }
    var_f0 = lbl_80387DE8;
    goto block_51;
block_26:
    if (!(lbl_80385DD4 > var_f0)) {
        goto block_28;
    }
    var_f2 = temp_f2_2 * __fres(lbl_80385DD4);
    goto block_29;
block_28:
    var_f2 = temp_f2_2 * lbl_80387E40;
block_29:
    if (!(temp_f1 < var_f2)) {
        goto block_31;
    }
    var_f0 = lbl_80387DEC;
    goto block_51;
block_31:
    if (!(temp_f1 < (lbl_80387DF4 + var_f2))) {
        goto block_33;
    }
    var_f0 = lbl_80387E44 * (temp_f1 - var_f2);
    goto block_51;
block_33:
    var_f0 = lbl_80387DE8;
    goto block_51;
block_34:
    ((s32)0);
    if (temp_f2_2 != var_f0) {
        goto block_42;
    }
    if (!(temp_f1 < var_f0)) {
        goto block_37;
    }
    goto block_51;
block_37:
    ((s32)0);
    if (temp_f1 >= lbl_80387DE8) {
        goto block_39;
    }
    goto block_51;
block_39:
    ((s32)0);
    if (temp_f1 != lbl_80387E14) {
        goto block_41;
    }
    var_f0 = lbl_80387E18 * (lbl_80387DE8 - temp_f1);
    goto block_51;
block_41:
    var_f0 = lbl_80387DE8;
    goto block_51;
block_42:
    ((s32)0);
    if (temp_f1 != temp_f2_2) {
        goto block_44;
    }
    goto block_51;
block_44:
    ((s32)0);
    if (temp_f1 != lbl_80387DE8) {
        goto block_46;
    }
    goto block_51;
block_46:
    if (!(temp_f1 < (temp_f2_2 + lbl_80387DF4))) {
        goto block_48;
    }
    var_f0 = lbl_80387E44 * (temp_f1 - temp_f2_2);
    goto block_51;
block_48:
    ((s32)0);
    if (temp_f1 != lbl_80387E14) {
        goto block_50;
    }
    var_f0 = lbl_80387E0C * (lbl_80387DE8 - temp_f1);
    goto block_51;
block_50:
    var_f0 = lbl_80387DE8;
block_51:
    if (!((temp_f29 * var_f0) > lbl_80387EE4)) {
        goto block_138;
    }
    fn_801621B0((s32) temp_r28, ((s32)0));
    return;
block_53:
    var_r28 = M2C_FIELD(temp_r30, s16 *, 0);
    var_r27 = 0;
    goto loop_135;
block_54:
    if (var_r31 != 2) {
        goto block_93;
    }
    if (fn_80160E14(var_r27 + M2C_FIELD(temp_r30, s16 *, 4), -1U, (u32) &arg_sp10) == 0) {
        goto block_93;
    }
    if (arg2 == 0) {
        goto block_58;
    }
    fn_80015884(&arg_sp20, &arg_sp10, (void *) arg2);
    goto block_59;
block_58:
    arg_sp20 = arg_sp10;
    arg_sp24 = arg_sp14;
    arg_sp28 = arg_sp18;
block_59:
    __m2c_bw2 = (fn_80068C7C((u32) &arg_sp20, 0U, arg_sp1C, var_f30));
    temp_f1_2 = (*( f32 *)(void *)&__m2c_bw2);
    ((s32)0);
    if (temp_f1_2 != lbl_80387DEC) {
        goto block_93;
    }
    if (!(temp_f1_2 > M2C_FIELD(temp_r30, f32 *, 0xC))) {
        goto block_93;
    }
    if (!(M2C_FIELD(temp_r30, s16 *, 6) & 8)) {
        goto block_63;
    }
    fn_8016106C(var_r27 + M2C_FIELD(temp_r30, s16 *, 4), 3);
block_63:
    var_f0_2 = lbl_80387DEC;
    temp_f2_3 = M2C_FIELD(temp_r30, f32 *, 0x10);
    ((s32)0);
    if (var_f30 != var_f0_2) {
        goto block_74;
    }
    ((s32)0);
    if (temp_f2_3 != var_f0_2) {
        goto block_66;
    }
    var_f0_2 = lbl_80387DE8;
    goto block_91;
block_66:
    if (!(lbl_80385DD4 > var_f0_2)) {
        goto block_68;
    }
    var_f2_2 = temp_f2_3 * __fres(lbl_80385DD4);
    goto block_69;
block_68:
    var_f2_2 = temp_f2_3 * lbl_80387E40;
block_69:
    if (!(temp_f1_2 < var_f2_2)) {
        goto block_71;
    }
    var_f0_2 = lbl_80387DEC;
    goto block_91;
block_71:
    if (!(temp_f1_2 < (lbl_80387DF4 + var_f2_2))) {
        goto block_73;
    }
    var_f0_2 = lbl_80387E44 * (temp_f1_2 - var_f2_2);
    goto block_91;
block_73:
    var_f0_2 = lbl_80387DE8;
    goto block_91;
block_74:
    ((s32)0);
    if (temp_f2_3 != var_f0_2) {
        goto block_82;
    }
    if (!(temp_f1_2 < var_f0_2)) {
        goto block_77;
    }
    goto block_91;
block_77:
    ((s32)0);
    if (temp_f1_2 != lbl_80387DE8) {
        goto block_79;
    }
    goto block_91;
block_79:
    ((s32)0);
    if (temp_f1_2 != lbl_80387E14) {
        goto block_81;
    }
    var_f0_2 = lbl_80387E18 * (lbl_80387DE8 - temp_f1_2);
    goto block_91;
block_81:
    var_f0_2 = lbl_80387DE8;
    goto block_91;
block_82:
    ((s32)0);
    if (temp_f1_2 != temp_f2_3) {
        goto block_84;
    }
    goto block_91;
block_84:
    ((s32)0);
    if (temp_f1_2 != lbl_80387DE8) {
        goto block_86;
    }
    goto block_91;
block_86:
    if (!(temp_f1_2 < (lbl_80387DF4 + temp_f2_3))) {
        goto block_88;
    }
    var_f0_2 = lbl_80387E44 * (temp_f1_2 - temp_f2_3);
    goto block_91;
block_88:
    ((s32)0);
    if (temp_f1_2 != lbl_80387E14) {
        goto block_90;
    }
    var_f0_2 = lbl_80387E0C * (lbl_80387DE8 - temp_f1_2);
    goto block_91;
block_90:
    var_f0_2 = lbl_80387DE8;
block_91:
    if (!((temp_f29 * var_f0_2) > lbl_80387EE4)) {
        goto block_134;
    }
    fn_801621B0(var_r27 + M2C_FIELD(temp_r30, s16 *, 4), ((s32)0));
    goto block_134;
block_93:
    if (fn_80160E14((u32) var_r28, -1U, (u32) &arg_sp10) == 0) {
        goto block_134;
    }
    if (arg2 == 0) {
        goto block_96;
    }
    fn_80015884(&arg_sp20, &arg_sp10, (void *) arg2);
    goto block_97;
block_96:
    arg_sp20 = arg_sp10;
    arg_sp24 = arg_sp14;
    arg_sp28 = arg_sp18;
block_97:
    __m2c_bw3 = (fn_80068C7C((u32) &arg_sp20, 0U, arg_sp1C, var_f30));
    temp_f1_3 = (*( f32 *)(void *)&__m2c_bw3);
    ((s32)0);
    if (temp_f1_3 != lbl_80387DEC) {
        goto block_134;
    }
    if (!(M2C_FIELD(temp_r30, s16 *, 6) & 8)) {
        goto block_100;
    }
    fn_8016106C((s32) var_r28, 3);
block_100:
    var_f0_3 = lbl_80387DEC;
    var_f2_3 = M2C_FIELD(temp_r30, f32 *, 0x10);
    ((s32)0);
    if (var_f30 != var_f0_3) {
        goto block_111;
    }
    ((s32)0);
    if (var_f2_3 != var_f0_3) {
        goto block_103;
    }
    var_f0_3 = lbl_80387DE8;
    goto block_128;
block_103:
    if (!(lbl_80385DD4 > var_f0_3)) {
        goto block_105;
    }
    var_f2_3 *= __fres(lbl_80385DD4);
    goto block_106;
block_105:
    var_f2_3 *= lbl_80387E40;
block_106:
    if (!(temp_f1_3 < var_f2_3)) {
        goto block_108;
    }
    var_f0_3 = lbl_80387DEC;
    goto block_128;
block_108:
    if (!(temp_f1_3 < (lbl_80387DF4 + var_f2_3))) {
        goto block_110;
    }
    var_f0_3 = lbl_80387E44 * (temp_f1_3 - var_f2_3);
    goto block_128;
block_110:
    var_f0_3 = lbl_80387DE8;
    goto block_128;
block_111:
    ((s32)0);
    if (var_f2_3 != var_f0_3) {
        goto block_119;
    }
    if (!(temp_f1_3 < var_f0_3)) {
        goto block_114;
    }
    goto block_128;
block_114:
    ((s32)0);
    if (temp_f1_3 != lbl_80387DE8) {
        goto block_116;
    }
    goto block_128;
block_116:
    ((s32)0);
    if (temp_f1_3 != lbl_80387E14) {
        goto block_118;
    }
    var_f0_3 = lbl_80387E18 * (lbl_80387DE8 - temp_f1_3);
    goto block_128;
block_118:
    var_f0_3 = lbl_80387DE8;
    goto block_128;
block_119:
    ((s32)0);
    if (temp_f1_3 != var_f2_3) {
        goto block_121;
    }
    goto block_128;
block_121:
    ((s32)0);
    if (temp_f1_3 != lbl_80387DE8) {
        goto block_123;
    }
    goto block_128;
block_123:
    if (!(temp_f1_3 < (lbl_80387DF4 + var_f2_3))) {
        goto block_125;
    }
    var_f0_3 = lbl_80387E44 * (temp_f1_3 - var_f2_3);
    goto block_128;
block_125:
    ((s32)0);
    if (temp_f1_3 != lbl_80387E14) {
        goto block_127;
    }
    var_f0_3 = lbl_80387E0C * (lbl_80387DE8 - temp_f1_3);
    goto block_128;
block_127:
    var_f0_3 = lbl_80387DE8;
block_128:
    temp_f1_4 = temp_f29 * var_f0_3;
    if (!(temp_f1_4 > lbl_80387EE4)) {
        goto block_134;
    }
    if (M2C_FIELD(temp_r30, s16 *, 6) & 1) {
        goto block_133;
    }
    if (!(temp_f1_3 < lbl_80385DDC)) {
        goto block_133;
    }
    if ((s16) (lbl_80385E68 == 0)) {
        goto block_133;
    }
    fn_800A22B4((u32) var_r28, temp_f1_4, var_f2_3, ((s32)0), ((s32)0), ((s32)0));
    goto block_134;
block_133:
    fn_801621B0((s32) var_r28, ((s32)0));
block_134:
    var_r27 += 1;
    var_r28 += 1;
loop_135:
    if (var_r28 <= (s16) M2C_FIELD(temp_r30, s16 *, 2)) {
        goto block_54;
    }
    if (M2C_FIELD(temp_r30, s16 *, 6) & 0x10) {
        goto block_138;
    }
    fn_80177604();
    fn_801775E4();
block_138:
    return;
}
