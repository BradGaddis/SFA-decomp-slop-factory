#include "types.h"

extern f32 fn_80011CCC();               /* extern */
extern M2C_UNK memcpy();               /* extern */
extern M2C_UNK memset();        /* extern */
extern void fn_14_348C();
extern void fn_14_34B0();
extern void fn_14_3510();
__declspec(section ".data") extern M2C_UNK lbl_14_bss_0;
__declspec(section ".data") extern f32 lbl_14_rodata_114;
__declspec(section ".data") extern f32 lbl_14_rodata_118;
__declspec(section ".data") extern const f32 lbl_14_rodata_11C;
__declspec(section ".data") extern f32 lbl_14_rodata_134;
__declspec(section ".data") extern f32 lbl_14_rodata_138;
__declspec(section ".data") extern f32 lbl_14_rodata_13C;
__declspec(section ".data") extern f32 lbl_14_rodata_140;
__declspec(section ".data") extern f32 lbl_14_rodata_144;
__declspec(section ".data") extern f32 lbl_14_rodata_148;
__declspec(section ".data") extern f32 lbl_14_rodata_14C;
__declspec(section ".data") extern f32 lbl_14_rodata_150;
__declspec(section ".data") extern f32 lbl_14_rodata_154;
__declspec(section ".data") extern f32 lbl_14_rodata_158;
__declspec(section ".data") extern f32 lbl_14_rodata_15C;
__declspec(section ".data") extern const f32 lbl_14_rodata_160;
__declspec(section ".data") extern f32 lbl_14_rodata_164;
__declspec(section ".data") extern f32 lbl_14_rodata_168;
__declspec(section ".data") extern f32 lbl_14_rodata_16C;
__declspec(section ".data") extern f32 lbl_14_rodata_170;
__declspec(section ".data") extern f32 lbl_14_rodata_174;
__declspec(section ".data") extern f32 lbl_14_rodata_178;
__declspec(section ".data") extern f32 lbl_14_rodata_17C;
__declspec(section ".data") extern f32 lbl_14_rodata_180;
__declspec(section ".data") extern M2C_UNK lbl_14_rodata_7C;
__declspec(section ".data") extern const f32 lbl_14_rodata_A8;
__declspec(section ".data") extern f32 lbl_14_rodata_AC;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802B2900;

void fn_14_1F38(u8 *arg0) {
    u8 sp_frame[240] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp18 (*(M2C_UNK *)(sp_frame - 0x8))
#define arg_sp20 (*(s32 *)(sp_frame + 0x0))
#define arg_sp24 (*(s32 *)(sp_frame + 0x4))
#define arg_sp28 (*(s32 *)(sp_frame + 0x8))
#define arg_sp2C (*(f32 *)(sp_frame + 0xC))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp3C (*(f32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp4C (*(f32 *)(sp_frame + 0x2C))
#define arg_sp50 (*(M2C_UNK *)(sp_frame + 0x30))
#define arg_sp90 (*(M2C_UNK *)(sp_frame + 0x70))
#define arg_spC0 (*(f32 *)(sp_frame + 0xA0))
#define arg_spC4 (*(f32 *)(sp_frame + 0xA4))
#define arg_spC8 (*(f32 *)(sp_frame + 0xA8))

    f32 __attribute__((aligned(16))) temp_f1;
    f32 __attribute__((aligned(16))) temp_f1_2;
    f32 __attribute__((aligned(16))) temp_f1_3;
    f32 __attribute__((aligned(16))) temp_f1_4;
    f32 __attribute__((aligned(16))) temp_f27;
    f32 __attribute__((aligned(16))) temp_f29;
    f32 __attribute__((aligned(16))) temp_f28;
    f32 __attribute__((aligned(16))) temp_f27_2;
    f32 __attribute__((aligned(16))) temp_f29_2;
    f32 __attribute__((aligned(16))) temp_f30;
    f32 __attribute__((aligned(16))) temp_f31;
    f32 __attribute__((aligned(16))) temp_f31_2;
    s16 __attribute__((aligned(16))) temp_r4_3;
    s32 __attribute__((aligned(16))) temp_r5;
    s32 __attribute__((aligned(16))) temp_r5_2;
    s32 var_r27;
    s32 var_r27_3;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u8 temp_r0;
    u8 temp_r4;
    u8 temp_r4_2;
    u8 var_r27_2;
    u8 var_r27_4;
    u8 var_r28;
    u8 *temp_r28;
    u8 *temp_r28_2;
    u8 *temp_r28_3;
    u8 *temp_r28_4;

    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1) {
        goto block_81;
    }
    temp_r0 = M2C_FIELD(arg0, u8 *, 0x101);
    if ((s32) temp_r0 == 1) {
        goto block_8;
    }
    if ((s32) temp_r0 >= 1) {
        goto block_5;
    }
    if ((s32) temp_r0 >= 0) {
        goto block_7;
    }
    goto block_10;
block_5:
    if ((s32) temp_r0 >= 3) {
        goto block_10;
    }
    goto block_9;
block_7:
    fn_8015D1C4();
    fn_8003D8A8(arg0 + 0x40);
    goto block_10;
block_8:
    fn_8015D214(M2C_FIELD(arg0, s32 *, 0x10) + 0x40);
    temp_r4 = M2C_FIELD(arg0, u8 *, 0x100);
    temp_r5 = M2C_FIELD(arg0, s32 *, 0x10);
    fn_8015D974(fn_80011CCC(&arg_sp90, temp_r5 + (((((s32) (-(s32) temp_r4 | temp_r4) >> 0x1F) + 5) * 0x30) + 0xF4), temp_r5), ((s32)0));
    fn_8003D8A8(arg0 + 0x40);
    goto block_10;
block_9:
    fn_8015D214(M2C_FIELD(arg0, s32 *, 0x10) + 0x40);
    temp_r4_2 = M2C_FIELD(arg0, u8 *, 0x100);
    temp_r5_2 = M2C_FIELD(arg0, s32 *, 0x10);
    fn_8015D974(fn_80011CCC(&arg_sp90, temp_r5_2 + (((((s32) (-(s32) temp_r4_2 | temp_r4_2) >> 0x1F) + 5) * 0x30) + 0xF4), temp_r5_2), ((s32)0));
    fn_8015D25C(&arg_sp90);
    M2C_FIELD(arg0, f32 *, 0x80) = arg_spC0;
    M2C_FIELD(arg0, f32 *, 0x84) = arg_spC4;
    M2C_FIELD(arg0, f32 *, 0x88) = arg_spC8;
    fn_8015D1C4();
    fn_8003D8A8(arg0 + 0x40);
block_10:
    if ((u8) M2C_FIELD(arg0, u8 *, 0x109) == 0) {
        goto block_12;
    }
    M2C_FIELD(arg0, u8 *, 0x109) = 0U;
    fn_8015CD34();
    fn_8015D974(fn_80011CCC(&arg_sp90, M2C_FIELD(arg0, s32 *, 0x140) + 0x450), ((s32)0));
    fn_8015D25C(&arg_sp90);
    fn_8015CD98();
    arg_sp2C = arg_spC0;
    arg_sp30 = arg_spC4;
    arg_sp34 = arg_spC8;
    fn_800D335C((u32) &arg_sp18, 0U, 0U, 0x1E4U, (u32) &arg_sp2C, 0U, 0U, 1U, lbl_14_rodata_134);
block_12:
    temp_r4_3 = M2C_FIELD(arg0, s16 *, 0x10C);
    if (temp_r4_3 >= 9) {
        goto block_16;
    }
    if (temp_r4_3 == 6) {
        goto block_19;
    }
    if (temp_r4_3 >= 6) {
        goto block_33;
    }
    return;
block_16:
    if (temp_r4_3 >= 0xD) {
        goto block_81;
    }
    if (temp_r4_3 >= 0xB) {
        goto block_69;
    }
    goto block_51;
block_19:
    if ((u8) M2C_FIELD(arg0, u8 *, 0x103) == 0) {
        goto block_22;
    }
    if (!(M2C_FIELD(arg0, f32 *, 0x114) > lbl_14_rodata_138)) {
        goto block_22;
    }
    M2C_FIELD(arg0, u8 *, 0x103) = 0U;
    M2C_FIELD(arg0, f32 *, 0x104) = (f32) lbl_14_rodata_13C;
block_22:
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x114);
    ((s32)0);
    if (temp_f1 >= lbl_14_rodata_140) {
        goto block_29;
    }
    ((s32)0);
    if (temp_f1 >= lbl_14_rodata_144) {
        goto block_29;
    }
    fn_800148BC(fn_80011CCC(&arg_sp90, M2C_FIELD(arg0, s32 *, 0x140) + 0xC0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    arg_sp44 = lbl_14_rodata_A8;
    arg_sp48 = lbl_14_rodata_114;
    arg_sp4C = lbl_14_rodata_118;
    fn_80015884(&arg_sp38, &arg_sp44, &arg_sp50);
    memset(&lbl_14_bss_0, 0, 0x2C);
    M2C_FIELD(&lbl_14_bss_0, void **, 0) = arg0;
    M2C_FIELD(&lbl_14_bss_0, s32 *, 0x24) = 0x2F0;
    M2C_FIELD(&lbl_14_bss_0, s8 *, 0x20) = 1;
    M2C_FIELD(&lbl_14_bss_0, f32 *, 4) = arg_sp38;
    M2C_FIELD(&lbl_14_bss_0, f32 *, 8) = arg_sp3C;
    M2C_FIELD(&lbl_14_bss_0, f32 *, 0xC) = arg_sp40;
    M2C_FIELD(&lbl_14_bss_0, f32 *, 0x10) = (f32) lbl_14_rodata_11C;
    M2C_FIELD(&lbl_14_bss_0, s16 *, 0x28) = 0x40;
    M2C_FIELD(&lbl_14_bss_0, s8 *, 0x2A) = 5;
    fn_80025494((u32) &lbl_14_bss_0, arg_sp40);
    temp_r3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x100);
    if (!temp_r3) {
        goto block_28;
    }
    /* add `extern f32 fn_8015FFD4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_8015FFD4(0x640);
    M2C_FIELD(temp_r3, u32 *, 0xE8) = temp_ret;
    if ((u32) M2C_FIELD(temp_r3, u32 *, 0xE8) == 0) {
        goto block_27;
    }
    temp_r28 = M2C_FIELD(temp_r3, void **, 0x10);
    fn_8002010C(temp_r3, 1U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
    M2C_FIELD(temp_r3, s32 *, 0xA8) = (s32) M2C_FIELD(temp_r28, s32 *, 0xA8);
    fn_800159AC(temp_r3 + 0x40, temp_r28 + 0x40);
    memcpy(temp_r3 + 0xC0, temp_r28 + 0x118, 0x24);
    M2C_FIELD(temp_r3, s32 *, 0xE4) = (s32) M2C_FIELD(temp_r28, s32 *, 0x13C);
    memcpy(M2C_FIELD(temp_r3, u32 *, 0xE8), M2C_FIELD(temp_r28, void **, 0x140), 0x640);
    M2C_FIELD(temp_r3, s32 *, 0xF0) = 2;
    M2C_FIELD(temp_r3, f32 *, 0xEC) = (f32) lbl_14_rodata_A8;
    M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_14_3510);
    M2C_FIELD(temp_r3, s32 *, 0x24) = 0;
    M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_14_34B0);
    M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *) (&fn_14_348C);
    goto block_28;
block_27:
    fn_8003CFD0((u32) &lbl_802B2900, temp_r3);
block_28:
    M2C_FIELD(arg0, u8 *, 0x10B) = 0U;
    return;
block_29:
    if ((u8) M2C_FIELD(arg0, u8 *, 0x100) == 0) {
        goto block_81;
    }
    if ((u8) M2C_FIELD(arg0, u8 *, 0x10B) != 0) {
        goto block_81;
    }
    if (!(temp_f1 > lbl_14_rodata_144)) {
        goto block_81;
    }
    arg_sp20 = M2C_FIELD(&lbl_14_rodata_7C, s32 *, 0);
    arg_sp24 = M2C_FIELD(&lbl_14_rodata_7C, s32 *, 4);
    arg_sp28 = M2C_FIELD(&lbl_14_rodata_7C, s32 *, 8);
    fn_800D335C((u32) &arg_sp10, (u32) (arg0 + 0x164), (u32) arg0, 0x13FU, (u32) &arg_sp20, 0U, 0U, 1U, lbl_14_rodata_148);
    M2C_FIELD(arg0, u8 *, 0x10B) = 1U;
    return;
block_33:
    if ((u8) M2C_FIELD(arg0, u8 *, 0x103) == 0) {
        goto block_40;
    }
    if (!(M2C_FIELD(arg0, f32 *, 0x114) > lbl_14_rodata_14C)) {
        goto block_40;
    }
    if (temp_r4_3 != 7) {
        goto block_37;
    }
    if ((u8) M2C_FIELD(arg0, u8 *, 0x100) == 0) {
        goto block_39;
    }
block_37:
    if (temp_r4_3 != 8) {
        goto block_40;
    }
    if ((u8) M2C_FIELD(arg0, u8 *, 0x100) != 1) {
        goto block_40;
    }
block_39:
    M2C_FIELD(arg0, f32 *, 0x104) = (f32) lbl_14_rodata_150;
    M2C_FIELD(arg0, u8 *, 0x103) = 0U;
block_40:
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x114);
    ((s32)0);
    if (temp_f1_2 >= lbl_14_rodata_154) {
        goto block_81;
    }
    ((s32)0);
    if (temp_f1_2 >= lbl_14_rodata_158) {
        goto block_81;
    }
    var_r28 = M2C_FIELD(arg0, u8 *, 0x100);
    fn_800148BC(fn_80011CCC(&arg_sp90, M2C_FIELD(arg0, s32 *, 0x140) + 0xC0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    if ((s16) M2C_FIELD(arg0, s16 *, 0x10C) != 7) {
        goto block_44;
    }
    var_r28 = 1 - var_r28;
block_44:
    if ((s32) var_r28 == 0) {
        goto block_81;
    }
    temp_f31 = lbl_14_rodata_11C;
    temp_f29 = lbl_14_rodata_114;
    var_r27 = 0;
    temp_f28 = lbl_14_rodata_15C;
    temp_f27 = lbl_14_rodata_160;
loop_46:
    arg_sp48 = temp_f29;
    arg_sp4C = temp_f28;
    arg_sp44 = temp_f31 * (f32) (var_r27 - 2);
    fn_80015884(&arg_sp38, &arg_sp44, &arg_sp50);
    memset(&lbl_14_bss_0, 0, 0x2C);
    M2C_FIELD(&lbl_14_bss_0, void **, 0) = arg0;
    M2C_FIELD(&lbl_14_bss_0, s32 *, 0x24) = 0x2F0;
    M2C_FIELD(&lbl_14_bss_0, s8 *, 0x20) = 1;
    M2C_FIELD(&lbl_14_bss_0, f32 *, 4) = arg_sp38;
    M2C_FIELD(&lbl_14_bss_0, f32 *, 8) = arg_sp3C;
    M2C_FIELD(&lbl_14_bss_0, f32 *, 0xC) = arg_sp40;
    M2C_FIELD(&lbl_14_bss_0, f32 *, 0x10) = temp_f27;
    M2C_FIELD(&lbl_14_bss_0, s16 *, 0x28) = 0x40;
    M2C_FIELD(&lbl_14_bss_0, s8 *, 0x2A) = 5;
    fn_80025494((u32) &lbl_14_bss_0, arg_sp3C);
    var_r27 += 1;
    if (var_r27 < 5) {
        goto loop_46;
    }
    temp_r3_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x100);
    if (temp_r3_2 == 0) {
        goto block_81;
    }
    temp_ret_2 = fn_8015FFD4(0x640);
    M2C_FIELD(temp_r3_2, u32 *, 0xE8) = temp_ret_2;
    if ((u32) M2C_FIELD(temp_r3_2, u32 *, 0xE8) == 0) {
        goto block_50;
    }
    temp_r28_2 = M2C_FIELD(temp_r3_2, void **, 0x10);
    fn_8002010C(temp_r3_2, 1U, (*( f32 *)(void *)&(temp_ret_2)), ((s32)0));
    M2C_FIELD(temp_r3_2, s32 *, 0xA8) = (s32) M2C_FIELD(temp_r28_2, s32 *, 0xA8);
    fn_800159AC(temp_r3_2 + 0x40, temp_r28_2 + 0x40);
    memcpy(temp_r3_2 + 0xC0, temp_r28_2 + 0x118, 0x24);
    M2C_FIELD(temp_r3_2, s32 *, 0xE4) = (s32) M2C_FIELD(temp_r28_2, s32 *, 0x13C);
    memcpy(M2C_FIELD(temp_r3_2, u32 *, 0xE8), M2C_FIELD(temp_r28_2, void **, 0x140), 0x640);
    M2C_FIELD(temp_r3_2, s32 *, 0xF0) = 2;
    M2C_FIELD(temp_r3_2, f32 *, 0xEC) = (f32) lbl_14_rodata_A8;
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0x20) = (int *) (&fn_14_3510);
    M2C_FIELD(temp_r3_2, s32 *, 0x24) = 0;
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0x2C) = (int *) (&fn_14_34B0);
    M2C_FIELD(temp_r3_2, M2C_UNK **, 0x28) = (int *) (&fn_14_348C);
    return;
block_50:
    fn_8003CFD0((u32) &lbl_802B2900, temp_r3_2);
    return;
block_51:
    if ((u8) M2C_FIELD(arg0, u8 *, 0x103) == 0) {
        goto block_58;
    }
    if (!(M2C_FIELD(arg0, f32 *, 0x114) > lbl_14_rodata_164)) {
        goto block_58;
    }
    if (temp_r4_3 != 9) {
        goto block_55;
    }
    if ((u8) M2C_FIELD(arg0, u8 *, 0x100) == 0) {
        goto block_57;
    }
block_55:
    if (temp_r4_3 != 0xA) {
        goto block_58;
    }
    if ((u8) M2C_FIELD(arg0, u8 *, 0x100) != 1) {
        goto block_58;
    }
block_57:
    M2C_FIELD(arg0, f32 *, 0x104) = (f32) lbl_14_rodata_168;
    M2C_FIELD(arg0, u8 *, 0x103) = 0U;
block_58:
    temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x114);
    ((s32)0);
    if (temp_f1_3 >= lbl_14_rodata_140) {
        goto block_81;
    }
    ((s32)0);
    if (temp_f1_3 >= lbl_14_rodata_16C) {
        goto block_81;
    }
    var_r27_2 = M2C_FIELD(arg0, u8 *, 0x100);
    fn_800148BC(fn_80011CCC(&arg_sp90, M2C_FIELD(arg0, s32 *, 0x140) + 0xC0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    if ((s16) M2C_FIELD(arg0, s16 *, 0x10C) != 9) {
        goto block_62;
    }
    var_r27_2 = 1 - var_r27_2;
block_62:
    if ((s32) var_r27_2 == 0) {
        goto block_81;
    }
    temp_f27_2 = lbl_14_rodata_11C;
    temp_f29_2 = lbl_14_rodata_114;
    var_r27_3 = 0;
    temp_f30 = lbl_14_rodata_AC;
    temp_f31_2 = lbl_14_rodata_170;
loop_64:
    arg_sp48 = temp_f29_2;
    arg_sp4C = temp_f30;
    arg_sp44 = temp_f27_2 * (f32) (var_r27_3 - 1);
    fn_80015884(&arg_sp38, &arg_sp44, &arg_sp50);
    memset(&lbl_14_bss_0, 0, 0x2C);
    M2C_FIELD(&lbl_14_bss_0, void **, 0) = arg0;
    M2C_FIELD(&lbl_14_bss_0, s32 *, 0x24) = 0x2F0;
    M2C_FIELD(&lbl_14_bss_0, s8 *, 0x20) = 1;
    M2C_FIELD(&lbl_14_bss_0, f32 *, 4) = arg_sp38;
    M2C_FIELD(&lbl_14_bss_0, f32 *, 8) = arg_sp3C;
    M2C_FIELD(&lbl_14_bss_0, f32 *, 0xC) = arg_sp40;
    M2C_FIELD(&lbl_14_bss_0, f32 *, 0x10) = temp_f31_2;
    M2C_FIELD(&lbl_14_bss_0, s16 *, 0x28) = 0x40;
    M2C_FIELD(&lbl_14_bss_0, s8 *, 0x2A) = 5;
    fn_80025494((u32) &lbl_14_bss_0, arg_sp3C);
    var_r27_3 += 1;
    if (var_r27_3 < 3) {
        goto loop_64;
    }
    temp_r3_3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x100);
    if (temp_r3_3 == 0) {
        goto block_81;
    }
    temp_ret_3 = fn_8015FFD4(0x640);
    M2C_FIELD(temp_r3_3, u32 *, 0xE8) = temp_ret_3;
    if ((u32) M2C_FIELD(temp_r3_3, u32 *, 0xE8) == 0) {
        goto block_68;
    }
    temp_r28_3 = M2C_FIELD(temp_r3_3, void **, 0x10);
    fn_8002010C(temp_r3_3, 1U, (*( f32 *)(void *)&(temp_ret_3)), ((s32)0));
    M2C_FIELD(temp_r3_3, s32 *, 0xA8) = (s32) M2C_FIELD(temp_r28_3, s32 *, 0xA8);
    fn_800159AC(temp_r3_3 + 0x40, temp_r28_3 + 0x40);
    memcpy(temp_r3_3 + 0xC0, temp_r28_3 + 0x118, 0x24);
    M2C_FIELD(temp_r3_3, s32 *, 0xE4) = (s32) M2C_FIELD(temp_r28_3, s32 *, 0x13C);
    memcpy(M2C_FIELD(temp_r3_3, u32 *, 0xE8), M2C_FIELD(temp_r28_3, void **, 0x140), 0x640);
    M2C_FIELD(temp_r3_3, s32 *, 0xF0) = 2;
    M2C_FIELD(temp_r3_3, f32 *, 0xEC) = (f32) lbl_14_rodata_A8;
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0x20) = (int *) (&fn_14_3510);
    M2C_FIELD(temp_r3_3, s32 *, 0x24) = 0;
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0x2C) = (int *) (&fn_14_34B0);
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0x28) = (int *) (&fn_14_348C);
    return;
block_68:
    fn_8003CFD0((u32) &lbl_802B2900, temp_r3_3);
    return;
block_69:
    temp_f1_4 = M2C_FIELD(arg0, f32 *, 0x114);
    ((s32)0);
    if (temp_f1_4 >= lbl_14_rodata_134) {
        goto block_81;
    }
    ((s32)0);
    if (temp_f1_4 >= lbl_14_rodata_174) {
        goto block_81;
    }
    var_r27_4 = M2C_FIELD(arg0, u8 *, 0x100);
    fn_800148BC(fn_80011CCC(&arg_sp90, M2C_FIELD(arg0, s32 *, 0x140) + 0xC0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    if ((s16) M2C_FIELD(arg0, s16 *, 0x10C) != 0xB) {
        goto block_73;
    }
    var_r27_4 = 1 - var_r27_4;
block_73:
    if ((s32) var_r27_4 == 0) {
        goto block_81;
    }
    if ((u8) M2C_FIELD(arg0, u8 *, 0x100) == 0) {
        goto block_76;
    }
    arg_sp44 = lbl_14_rodata_178;
    arg_sp48 = lbl_14_rodata_114;
    arg_sp4C = lbl_14_rodata_17C;
    goto block_77;
block_76:
    arg_sp44 = lbl_14_rodata_180;
    arg_sp48 = lbl_14_rodata_114;
    arg_sp4C = lbl_14_rodata_17C;
block_77:
    fn_80015884(&arg_sp38, &arg_sp44, &arg_sp50);
    memset(&lbl_14_bss_0, 0, 0x2C);
    M2C_FIELD(&lbl_14_bss_0, void **, 0) = arg0;
    M2C_FIELD(&lbl_14_bss_0, s32 *, 0x24) = 0x2F0;
    M2C_FIELD(&lbl_14_bss_0, s8 *, 0x20) = 1;
    M2C_FIELD(&lbl_14_bss_0, f32 *, 4) = arg_sp38;
    M2C_FIELD(&lbl_14_bss_0, f32 *, 8) = arg_sp3C;
    M2C_FIELD(&lbl_14_bss_0, f32 *, 0xC) = arg_sp40;
    M2C_FIELD(&lbl_14_bss_0, f32 *, 0x10) = (f32) lbl_14_rodata_160;
    M2C_FIELD(&lbl_14_bss_0, s16 *, 0x28) = 0x40;
    M2C_FIELD(&lbl_14_bss_0, s8 *, 0x2A) = 5;
    fn_80025494((u32) &lbl_14_bss_0, arg_sp40);
    temp_r3_4 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x100);
    if (temp_r3_4 == 0) {
        goto block_81;
    }
    temp_ret_4 = fn_8015FFD4(0x640);
    M2C_FIELD(temp_r3_4, u32 *, 0xE8) = temp_ret_4;
    if ((u32) M2C_FIELD(temp_r3_4, u32 *, 0xE8) == 0) {
        goto block_80;
    }
    temp_r28_4 = M2C_FIELD(temp_r3_4, void **, 0x10);
    fn_8002010C(temp_r3_4, 1U, (*( f32 *)(void *)&(temp_ret_4)), ((s32)0));
    M2C_FIELD(temp_r3_4, s32 *, 0xA8) = (s32) M2C_FIELD(temp_r28_4, s32 *, 0xA8);
    fn_800159AC(temp_r3_4 + 0x40, temp_r28_4 + 0x40);
    memcpy(temp_r3_4 + 0xC0, temp_r28_4 + 0x118, 0x24);
    M2C_FIELD(temp_r3_4, s32 *, 0xE4) = (s32) M2C_FIELD(temp_r28_4, s32 *, 0x13C);
    memcpy(M2C_FIELD(temp_r3_4, u32 *, 0xE8), M2C_FIELD(temp_r28_4, void **, 0x140), 0x640);
    M2C_FIELD(temp_r3_4, s32 *, 0xF0) = 2;
    M2C_FIELD(temp_r3_4, f32 *, 0xEC) = (f32) lbl_14_rodata_A8;
    M2C_FIELD(temp_r3_4, M2C_UNK **, 0x20) = (int *) (&fn_14_3510);
    M2C_FIELD(temp_r3_4, s32 *, 0x24) = 0;
    M2C_FIELD(temp_r3_4, M2C_UNK **, 0x2C) = (int *) (&fn_14_34B0);
    M2C_FIELD(temp_r3_4, M2C_UNK **, 0x28) = (int *) (&fn_14_348C);
    return;
block_80:
    fn_8003CFD0((u32) &lbl_802B2900, temp_r3_4);
block_81:
    return;
}
