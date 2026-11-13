#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_7_data_18C;
__declspec(section ".data") extern f32 lbl_7_rodata_184;
extern M2C_UNK lbl_802995E0;
extern M2C_UNK lbl_8029E460;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802A2E54;

void fn_7_3CF8(void *arg0) {
    M2C_UNK *spB4;
    f32 *spB0;
    u8 *spAC;
    u16 *spA8;
    u16 *spA4;
    u16 *spA0;
    u16 *sp9C;
    u16 *sp98;
    u16 *sp94;
    u16 *sp90;
    u16 *sp8C;
    u16 *sp88;
    u16 *sp84;
    u16 *sp80;
    u16 *sp7C;
    u16 *sp78;
    u16 *sp74;
    u16 *sp70;
    u16 *sp6C;
    u16 *sp68;
    u16 *sp64;
    u16 *sp60;
    u16 *sp5C;
    u16 *sp58;
    u16 *sp54;
    u16 *sp50;
    u16 *sp4C;
    u16 *sp48;
    u16 *sp44;
    u16 *sp40;
    u16 *sp3C;
    u16 *sp38;
    u16 *sp34;
    u16 *sp30;
    u16 *sp2C;
    u16 *sp28;
    u16 *sp24;
    u8 *sp20;
    M2C_UNK *sp1C;
    M2C_UNK *sp18;
    M2C_UNK *var_r29;
    M2C_UNK *var_r31;
    M2C_UNK *var_r4;
    M2C_UNK *var_r6;
    f32 *var_r20;
    f32 temp_f1;
    s32 temp_r21;
    s32 temp_r21_2;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r5_3;
    s32 temp_r5_4;
    s32 var_r22;
    s32 var_r28;
    u32 var_r19;
    u32 var_r3;
    u8 temp_r0;
    u8 temp_r15;
    u8 temp_r3;
    u8 *temp_r21_3;
    u8 *temp_r21_4;
    u8 *temp_r21_5;
    u8 *temp_r21_6;
    u8 *temp_r3_2;
    u8 *temp_r7;
    u8 *temp_r7_2;
    u8 *var_r30;

    sp1C = &lbl_802A2E54;
    var_r30 = arg0;
    var_r31 = sp1C;
    var_r28 = 0;
    sp20 = arg0;
    var_r29 = var_r31;
    M2C_FIELD(&lbl_8029E460, s32 *, 0xD8) = (s32) (M2C_FIELD(&lbl_8029E460, s32 *, 0xD8) + 1);
    sp18 = var_r31;
    spB4 = &lbl_802995E0;
    __typeof__(*var_r20) __m2c_bw1;
    __typeof__(*var_r20) __m2c_bw2;
    __typeof__((M2C_BITWISE(s32, *var_r20) + *spA8)) __m2c_bw3;
    __typeof__(*var_r20) __m2c_bw4;
    __typeof__((M2C_BITWISE(s32, *var_r20) + 1)) __m2c_bw5;
    __typeof__(*var_r20) __m2c_bw6;
    __typeof__((M2C_BITWISE(s32, *var_r20) + 1)) __m2c_bw7;
    __typeof__(*var_r20) __m2c_bw8;
    __typeof__((M2C_BITWISE(s32, *var_r20) + 1)) __m2c_bw9;
    __typeof__(*var_r20) __m2c_bw10;
    __typeof__((M2C_BITWISE(s32, *var_r20) + 1)) __m2c_bw11;
    __typeof__(*var_r20) __m2c_bw12;
    __typeof__((M2C_BITWISE(s32, *var_r20) + 1)) __m2c_bw13;
    __typeof__(*var_r20) __m2c_bw14;
    __typeof__((M2C_BITWISE(s32, *var_r20) + 1)) __m2c_bw15;
    __typeof__(*var_r20) __m2c_bw16;
    __typeof__((M2C_BITWISE(s32, *var_r20) + M2C_FIELD(var_r31, u16 *, 0x7C))) __m2c_bw17;
    __typeof__(*var_r20) __m2c_bw18;
    __typeof__((M2C_BITWISE(s32, *var_r20) + M2C_FIELD(temp_r21_3, u16 *, 0x7C))) __m2c_bw19;
    __typeof__(*var_r20) __m2c_bw20;
    __typeof__((M2C_BITWISE(s32, *var_r20) + M2C_FIELD(temp_r21_4, u16 *, 0x7C))) __m2c_bw21;
    __typeof__(*var_r20) __m2c_bw22;
    __typeof__((M2C_BITWISE(s32, *var_r20) + M2C_FIELD((temp_r21_4 + 2), u16 *, 0x7C))) __m2c_bw23;
    __typeof__(*var_r20) __m2c_bw24;
    __typeof__((M2C_BITWISE(s32, *var_r20) + M2C_FIELD(var_r29, u16 *, 0x7C))) __m2c_bw25;
    __typeof__(*var_r20) __m2c_bw26;
    __typeof__((M2C_BITWISE(s32, *var_r20) + M2C_FIELD(temp_r21_5, u16 *, 0x7C))) __m2c_bw27;
    __typeof__(*var_r20) __m2c_bw28;
    __typeof__((M2C_BITWISE(s32, *var_r20) + M2C_FIELD(temp_r21_6, u16 *, 0x7C))) __m2c_bw29;
    __typeof__(*var_r20) __m2c_bw30;
    __typeof__((M2C_BITWISE(s32, *var_r20) + M2C_FIELD((temp_r21_6 + 0x74), u16 *, 0x7C))) __m2c_bw31;
    __typeof__(*var_r20) __m2c_bw32;
    __typeof__((M2C_BITWISE(s32, *var_r20) + *spA4)) __m2c_bw33;
    __typeof__(*var_r20) __m2c_bw34;
    __typeof__((*sp9C + (*spA0 + *sp98 + M2C_BITWISE(s32, *var_r20)))) __m2c_bw35;
    __typeof__(*var_r20) __m2c_bw36;
    __typeof__((M2C_BITWISE(s32, *var_r20) + *sp94)) __m2c_bw37;
    __typeof__(*var_r20) __m2c_bw38;
    __typeof__((M2C_BITWISE(s32, *var_r20) + *sp90)) __m2c_bw39;
    __typeof__(*var_r20) __m2c_bw40;
    __typeof__((M2C_BITWISE(s32, *var_r20) + *sp8C)) __m2c_bw41;
    __typeof__(*var_r20) __m2c_bw42;
    __typeof__((M2C_BITWISE(s32, *var_r20) + *sp88)) __m2c_bw43;
    __typeof__(*var_r20) __m2c_bw44;
    __typeof__((M2C_BITWISE(s32, *var_r20) + *sp84)) __m2c_bw45;
    __typeof__(*var_r20) __m2c_bw46;
    __typeof__((M2C_BITWISE(s32, *var_r20) + *sp80)) __m2c_bw47;
    __typeof__(*var_r20) __m2c_bw48;
    __typeof__((M2C_BITWISE(s32, *var_r20) + *sp7C)) __m2c_bw49;
    __typeof__(*var_r20) __m2c_bw50;
    __typeof__((M2C_BITWISE(s32, *var_r20) + *sp78)) __m2c_bw51;
    __typeof__(*var_r20) __m2c_bw52;
    __typeof__((M2C_BITWISE(s32, *var_r20) + *sp74)) __m2c_bw53;
    __typeof__(*var_r20) __m2c_bw54;
    __typeof__((M2C_BITWISE(s32, *var_r20) + *sp70)) __m2c_bw55;
    __typeof__(*var_r20) __m2c_bw56;
    __typeof__((M2C_BITWISE(s32, *var_r20) + *sp6C)) __m2c_bw57;
    __typeof__(*var_r20) __m2c_bw58;
    __typeof__((M2C_BITWISE(s32, *var_r20) + *sp68)) __m2c_bw59;
    __typeof__(*var_r20) __m2c_bw60;
    __typeof__((*sp60 + (*sp64 + *sp5C + *sp58 + M2C_BITWISE(s32, *var_r20)))) __m2c_bw61;
    __typeof__(*var_r20) __m2c_bw62;
    __typeof__((*sp50 + (*sp54 + M2C_BITWISE(s32, *var_r20)))) __m2c_bw63;
    __typeof__(*var_r20) __m2c_bw64;
    __typeof__((M2C_BITWISE(s32, *var_r20) + *sp4C)) __m2c_bw65;
    __typeof__(*var_r20) __m2c_bw66;
    __typeof__((*sp44 + (*sp48 + *sp40 + *sp3C + M2C_BITWISE(s32, *var_r20)))) __m2c_bw67;
    __typeof__(*var_r20) __m2c_bw68;
    __typeof__((*sp34 + (*sp38 + M2C_BITWISE(s32, *var_r20)))) __m2c_bw69;
    __typeof__(*var_r20) __m2c_bw70;
    __typeof__((*sp2C + (*sp30 + M2C_BITWISE(s32, *var_r20)))) __m2c_bw71;
    __typeof__(*var_r20) __m2c_bw72;
    __typeof__((M2C_FIELD(var_r31, u16 *, 0x5E) + (*sp28 + M2C_BITWISE(s32, *var_r20)))) __m2c_bw73;
    __typeof__(*var_r20) __m2c_bw74;
    __typeof__((M2C_BITWISE(s32, *var_r20) + M2C_FIELD(var_r31, u16 *, 0x72))) __m2c_bw75;
    __typeof__(*var_r20) __m2c_bw76;
    __typeof__((M2C_BITWISE(s32, *var_r20) + M2C_FIELD(var_r31, u16 *, 0x74))) __m2c_bw77;
    __typeof__(*var_r20) __m2c_bw78;
    __typeof__((M2C_FIELD(var_r31, u16 *, 0x76) + (M2C_FIELD(var_r31, u16 *, 0x78) + M2C_BITWISE(s32, *var_r20)))) __m2c_bw79;
    __typeof__(*var_r20) __m2c_bw80;
    __typeof__((M2C_BITWISE(s32, *var_r20) + M2C_FIELD(var_r31, u16 *, 0x7A))) __m2c_bw81;
    __typeof__(*var_r20) __m2c_bw82;
    __typeof__((M2C_BITWISE(s32, *var_r20) + M2C_FIELD(var_r31, u16 *, 0x84))) __m2c_bw83;
    __typeof__(*var_r20) __m2c_bw84;
    __typeof__((M2C_BITWISE(s32, *var_r20) + M2C_FIELD(var_r31, u16 *, 0x86))) __m2c_bw85;
    __typeof__(*var_r20) __m2c_bw86;
    __typeof__((M2C_BITWISE(s32, *var_r20) + M2C_FIELD(var_r31, u16 *, 0x88))) __m2c_bw87;
    __typeof__(*var_r20) __m2c_bw88;
    __typeof__((M2C_BITWISE(s32, *var_r20) + M2C_FIELD(var_r31, u16 *, 0x8A))) __m2c_bw89;
    __typeof__(*var_r20) __m2c_bw90;
    __typeof__((M2C_BITWISE(s32, *var_r20) + M2C_FIELD(var_r31, u16 *, 0x8C))) __m2c_bw91;
    __typeof__(*var_r20) __m2c_bw92;
    __typeof__((M2C_BITWISE(s32, *var_r20) + M2C_FIELD(var_r31, u16 *, 0x8E))) __m2c_bw93;
    __typeof__(*var_r20) __m2c_bw94;
    __typeof__((M2C_BITWISE(s32, *var_r20) + M2C_FIELD(var_r31, u16 *, 0x90))) __m2c_bw95;
    __typeof__(*var_r20) __m2c_bw96;
    __typeof__((M2C_BITWISE(s32, *var_r20) + M2C_FIELD(var_r31, u16 *, 0x92))) __m2c_bw97;
    __typeof__(*var_r20) __m2c_bw98;
    __typeof__((M2C_BITWISE(s32, *var_r20) + M2C_FIELD(var_r31, u16 *, 0x94))) __m2c_bw99;
    __typeof__(*var_r20) __m2c_bw100;
loop_1:
    temp_r3 = 1 << var_r28;
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & temp_r3)) {
        goto block_136;
    }
    temp_r3_2 = fn_8001CAB4(M2C_FIELD(sp20, s32 *, 0xF0));
    M2C_FIELD(temp_r3_2, s32 *, 0x74) = (s32) (M2C_FIELD(temp_r3_2, s32 *, 0x74) + 1);
    M2C_FIELD(temp_r3_2, s32 *, 0x70) = (s32) ((f32) M2C_FIELD(temp_r3_2, s32 *, 0x70) + M2C_FIELD(sp1C, f32 *, 0x18));
    if (var_r28 == 0) {
        goto block_5;
    }
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 << 0))) {
        goto block_5;
    }
    temp_r5 = (M2C_FIELD(arg0, s32 *, 0xF0) * 4) + 0x78;
    *(temp_r3_2 + temp_r5) = *(temp_r3_2 + temp_r5) + M2C_FIELD(var_r31, u16 *, 0x7C);
block_5:
    temp_r7 = var_r31 + 2;
    if (var_r28 == 1) {
        goto block_8;
    }
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 2))) {
        goto block_8;
    }
    temp_r5_2 = (M2C_FIELD(arg0, s32 *, 0xF4) * 4) + 0x78;
    *(temp_r3_2 + temp_r5_2) = *(temp_r3_2 + temp_r5_2) + M2C_FIELD(temp_r7, u16 *, 0x7C);
block_8:
    temp_r7_2 = temp_r7 + 2;
    if (var_r28 == 2) {
        goto block_11;
    }
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 4))) {
        goto block_11;
    }
    temp_r5_3 = (M2C_FIELD(arg0, s32 *, 0xF8) * 4) + 0x78;
    *(temp_r3_2 + temp_r5_3) = *(temp_r3_2 + temp_r5_3) + M2C_FIELD(temp_r7_2, u16 *, 0x7C);
block_11:
    if (var_r28 == 3) {
        goto block_14;
    }
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 8))) {
        goto block_14;
    }
    temp_r5_4 = (M2C_FIELD(arg0, s32 *, 0xFC) * 4) + 0x78;
    *(temp_r3_2 + temp_r5_4) = *(temp_r3_2 + temp_r5_4) + M2C_FIELD((temp_r7_2 + 2), u16 *, 0x7C);
block_14:
    var_r20 = temp_r3_2 + 0xF0;
    var_r19 = 0U;
    spB0 = sp1C + 0x18;
    var_r22 = 0;
    spAC = sp18 + 0x10;
    spA8 = var_r31 + 0x96;
    spA4 = var_r31 + 0x2E;
    spA0 = var_r31 + 0x32;
    sp9C = var_r31 + 0x30;
    sp98 = var_r31 + 0x34;
    sp94 = var_r31 + 0x3E;
    sp90 = var_r31 + 0x40;
    sp8C = var_r31 + 0x3C;
    sp88 = var_r31 + 0x46;
    sp84 = var_r31 + 0x42;
    sp80 = var_r31 + 0x4A;
    sp7C = var_r31 + 0x38;
    sp78 = var_r31 + 0x3A;
    sp74 = var_r31 + 0x36;
    sp70 = var_r31 + 0x4C;
    sp6C = var_r31 + 0x44;
    sp68 = var_r31 + 0x4E;
    sp64 = var_r31 + 0x52;
    sp60 = var_r31 + 0x50;
    sp5C = var_r31 + 0x54;
    sp58 = var_r31 + 0x56;
    sp54 = var_r31 + 0x5A;
    sp50 = var_r31 + 0x58;
    sp4C = var_r31 + 0x60;
    sp48 = var_r31 + 0x64;
    sp44 = var_r31 + 0x62;
    sp40 = var_r31 + 0x66;
    sp3C = var_r31 + 0x68;
    sp38 = var_r31 + 0x6C;
    sp34 = var_r31 + 0x6A;
    sp30 = var_r31 + 0x6E;
    sp2C = var_r31 + 0x5C;
    sp28 = var_r31 + 0x70;
loop_15:
    if (var_r19 > 0x30U) {
        goto block_88;
    }
    switch (*((u8 *)&jumptable_7_data_41C + var_r22));    /* switch 1; unable to parse jump table */
case 0:                                             /* switch 1 */
    temp_f1 = *var_r20 + *spB0;
    *var_r20 = temp_f1;
    if (!(temp_f1 > lbl_7_rodata_184)) {
        goto block_88;
    }
    *var_r20 = lbl_7_rodata_184;
    goto block_88;
case 1:                                             /* switch 1 */
    __m2c_bw1 = (*var_r20);
    temp_r21 = (*( s32 *)(void *)&__m2c_bw1) + 1;
    *var_r20 = (*( f32 *)(void *)&(temp_r21));
    if (temp_r21 <= 0x98967F) {
        goto block_88;
    }
    *var_r20 = 1.4012983e-38f;
    goto block_88;
case 2:                                             /* switch 1 */
    if ((u8) *spAC != 0) {
        goto block_88;
    }
    __m2c_bw2 = (*var_r20);
    temp_r21_2 = (*( s32 *)(void *)&__m2c_bw2) + 1;
    *var_r20 = (*( f32 *)(void *)&(temp_r21_2));
    if (temp_r21_2 <= 0x98967F) {
        goto block_88;
    }
    *var_r20 = 1.4012983e-38f;
    goto block_88;
case 3:                                             /* switch 1 */
    __m2c_bw4 = (*var_r20);
    __m2c_bw3 = (((*( s32 *)(void *)&__m2c_bw4) + *spA8));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw3);
    goto block_88;
case 4:                                             /* switch 1 */
    if ((s8) M2C_FIELD(var_r30, u8 *, 0x121) != 0) {
        goto block_88;
    }
    __m2c_bw6 = (*var_r20);
    __m2c_bw5 = (((*( s32 *)(void *)&__m2c_bw6) + 1));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw5);
    goto block_88;
case 5:                                             /* switch 1 */
    if ((s32) M2C_FIELD(var_r30, u8 *, 0x121) != 1) {
        goto block_88;
    }
    __m2c_bw8 = (*var_r20);
    __m2c_bw7 = (((*( s32 *)(void *)&__m2c_bw8) + 1));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw7);
    goto block_88;
case 6:                                             /* switch 1 */
    if ((s32) M2C_FIELD(var_r30, u8 *, 0x121) != 2) {
        goto block_88;
    }
    __m2c_bw10 = (*var_r20);
    __m2c_bw9 = (((*( s32 *)(void *)&__m2c_bw10) + 1));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw9);
    goto block_88;
case 7:                                             /* switch 1 */
    if ((s32) M2C_FIELD(var_r30, u8 *, 0x121) != 3) {
        goto block_88;
    }
    __m2c_bw12 = (*var_r20);
    __m2c_bw11 = (((*( s32 *)(void *)&__m2c_bw12) + 1));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw11);
    goto block_88;
case 8:                                             /* switch 1 */
    if ((s32) M2C_FIELD(var_r30, u8 *, 0x121) != 4) {
        goto block_88;
    }
    __m2c_bw14 = (*var_r20);
    __m2c_bw13 = (((*( s32 *)(void *)&__m2c_bw14) + 1));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw13);
    goto block_88;
case 9:                                             /* switch 1 */
    if ((s32) M2C_FIELD(var_r30, u8 *, 0x121) != 5) {
        goto block_88;
    }
    __m2c_bw16 = (*var_r20);
    __m2c_bw15 = (((*( s32 *)(void *)&__m2c_bw16) + 1));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw15);
    goto block_88;
case 10:                                            /* switch 1 */
    if (var_r28 == 0) {
        goto block_39;
    }
    __m2c_bw18 = (*var_r20);
    __m2c_bw17 = (((*( s32 *)(void *)&__m2c_bw18) + M2C_FIELD(var_r31, u16 *, 0x7C)));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw17);
block_39:
    temp_r21_3 = var_r31 + 2;
    if (var_r28 == 1) {
        goto block_41;
    }
    __m2c_bw20 = (*var_r20);
    __m2c_bw19 = (((*( s32 *)(void *)&__m2c_bw20) + M2C_FIELD(temp_r21_3, u16 *, 0x7C)));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw19);
block_41:
    temp_r21_4 = temp_r21_3 + 2;
    if (var_r28 == 2) {
        goto block_43;
    }
    __m2c_bw22 = (*var_r20);
    __m2c_bw21 = (((*( s32 *)(void *)&__m2c_bw22) + M2C_FIELD(temp_r21_4, u16 *, 0x7C)));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw21);
block_43:
    if (var_r28 == 3) {
        goto block_88;
    }
    __m2c_bw24 = (*var_r20);
    __m2c_bw23 = (((*( s32 *)(void *)&__m2c_bw24) + M2C_FIELD((temp_r21_4 + 2), u16 *, 0x7C)));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw23);
    goto block_88;
case 11:                                            /* switch 1 */
    if (var_r28 == 0) {
        goto block_47;
    }
    __m2c_bw26 = (*var_r20);
    __m2c_bw25 = (((*( s32 *)(void *)&__m2c_bw26) + M2C_FIELD(var_r29, u16 *, 0x7C)));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw25);
block_47:
    temp_r21_5 = var_r29 + 0x74;
    if (var_r28 == 1) {
        goto block_49;
    }
    __m2c_bw28 = (*var_r20);
    __m2c_bw27 = (((*( s32 *)(void *)&__m2c_bw28) + M2C_FIELD(temp_r21_5, u16 *, 0x7C)));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw27);
block_49:
    temp_r21_6 = temp_r21_5 + 0x74;
    if (var_r28 == 2) {
        goto block_51;
    }
    __m2c_bw30 = (*var_r20);
    __m2c_bw29 = (((*( s32 *)(void *)&__m2c_bw30) + M2C_FIELD(temp_r21_6, u16 *, 0x7C)));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw29);
block_51:
    if (var_r28 == 3) {
        goto block_88;
    }
    __m2c_bw32 = (*var_r20);
    __m2c_bw31 = (((*( s32 *)(void *)&__m2c_bw32) + M2C_FIELD((temp_r21_6 + 0x74), u16 *, 0x7C)));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw31);
    goto block_88;
case 13:                                            /* switch 1 */
    __m2c_bw34 = (*var_r20);
    __m2c_bw33 = (((*( s32 *)(void *)&__m2c_bw34) + *spA4));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw33);
    goto block_88;
case 14:                                            /* switch 1 */
    __m2c_bw36 = (*var_r20);
    __m2c_bw35 = ((*sp9C + (*spA0 + *sp98 + (*( s32 *)(void *)&__m2c_bw36))));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw35);
    goto block_88;
case 15:                                            /* switch 1 */
    __m2c_bw38 = (*var_r20);
    __m2c_bw37 = (((*( s32 *)(void *)&__m2c_bw38) + *sp94));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw37);
    goto block_88;
case 16:                                            /* switch 1 */
    __m2c_bw40 = (*var_r20);
    __m2c_bw39 = (((*( s32 *)(void *)&__m2c_bw40) + *sp90));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw39);
    goto block_88;
case 17:                                            /* switch 1 */
    __m2c_bw42 = (*var_r20);
    __m2c_bw41 = (((*( s32 *)(void *)&__m2c_bw42) + *sp8C));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw41);
    goto block_88;
case 18:                                            /* switch 1 */
    __m2c_bw44 = (*var_r20);
    __m2c_bw43 = (((*( s32 *)(void *)&__m2c_bw44) + *sp88));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw43);
    goto block_88;
case 19:                                            /* switch 1 */
    __m2c_bw46 = (*var_r20);
    __m2c_bw45 = (((*( s32 *)(void *)&__m2c_bw46) + *sp84));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw45);
    goto block_88;
case 20:                                            /* switch 1 */
    __m2c_bw48 = (*var_r20);
    __m2c_bw47 = (((*( s32 *)(void *)&__m2c_bw48) + *sp80));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw47);
    goto block_88;
case 21:                                            /* switch 1 */
    __m2c_bw50 = (*var_r20);
    __m2c_bw49 = (((*( s32 *)(void *)&__m2c_bw50) + *sp7C));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw49);
    goto block_88;
case 22:                                            /* switch 1 */
    __m2c_bw52 = (*var_r20);
    __m2c_bw51 = (((*( s32 *)(void *)&__m2c_bw52) + *sp78));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw51);
    goto block_88;
case 23:                                            /* switch 1 */
    __m2c_bw54 = (*var_r20);
    __m2c_bw53 = (((*( s32 *)(void *)&__m2c_bw54) + *sp74));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw53);
    goto block_88;
case 24:                                            /* switch 1 */
    __m2c_bw56 = (*var_r20);
    __m2c_bw55 = (((*( s32 *)(void *)&__m2c_bw56) + *sp70));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw55);
    goto block_88;
case 25:                                            /* switch 1 */
    __m2c_bw58 = (*var_r20);
    __m2c_bw57 = (((*( s32 *)(void *)&__m2c_bw58) + *sp6C));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw57);
    goto block_88;
case 26:                                            /* switch 1 */
    __m2c_bw60 = (*var_r20);
    __m2c_bw59 = (((*( s32 *)(void *)&__m2c_bw60) + *sp68));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw59);
    goto block_88;
case 27:                                            /* switch 1 */
    __m2c_bw62 = (*var_r20);
    __m2c_bw61 = ((*sp60 + (*sp64 + *sp5C + *sp58 + (*( s32 *)(void *)&__m2c_bw62))));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw61);
    goto block_88;
case 28:                                            /* switch 1 */
    __m2c_bw64 = (*var_r20);
    __m2c_bw63 = ((*sp50 + (*sp54 + (*( s32 *)(void *)&__m2c_bw64))));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw63);
    goto block_88;
case 29:                                            /* switch 1 */
    __m2c_bw66 = (*var_r20);
    __m2c_bw65 = (((*( s32 *)(void *)&__m2c_bw66) + *sp4C));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw65);
    goto block_88;
case 30:                                            /* switch 1 */
    __m2c_bw68 = (*var_r20);
    __m2c_bw67 = ((*sp44 + (*sp48 + *sp40 + *sp3C + (*( s32 *)(void *)&__m2c_bw68))));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw67);
    goto block_88;
case 31:                                            /* switch 1 */
    __m2c_bw70 = (*var_r20);
    __m2c_bw69 = ((*sp34 + (*sp38 + (*( s32 *)(void *)&__m2c_bw70))));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw69);
    goto block_88;
case 32:                                            /* switch 1 */
    __m2c_bw72 = (*var_r20);
    __m2c_bw71 = ((*sp2C + (*sp30 + (*( s32 *)(void *)&__m2c_bw72))));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw71);
    goto block_88;
case 33:                                            /* switch 1 */
    __m2c_bw74 = (*var_r20);
    __m2c_bw73 = ((M2C_FIELD(var_r31, u16 *, 0x5E) + (*sp28 + (*( s32 *)(void *)&__m2c_bw74))));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw73);
    goto block_88;
case 34:                                            /* switch 1 */
    __m2c_bw76 = (*var_r20);
    __m2c_bw75 = (((*( s32 *)(void *)&__m2c_bw76) + M2C_FIELD(var_r31, u16 *, 0x72)));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw75);
    goto block_88;
case 35:                                            /* switch 1 */
    __m2c_bw78 = (*var_r20);
    __m2c_bw77 = (((*( s32 *)(void *)&__m2c_bw78) + M2C_FIELD(var_r31, u16 *, 0x74)));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw77);
    goto block_88;
case 36:                                            /* switch 1 */
    __m2c_bw80 = (*var_r20);
    __m2c_bw79 = ((M2C_FIELD(var_r31, u16 *, 0x76) + (M2C_FIELD(var_r31, u16 *, 0x78) + (*( s32 *)(void *)&__m2c_bw80))));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw79);
    goto block_88;
case 37:                                            /* switch 1 */
    __m2c_bw82 = (*var_r20);
    __m2c_bw81 = (((*( s32 *)(void *)&__m2c_bw82) + M2C_FIELD(var_r31, u16 *, 0x7A)));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw81);
    goto block_88;
case 39:                                            /* switch 1 */
    __m2c_bw84 = (*var_r20);
    __m2c_bw83 = (((*( s32 *)(void *)&__m2c_bw84) + M2C_FIELD(var_r31, u16 *, 0x84)));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw83);
    goto block_88;
case 40:                                            /* switch 1 */
    __m2c_bw86 = (*var_r20);
    __m2c_bw85 = (((*( s32 *)(void *)&__m2c_bw86) + M2C_FIELD(var_r31, u16 *, 0x86)));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw85);
    goto block_88;
case 41:                                            /* switch 1 */
    __m2c_bw88 = (*var_r20);
    __m2c_bw87 = (((*( s32 *)(void *)&__m2c_bw88) + M2C_FIELD(var_r31, u16 *, 0x88)));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw87);
    goto block_88;
case 42:                                            /* switch 1 */
    __m2c_bw90 = (*var_r20);
    __m2c_bw89 = (((*( s32 *)(void *)&__m2c_bw90) + M2C_FIELD(var_r31, u16 *, 0x8A)));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw89);
    goto block_88;
case 43:                                            /* switch 1 */
    __m2c_bw92 = (*var_r20);
    __m2c_bw91 = (((*( s32 *)(void *)&__m2c_bw92) + M2C_FIELD(var_r31, u16 *, 0x8C)));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw91);
    goto block_88;
case 44:                                            /* switch 1 */
    __m2c_bw94 = (*var_r20);
    __m2c_bw93 = (((*( s32 *)(void *)&__m2c_bw94) + M2C_FIELD(var_r31, u16 *, 0x8E)));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw93);
    goto block_88;
case 45:                                            /* switch 1 */
    __m2c_bw96 = (*var_r20);
    __m2c_bw95 = (((*( s32 *)(void *)&__m2c_bw96) + M2C_FIELD(var_r31, u16 *, 0x90)));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw95);
    goto block_88;
case 46:                                            /* switch 1 */
    __m2c_bw98 = (*var_r20);
    __m2c_bw97 = (((*( s32 *)(void *)&__m2c_bw98) + M2C_FIELD(var_r31, u16 *, 0x92)));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw97);
    goto block_88;
case 47:                                            /* switch 1 */
    __m2c_bw100 = (*var_r20);
    __m2c_bw99 = (((*( s32 *)(void *)&__m2c_bw100) + M2C_FIELD(var_r31, u16 *, 0x94)));
    *var_r20 = (*( f32 *)(void *)&__m2c_bw99);
    goto block_88;
case 48:                                            /* switch 1 */
    *var_r20 += M2C_FIELD(var_r31, f32 *, 0x98);
block_88:
    var_r19 += 1;
    var_r20 += 4;
    var_r22 += 4;
    if ((s32) var_r19 < 0x31) {
        goto loop_15;
    }
    var_r6 = &lbl_7_data_18C;
    sp24 = var_r31 + 0x30;
    var_r4 = &lbl_7_data_18C;
    var_r3 = 0U;
loop_90:
    temp_r0 = M2C_FIELD(var_r4, u8 *, 0);
    if ((s8) temp_r0 == 3) {
        goto block_133;
    }
    if ((s8) temp_r0 >= 3) {
        goto block_96;
    }
    if ((s8) temp_r0 == 1) {
        goto block_135;
    }
    if ((s8) temp_r0 >= 1) {
        goto block_128;
    }
    if ((s8) temp_r0 >= 0) {
        goto block_134;
    }
    goto block_135;
block_96:
    if ((s8) temp_r0 == 5) {
        goto block_99;
    }
    if ((s8) temp_r0 >= 5) {
        goto block_135;
    }
    goto block_126;
block_99:
    temp_r15 = M2C_FIELD(var_r4, u8 *, 1);
    if ((u32) (s8) temp_r15 > 0x24U) {
        goto block_124;
    }
    switch ((s8) temp_r15);                         /* switch 2; jump table: jumptable_7_data_388 */
case 1:                                             /* switch 2 */
    if ((u16) *sp24 != 0) {
        goto block_104;
    }
    if ((u16) M2C_FIELD(var_r31, u16 *, 0x32) != 0) {
        goto block_104;
    }
    if ((u16) M2C_FIELD(var_r31, u16 *, 0x34) == 0) {
        goto block_135;
    }
block_104:
    M2C_FIELD(var_r4, u8 *, 2) = (u8) (M2C_FIELD(var_r4, u8 *, 2) | temp_r3);
    M2C_FIELD(var_r6, u8 *, -1) = (u8) (M2C_FIELD(var_r6, u8 *, -1) | temp_r3);
    goto block_135;
case 19:                                            /* switch 2 */
    if ((u16) M2C_FIELD(var_r31, u16 *, 0x50) != 0) {
        goto block_109;
    }
    if ((u16) M2C_FIELD(var_r31, u16 *, 0x52) != 0) {
        goto block_109;
    }
    if ((u16) M2C_FIELD(var_r31, u16 *, 0x54) != 0) {
        goto block_109;
    }
    if ((u16) M2C_FIELD(var_r31, u16 *, 0x56) == 0) {
        goto block_135;
    }
block_109:
    M2C_FIELD(var_r4, u8 *, 2) = (u8) (M2C_FIELD(var_r4, u8 *, 2) | temp_r3);
    M2C_FIELD(var_r6, u8 *, -1) = (u8) (M2C_FIELD(var_r6, u8 *, -1) | temp_r3);
    goto block_135;
case 28:                                            /* switch 2 */
    if ((u16) M2C_FIELD(var_r31, u16 *, 0x62) != 0) {
        goto block_114;
    }
    if ((u16) M2C_FIELD(var_r31, u16 *, 0x64) != 0) {
        goto block_114;
    }
    if ((u16) M2C_FIELD(var_r31, u16 *, 0x66) != 0) {
        goto block_114;
    }
    if ((u16) M2C_FIELD(var_r31, u16 *, 0x68) == 0) {
        goto block_135;
    }
block_114:
    M2C_FIELD(var_r4, u8 *, 2) = (u8) (M2C_FIELD(var_r4, u8 *, 2) | temp_r3);
    M2C_FIELD(var_r6, u8 *, -1) = (u8) (M2C_FIELD(var_r6, u8 *, -1) | temp_r3);
    goto block_135;
case 23:                                            /* switch 2 */
    if ((u16) M2C_FIELD(var_r31, u16 *, 0x5C) != 0) {
        goto block_117;
    }
    if ((u16) M2C_FIELD(var_r31, u16 *, 0x6E) == 0) {
        goto block_135;
    }
block_117:
    M2C_FIELD(var_r4, u8 *, 2) = (u8) (M2C_FIELD(var_r4, u8 *, 2) | temp_r3);
    M2C_FIELD(var_r6, u8 *, -1) = (u8) (M2C_FIELD(var_r6, u8 *, -1) | temp_r3);
    goto block_135;
case 24:                                            /* switch 2 */
    if ((u16) M2C_FIELD(var_r31, u16 *, 0x5E) != 0) {
        goto block_120;
    }
    if ((u16) M2C_FIELD(var_r31, u16 *, 0x70) == 0) {
        goto block_135;
    }
block_120:
    M2C_FIELD(var_r4, u8 *, 2) = (u8) (M2C_FIELD(var_r4, u8 *, 2) | temp_r3);
    M2C_FIELD(var_r6, u8 *, -1) = (u8) (M2C_FIELD(var_r6, u8 *, -1) | temp_r3);
    goto block_135;
case 36:                                            /* switch 2 */
    if ((u16) M2C_FIELD(var_r31, u16 *, 0x76) != 0) {
        goto block_123;
    }
    if ((u16) M2C_FIELD(var_r31, u16 *, 0x78) == 0) {
        goto block_135;
    }
block_123:
    M2C_FIELD(var_r4, u8 *, 2) = (u8) (M2C_FIELD(var_r4, u8 *, 2) | temp_r3);
    M2C_FIELD(var_r6, u8 *, -1) = (u8) (M2C_FIELD(var_r6, u8 *, -1) | temp_r3);
    goto block_135;
case 0:                                             /* switch 2 */
case 2:                                             /* switch 2 */
case 3:                                             /* switch 2 */
case 4:                                             /* switch 2 */
case 5:                                             /* switch 2 */
case 6:                                             /* switch 2 */
case 7:                                             /* switch 2 */
case 8:                                             /* switch 2 */
case 9:                                             /* switch 2 */
case 10:                                            /* switch 2 */
case 11:                                            /* switch 2 */
case 12:                                            /* switch 2 */
case 13:                                            /* switch 2 */
case 14:                                            /* switch 2 */
case 15:                                            /* switch 2 */
case 16:                                            /* switch 2 */
case 17:                                            /* switch 2 */
case 18:                                            /* switch 2 */
case 20:                                            /* switch 2 */
case 21:                                            /* switch 2 */
case 22:                                            /* switch 2 */
case 25:                                            /* switch 2 */
case 26:                                            /* switch 2 */
case 27:                                            /* switch 2 */
case 29:                                            /* switch 2 */
case 30:                                            /* switch 2 */
case 31:                                            /* switch 2 */
case 32:                                            /* switch 2 */
case 33:                                            /* switch 2 */
case 34:                                            /* switch 2 */
case 35:                                            /* switch 2 */
block_124:
    if ((u16) *(var_r31 + (((s8) temp_r15 * 2) + 0x2E)) == 0) {
        goto block_135;
    }
    M2C_FIELD(var_r4, u8 *, 2) = (u8) (M2C_FIELD(var_r4, u8 *, 2) | temp_r3);
    M2C_FIELD(var_r6, u8 *, -1) = (u8) (M2C_FIELD(var_r6, u8 *, -1) | temp_r3);
    goto block_135;
block_126:
    if ((u16) *(var_r31 + (((s8) M2C_FIELD(var_r4, u8 *, 1) * 2) + 0x84)) == 0) {
        goto block_135;
    }
    M2C_FIELD(var_r4, u8 *, 2) = (u8) (M2C_FIELD(var_r4, u8 *, 2) | temp_r3);
    M2C_FIELD(var_r6, u8 *, -1) = (u8) (M2C_FIELD(var_r6, u8 *, -1) | temp_r3);
    goto block_135;
block_128:
    if ((s32) M2C_FIELD(var_r4, u8 *, 1) == 1) {
        goto block_130;
    }
    goto block_132;
block_130:
    if ((s32) M2C_FIELD(spB4, u8 *, 6) != 7) {
        goto block_135;
    }
    M2C_FIELD(var_r4, u8 *, 2) = (u8) (M2C_FIELD(var_r4, u8 *, 2) | temp_r3);
    M2C_FIELD(var_r6, u8 *, -1) = (u8) (M2C_FIELD(var_r6, u8 *, -1) | temp_r3);
    goto block_135;
block_132:
    M2C_FIELD(var_r4, u8 *, 2) = (u8) (M2C_FIELD(var_r4, u8 *, 2) | temp_r3);
    M2C_FIELD(var_r6, u8 *, -1) = (u8) (M2C_FIELD(var_r6, u8 *, -1) | temp_r3);
    goto block_135;
block_133:
    M2C_FIELD(var_r4, u8 *, 2) = (u8) (M2C_FIELD(var_r4, u8 *, 2) | temp_r3);
    M2C_FIELD(var_r6, u8 *, -1) = (u8) (M2C_FIELD(var_r6, u8 *, -1) | temp_r3);
    goto block_135;
block_134:
    M2C_FIELD(var_r4, u8 *, 2) = (u8) (M2C_FIELD(var_r4, u8 *, 2) | temp_r3);
block_135:
    var_r3 += 1;
    var_r4 += 3;
    var_r6 += 3;
    if (var_r3 < 0x4CU) {
        goto loop_90;
    }
block_136:
    var_r28 += 1;
    var_r31 += 0x74;
    var_r30 += 0x3C;
    sp1C += 4;
    var_r29 += 2;
    sp18 += 1;
    sp20 += 4;
    if (var_r28 < 4) {
        goto loop_1;
    }
    return;
}