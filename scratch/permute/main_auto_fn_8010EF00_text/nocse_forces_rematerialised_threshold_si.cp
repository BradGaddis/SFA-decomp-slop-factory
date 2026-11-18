#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800159AC(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8001DA20(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8008C92C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800FACA8(void *, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800FB840(void *);
extern "C" M2C_UNK fn_8010FD04(void *);
extern "C" M2C_UNK fn_8015D1C4();
extern "C" M2C_UNK fn_8015D25C(M2C_UNK);
extern "C" M2C_UNK fn_8015D840();
extern "C" M2C_UNK fn_8015E8A8(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015ECE4();

extern "C" f32 lbl_80385AF8;
extern "C" f32 lbl_80385B08;
extern "C" const f32 lbl_8038A2E0;
extern "C" f32 lbl_8038A2E4;
extern "C" const f32 lbl_8038A2E8;
extern "C" f32 lbl_8038A2EC;
extern "C" const f32 lbl_8038A2F4;
extern "C" f32 lbl_8038A2F8;

extern "C" u32 fn_8010EF00(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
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
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 var_r29_2;
    s32 var_r30;
    u32 var_r29;
    u32 var_r30_2;
    u8 *temp_r3;
    u8 *temp_r8;
    u8 *temp_r8_2;

    fn_8015D1C4();
    temp_r3 = (unsigned char *) (M2C_FIELD(arg0, void **, 0xC0));
    if (temp_r3 == NULL) {
        goto block_2;
    }
    M2C_FIELD(arg0, u8 *, 0x245) = (u8) M2C_FIELD(temp_r3, u8 *, 0x145);
block_2:
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x220);
    if (temp_r0 == 3) {
        goto block_54;
    }
    if (temp_r0 >= 3) {
        goto block_8;
    }
    if (temp_r0 == 1) {
        goto block_13;
    }
    if (1 <= temp_r0) {
        goto block_46;
    }
    keep the source, add -opt nocse so 0 is reloaded per chain {
        goto block_11;
    }
    goto block_74;
block_8:
    if (temp_r0 == 5) {
        goto block_35;
    }
    if (temp_r0 >= 5) {
        goto block_74;
    }
    goto block_63;
block_11:
    if ((s8) M2C_FIELD(M2C_FIELD(arg0, void **, 0xC0), u8 *, 0x144) == 0) {
        goto block_75;
    }
    M2C_FIELD(arg0, s32 *, 0x224) = 3;
    M2C_FIELD(arg0, s32 *, 0x220) = 1;
    goto block_75;
block_13:
    temp_r8 = (unsigned char *) (M2C_FIELD(arg0, void **, 0xC4));
    var_r30 = 0;
    var_r29 = 0;
    temp_f10 = M2C_FIELD(arg0, f32 *, 0x84);
    temp_f9 = M2C_FIELD(arg0, f32 *, 0x80);
    temp_f11 = M2C_FIELD(arg0, f32 *, 0x88);
    temp_f26 = temp_f9 + ((f32) M2C_FIELD(temp_r8, s16 *, 0x18) / lbl_8038A2F4);
    temp_f29 = temp_f9 + ((f32) M2C_FIELD(temp_r8, s16 *, 0x1A) / lbl_8038A2F4);
    temp_f27 = (temp_f10 + ((f32) M2C_FIELD(temp_r8, s16 *, 0x1C) / lbl_8038A2F4)) - lbl_8038A2F8;
    temp_f30 = temp_f10 + ((f32) M2C_FIELD(temp_r8, s16 *, 0x1E) / lbl_8038A2F4);
    temp_f28 = temp_f11 + ((f32) M2C_FIELD(temp_r8, s16 *, 0x20) / lbl_8038A2F4);
    temp_f31 = temp_f11 + ((f32) M2C_FIELD(temp_r8, s16 *, 0x22) / lbl_8038A2F4);
loop_14:
    fn_8001DA20(var_r29, (u32) &arg_sp1C);
    if (!(temp_f26 < arg_sp1C)) {
        goto block_21;
    }
    if (!(arg_sp1C < temp_f29)) {
        goto block_21;
    }
    if (!(temp_f27 < arg_sp20)) {
        goto block_21;
    }
    if (!(arg_sp20 < temp_f30)) {
        goto block_21;
    }
    if (!(temp_f28 < arg_sp24)) {
        goto block_21;
    }
    if (!(arg_sp24 < temp_f31)) {
        goto block_21;
    }
    var_r30 = 1;
block_21:
    var_r29 += 1;
    if ((s32) var_r29 < 4) {
        goto loop_14;
    }
    if (var_r30 == 0) {
        goto block_24;
    }
    M2C_FIELD(arg0, s32 *, 0x220) = 5;
    goto block_75;
block_24:
    M2C_FIELD(arg0, s32 *, 0x22C) = (s32) (M2C_FIELD(arg0, s32 *, 0x22C) + 1);
    arg_sp58 = 0x43300000;
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (((f32) M2C_FIELD(arg0, s32 *, 0x22C) * (M2C_FIELD(arg0, f32 *, 0x1C0) / (f32) M2C_FIELD(arg0, s32 *, 0x228))) + M2C_FIELD(arg0, f32 *, 0x1A0));
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (((f32) M2C_FIELD(arg0, s32 *, 0x22C) * (M2C_FIELD(arg0, f32 *, 0x1C4) / (f32) M2C_FIELD(arg0, s32 *, 0x228))) + M2C_FIELD(arg0, f32 *, 0x1A4));
    temp_r3_2 = M2C_FIELD(arg0, s32 *, 0x22C);
    arg_sp5C = temp_r3_2 ^ 0x80000000;
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (((f32) temp_r3_2 * (M2C_FIELD(arg0, f32 *, 0x1C8) / (f32) M2C_FIELD(arg0, s32 *, 0x228))) + M2C_FIELD(arg0, f32 *, 0x1A8));
    if ((s32) M2C_FIELD(arg0, s32 *, 0x22C) < (s32) M2C_FIELD(arg0, s32 *, 0x228)) {
        goto block_75;
    }
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x1B0);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x1B4);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x1B8);
    if ((s8) M2C_FIELD(arg0, u8 *, 0x1E0) != 0) {
        goto block_33;
    }
    M2C_FIELD(arg0, s32 *, 0x194) = (s32) (M2C_FIELD(arg0, s32 *, 0x194) + 1);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x194) < (s32) M2C_FIELD(arg0, s32 *, 0x190)) {
        goto block_28;
    }
    M2C_FIELD(arg0, s32 *, 0x224) = 1;
    M2C_FIELD(arg0, s32 *, 0x220) = 3;
    M2C_FIELD(arg0, f32 *, 0x21C) = (f32) lbl_8038A2E4;
    goto block_75;
block_28:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x20C) != 1) {
        goto block_30;
    }
    M2C_FIELD(arg0, s32 *, 0x224) = 1;
    M2C_FIELD(arg0, s32 *, 0x220) = 4;
    M2C_FIELD(arg0, f32 *, 0x21C) = (f32) lbl_8038A2E4;
    goto block_75;
block_30:
    M2C_FIELD(arg0, f32 *, 0x1A0) = (f32) M2C_FIELD(arg0, f32 *, 0x1B0);
    M2C_FIELD(arg0, f32 *, 0x1A4) = (f32) M2C_FIELD(arg0, f32 *, 0x1B4);
    M2C_FIELD(arg0, f32 *, 0x1A8) = (f32) M2C_FIELD(arg0, f32 *, 0x1B8);
    M2C_FIELD(arg0, f32 *, 0x1B0) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), f32 *, 0x50);
    M2C_FIELD(arg0, f32 *, 0x1B4) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), f32 *, 0x54);
    M2C_FIELD(arg0, f32 *, 0x1B8) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), f32 *, 0x58);
    M2C_FIELD(arg0, s32 *, 0x20C) = (s32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), s16 *, 0x92);
    fn_8015E8A8(arg0 + 0x1C0, arg0 + 0x1B0, arg0 + 0x1A0);
    __m2c_bw1 = (fn_8015ECE4());
    M2C_FIELD(arg0, s32 *, 0x228) = (s32) ((*( f32 *)(void *)&__m2c_bw1) / (((lbl_8038A2E8 * M2C_FIELD(arg0, f32 *, 0x1CC)) / lbl_8038A2EC) / lbl_80385AF8));
    if ((s32) M2C_FIELD(arg0, s32 *, 0x228) > 1) {
        goto block_32;
    }
    M2C_FIELD(arg0, s32 *, 0x228) = 1;
block_32:
    M2C_FIELD(arg0, s32 *, 0x22C) = 0;
    goto block_75;
block_33:
    fn_8010FD04((void *) arg0);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x20C) != 1) {
        goto block_75;
    }
    M2C_FIELD(arg0, s32 *, 0x220) = 4;
    M2C_FIELD(arg0, f32 *, 0x21C) = (f32) lbl_8038A2E4;
    goto block_75;
block_35:
    temp_r8_2 = (unsigned char *) (M2C_FIELD(arg0, void **, 0xC4));
    var_r29_2 = 0;
    var_r30_2 = 0;
    temp_f10_2 = M2C_FIELD(arg0, f32 *, 0x84);
    temp_f9_2 = M2C_FIELD(arg0, f32 *, 0x80);
    temp_f11_2 = M2C_FIELD(arg0, f32 *, 0x88);
    temp_f31_2 = temp_f9_2 + ((f32) M2C_FIELD(temp_r8_2, s16 *, 0x18) / lbl_8038A2F4);
    temp_f28_2 = temp_f9_2 + ((f32) M2C_FIELD(temp_r8_2, s16 *, 0x1A) / lbl_8038A2F4);
    temp_f30_2 = (temp_f10_2 + ((f32) M2C_FIELD(temp_r8_2, s16 *, 0x1C) / lbl_8038A2F4)) - lbl_8038A2F8;
    temp_f27_2 = temp_f10_2 + ((f32) M2C_FIELD(temp_r8_2, s16 *, 0x1E) / lbl_8038A2F4);
    temp_f29_2 = temp_f11_2 + ((f32) M2C_FIELD(temp_r8_2, s16 *, 0x20) / lbl_8038A2F4);
    temp_f26_2 = temp_f11_2 + ((f32) M2C_FIELD(temp_r8_2, s16 *, 0x22) / lbl_8038A2F4);
loop_36:
    fn_8001DA20(var_r30_2, (u32) &arg_sp10);
    if (!(temp_f31_2 < arg_sp10)) {
        goto block_43;
    }
    if (!(arg_sp10 < temp_f28_2)) {
        goto block_43;
    }
    if (!(temp_f30_2 < arg_sp14)) {
        goto block_43;
    }
    if (!(arg_sp14 < temp_f27_2)) {
        goto block_43;
    }
    if (!(temp_f29_2 < arg_sp18)) {
        goto block_43;
    }
    if (!(arg_sp18 < temp_f26_2)) {
        goto block_43;
    }
    var_r29_2 = 1;
block_43:
    var_r30_2 += 1;
    if ((s32) var_r30_2 < 4) {
        goto loop_36;
    }
    if (var_r29_2 != 0) {
        goto block_75;
    }
    M2C_FIELD(arg0, s32 *, 0x220) = 1;
    goto block_75;
block_46:
    M2C_FIELD(arg0, s32 *, 0x22C) = (s32) (M2C_FIELD(arg0, s32 *, 0x22C) + 1);
    arg_sp58 = 0x43300000;
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (((f32) M2C_FIELD(arg0, s32 *, 0x22C) * (M2C_FIELD(arg0, f32 *, 0x1C0) / (f32) M2C_FIELD(arg0, s32 *, 0x228))) + M2C_FIELD(arg0, f32 *, 0x1A0));
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (((f32) M2C_FIELD(arg0, s32 *, 0x22C) * (M2C_FIELD(arg0, f32 *, 0x1C4) / (f32) M2C_FIELD(arg0, s32 *, 0x228))) + M2C_FIELD(arg0, f32 *, 0x1A4));
    temp_r3_3 = M2C_FIELD(arg0, s32 *, 0x22C);
    arg_sp5C = temp_r3_3 ^ 0x80000000;
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (((f32) temp_r3_3 * (M2C_FIELD(arg0, f32 *, 0x1C8) / (f32) M2C_FIELD(arg0, s32 *, 0x228))) + M2C_FIELD(arg0, f32 *, 0x1A8));
    if ((s32) M2C_FIELD(arg0, s32 *, 0x22C) < (s32) M2C_FIELD(arg0, s32 *, 0x228)) {
        goto block_75;
    }
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x1B0);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x1B4);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x1B8);
    M2C_FIELD(arg0, s32 *, 0x194) = (s32) (M2C_FIELD(arg0, s32 *, 0x194) - 1);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x194) > 0) {
        goto block_49;
    }
    M2C_FIELD(arg0, s32 *, 0x224) = 2;
    M2C_FIELD(arg0, s32 *, 0x220) = 3;
    M2C_FIELD(arg0, f32 *, 0x21C) = (f32) lbl_8038A2E4;
    goto block_75;
block_49:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x20C) != 1) {
        goto block_51;
    }
    M2C_FIELD(arg0, s32 *, 0x224) = 2;
    M2C_FIELD(arg0, s32 *, 0x220) = 4;
    M2C_FIELD(arg0, f32 *, 0x21C) = (f32) lbl_8038A2E4;
    goto block_75;
block_51:
    M2C_FIELD(arg0, f32 *, 0x1A0) = (f32) M2C_FIELD(arg0, f32 *, 0x1B0);
    M2C_FIELD(arg0, f32 *, 0x1A4) = (f32) M2C_FIELD(arg0, f32 *, 0x1B4);
    M2C_FIELD(arg0, f32 *, 0x1A8) = (f32) M2C_FIELD(arg0, f32 *, 0x1B8);
    M2C_FIELD(arg0, f32 *, 0x1B0) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), f32 *, -0x50);
    M2C_FIELD(arg0, f32 *, 0x1B4) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), f32 *, -0x4C);
    M2C_FIELD(arg0, f32 *, 0x1B8) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), f32 *, -0x48);
    M2C_FIELD(arg0, s32 *, 0x20C) = (s32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), s16 *, -0xE);
    fn_8015E8A8(arg0 + 0x1C0, arg0 + 0x1B0, arg0 + 0x1A0);
    __m2c_bw2 = (fn_8015ECE4());
    M2C_FIELD(arg0, s32 *, 0x228) = (s32) ((*( f32 *)(void *)&__m2c_bw2) / (((lbl_8038A2E8 * M2C_FIELD(arg0, f32 *, 0x1CC)) / lbl_8038A2EC) / lbl_80385AF8));
    if ((s32) M2C_FIELD(arg0, s32 *, 0x228) > 1) {
        goto block_53;
    }
    M2C_FIELD(arg0, s32 *, 0x228) = 1;
block_53:
    M2C_FIELD(arg0, s32 *, 0x22C) = 0;
    goto block_75;
block_54:
    M2C_FIELD(arg0, f32 *, 0x21C) = (f32) (M2C_FIELD(arg0, f32 *, 0x21C) - lbl_80385B08);
    if (!(M2C_FIELD(arg0, f32 *, 0x21C) < lbl_8038A2E0)) {
        goto block_75;
    }
    temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x224);
    if (temp_r0_2 != 1) {
        goto block_59;
    }
    M2C_FIELD(arg0, s32 *, 0x220) = 2;
    M2C_FIELD(arg0, f32 *, 0x1A0) = (f32) M2C_FIELD(arg0, f32 *, 0x1B0);
    M2C_FIELD(arg0, f32 *, 0x1A4) = (f32) M2C_FIELD(arg0, f32 *, 0x1B4);
    M2C_FIELD(arg0, f32 *, 0x1A8) = (f32) M2C_FIELD(arg0, f32 *, 0x1B8);
    M2C_FIELD(arg0, f32 *, 0x1B0) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), f32 *, -0x50);
    M2C_FIELD(arg0, f32 *, 0x1B4) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), f32 *, -0x4C);
    M2C_FIELD(arg0, f32 *, 0x1B8) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), f32 *, -0x48);
    M2C_FIELD(arg0, s32 *, 0x20C) = (s32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), s16 *, -0xE);
    fn_8015E8A8(arg0 + 0x1C0, arg0 + 0x1B0, arg0 + 0x1A0);
    __m2c_bw3 = (fn_8015ECE4());
    M2C_FIELD(arg0, s32 *, 0x228) = (s32) ((*( f32 *)(void *)&__m2c_bw3) / (((lbl_8038A2E8 * M2C_FIELD(arg0, f32 *, 0x1CC)) / lbl_8038A2EC) / lbl_80385AF8));
    if ((s32) M2C_FIELD(arg0, s32 *, 0x228) > 1) {
        goto block_58;
    }
    M2C_FIELD(arg0, s32 *, 0x228) = 1;
block_58:
    M2C_FIELD(arg0, s32 *, 0x22C) = 0;
    goto block_75;
block_59:
    if (temp_r0_2 != 2) {
        goto block_75;
    }
    M2C_FIELD(arg0, s32 *, 0x220) = 1;
    M2C_FIELD(arg0, f32 *, 0x1A0) = (f32) M2C_FIELD(arg0, f32 *, 0x1B0);
    M2C_FIELD(arg0, f32 *, 0x1A4) = (f32) M2C_FIELD(arg0, f32 *, 0x1B4);
    M2C_FIELD(arg0, f32 *, 0x1A8) = (f32) M2C_FIELD(arg0, f32 *, 0x1B8);
    M2C_FIELD(arg0, f32 *, 0x1B0) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), f32 *, 0x50);
    M2C_FIELD(arg0, f32 *, 0x1B4) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), f32 *, 0x54);
    M2C_FIELD(arg0, f32 *, 0x1B8) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), f32 *, 0x58);
    M2C_FIELD(arg0, s32 *, 0x20C) = (s32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), s16 *, 0x92);
    fn_8015E8A8(arg0 + 0x1C0, arg0 + 0x1B0, arg0 + 0x1A0);
    __m2c_bw4 = (fn_8015ECE4());
    M2C_FIELD(arg0, s32 *, 0x228) = (s32) ((*( f32 *)(void *)&__m2c_bw4) / (((lbl_8038A2E8 * M2C_FIELD(arg0, f32 *, 0x1CC)) / lbl_8038A2EC) / lbl_80385AF8));
    if ((s32) M2C_FIELD(arg0, s32 *, 0x228) > 1) {
        goto block_62;
    }
    M2C_FIELD(arg0, s32 *, 0x228) = 1;
block_62:
    M2C_FIELD(arg0, s32 *, 0x22C) = 0;
    goto block_75;
block_63:
    M2C_FIELD(arg0, f32 *, 0x21C) = (f32) (M2C_FIELD(arg0, f32 *, 0x21C) - lbl_80385B08);
    if (!(M2C_FIELD(arg0, f32 *, 0x21C) < lbl_8038A2E0)) {
        goto block_75;
    }
    if ((s32) M2C_FIELD(arg0, u8 *, 0x1E0) != 1) {
        goto block_66;
    }
    M2C_FIELD(arg0, s32 *, 0x220) = 1;
    goto block_75;
block_66:
    temp_r0_3 = M2C_FIELD(arg0, s32 *, 0x224);
    if (temp_r0_3 != 1) {
        goto block_70;
    }
    M2C_FIELD(arg0, s32 *, 0x220) = 1;
    M2C_FIELD(arg0, f32 *, 0x1A0) = (f32) M2C_FIELD(arg0, f32 *, 0x1B0);
    M2C_FIELD(arg0, f32 *, 0x1A4) = (f32) M2C_FIELD(arg0, f32 *, 0x1B4);
    M2C_FIELD(arg0, f32 *, 0x1A8) = (f32) M2C_FIELD(arg0, f32 *, 0x1B8);
    M2C_FIELD(arg0, f32 *, 0x1B0) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), f32 *, 0x50);
    M2C_FIELD(arg0, f32 *, 0x1B4) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), f32 *, 0x54);
    M2C_FIELD(arg0, f32 *, 0x1B8) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), f32 *, 0x58);
    M2C_FIELD(arg0, s32 *, 0x20C) = (s32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), s16 *, 0x92);
    fn_8015E8A8(arg0 + 0x1C0, arg0 + 0x1B0, arg0 + 0x1A0);
    __m2c_bw5 = (fn_8015ECE4());
    M2C_FIELD(arg0, s32 *, 0x228) = (s32) ((*( f32 *)(void *)&__m2c_bw5) / (((lbl_8038A2E8 * M2C_FIELD(arg0, f32 *, 0x1CC)) / lbl_8038A2EC) / lbl_80385AF8));
    if ((s32) M2C_FIELD(arg0, s32 *, 0x228) > 1) {
        goto block_69;
    }
    M2C_FIELD(arg0, s32 *, 0x228) = 1;
block_69:
    M2C_FIELD(arg0, s32 *, 0x22C) = 0;
    goto block_75;
block_70:
    if (temp_r0_3 != 2) {
        goto block_75;
    }
    M2C_FIELD(arg0, s32 *, 0x220) = 2;
    M2C_FIELD(arg0, f32 *, 0x1A0) = (f32) M2C_FIELD(arg0, f32 *, 0x1B0);
    M2C_FIELD(arg0, f32 *, 0x1A4) = (f32) M2C_FIELD(arg0, f32 *, 0x1B4);
    M2C_FIELD(arg0, f32 *, 0x1A8) = (f32) M2C_FIELD(arg0, f32 *, 0x1B8);
    M2C_FIELD(arg0, f32 *, 0x1B0) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), f32 *, -0x50);
    M2C_FIELD(arg0, f32 *, 0x1B4) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), f32 *, -0x4C);
    M2C_FIELD(arg0, f32 *, 0x1B8) = (f32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), f32 *, -0x48);
    M2C_FIELD(arg0, s32 *, 0x20C) = (s32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0xC8) + (M2C_FIELD(arg0, s32 *, 0x194) * 0x50)), s16 *, -0xE);
    fn_8015E8A8(arg0 + 0x1C0, arg0 + 0x1B0, arg0 + 0x1A0);
    __m2c_bw6 = (fn_8015ECE4());
    M2C_FIELD(arg0, s32 *, 0x228) = (s32) ((*( f32 *)(void *)&__m2c_bw6) / (((lbl_8038A2E8 * M2C_FIELD(arg0, f32 *, 0x1CC)) / lbl_8038A2EC) / lbl_80385AF8));
    if ((s32) M2C_FIELD(arg0, s32 *, 0x228) > 1) {
        goto block_73;
    }
    M2C_FIELD(arg0, s32 *, 0x228) = 1;
block_73:
    M2C_FIELD(arg0, s32 *, 0x22C) = 0;
    goto block_75;
block_74:
    M2C_FIELD(arg0, s32 *, 0x220) = 3;
block_75:
    if ((s8) M2C_FIELD(arg0, u8 *, 0x1E1) != 0) {
        goto block_80;
    }
    temp_r0_4 = M2C_FIELD(arg0, s32 *, 0x220);
    if (temp_r0_4 != 1) {
        goto block_78;
    }
    M2C_FIELD(arg0, s32 *, 0x98) = (s32) (M2C_FIELD(arg0, s32 *, 0x98) + ((s32) M2C_FIELD(arg0, s32 *, 0x1D8) / (s32) M2C_FIELD(arg0, s32 *, 0x228)));
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) (M2C_FIELD(arg0, s32 *, 0x90) + ((s32) M2C_FIELD(arg0, s32 *, 0x1D0) / (s32) M2C_FIELD(arg0, s32 *, 0x228)));
    M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + ((s32) M2C_FIELD(arg0, s32 *, 0x1D4) / (s32) M2C_FIELD(arg0, s32 *, 0x228)));
    goto block_80;
block_78:
    if (temp_r0_4 != 2) {
        goto block_80;
    }
    M2C_FIELD(arg0, s32 *, 0x98) = (s32) (M2C_FIELD(arg0, s32 *, 0x98) - ((s32) M2C_FIELD(arg0, s32 *, 0x1D8) / (s32) M2C_FIELD(arg0, s32 *, 0x228)));
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) (M2C_FIELD(arg0, s32 *, 0x90) - ((s32) M2C_FIELD(arg0, s32 *, 0x1D0) / (s32) M2C_FIELD(arg0, s32 *, 0x228)));
    M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) - ((s32) M2C_FIELD(arg0, s32 *, 0x1D4) / (s32) M2C_FIELD(arg0, s32 *, 0x228)));
block_80:
    arg_sp40 = M2C_FIELD(arg0, f32 *, 0x80);
    arg_sp44 = M2C_FIELD(arg0, f32 *, 0x84);
    arg_sp48 = M2C_FIELD(arg0, f32 *, 0x88);
    fn_800FACA8(&arg_sp40, arg0 + 0x1E4, arg0 + 0x1F0, arg0 + 0x200);
    fn_8015D840();
    arg_sp28 = M2C_FIELD(arg0, s32 *, 0x90);
    arg_sp2C = M2C_FIELD(arg0, s32 *, 0x94);
    arg_sp30 = M2C_FIELD(arg0, s32 *, 0x98);
    fn_800FB840(&arg_sp28);
    fn_8015D25C(arg0 + 0x40);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x23C) == 0) {
        goto block_82;
    }
    fn_800159AC(arg0 + 0xD0, arg0 + 0x40);
block_82:
    return fn_8008C92C((u32) &arg_sp40, arg0 + 0x260, arg0 + 0x278, arg0 + 0x250, 0U, 6U, 0U);
}
