#include "types.h"

extern M2C_UNK fn_4_1354();                          /* extern */
extern M2C_UNK fn_4_14C0();                             /* extern */
extern s32 fn_4_16C();                       /* extern */
extern M2C_UNK fn_4_18E4();               /* extern */
extern M2C_UNK fn_4_1C54();                                /* extern */
extern M2C_UNK fn_80079580();                              /* extern */
extern M2C_UNK memset();        /* extern */
__declspec(section ".data") extern M2C_UNK lbl_4_bss_0;
__declspec(section ".data") extern u8 lbl_4_data_0;
__declspec(section ".data") extern f32 lbl_4_rodata_74;
__declspec(section ".data") extern f64 lbl_4_rodata_80;
__declspec(section ".data") extern f32 lbl_4_rodata_88;
__declspec(section ".data") extern f32 lbl_4_rodata_8C;
__declspec(section ".data") extern f32 lbl_4_rodata_90;
__declspec(section ".data") extern f32 lbl_4_rodata_94;
__declspec(section ".data") extern f32 lbl_4_rodata_98;
__declspec(section ".data") extern f32 lbl_4_rodata_9C;
__declspec(section ".data") extern f32 lbl_4_rodata_A0;
__declspec(section ".data") extern f32 lbl_4_rodata_A4;
__declspec(section ".data") extern f32 lbl_4_rodata_A8;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802A2E54;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B00;
extern f32 lbl_80385B08;

void fn_4_A20(void *arg0) {
    s32 sp8;
    M2C_UNK *var_r30_2;
    M2C_UNK *var_r8;
    M2C_UNK var_r31;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 var_f1;
    f32 var_f3;
    s32 *var_r7;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_6;
    s32 temp_r0_7;
    s32 temp_r12;
    s32 temp_r3;
    s32 temp_r3_3;
    s32 var_ctr;
    s32 var_r12;
    s32 var_r29;
    s32 var_r29_2;
    s32 var_r7_2;
    u32 var_r30;
    u8 temp_r0_4;
    u8 temp_r0_5;
    void *temp_r3_2;
    u8 *temp_r4;
    u8 *temp_r4_2;
    u8 *temp_r8;

    u8 *spC;
    u8 *sp18;
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x14C) == 0) {
        goto block_2;
    }
    fn_8001D398(7);
    return;
block_2:
    if ((u16) M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) != 0) {
        goto block_4;
    }
    M2C_FIELD(&lbl_802A2B60, s32 *, 0x15C) = (s32) (M2C_FIELD(&lbl_802A2B60, s32 *, 0x15C) + 1);
block_4:
    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1) {
        goto block_126;
    }
    if ((u32) M2C_FIELD(&lbl_4_bss_0, u32 *, 0x268) == 0U) {
        goto block_9;
    }
    if (fn_8001AF34() > 0) {
        goto block_9;
    }
    /* add `extern f32 fn_80059138(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_80059138(0x1000U);
    if (temp_r3 <= 0) {
        goto block_9;
    }
    fn_4_14C0(temp_r3 - 1);
block_9:
    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1) {
        goto block_126;
    }
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r0 == 2) {
        goto block_31;
    }
    if (temp_r0 >= 2) {
        goto block_15;
    }
    if (temp_r0 == 0) {
        goto block_18;
    }
    if (temp_r0 >= 0) {
        goto block_21;
    }
    return;
block_15:
    if (temp_r0 == 4) {
        goto block_105;
    }
    if (temp_r0 >= 4) {
        goto block_126;
    }
    goto block_41;
block_18:
    fn_8001D398(4);
    fn_4_1354(arg0);
    fn_8003E878(0xF);
    fn_8003E828(0U);
    var_f1 = lbl_4_rodata_88;
    M2C_FIELD(&lbl_4_bss_0, u8 *, 0x264) = (u8) M2C_FIELD(&lbl_802A2E54, u8 *, 8);
    M2C_FIELD(&lbl_802A2B60, f32 *, 0x160) = var_f1;
    M2C_FIELD(&lbl_802A2B60, f32 *, 0x164) = (f32) M2C_FIELD(&lbl_802A2E54, f32 *, 0xC);
    M2C_FIELD(&lbl_4_bss_0, s8 *, 0x265) = 0;
    if ((u8) M2C_FIELD(&lbl_802A2E54, u8 *, 5) != 7) {
        goto block_20;
    }
    var_f1 = (f32) lbl_4_rodata_80;
    M2C_FIELD(&lbl_802A2B60, f32 *, 0x164) = (f32) lbl_4_data_0;
block_20:
    M2C_FIELD(&lbl_802A2B60, s8 *, 0x168) = 0;
    fn_4_16C(&lbl_802A2B60, (f64) var_f1);
    M2C_FIELD(arg0, s32 *, 0x34) = 1;
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    return;
block_21:
    temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x38);
    if (temp_r0_2 == 1) {
        goto block_28;
    }
    if (temp_r0_2 >= 1) {
        goto block_126;
    }
    if (temp_r0_2 >= 0) {
        goto block_25;
    }
    return;
block_25:
    fn_80043BBC((void *)4, (s32) arg0);
    temp_r3_2 = (void *) (fn_8003E944(4));
    if (temp_r3_2 == NULL) {
        goto block_27;
    }
    M2C_FIELD(temp_r3_2, f32 *, 0x6C) = (f32) lbl_4_rodata_88;
    M2C_FIELD(temp_r3_2, f32 *, 0x70) = (f32) lbl_4_rodata_8C;
    M2C_FIELD(temp_r3_2, f32 *, 0x74) = (f32) lbl_4_rodata_90;
    M2C_FIELD(temp_r3_2, f32 *, 0x78) = (f32) lbl_4_rodata_94;
block_27:
    fn_8003E878(0x1F);
    fn_8003E828(0U);
    M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) + 1);
    return;
block_28:
    if (fn_800446B0() == 0U) {
        goto block_30;
    }
    fn_8003E878(0x10);
    fn_8003E828(0x10U);
    return;
block_30:
    M2C_FIELD(arg0, u32 *, 0x44) = fn_8003DBF4(M2C_FIELD(&lbl_802A2B60, u32 *, 0x178), -1U, 0U, 1U, lbl_4_rodata_98, ((s32)0), ((s32)0), ((s32)0));
    M2C_FIELD(arg0, s32 *, 0x34) = 2;
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    return;
block_31:
    temp_r0_3 = M2C_FIELD(arg0, s32 *, 0x38);
    if (temp_r0_3 == 1) {
        goto block_36;
    }
    if (temp_r0_3 >= 1) {
        goto block_126;
    }
    if (temp_r0_3 >= 0) {
        goto block_35;
    }
    return;
block_35:
    fn_8003E878(0xF);
    fn_8003E828(0xFU);
    fn_4_1C54();
    fn_8008FD50(2, 0);
    fn_80079580();
    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) lbl_4_rodata_98;
    M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) + 1);
    return;
block_36:
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x3C);
    if (!(temp_f2 > lbl_4_rodata_88)) {
        goto block_39;
    }
    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) (temp_f2 - lbl_80385B08);
    ((s32)0);
    if (M2C_FIELD(arg0, f32 *, 0x3C) != lbl_4_rodata_88) {
        goto block_39;
    }
    M2C_FIELD(&lbl_4_bss_0, u32 *, 0x268) = 1U;
block_39:
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) < 5U) {
        goto block_126;
    }
    fn_8003E504(4);
    fn_8003CFD0((u32) &lbl_802B2900, M2C_FIELD(arg0, u32 *, 0x44));
    M2C_FIELD(arg0, u32 *, 0x44) = 0U;
    M2C_FIELD(arg0, s32 *, 0x34) = 3;
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    return;
block_41:
    temp_r3_3 = M2C_FIELD(arg0, s32 *, 0x38);
    if (temp_r3_3 != 0) {
        goto block_43;
    }
    M2C_FIELD(arg0, s32 *, 0x38) = (s32) (temp_r3_3 + 1);
block_43:
    temp_f1 = M2C_FIELD(&lbl_802A2B60, f32 *, 0x160) + lbl_80385B08;
    M2C_FIELD(&lbl_802A2B60, f32 *, 0x160) = temp_f1;
    if (!(temp_f1 > lbl_4_rodata_9C)) {
        goto block_45;
    }
    M2C_FIELD(&lbl_802A2B60, f32 *, 0x160) = (f32) lbl_4_rodata_9C;
block_45:
    var_r30 = 0U;
    if (fn_4_16C() > 1) {
        goto block_47;
    }
    var_r30 = 1U;
block_47:
    if (!(M2C_FIELD(&lbl_802A2E54, u8 *, 1) & 1)) {
        goto block_60;
    }
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 << 0))) {
        goto block_51;
    }
    if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 3) > (s16) M2C_FIELD(&lbl_802A2B60, s16 *, 0x24)) {
        goto block_51;
    }
    var_r30 = 1U;
    goto block_60;
block_51:
    temp_r4 = (unsigned char *) (&lbl_802A2B60 + 0x48);
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 2))) {
        goto block_54;
    }
    if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 3) > (s16) M2C_FIELD(temp_r4, s16 *, 0x24)) {
        goto block_54;
    }
    var_r30 = 1U;
    goto block_60;
block_54:
    temp_r4_2 = temp_r4 + 0x48;
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 4))) {
        goto block_57;
    }
    if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 3) > (s16) M2C_FIELD(temp_r4_2, s16 *, 0x24)) {
        goto block_57;
    }
    var_r30 = 1U;
    goto block_60;
block_57:
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 8))) {
        goto block_60;
    }
    if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 3) > (s16) M2C_FIELD((temp_r4_2 + 0x48), s16 *, 0x24)) {
        goto block_60;
    }
    var_r30 = 1U;
block_60:
    if (!(M2C_FIELD(&lbl_802A2E54, u8 *, 1) & 2)) {
        goto block_69;
    }
    if ((u8) M2C_FIELD(&lbl_802A2E54, u8 *, 5) != 7) {
        goto block_66;
    }
    if ((u8) M2C_FIELD(&lbl_802A2E54, u8 *, 8) >= 4U) {
        goto block_67;
    }
    if (!(M2C_FIELD(&lbl_4_bss_0, f32 *, 0x260) > lbl_4_rodata_88)) {
        goto block_65;
    }
    M2C_FIELD(&lbl_4_bss_0, f32 *, 0x260) = (f32) (M2C_FIELD(&lbl_4_bss_0, f32 *, 0x260) - lbl_80385B08);
    goto block_67;
block_65:
    M2C_FIELD(&lbl_802A2B60, f32 *, 0x164) = (f32) (M2C_FIELD(&lbl_802A2B60, f32 *, 0x164) - lbl_80385B08);
    goto block_67;
block_66:
    M2C_FIELD(&lbl_802A2B60, f32 *, 0x164) = (f32) (M2C_FIELD(&lbl_802A2B60, f32 *, 0x164) - lbl_80385B08);
block_67:
    ((s32)0);
    if (M2C_FIELD(&lbl_802A2B60, f32 *, 0x164) != lbl_4_rodata_88) {
        goto block_69;
    }
    M2C_FIELD(&lbl_802A2B60, f32 *, 0x164) = (f32) lbl_4_rodata_88;
    var_r30 = 1U;
block_69:
    if (var_r30 == 0U) {
        goto block_126;
    }
    M2C_FIELD(&lbl_802A2E54, u8 *, 0xA) = 6U;
    var_r29 = 0;
    memset((s32 (*)[]) &sp18[0], 0, 0x10);
    var_r30_2 = &lbl_802A2E54;
    var_r7 = &sp8;
    var_r8 = &lbl_802A2E54;
    var_r12 = 0;
    var_ctr = 2;
loop_71:
    M2C_FIELD(var_r7, s32 *, 0) = 0;
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 << var_r12))) {
        goto block_77;
    }
    if ((u8) M2C_FIELD(var_r8, u8 *, 0x10) != 0) {
        goto block_75;
    }
    temp_r0_4 = M2C_FIELD(var_r8, u8 *, 0x14);
    M2C_FIELD(var_r7, s32 *, 0) = 0xA;
    if ((s32) (&sp18[0])[temp_r0_4] != 0) {
        goto block_75;
    }
    (&sp18[0])[temp_r0_4] = 1;
    var_r29 += 1;
block_75:
    if (var_r12 != (s32) M2C_FIELD(&lbl_802A2E54, u8 *, 9)) {
        goto block_77;
    }
    M2C_FIELD(var_r7, s32 *, 0) += 1;
block_77:
    temp_r12 = var_r12 + 1;
    M2C_FIELD(var_r7, s32 *, 4) = 0;
    temp_r8 = (unsigned char *) (var_r8 + 1);
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 << temp_r12))) {
        goto block_83;
    }
    if ((u8) M2C_FIELD(temp_r8, u8 *, 0x10) != 0) {
        goto block_81;
    }
    temp_r0_5 = M2C_FIELD(temp_r8, u8 *, 0x14);
    M2C_FIELD(var_r7, s32 *, 4) = 0xA;
    if ((s32) (&sp18[20])[temp_r0_5] != 0) {
        goto block_81;
    }
    (&sp18[0])[temp_r0_5] = 1;
    var_r29 += 1;
block_81:
    if (temp_r12 != (s32) M2C_FIELD(&lbl_802A2E54, u8 *, 9)) {
        goto block_83;
    }
    M2C_FIELD(var_r7, s32 *, 4) = (s32) (M2C_FIELD(var_r7, s32 *, 4) + 1);
block_83:
    var_r7 += 8;
    var_r8 = (int *) (temp_r8 + 1);
    var_r12 = temp_r12 + 1;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_71;
    }
    M2C_FIELD(&lbl_802A2E54, u8 *, 0xA) = 0U;
    var_r7_2 = -1;
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 << 0))) {
        goto block_87;
    }
    if (sp8 <= -1) {
        goto block_87;
    }
    var_r7_2 = sp8;
    M2C_FIELD(&lbl_802A2E54, u8 *, 0xA) = 0U;
block_87:
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 2))) {
        goto block_90;
    }
    if ((unsigned char *) var_r7_2 >= (unsigned char *) (u32) (unsigned char *) (u32) (unsigned char *) (u32) spC) {
        goto block_90;
    }
    var_r7_2 = (int) (spC);
    M2C_FIELD(&lbl_802A2E54, u8 *, 0xA) = 1U;
block_90:
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 4))) {
        goto block_93;
    }
    temp_r0_6 = M2C_FIELD(&sp8, s32 *, 8);
    if (var_r7_2 >= temp_r0_6) {
        goto block_93;
    }
    var_r7_2 = temp_r0_6;
    M2C_FIELD(&lbl_802A2E54, u8 *, 0xA) = 2U;
block_93:
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 8))) {
        goto block_96;
    }
    if (var_r7_2 >= (s32) M2C_FIELD(&sp8, s32 *, 0xC)) {
        goto block_96;
    }
    M2C_FIELD(&lbl_802A2E54, u8 *, 0xA) = 3U;
block_96:
    if (var_r29 != 1) {
        goto block_98;
    }
    var_r31 = 0;
    M2C_FIELD(arg0, s16 *, 0x4C) = 1;
    goto block_99;
block_98:
    var_r31 = 2;
    M2C_FIELD(arg0, s16 *, 0x4C) = 0;
block_99:
    var_r29_2 = 0;
loop_100:
    if ((u8) M2C_FIELD(var_r30_2, u8 *, 0x10) != 0) {
        goto block_102;
    }
    fn_4_18E4(M2C_FIELD(arg0, s32 *, 0x40), var_r29_2, var_r31);
    goto block_103;
block_102:
    fn_4_18E4(M2C_FIELD(arg0, s32 *, 0x40), var_r29_2, 1);
block_103:
    var_r29_2 += 1;
    var_r30_2 += 1;
    if (var_r29_2 < 4) {
        goto loop_100;
    }
    fn_8001D1FC();
    M2C_FIELD(arg0, s32 *, 0x34) = 4;
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    return;
block_105:
    temp_r0_7 = M2C_FIELD(arg0, s32 *, 0x38);
    if (temp_r0_7 == 1) {
        goto block_112;
    }
    if (temp_r0_7 >= 1) {
        goto block_109;
    }
    if (temp_r0_7 >= 0) {
        goto block_111;
    }
    return;
block_109:
    if (temp_r0_7 >= 3) {
        goto block_126;
    }
    goto block_116;
block_111:
    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) lbl_4_rodata_A0;
    M2C_FIELD(&lbl_4_bss_0, u32 *, 0x268) = 0U;
    M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) + 1);
block_112:
    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) (M2C_FIELD(arg0, f32 *, 0x3C) - lbl_80385B08);
    if (!(M2C_FIELD(arg0, f32 *, 0x3C) < lbl_4_rodata_88)) {
        goto block_126;
    }
    M2C_FIELD(&lbl_802A2B60, s8 *, 0x168) = 1;
    if ((s16) M2C_FIELD(arg0, s16 *, 0x4C) == 0) {
        goto block_115;
    }
    fn_8003E484((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 0xA));
block_115:
    M2C_FIELD(arg0, f32 *, 0x48) = (f32) lbl_4_rodata_88;
    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) lbl_4_rodata_A4;
    M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) + 1);
    return;
block_116:
    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) (M2C_FIELD(arg0, f32 *, 0x3C) - lbl_80385B08);
    if ((s16) M2C_FIELD(arg0, s16 *, 0x4C) == 0) {
        goto block_121;
    }
    var_f3 = lbl_4_rodata_98;
    M2C_FIELD(arg0, f32 *, 0x48) = (f32) ((lbl_4_rodata_A8 * lbl_80385B00) + M2C_FIELD(arg0, f32 *, 0x48));
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x48);
    if (!(temp_f0 > var_f3)) {
        goto block_119;
    }
    goto block_120;
block_119:
    var_f3 = temp_f0;
block_120:
    M2C_FIELD(arg0, f32 *, 0x48) = var_f3;
    fn_8003FC30((s32) &lbl_4_rodata_98);
block_121:
    if ((u32) M2C_FIELD(arg0, u32 *, 0x44) != 0) {
        goto block_124;
    }
    ((s32)0);
    if (M2C_FIELD(arg0, f32 *, 0x3C) != lbl_4_rodata_74) {
        goto block_124;
    }
    M2C_FIELD(arg0, u32 *, 0x44) = fn_8003DBF4(M2C_FIELD(&lbl_802A2B60, u32 *, 0x178), 0U, 0xFFU, 1U, lbl_4_rodata_74, ((s32)0), ((s32)0), ((s32)0));
block_124:
    if (!(M2C_FIELD(arg0, f32 *, 0x3C) < lbl_4_rodata_88)) {
        goto block_126;
    }
    M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) + 1);
    fn_8001D398(7);
block_126:
    return;
}
