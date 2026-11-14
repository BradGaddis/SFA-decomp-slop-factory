#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800159AC(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8001DA20(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8008C92C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800F675C(void *);
extern "C" M2C_UNK fn_800FACA8(void *, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800FB840(void *);
extern "C" M2C_UNK fn_8015D1C4();
extern "C" M2C_UNK fn_8015D25C(M2C_UNK);
extern "C" M2C_UNK fn_8015D840();
extern "C" M2C_UNK fn_8015E8A8(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015ECE4();

extern "C" f32 lbl_80385AF8;
extern "C" f32 lbl_80385B08;
extern "C" const f32 lbl_80389B70;
extern "C" f32 lbl_80389B74;
extern "C" const f32 lbl_80389B78;
extern "C" f32 lbl_80389B7C;
extern "C" const f32 lbl_80389BA0;
extern "C" f32 lbl_80389BA4;

extern "C" u32 fn_800F6A64(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    f32 __m2c_bw4;
    f32 __m2c_bw5;
    f32 __m2c_bw6;
    u8 sp_frame[32] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x8C))
#define arg_sp10 (*(f32 *)(sp_frame - 0x7C))
#define arg_sp14 (*(f32 *)(sp_frame - 0x78))
#define arg_sp18 (*(f32 *)(sp_frame - 0x74))
#define arg_sp1C (*(f32 *)(sp_frame - 0x70))
#define arg_sp20 (*(f32 *)(sp_frame - 0x6C))
#define arg_sp24 (*(f32 *)(sp_frame - 0x68))
#define arg_sp28 (*(s32 *)(sp_frame - 0x64))
#define arg_sp2C (*(s32 *)(sp_frame - 0x60))
#define arg_sp30 (*(s32 *)(sp_frame - 0x5C))
#define arg_sp40 (*(f32 *)(sp_frame - 0x4C))
#define arg_sp44 (*(f32 *)(sp_frame - 0x48))
#define arg_sp48 (*(f32 *)(sp_frame - 0x44))
#define arg_sp58 (*(s32 *)(sp_frame - 0x34))
#define arg_sp5C (*(s32 *)(sp_frame - 0x30))

    f32 temp_f10;
    f32 temp_f10_2;
    f32 temp_f11;
    f32 temp_f11_2;
    f32 temp_f26;
    f32 temp_f26_2;
    f32 temp_f27;
    f32 temp_f27_2;
    f32 temp_f28;
    f32 temp_f28_2;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f9;
    f32 temp_f9_2;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 var_r29_2;
    s32 var_r30;
    u32 var_r29;
    u32 var_r30_2;
    u8 *temp_r8;
    u8 *temp_r8_2;

    fn_8015D1C4();
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x1C0);
    if (temp_r0 == 2) {
        goto block_49;
    }
    if (temp_r0 >= 2) {
        goto block_5;
    }
    if (temp_r0 == 0) {
        goto block_8;
    }
    if (temp_r0 >= 0) {
        goto block_41;
    }
    goto block_69;
block_5:
    if (temp_r0 == 4) {
        goto block_30;
    }
    if (temp_r0 >= 4) {
        goto block_69;
    }
    goto block_58;
block_8:
    temp_r8 = (unsigned char *) (M2C_FIELD(arg0, void **, 0xE0));
    var_r30 = 0;
    var_r29 = 0;
    temp_f10 = M2C_FIELD(arg0, f32 *, 0x84);
    temp_f9 = M2C_FIELD(arg0, f32 *, 0x80);
    temp_f11 = M2C_FIELD(arg0, f32 *, 0x88);
    temp_f26 = temp_f9 + ((f32) M2C_FIELD(temp_r8, s16 *, 0x18) / lbl_80389BA0);
    temp_f29 = temp_f9 + ((f32) M2C_FIELD(temp_r8, s16 *, 0x1A) / lbl_80389BA0);
    temp_f27 = (temp_f10 + ((f32) M2C_FIELD(temp_r8, s16 *, 0x1C) / lbl_80389BA0)) - lbl_80389BA4;
    temp_f30 = temp_f10 + ((f32) M2C_FIELD(temp_r8, s16 *, 0x1E) / lbl_80389BA0);
    temp_f28 = temp_f11 + ((f32) M2C_FIELD(temp_r8, s16 *, 0x20) / lbl_80389BA0);
    temp_f31 = temp_f11 + ((f32) M2C_FIELD(temp_r8, s16 *, 0x22) / lbl_80389BA0);
loop_9:
    fn_8001DA20(var_r29, (u32) &arg_sp1C);
    if (!(temp_f26 < arg_sp1C)) {
        goto block_16;
    }
    if (!(arg_sp1C < temp_f29)) {
        goto block_16;
    }
    if (!(temp_f27 < arg_sp20)) {
        goto block_16;
    }
    if (!(arg_sp20 < temp_f30)) {
        goto block_16;
    }
    if (!(temp_f28 < arg_sp24)) {
        goto block_16;
    }
    if (!(arg_sp24 < temp_f31)) {
        goto block_16;
    }
    var_r30 = 1;
block_16:
    var_r29 += 1;
    if ((s32) var_r29 < 4) {
        goto loop_9;
    }
    if (var_r30 == 0) {
        goto block_19;
    }
    M2C_FIELD(arg0, s32 *, 0x1C0) = 4;
    goto block_70;
block_19:
    M2C_FIELD(arg0, s32 *, 0x1CC) = (s32) (M2C_FIELD(arg0, s32 *, 0x1CC) + 1);
    arg_sp58 = 0x43300000;
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (((f32) M2C_FIELD(arg0, s32 *, 0x1CC) * (M2C_FIELD(arg0, f32 *, 0x160) / (f32) M2C_FIELD(arg0, s32 *, 0x1C8))) + M2C_FIELD(arg0, f32 *, 0x140));
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (((f32) M2C_FIELD(arg0, s32 *, 0x1CC) * (M2C_FIELD(arg0, f32 *, 0x164) / (f32) M2C_FIELD(arg0, s32 *, 0x1C8))) + M2C_FIELD(arg0, f32 *, 0x144));
    temp_r3 = M2C_FIELD(arg0, s32 *, 0x1CC);
    arg_sp5C = temp_r3 ^ 0x80000000;
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (((f32) temp_r3 * (M2C_FIELD(arg0, f32 *, 0x168) / (f32) M2C_FIELD(arg0, s32 *, 0x1C8))) + M2C_FIELD(arg0, f32 *, 0x148));
    if ((s32) M2C_FIELD(arg0, s32 *, 0x1CC) < (s32) M2C_FIELD(arg0, s32 *, 0x1C8)) {
        goto block_70;
    }
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x150);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x154);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x158);
    if ((s8) M2C_FIELD(arg0, u8 *, 0x180) != 0) {
        goto block_28;
    }
    M2C_FIELD(arg0, s32 *, 0x134) = (s32) (M2C_FIELD(arg0, s32 *, 0x134) + 1);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x134) < (s32) M2C_FIELD(arg0, s32 *, 0x130)) {
        goto block_23;
    }
    M2C_FIELD(arg0, s32 *, 0x1C4) = 0;
    if (M2C_FIELD(arg0, s32 *, 0x1C4)) M2C_FIELD(arg0, s32 *, 0x1C0) = 2;
    M2C_FIELD(arg0, f32 *, 0x1BC) = (f32) lbl_80389B74;
    goto block_70;
block_23:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x1AC) != 1) {
        goto block_25;
    }
    M2C_FIELD(arg0, s32 *, 0x1C4) = 0;
    M2C_FIELD(arg0, s32 *, 0x1C0) = 3;
    M2C_FIELD(arg0, f32 *, 0x1BC) = (f32) lbl_80389B74;
    goto block_70;
block_25:
    M2C_FIELD(arg0, f32 *, 0x140) = (f32) M2C_FIELD(arg0, f32 *, 0x150);
    M2C_FIELD(arg0, f32 *, 0x144) = (f32) M2C_FIELD(arg0, f32 *, 0x154);
    M2C_FIELD(arg0, f32 *, 0x148) = (f32) M2C_FIELD(arg0, f32 *, 0x158);
    M2C_FIELD(arg0, f32 *, 0x150) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), f32 *, 0x50);
    M2C_FIELD(arg0, f32 *, 0x154) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), f32 *, 0x54);
    M2C_FIELD(arg0, f32 *, 0x158) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), f32 *, 0x58);
    M2C_FIELD(arg0, s32 *, 0x1AC) = (s32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), s16 *, 0x92);
    fn_8015E8A8(arg0 + 0x160, arg0 + 0x150, arg0 + 0x140);
    __m2c_bw1 = (fn_8015ECE4());
    M2C_FIELD(arg0, s32 *, 0x1C8) = (s32) ((*( f32 *)(void *)&__m2c_bw1) / (((lbl_80389B78 * M2C_FIELD(arg0, f32 *, 0x16C)) / lbl_80389B7C) / lbl_80385AF8));
    if ((s32) M2C_FIELD(arg0, s32 *, 0x1C8) > 1) {
        goto block_27;
    }
    M2C_FIELD(arg0, s32 *, 0x1C8) = 1;
block_27:
    M2C_FIELD(arg0, s32 *, 0x1CC) = 0;
    goto block_70;
block_28:
    fn_800F675C((void *) arg0);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x1AC) != 1) {
        goto block_70;
    }
    M2C_FIELD(arg0, s32 *, 0x1C0) = 3;
    M2C_FIELD(arg0, f32 *, 0x1BC) = (f32) lbl_80389B74;
    goto block_70;
block_30:
    temp_r8_2 = (unsigned char *) (M2C_FIELD(arg0, void **, 0xE0));
    var_r29_2 = 0;
    var_r30_2 = 0;
    temp_f10_2 = M2C_FIELD(arg0, f32 *, 0x84);
    temp_f9_2 = M2C_FIELD(arg0, f32 *, 0x80);
    temp_f11_2 = M2C_FIELD(arg0, f32 *, 0x88);
    temp_f31_2 = temp_f9_2 + ((f32) M2C_FIELD(temp_r8_2, s16 *, 0x18) / lbl_80389BA0);
    temp_f28_2 = temp_f9_2 + ((f32) M2C_FIELD(temp_r8_2, s16 *, 0x1A) / lbl_80389BA0);
    temp_f30_2 = (temp_f10_2 + ((f32) M2C_FIELD(temp_r8_2, s16 *, 0x1C) / lbl_80389BA0)) - lbl_80389BA4;
    temp_f27_2 = temp_f10_2 + ((f32) M2C_FIELD(temp_r8_2, s16 *, 0x1E) / lbl_80389BA0);
    temp_f29_2 = temp_f11_2 + ((f32) M2C_FIELD(temp_r8_2, s16 *, 0x20) / lbl_80389BA0);
    temp_f26_2 = temp_f11_2 + ((f32) M2C_FIELD(temp_r8_2, s16 *, 0x22) / lbl_80389BA0);
loop_31:
    fn_8001DA20(var_r30_2, (u32) &arg_sp10);
    if (!(temp_f31_2 < arg_sp10)) {
        goto block_38;
    }
    if (!(arg_sp10 < temp_f28_2)) {
        goto block_38;
    }
    if (!(temp_f30_2 < arg_sp14)) {
        goto block_38;
    }
    if (!(arg_sp14 < temp_f27_2)) {
        goto block_38;
    }
    if (!(temp_f29_2 < arg_sp18)) {
        goto block_38;
    }
    if (!(arg_sp18 < temp_f26_2)) {
        goto block_38;
    }
    var_r29_2 = 1;
block_38:
    var_r30_2 += 1;
    if ((s32) var_r30_2 < 4) {
        goto loop_31;
    }
    if (var_r29_2 != 0) {
        goto block_70;
    }
    M2C_FIELD(arg0, s32 *, 0x1C0) = 0;
    goto block_70;
block_41:
    M2C_FIELD(arg0, s32 *, 0x1CC) = (s32) (M2C_FIELD(arg0, s32 *, 0x1CC) + 1);
    arg_sp58 = 0x43300000;
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (((f32) M2C_FIELD(arg0, s32 *, 0x1CC) * (M2C_FIELD(arg0, f32 *, 0x160) / (f32) M2C_FIELD(arg0, s32 *, 0x1C8))) + M2C_FIELD(arg0, f32 *, 0x140));
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (((f32) M2C_FIELD(arg0, s32 *, 0x1CC) * (M2C_FIELD(arg0, f32 *, 0x164) / (f32) M2C_FIELD(arg0, s32 *, 0x1C8))) + M2C_FIELD(arg0, f32 *, 0x144));
    temp_r3_2 = M2C_FIELD(arg0, s32 *, 0x1CC);
    arg_sp5C = temp_r3_2 ^ 0x80000000;
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (((f32) temp_r3_2 * (M2C_FIELD(arg0, f32 *, 0x168) / (f32) M2C_FIELD(arg0, s32 *, 0x1C8))) + M2C_FIELD(arg0, f32 *, 0x148));
    if ((s32) M2C_FIELD(arg0, s32 *, 0x1CC) < (s32) M2C_FIELD(arg0, s32 *, 0x1C8)) {
        goto block_70;
    }
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x150);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x154);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x158);
    M2C_FIELD(arg0, s32 *, 0x134) = (s32) (M2C_FIELD(arg0, s32 *, 0x134) - 1);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x134) > 0) {
        goto block_44;
    }
    M2C_FIELD(arg0, s32 *, 0x1C4) = 1;
    M2C_FIELD(arg0, s32 *, 0x1C0) = 2;
    M2C_FIELD(arg0, f32 *, 0x1BC) = (f32) lbl_80389B74;
    goto block_70;
block_44:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x1AC) != 1) {
        goto block_46;
    }
    M2C_FIELD(arg0, s32 *, 0x1C4) = 1;
    M2C_FIELD(arg0, s32 *, 0x1C0) = 3;
    M2C_FIELD(arg0, f32 *, 0x1BC) = (f32) lbl_80389B74;
    goto block_70;
block_46:
    M2C_FIELD(arg0, f32 *, 0x140) = (f32) M2C_FIELD(arg0, f32 *, 0x150);
    M2C_FIELD(arg0, f32 *, 0x144) = (f32) M2C_FIELD(arg0, f32 *, 0x154);
    M2C_FIELD(arg0, f32 *, 0x148) = (f32) M2C_FIELD(arg0, f32 *, 0x158);
    M2C_FIELD(arg0, f32 *, 0x150) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), f32 *, -0x50);
    M2C_FIELD(arg0, f32 *, 0x154) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), f32 *, -0x4C);
    M2C_FIELD(arg0, f32 *, 0x158) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), f32 *, -0x48);
    M2C_FIELD(arg0, s32 *, 0x1AC) = (s32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), s16 *, -0xE);
    fn_8015E8A8(arg0 + 0x160, arg0 + 0x150, arg0 + 0x140);
    __m2c_bw2 = (fn_8015ECE4());
    M2C_FIELD(arg0, s32 *, 0x1C8) = (s32) ((*( f32 *)(void *)&__m2c_bw2) / (((lbl_80389B78 * M2C_FIELD(arg0, f32 *, 0x16C)) / lbl_80389B7C) / lbl_80385AF8));
    if ((s32) M2C_FIELD(arg0, s32 *, 0x1C8) > 1) {
        goto block_48;
    }
    M2C_FIELD(arg0, s32 *, 0x1C8) = 1;
block_48:
    M2C_FIELD(arg0, s32 *, 0x1CC) = 0;
    goto block_70;
block_49:
    M2C_FIELD(arg0, f32 *, 0x1BC) = (f32) (M2C_FIELD(arg0, f32 *, 0x1BC) - lbl_80385B08);
    if (!(M2C_FIELD(arg0, f32 *, 0x1BC) < lbl_80389B70)) {
        goto block_70;
    }
    temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x1C4);
    if (temp_r0_2 != 0) {
        goto block_54;
    }
    M2C_FIELD(arg0, s32 *, 0x1C0) = 1;
    M2C_FIELD(arg0, f32 *, 0x140) = (f32) M2C_FIELD(arg0, f32 *, 0x150);
    M2C_FIELD(arg0, f32 *, 0x144) = (f32) M2C_FIELD(arg0, f32 *, 0x154);
    M2C_FIELD(arg0, f32 *, 0x148) = (f32) M2C_FIELD(arg0, f32 *, 0x158);
    M2C_FIELD(arg0, f32 *, 0x150) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), f32 *, -0x50);
    M2C_FIELD(arg0, f32 *, 0x154) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), f32 *, -0x4C);
    M2C_FIELD(arg0, f32 *, 0x158) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), f32 *, -0x48);
    M2C_FIELD(arg0, s32 *, 0x1AC) = (s32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), s16 *, -0xE);
    fn_8015E8A8(arg0 + 0x160, arg0 + 0x150, arg0 + 0x140);
    __m2c_bw3 = (fn_8015ECE4());
    M2C_FIELD(arg0, s32 *, 0x1C8) = (s32) ((*( f32 *)(void *)&__m2c_bw3) / (((lbl_80389B78 * M2C_FIELD(arg0, f32 *, 0x16C)) / lbl_80389B7C) / lbl_80385AF8));
    if ((s32) M2C_FIELD(arg0, s32 *, 0x1C8) > 1) {
        goto block_53;
    }
    M2C_FIELD(arg0, s32 *, 0x1C8) = 1;
block_53:
    M2C_FIELD(arg0, s32 *, 0x1CC) = 0;
    goto block_70;
block_54:
    if (temp_r0_2 != 1) {
        goto block_70;
    }
    M2C_FIELD(arg0, s32 *, 0x1C0) = 0;
    M2C_FIELD(arg0, f32 *, 0x140) = (f32) M2C_FIELD(arg0, f32 *, 0x150);
    M2C_FIELD(arg0, f32 *, 0x144) = (f32) M2C_FIELD(arg0, f32 *, 0x154);
    M2C_FIELD(arg0, f32 *, 0x148) = (f32) M2C_FIELD(arg0, f32 *, 0x158);
    M2C_FIELD(arg0, f32 *, 0x150) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), f32 *, 0x50);
    M2C_FIELD(arg0, f32 *, 0x154) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), f32 *, 0x54);
    M2C_FIELD(arg0, f32 *, 0x158) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), f32 *, 0x58);
    M2C_FIELD(arg0, s32 *, 0x1AC) = (s32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), s16 *, 0x92);
    fn_8015E8A8(arg0 + 0x160, arg0 + 0x150, arg0 + 0x140);
    __m2c_bw4 = (fn_8015ECE4());
    M2C_FIELD(arg0, s32 *, 0x1C8) = (s32) ((*( f32 *)(void *)&__m2c_bw4) / (((lbl_80389B78 * M2C_FIELD(arg0, f32 *, 0x16C)) / lbl_80389B7C) / lbl_80385AF8));
    if ((s32) M2C_FIELD(arg0, s32 *, 0x1C8) > 1) {
        goto block_57;
    }
    M2C_FIELD(arg0, s32 *, 0x1C8) = 1;
block_57:
    M2C_FIELD(arg0, s32 *, 0x1CC) = 0;
    goto block_70;
block_58:
    M2C_FIELD(arg0, f32 *, 0x1BC) = (f32) (M2C_FIELD(arg0, f32 *, 0x1BC) - lbl_80385B08);
    if (!(M2C_FIELD(arg0, f32 *, 0x1BC) < lbl_80389B70)) {
        goto block_70;
    }
    if ((s32) M2C_FIELD(arg0, u8 *, 0x180) != 1) {
        goto block_61;
    }
    M2C_FIELD(arg0, s32 *, 0x1C0) = 0;
    goto block_70;
block_61:
    temp_r0_3 = M2C_FIELD(arg0, s32 *, 0x1C4);
    if (temp_r0_3 != 0) {
        goto block_65;
    }
    M2C_FIELD(arg0, s32 *, 0x1C0) = 0;
    M2C_FIELD(arg0, f32 *, 0x140) = (f32) M2C_FIELD(arg0, f32 *, 0x150);
    M2C_FIELD(arg0, f32 *, 0x144) = (f32) M2C_FIELD(arg0, f32 *, 0x154);
    M2C_FIELD(arg0, f32 *, 0x148) = (f32) M2C_FIELD(arg0, f32 *, 0x158);
    M2C_FIELD(arg0, f32 *, 0x150) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), f32 *, 0x50);
    M2C_FIELD(arg0, f32 *, 0x154) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), f32 *, 0x54);
    M2C_FIELD(arg0, f32 *, 0x158) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), f32 *, 0x58);
    M2C_FIELD(arg0, s32 *, 0x1AC) = (s32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), s16 *, 0x92);
    fn_8015E8A8(arg0 + 0x160, arg0 + 0x150, arg0 + 0x140);
    __m2c_bw5 = (fn_8015ECE4());
    M2C_FIELD(arg0, s32 *, 0x1C8) = (s32) ((*( f32 *)(void *)&__m2c_bw5) / (((lbl_80389B78 * M2C_FIELD(arg0, f32 *, 0x16C)) / lbl_80389B7C) / lbl_80385AF8));
    if ((s32) M2C_FIELD(arg0, s32 *, 0x1C8) > 1) {
        goto block_64;
    }
    M2C_FIELD(arg0, s32 *, 0x1C8) = 1;
block_64:
    M2C_FIELD(arg0, s32 *, 0x1CC) = 0;
    goto block_70;
block_65:
    if (temp_r0_3 != 1) {
        goto block_70;
    }
    M2C_FIELD(arg0, s32 *, 0x1C0) = 1;
    M2C_FIELD(arg0, f32 *, 0x140) = (f32) M2C_FIELD(arg0, f32 *, 0x150);
    M2C_FIELD(arg0, f32 *, 0x144) = (f32) M2C_FIELD(arg0, f32 *, 0x154);
    M2C_FIELD(arg0, f32 *, 0x148) = (f32) M2C_FIELD(arg0, f32 *, 0x158);
    M2C_FIELD(arg0, f32 *, 0x150) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), f32 *, -0x50);
    M2C_FIELD(arg0, f32 *, 0x154) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), f32 *, -0x4C);
    M2C_FIELD(arg0, f32 *, 0x158) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), f32 *, -0x48);
    M2C_FIELD(arg0, s32 *, 0x1AC) = (s32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xE4) + (M2C_FIELD(arg0, s32 *, 0x134) * 0x50)), s16 *, -0xE);
    fn_8015E8A8(arg0 + 0x160, arg0 + 0x150, arg0 + 0x140);
    __m2c_bw6 = (fn_8015ECE4());
    M2C_FIELD(arg0, s32 *, 0x1C8) = (s32) ((*( f32 *)(void *)&__m2c_bw6) / (((lbl_80389B78 * M2C_FIELD(arg0, f32 *, 0x16C)) / lbl_80389B7C) / lbl_80385AF8));
    if ((s32) M2C_FIELD(arg0, s32 *, 0x1C8) > 1) {
        goto block_68;
    }
    M2C_FIELD(arg0, s32 *, 0x1C8) = 1;
block_68:
    M2C_FIELD(arg0, s32 *, 0x1CC) = 0;
    goto block_70;
block_69:
    M2C_FIELD(arg0, s32 *, 0x1C0) = 2;
block_70:
    if ((s8) M2C_FIELD(arg0, u8 *, 0x181) != 0) {
        goto block_75;
    }
    temp_r0_4 = M2C_FIELD(arg0, s32 *, 0x1C0);
    if (temp_r0_4 != 0) {
        goto block_73;
    }
    M2C_FIELD(arg0, s32 *, 0x98) = (s32) (M2C_FIELD(arg0, s32 *, 0x98) + ((s32) M2C_FIELD(arg0, s32 *, 0x178) / (s32) M2C_FIELD(arg0, s32 *, 0x1C8)));
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) (M2C_FIELD(arg0, s32 *, 0x90) + ((s32) M2C_FIELD(arg0, s32 *, 0x170) / (s32) M2C_FIELD(arg0, s32 *, 0x1C8)));
    M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + ((s32) M2C_FIELD(arg0, s32 *, 0x174) / (s32) M2C_FIELD(arg0, s32 *, 0x1C8)));
    goto block_75;
block_73:
    if (temp_r0_4 != 1) {
        goto block_75;
    }
    M2C_FIELD(arg0, s32 *, 0x98) = (s32) (M2C_FIELD(arg0, s32 *, 0x98) - ((s32) M2C_FIELD(arg0, s32 *, 0x178) / (s32) M2C_FIELD(arg0, s32 *, 0x1C8)));
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) (M2C_FIELD(arg0, s32 *, 0x90) - ((s32) M2C_FIELD(arg0, s32 *, 0x170) / (s32) M2C_FIELD(arg0, s32 *, 0x1C8)));
    M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) - ((s32) M2C_FIELD(arg0, s32 *, 0x174) / (s32) M2C_FIELD(arg0, s32 *, 0x1C8)));
block_75:
    arg_sp40 = M2C_FIELD(arg0, f32 *, 0x80);
    arg_sp44 = M2C_FIELD(arg0, f32 *, 0x84);
    arg_sp48 = M2C_FIELD(arg0, f32 *, 0x88);
    fn_800FACA8(&arg_sp40, arg0 + 0x184, arg0 + 0x190, arg0 + 0x1A0);
    fn_8015D840();
    arg_sp28 = M2C_FIELD(arg0, s32 *, 0x90);
    arg_sp2C = M2C_FIELD(arg0, s32 *, 0x94);
    arg_sp30 = M2C_FIELD(arg0, s32 *, 0x98);
    fn_800FB840(&arg_sp28);
    fn_8015D25C(arg0 + 0x40);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x1DC) == 0) {
        goto block_77;
    }
    fn_800159AC(arg0 + 0xF0, arg0 + 0x40);
block_77:
    return fn_8008C92C((u32) &arg_sp40, arg0 + 0x200, arg0 + 0x218, arg0 + 0x1F0, 0U, 6U, 0U);
}
