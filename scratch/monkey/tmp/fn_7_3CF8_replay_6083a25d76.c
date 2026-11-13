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
    f32 temp_f1;
    s32 temp_r19;
    s32 temp_r21;
    s32 temp_r21_2;
    s32 temp_r28;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r5_3;
    s32 temp_r5_4;
    u32 temp_r3_3;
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
    s32 phi_r28;
    M2C_UNK *phi_r31;
    u32 phi_r19;
    u32 phi_r22;
    f32 *phi_r20;
    u8 *phi_r30;
    M2C_UNK *phi_r29;
    M2C_UNK *phi_r4;
    M2C_UNK *phi_r6;
    u32 phi_r3;

    sp1C = &lbl_802A2E54;
    sp20 = arg0;
    M2C_FIELD(&lbl_8029E460, s32 *, 0xD8) = (s32) (M2C_FIELD(&lbl_8029E460, s32 *, 0xD8) + 1);
    sp18 = sp1C;
    spB4 = &lbl_802995E0;
    phi_r28 = 0;
    phi_r31 = sp1C;
    phi_r30 = arg0;
    phi_r29 = sp1C;
    __typeof__(*phi_r20) __m2c_bw1;
    __typeof__(*phi_r20) __m2c_bw2;
    __typeof__((M2C_BITWISE(s32, *phi_r20) + *spA8)) __m2c_bw3;
    __typeof__(*phi_r20) __m2c_bw4;
    __typeof__((M2C_BITWISE(s32, *phi_r20) + 1)) __m2c_bw5;
    __typeof__(*phi_r20) __m2c_bw6;
    __typeof__((M2C_BITWISE(s32, *phi_r20) + 1)) __m2c_bw7;
    __typeof__(*phi_r20) __m2c_bw8;
    __typeof__((M2C_BITWISE(s32, *phi_r20) + 1)) __m2c_bw9;
    __typeof__(*phi_r20) __m2c_bw10;
    __typeof__((M2C_BITWISE(s32, *phi_r20) + 1)) __m2c_bw11;
    __typeof__(*phi_r20) __m2c_bw12;
    __typeof__((M2C_BITWISE(s32, *phi_r20) + 1)) __m2c_bw13;
    __typeof__(*phi_r20) __m2c_bw14;
    __typeof__((M2C_BITWISE(s32, *phi_r20) + 1)) __m2c_bw15;
    __typeof__(*phi_r20) __m2c_bw16;
    __typeof__((M2C_BITWISE(s32, *phi_r20) + M2C_FIELD(phi_r31, u16 *, 0x7C))) __m2c_bw17;
    __typeof__(*phi_r20) __m2c_bw18;
    __typeof__((M2C_BITWISE(s32, *phi_r20) + M2C_FIELD(temp_r21_3, u16 *, 0x7C))) __m2c_bw19;
    __typeof__(*phi_r20) __m2c_bw20;
    __typeof__((M2C_BITWISE(s32, *phi_r20) + M2C_FIELD(temp_r21_4, u16 *, 0x7C))) __m2c_bw21;
    __typeof__(*phi_r20) __m2c_bw22;
    __typeof__((M2C_BITWISE(s32, *phi_r20) + M2C_FIELD((temp_r21_4 + 2), u16 *, 0x7C))) __m2c_bw23;
    __typeof__(*phi_r20) __m2c_bw24;
    __typeof__((M2C_BITWISE(s32, *phi_r20) + M2C_FIELD(phi_r29, u16 *, 0x7C))) __m2c_bw25;
    __typeof__(*phi_r20) __m2c_bw26;
    __typeof__((M2C_BITWISE(s32, *phi_r20) + M2C_FIELD(temp_r21_5, u16 *, 0x7C))) __m2c_bw27;
    __typeof__(*phi_r20) __m2c_bw28;
    __typeof__((M2C_BITWISE(s32, *phi_r20) + M2C_FIELD(temp_r21_6, u16 *, 0x7C))) __m2c_bw29;
    __typeof__(*phi_r20) __m2c_bw30;
    __typeof__((M2C_BITWISE(s32, *phi_r20) + M2C_FIELD((temp_r21_6 + 0x74), u16 *, 0x7C))) __m2c_bw31;
    __typeof__(*phi_r20) __m2c_bw32;
    __typeof__((M2C_BITWISE(s32, *phi_r20) + *spA4)) __m2c_bw33;
    __typeof__(*phi_r20) __m2c_bw34;
    __typeof__((*sp9C + (*spA0 + *sp98 + M2C_BITWISE(s32, *phi_r20)))) __m2c_bw35;
    __typeof__(*phi_r20) __m2c_bw36;
    __typeof__((M2C_BITWISE(s32, *phi_r20) + *sp94)) __m2c_bw37;
    __typeof__(*phi_r20) __m2c_bw38;
    __typeof__((M2C_BITWISE(s32, *phi_r20) + *sp90)) __m2c_bw39;
    __typeof__(*phi_r20) __m2c_bw40;
    __typeof__((M2C_BITWISE(s32, *phi_r20) + *sp8C)) __m2c_bw41;
    __typeof__(*phi_r20) __m2c_bw42;
    __typeof__((M2C_BITWISE(s32, *phi_r20) + *sp88)) __m2c_bw43;
    __typeof__(*phi_r20) __m2c_bw44;
    __typeof__((M2C_BITWISE(s32, *phi_r20) + *sp84)) __m2c_bw45;
    __typeof__(*phi_r20) __m2c_bw46;
    __typeof__((M2C_BITWISE(s32, *phi_r20) + *sp80)) __m2c_bw47;
    __typeof__(*phi_r20) __m2c_bw48;
    __typeof__((M2C_BITWISE(s32, *phi_r20) + *sp7C)) __m2c_bw49;
    __typeof__(*phi_r20) __m2c_bw50;
    __typeof__((M2C_BITWISE(s32, *phi_r20) + *sp78)) __m2c_bw51;
    __typeof__(*phi_r20) __m2c_bw52;
    __typeof__((M2C_BITWISE(s32, *phi_r20) + *sp74)) __m2c_bw53;
    __typeof__(*phi_r20) __m2c_bw54;
    __typeof__((M2C_BITWISE(s32, *phi_r20) + *sp70)) __m2c_bw55;
    __typeof__(*phi_r20) __m2c_bw56;
    __typeof__((M2C_BITWISE(s32, *phi_r20) + *sp6C)) __m2c_bw57;
    __typeof__(*phi_r20) __m2c_bw58;
    __typeof__((M2C_BITWISE(s32, *phi_r20) + *sp68)) __m2c_bw59;
    __typeof__(*phi_r20) __m2c_bw60;
    __typeof__((*sp60 + (*sp64 + *sp5C + *sp58 + M2C_BITWISE(s32, *phi_r20)))) __m2c_bw61;
    __typeof__(*phi_r20) __m2c_bw62;
    __typeof__((*sp50 + (*sp54 + M2C_BITWISE(s32, *phi_r20)))) __m2c_bw63;
    __typeof__(*phi_r20) __m2c_bw64;
    __typeof__((M2C_BITWISE(s32, *phi_r20) + *sp4C)) __m2c_bw65;
    __typeof__(*phi_r20) __m2c_bw66;
    __typeof__((*sp44 + (*sp48 + *sp40 + *sp3C + M2C_BITWISE(s32, *phi_r20)))) __m2c_bw67;
    __typeof__(*phi_r20) __m2c_bw68;
    __typeof__((*sp34 + (*sp38 + M2C_BITWISE(s32, *phi_r20)))) __m2c_bw69;
    __typeof__(*phi_r20) __m2c_bw70;
    __typeof__((*sp2C + (*sp30 + M2C_BITWISE(s32, *phi_r20)))) __m2c_bw71;
    __typeof__(*phi_r20) __m2c_bw72;
    __typeof__((M2C_FIELD(phi_r31, u16 *, 0x5E) + (*sp28 + M2C_BITWISE(s32, *phi_r20)))) __m2c_bw73;
    __typeof__(*phi_r20) __m2c_bw74;
    __typeof__((M2C_BITWISE(s32, *phi_r20) + M2C_FIELD(phi_r31, u16 *, 0x72))) __m2c_bw75;
    __typeof__(*phi_r20) __m2c_bw76;
    __typeof__((M2C_BITWISE(s32, *phi_r20) + M2C_FIELD(phi_r31, u16 *, 0x74))) __m2c_bw77;
    __typeof__(*phi_r20) __m2c_bw78;
    __typeof__((M2C_FIELD(phi_r31, u16 *, 0x76) + (M2C_FIELD(phi_r31, u16 *, 0x78) + M2C_BITWISE(s32, *phi_r20)))) __m2c_bw79;
    __typeof__(*phi_r20) __m2c_bw80;
    __typeof__((M2C_BITWISE(s32, *phi_r20) + M2C_FIELD(phi_r31, u16 *, 0x7A))) __m2c_bw81;
    __typeof__(*phi_r20) __m2c_bw82;
    __typeof__((M2C_BITWISE(s32, *phi_r20) + M2C_FIELD(phi_r31, u16 *, 0x84))) __m2c_bw83;
    __typeof__(*phi_r20) __m2c_bw84;
    __typeof__((M2C_BITWISE(s32, *phi_r20) + M2C_FIELD(phi_r31, u16 *, 0x86))) __m2c_bw85;
    __typeof__(*phi_r20) __m2c_bw86;
    __typeof__((M2C_BITWISE(s32, *phi_r20) + M2C_FIELD(phi_r31, u16 *, 0x88))) __m2c_bw87;
    __typeof__(*phi_r20) __m2c_bw88;
    __typeof__((M2C_BITWISE(s32, *phi_r20) + M2C_FIELD(phi_r31, u16 *, 0x8A))) __m2c_bw89;
    __typeof__(*phi_r20) __m2c_bw90;
    __typeof__((M2C_BITWISE(s32, *phi_r20) + M2C_FIELD(phi_r31, u16 *, 0x8C))) __m2c_bw91;
    __typeof__(*phi_r20) __m2c_bw92;
    __typeof__((M2C_BITWISE(s32, *phi_r20) + M2C_FIELD(phi_r31, u16 *, 0x8E))) __m2c_bw93;
    __typeof__(*phi_r20) __m2c_bw94;
    __typeof__((M2C_BITWISE(s32, *phi_r20) + M2C_FIELD(phi_r31, u16 *, 0x90))) __m2c_bw95;
    __typeof__(*phi_r20) __m2c_bw96;
    __typeof__((M2C_BITWISE(s32, *phi_r20) + M2C_FIELD(phi_r31, u16 *, 0x92))) __m2c_bw97;
    __typeof__(*phi_r20) __m2c_bw98;
    __typeof__((M2C_BITWISE(s32, *phi_r20) + M2C_FIELD(phi_r31, u16 *, 0x94))) __m2c_bw99;
    __typeof__(*phi_r20) __m2c_bw100;
    do {
        temp_r3 = 1 << phi_r28;
        if (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & temp_r3) {
            temp_r3_2 = fn_8001CAB4(M2C_FIELD(sp20, s32 *, 0xF0));
            M2C_FIELD(temp_r3_2, s32 *, 0x74) = (s32) (M2C_FIELD(temp_r3_2, s32 *, 0x74) + 1);
            M2C_FIELD(temp_r3_2, s32 *, 0x70) = (s32) ((f32) M2C_FIELD(temp_r3_2, s32 *, 0x70) + M2C_FIELD(sp1C, f32 *, 0x18));
            if ((phi_r28 != 0) && (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 << 0))) {
                temp_r5 = (M2C_FIELD(arg0, s32 *, 0xF0) * 4) + 0x78;
                *(temp_r3_2 + temp_r5) = *(temp_r3_2 + temp_r5) + M2C_FIELD(phi_r31, u16 *, 0x7C);
            }
            temp_r7 = phi_r31 + 2;
            if ((phi_r28 != 1) && (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 2))) {
                temp_r5_2 = (M2C_FIELD(arg0, s32 *, 0xF4) * 4) + 0x78;
                *(temp_r3_2 + temp_r5_2) = *(temp_r3_2 + temp_r5_2) + M2C_FIELD(temp_r7, u16 *, 0x7C);
            }
            temp_r7_2 = temp_r7 + 2;
            if ((phi_r28 != 2) && (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 4))) {
                temp_r5_3 = (M2C_FIELD(arg0, s32 *, 0xF8) * 4) + 0x78;
                *(temp_r3_2 + temp_r5_3) = *(temp_r3_2 + temp_r5_3) + M2C_FIELD(temp_r7_2, u16 *, 0x7C);
            }
            if ((phi_r28 != 3) && (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 8))) {
                temp_r5_4 = (M2C_FIELD(arg0, s32 *, 0xFC) * 4) + 0x78;
                *(temp_r3_2 + temp_r5_4) = *(temp_r3_2 + temp_r5_4) + M2C_FIELD((temp_r7_2 + 2), u16 *, 0x7C);
            }
            spB0 = sp1C + 0x18;
            spAC = sp18 + 0x10;
            spA8 = phi_r31 + 0x96;
            spA4 = phi_r31 + 0x2E;
            spA0 = phi_r31 + 0x32;
            sp9C = phi_r31 + 0x30;
            sp98 = phi_r31 + 0x34;
            sp94 = phi_r31 + 0x3E;
            sp90 = phi_r31 + 0x40;
            sp8C = phi_r31 + 0x3C;
            sp88 = phi_r31 + 0x46;
            sp84 = phi_r31 + 0x42;
            sp80 = phi_r31 + 0x4A;
            sp7C = phi_r31 + 0x38;
            sp78 = phi_r31 + 0x3A;
            sp74 = phi_r31 + 0x36;
            sp70 = phi_r31 + 0x4C;
            sp6C = phi_r31 + 0x44;
            sp68 = phi_r31 + 0x4E;
            sp64 = phi_r31 + 0x52;
            sp60 = phi_r31 + 0x50;
            sp5C = phi_r31 + 0x54;
            sp58 = phi_r31 + 0x56;
            sp54 = phi_r31 + 0x5A;
            sp50 = phi_r31 + 0x58;
            sp4C = phi_r31 + 0x60;
            sp48 = phi_r31 + 0x64;
            sp44 = phi_r31 + 0x62;
            sp40 = phi_r31 + 0x66;
            sp3C = phi_r31 + 0x68;
            sp38 = phi_r31 + 0x6C;
            sp34 = phi_r31 + 0x6A;
            sp30 = phi_r31 + 0x6E;
            sp2C = phi_r31 + 0x5C;
            sp28 = phi_r31 + 0x70;
            phi_r19 = 0U;
            phi_r22 = 0U;
            phi_r20 = temp_r3_2 + 0xF0;
            do {
                if (phi_r19 <= 0x30U) {
                    switch (*((u8 *)&jumptable_7_data_41C + phi_r22)) { /* switch 1; unable to parse jump table */
                    case 0:                         /* switch 1 */
                        temp_f1 = *phi_r20 + *spB0;
                        *phi_r20 = temp_f1;
                        if (temp_f1 > lbl_7_rodata_184) {
                            *phi_r20 = lbl_7_rodata_184;
                        }
                        break;
                    case 1:                         /* switch 1 */
                        __m2c_bw1 = (*phi_r20);
                        temp_r21 = (*( s32 *)(void *)&__m2c_bw1) + 1;
                        *phi_r20 = (*( f32 *)(void *)&(temp_r21));
                        if (temp_r21 > 0x98967F) {
                            *phi_r20 = 1.4012983e-38f;
                        }
                        break;
                    case 2:                         /* switch 1 */
                        if ((u8) *spAC == 0) {
                            __m2c_bw2 = (*phi_r20);
                            temp_r21_2 = (*( s32 *)(void *)&__m2c_bw2) + 1;
                            *phi_r20 = (*( f32 *)(void *)&(temp_r21_2));
                            if (temp_r21_2 > 0x98967F) {
                                *phi_r20 = 1.4012983e-38f;
                            }
                        }
                        break;
                    case 3:                         /* switch 1 */
                        __m2c_bw4 = (*phi_r20);
                        __m2c_bw3 = (((*( s32 *)(void *)&__m2c_bw4) + *spA8));
                        *phi_r20 = (*( f32 *)(void *)&__m2c_bw3);
                        break;
                    case 4:                         /* switch 1 */
                        if ((s8) M2C_FIELD(phi_r30, u8 *, 0x121) == 0) {
                            __m2c_bw6 = (*phi_r20);
                            __m2c_bw5 = (((*( s32 *)(void *)&__m2c_bw6) + 1));
                            *phi_r20 = (*( f32 *)(void *)&__m2c_bw5);
                        }
                        break;
                    case 5:                         /* switch 1 */
                        if ((s32) M2C_FIELD(phi_r30, u8 *, 0x121) == 1) {
                            __m2c_bw8 = (*phi_r20);
                            __m2c_bw7 = (((*( s32 *)(void *)&__m2c_bw8) + 1));
                            *phi_r20 = (*( f32 *)(void *)&__m2c_bw7);
                        }
                        break;
                    case 6:                         /* switch 1 */
                        if ((s32) M2C_FIELD(phi_r30, u8 *, 0x121) == 2) {
                            __m2c_bw10 = (*phi_r20);
                            __m2c_bw9 = (((*( s32 *)(void *)&__m2c_bw10) + 1));
                            *phi_r20 = (*( f32 *)(void *)&__m2c_bw9);
                        }
                        break;
                    case 7:                         /* switch 1 */
                        if ((s32) M2C_FIELD(phi_r30, u8 *, 0x121) == 3) {
                            __m2c_bw12 = (*phi_r20);
                            __m2c_bw11 = (((*( s32 *)(void *)&__m2c_bw12) + 1));
                            *phi_r20 = (*( f32 *)(void *)&__m2c_bw11);
                        }
                        break;
                    case 8:                         /* switch 1 */
                        if ((s32) M2C_FIELD(phi_r30, u8 *, 0x121) == 4) {
                            __m2c_bw14 = (*phi_r20);
                            __m2c_bw13 = (((*( s32 *)(void *)&__m2c_bw14) + 1));
                            *phi_r20 = (*( f32 *)(void *)&__m2c_bw13);
                        }
                        break;
                    case 9:                         /* switch 1 */
                        if ((s32) M2C_FIELD(phi_r30, u8 *, 0x121) == 5) {
                            __m2c_bw16 = (*phi_r20);
                            __m2c_bw15 = (((*( s32 *)(void *)&__m2c_bw16) + 1));
                            *phi_r20 = (*( f32 *)(void *)&__m2c_bw15);
                        }
                        break;
                    case 10:                        /* switch 1 */
                        if (phi_r28 != 0) {
                            __m2c_bw18 = (*phi_r20);
                            __m2c_bw17 = (((*( s32 *)(void *)&__m2c_bw18) + M2C_FIELD(phi_r31, u16 *, 0x7C)));
                            *phi_r20 = (*( f32 *)(void *)&__m2c_bw17);
                        }
                        temp_r21_3 = phi_r31 + 2;
                        if (phi_r28 != 1) {
                            __m2c_bw20 = (*phi_r20);
                            __m2c_bw19 = (((*( s32 *)(void *)&__m2c_bw20) + M2C_FIELD(temp_r21_3, u16 *, 0x7C)));
                            *phi_r20 = (*( f32 *)(void *)&__m2c_bw19);
                        }
                        temp_r21_4 = temp_r21_3 + 2;
                        if (phi_r28 != 2) {
                            __m2c_bw22 = (*phi_r20);
                            __m2c_bw21 = (((*( s32 *)(void *)&__m2c_bw22) + M2C_FIELD(temp_r21_4, u16 *, 0x7C)));
                            *phi_r20 = (*( f32 *)(void *)&__m2c_bw21);
                        }
                        if (phi_r28 != 3) {
                            __m2c_bw24 = (*phi_r20);
                            __m2c_bw23 = (((*( s32 *)(void *)&__m2c_bw24) + M2C_FIELD((temp_r21_4 + 2), u16 *, 0x7C)));
                            *phi_r20 = (*( f32 *)(void *)&__m2c_bw23);
                        }
                        break;
                    case 11:                        /* switch 1 */
                        if (phi_r28 != 0) {
                            __m2c_bw26 = (*phi_r20);
                            __m2c_bw25 = (((*( s32 *)(void *)&__m2c_bw26) + M2C_FIELD(phi_r29, u16 *, 0x7C)));
                            *phi_r20 = (*( f32 *)(void *)&__m2c_bw25);
                        }
                        temp_r21_5 = phi_r29 + 0x74;
                        if (phi_r28 != 1) {
                            __m2c_bw28 = (*phi_r20);
                            __m2c_bw27 = (((*( s32 *)(void *)&__m2c_bw28) + M2C_FIELD(temp_r21_5, u16 *, 0x7C)));
                            *phi_r20 = (*( f32 *)(void *)&__m2c_bw27);
                        }
                        temp_r21_6 = temp_r21_5 + 0x74;
                        if (phi_r28 != 2) {
                            __m2c_bw30 = (*phi_r20);
                            __m2c_bw29 = (((*( s32 *)(void *)&__m2c_bw30) + M2C_FIELD(temp_r21_6, u16 *, 0x7C)));
                            *phi_r20 = (*( f32 *)(void *)&__m2c_bw29);
                        }
                        if (phi_r28 != 3) {
                            __m2c_bw32 = (*phi_r20);
                            __m2c_bw31 = (((*( s32 *)(void *)&__m2c_bw32) + M2C_FIELD((temp_r21_6 + 0x74), u16 *, 0x7C)));
                            *phi_r20 = (*( f32 *)(void *)&__m2c_bw31);
                        }
                        break;
                    case 13:                        /* switch 1 */
                        __m2c_bw34 = (*phi_r20);
                        __m2c_bw33 = (((*( s32 *)(void *)&__m2c_bw34) + *spA4));
                        *phi_r20 = (*( f32 *)(void *)&__m2c_bw33);
                        break;
                    case 14:                        /* switch 1 */
                        __m2c_bw36 = (*phi_r20);
                        __m2c_bw35 = ((*sp9C + (*spA0 + *sp98 + (*( s32 *)(void *)&__m2c_bw36))));
                        *phi_r20 = (*( f32 *)(void *)&__m2c_bw35);
                        break;
                    case 15:                        /* switch 1 */
                        __m2c_bw38 = (*phi_r20);
                        __m2c_bw37 = (((*( s32 *)(void *)&__m2c_bw38) + *sp94));
                        *phi_r20 = (*( f32 *)(void *)&__m2c_bw37);
                        break;
                    case 16:                        /* switch 1 */
                        __m2c_bw40 = (*phi_r20);
                        __m2c_bw39 = (((*( s32 *)(void *)&__m2c_bw40) + *sp90));
                        *phi_r20 = (*( f32 *)(void *)&__m2c_bw39);
                        break;
                    case 17:                        /* switch 1 */
                        __m2c_bw42 = (*phi_r20);
                        __m2c_bw41 = (((*( s32 *)(void *)&__m2c_bw42) + *sp8C));
                        *phi_r20 = (*( f32 *)(void *)&__m2c_bw41);
                        break;
                    case 18:                        /* switch 1 */
                        __m2c_bw44 = (*phi_r20);
                        __m2c_bw43 = (((*( s32 *)(void *)&__m2c_bw44) + *sp88));
                        *phi_r20 = (*( f32 *)(void *)&__m2c_bw43);
                        break;
                    case 19:                        /* switch 1 */
                        __m2c_bw46 = (*phi_r20);
                        __m2c_bw45 = (((*( s32 *)(void *)&__m2c_bw46) + *sp84));
                        *phi_r20 = (*( f32 *)(void *)&__m2c_bw45);
                        break;
                    case 20:                        /* switch 1 */
                        __m2c_bw48 = (*phi_r20);
                        __m2c_bw47 = (((*( s32 *)(void *)&__m2c_bw48) + *sp80));
                        *phi_r20 = (*( f32 *)(void *)&__m2c_bw47);
                        break;
                    case 21:                        /* switch 1 */
                        __m2c_bw50 = (*phi_r20);
                        __m2c_bw49 = (((*( s32 *)(void *)&__m2c_bw50) + *sp7C));
                        *phi_r20 = (*( f32 *)(void *)&__m2c_bw49);
                        break;
                    case 22:                        /* switch 1 */
                        __m2c_bw52 = (*phi_r20);
                        __m2c_bw51 = (((*( s32 *)(void *)&__m2c_bw52) + *sp78));
                        *phi_r20 = (*( f32 *)(void *)&__m2c_bw51);
                        break;
                    case 23:                        /* switch 1 */
                        __m2c_bw54 = (*phi_r20);
                        __m2c_bw53 = (((*( s32 *)(void *)&__m2c_bw54) + *sp74));
                        *phi_r20 = (*( f32 *)(void *)&__m2c_bw53);
                        break;
                    case 24:                        /* switch 1 */
                        __m2c_bw56 = (*phi_r20);
                        __m2c_bw55 = (((*( s32 *)(void *)&__m2c_bw56) + *sp70));
                        *phi_r20 = (*( f32 *)(void *)&__m2c_bw55);
                        break;
                    case 25:                        /* switch 1 */
                        __m2c_bw58 = (*phi_r20);
                        __m2c_bw57 = (((*( s32 *)(void *)&__m2c_bw58) + *sp6C));
                        *phi_r20 = (*( f32 *)(void *)&__m2c_bw57);
                        break;
                    case 26:                        /* switch 1 */
                        __m2c_bw60 = (*phi_r20);
                        __m2c_bw59 = (((*( s32 *)(void *)&__m2c_bw60) + *sp68));
                        *phi_r20 = (*( f32 *)(void *)&__m2c_bw59);
                        break;
                    case 27:                        /* switch 1 */
                        __m2c_bw62 = (*phi_r20);
                        __m2c_bw61 = ((*sp60 + (*sp64 + *sp5C + *sp58 + (*( s32 *)(void *)&__m2c_bw62))));
                        *phi_r20 = (*( f32 *)(void *)&__m2c_bw61);
                        break;
                    case 28:                        /* switch 1 */
                        __m2c_bw64 = (*phi_r20);
                        __m2c_bw63 = ((*sp50 + (*sp54 + (*( s32 *)(void *)&__m2c_bw64))));
                        *phi_r20 = (*( f32 *)(void *)&__m2c_bw63);
                        break;
                    case 29:                        /* switch 1 */
                        __m2c_bw66 = (*phi_r20);
                        __m2c_bw65 = (((*( s32 *)(void *)&__m2c_bw66) + *sp4C));
                        *phi_r20 = (*( f32 *)(void *)&__m2c_bw65);
                        break;
                    case 30:                        /* switch 1 */
                        __m2c_bw68 = (*phi_r20);
                        __m2c_bw67 = ((*sp44 + (*sp48 + *sp40 + *sp3C + (*( s32 *)(void *)&__m2c_bw68))));
                        *phi_r20 = (*( f32 *)(void *)&__m2c_bw67);
                        break;
                    case 31:                        /* switch 1 */
                        __m2c_bw70 = (*phi_r20);
                        __m2c_bw69 = ((*sp34 + (*sp38 + (*( s32 *)(void *)&__m2c_bw70))));
                        *phi_r20 = (*( f32 *)(void *)&__m2c_bw69);
                        break;
                    case 32:                        /* switch 1 */
                        __m2c_bw72 = (*phi_r20);
                        __m2c_bw71 = ((*sp2C + (*sp30 + (*( s32 *)(void *)&__m2c_bw72))));
                        *phi_r20 = (*( f32 *)(void *)&__m2c_bw71);
                        break;
                    case 33:                        /* switch 1 */
                        __m2c_bw74 = (*phi_r20);
                        __m2c_bw73 = ((M2C_FIELD(phi_r31, u16 *, 0x5E) + (*sp28 + (*( s32 *)(void *)&__m2c_bw74))));
                        *phi_r20 = (*( f32 *)(void *)&__m2c_bw73);
                        break;
                    case 34:                        /* switch 1 */
                        __m2c_bw76 = (*phi_r20);
                        __m2c_bw75 = (((*( s32 *)(void *)&__m2c_bw76) + M2C_FIELD(phi_r31, u16 *, 0x72)));
                        *phi_r20 = (*( f32 *)(void *)&__m2c_bw75);
                        break;
                    case 35:                        /* switch 1 */
                        __m2c_bw78 = (*phi_r20);
                        __m2c_bw77 = (((*( s32 *)(void *)&__m2c_bw78) + M2C_FIELD(phi_r31, u16 *, 0x74)));
                        *phi_r20 = (*( f32 *)(void *)&__m2c_bw77);
                        break;
                    case 36:                        /* switch 1 */
                        __m2c_bw80 = (*phi_r20);
                        __m2c_bw79 = ((M2C_FIELD(phi_r31, u16 *, 0x76) + (M2C_FIELD(phi_r31, u16 *, 0x78) + (*( s32 *)(void *)&__m2c_bw80))));
                        *phi_r20 = (*( f32 *)(void *)&__m2c_bw79);
                        break;
                    case 37:                        /* switch 1 */
                        __m2c_bw82 = (*phi_r20);
                        __m2c_bw81 = (((*( s32 *)(void *)&__m2c_bw82) + M2C_FIELD(phi_r31, u16 *, 0x7A)));
                        *phi_r20 = (*( f32 *)(void *)&__m2c_bw81);
                        break;
                    case 39:                        /* switch 1 */
                        __m2c_bw84 = (*phi_r20);
                        __m2c_bw83 = (((*( s32 *)(void *)&__m2c_bw84) + M2C_FIELD(phi_r31, u16 *, 0x84)));
                        *phi_r20 = (*( f32 *)(void *)&__m2c_bw83);
                        break;
                    case 40:                        /* switch 1 */
                        __m2c_bw86 = (*phi_r20);
                        __m2c_bw85 = (((*( s32 *)(void *)&__m2c_bw86) + M2C_FIELD(phi_r31, u16 *, 0x86)));
                        *phi_r20 = (*( f32 *)(void *)&__m2c_bw85);
                        break;
                    case 41:                        /* switch 1 */
                        __m2c_bw88 = (*phi_r20);
                        __m2c_bw87 = (((*( s32 *)(void *)&__m2c_bw88) + M2C_FIELD(phi_r31, u16 *, 0x88)));
                        *phi_r20 = (*( f32 *)(void *)&__m2c_bw87);
                        break;
                    case 42:                        /* switch 1 */
                        __m2c_bw90 = (*phi_r20);
                        __m2c_bw89 = (((*( s32 *)(void *)&__m2c_bw90) + M2C_FIELD(phi_r31, u16 *, 0x8A)));
                        *phi_r20 = (*( f32 *)(void *)&__m2c_bw89);
                        break;
                    case 43:                        /* switch 1 */
                        __m2c_bw92 = (*phi_r20);
                        __m2c_bw91 = (((*( s32 *)(void *)&__m2c_bw92) + M2C_FIELD(phi_r31, u16 *, 0x8C)));
                        *phi_r20 = (*( f32 *)(void *)&__m2c_bw91);
                        break;
                    case 44:                        /* switch 1 */
                        __m2c_bw94 = (*phi_r20);
                        __m2c_bw93 = (((*( s32 *)(void *)&__m2c_bw94) + M2C_FIELD(phi_r31, u16 *, 0x8E)));
                        *phi_r20 = (*( f32 *)(void *)&__m2c_bw93);
                        break;
                    case 45:                        /* switch 1 */
                        __m2c_bw96 = (*phi_r20);
                        __m2c_bw95 = (((*( s32 *)(void *)&__m2c_bw96) + M2C_FIELD(phi_r31, u16 *, 0x90)));
                        *phi_r20 = (*( f32 *)(void *)&__m2c_bw95);
                        break;
                    case 46:                        /* switch 1 */
                        __m2c_bw98 = (*phi_r20);
                        __m2c_bw97 = (((*( s32 *)(void *)&__m2c_bw98) + M2C_FIELD(phi_r31, u16 *, 0x92)));
                        *phi_r20 = (*( f32 *)(void *)&__m2c_bw97);
                        break;
                    case 47:                        /* switch 1 */
                        __m2c_bw100 = (*phi_r20);
                        __m2c_bw99 = (((*( s32 *)(void *)&__m2c_bw100) + M2C_FIELD(phi_r31, u16 *, 0x94)));
                        *phi_r20 = (*( f32 *)(void *)&__m2c_bw99);
                        break;
                    case 48:                        /* switch 1 */
                        *phi_r20 += M2C_FIELD(phi_r31, f32 *, 0x98);
                        break;
                    }
                }
                temp_r19 = phi_r19 + 1;
                phi_r19 = (u32) temp_r19;
                phi_r22 += 4;
                phi_r20 += 4;
            } while (temp_r19 < 0x31);
            sp24 = phi_r31 + 0x30;
            phi_r4 = &lbl_7_data_18C;
            phi_r6 = &lbl_7_data_18C;
            phi_r3 = 0U;
            do {
                temp_r0 = M2C_FIELD(phi_r4, u8 *, 0);
                switch ((s8) temp_r0) {             /* switch 2; irregular */
                case 5:                             /* switch 2 */
                    temp_r15 = M2C_FIELD(phi_r4, u8 *, 1);
                    if ((u32) (s8) temp_r15 <= 0x24U) {
                        switch ((s8) temp_r15) {    /* switch 3 */
                        case 1:                     /* switch 3 */
                            if (((u16) *sp24 != 0) || ((u16) M2C_FIELD(phi_r31, u16 *, 0x32) != 0) || ((u16) M2C_FIELD(phi_r31, u16 *, 0x34) != 0)) {
                                M2C_FIELD(phi_r4, u8 *, 2) = (u8) (M2C_FIELD(phi_r4, u8 *, 2) | temp_r3);
                                M2C_FIELD(phi_r6, u8 *, -1) = (u8) (M2C_FIELD(phi_r6, u8 *, -1) | temp_r3);
                            }
                            break;
                        case 19:                    /* switch 3 */
                            if (((u16) M2C_FIELD(phi_r31, u16 *, 0x50) != 0) || ((u16) M2C_FIELD(phi_r31, u16 *, 0x52) != 0) || ((u16) M2C_FIELD(phi_r31, u16 *, 0x54) != 0) || ((u16) M2C_FIELD(phi_r31, u16 *, 0x56) != 0)) {
                                M2C_FIELD(phi_r4, u8 *, 2) = (u8) (M2C_FIELD(phi_r4, u8 *, 2) | temp_r3);
                                M2C_FIELD(phi_r6, u8 *, -1) = (u8) (M2C_FIELD(phi_r6, u8 *, -1) | temp_r3);
                            }
                            break;
                        case 28:                    /* switch 3 */
                            if (((u16) M2C_FIELD(phi_r31, u16 *, 0x62) != 0) || ((u16) M2C_FIELD(phi_r31, u16 *, 0x64) != 0) || ((u16) M2C_FIELD(phi_r31, u16 *, 0x66) != 0) || ((u16) M2C_FIELD(phi_r31, u16 *, 0x68) != 0)) {
                                M2C_FIELD(phi_r4, u8 *, 2) = (u8) (M2C_FIELD(phi_r4, u8 *, 2) | temp_r3);
                                M2C_FIELD(phi_r6, u8 *, -1) = (u8) (M2C_FIELD(phi_r6, u8 *, -1) | temp_r3);
                            }
                            break;
                        case 23:                    /* switch 3 */
                            if (((u16) M2C_FIELD(phi_r31, u16 *, 0x5C) != 0) || ((u16) M2C_FIELD(phi_r31, u16 *, 0x6E) != 0)) {
                                M2C_FIELD(phi_r4, u8 *, 2) = (u8) (M2C_FIELD(phi_r4, u8 *, 2) | temp_r3);
                                M2C_FIELD(phi_r6, u8 *, -1) = (u8) (M2C_FIELD(phi_r6, u8 *, -1) | temp_r3);
                            }
                            break;
                        case 24:                    /* switch 3 */
                            if (((u16) M2C_FIELD(phi_r31, u16 *, 0x5E) != 0) || ((u16) M2C_FIELD(phi_r31, u16 *, 0x70) != 0)) {
                                M2C_FIELD(phi_r4, u8 *, 2) = (u8) (M2C_FIELD(phi_r4, u8 *, 2) | temp_r3);
                                M2C_FIELD(phi_r6, u8 *, -1) = (u8) (M2C_FIELD(phi_r6, u8 *, -1) | temp_r3);
                            }
                            break;
                        case 36:                    /* switch 3 */
                            if (((u16) M2C_FIELD(phi_r31, u16 *, 0x76) != 0) || ((u16) M2C_FIELD(phi_r31, u16 *, 0x78) != 0)) {
                                M2C_FIELD(phi_r4, u8 *, 2) = (u8) (M2C_FIELD(phi_r4, u8 *, 2) | temp_r3);
                                M2C_FIELD(phi_r6, u8 *, -1) = (u8) (M2C_FIELD(phi_r6, u8 *, -1) | temp_r3);
                            }
                            break;
                        }
                    } else {
                    case 0:                         /* switch 3 */
                    case 2:                         /* switch 3 */
                    case 3:                         /* switch 3 */
                    case 4:                         /* switch 3 */
                    case 5:                         /* switch 3 */
                    case 6:                         /* switch 3 */
                    case 7:                         /* switch 3 */
                    case 8:                         /* switch 3 */
                    case 9:                         /* switch 3 */
                    case 10:                        /* switch 3 */
                    case 11:                        /* switch 3 */
                    case 12:                        /* switch 3 */
                    case 13:                        /* switch 3 */
                    case 14:                        /* switch 3 */
                    case 15:                        /* switch 3 */
                    case 16:                        /* switch 3 */
                    case 17:                        /* switch 3 */
                    case 18:                        /* switch 3 */
                    case 20:                        /* switch 3 */
                    case 21:                        /* switch 3 */
                    case 22:                        /* switch 3 */
                    case 25:                        /* switch 3 */
                    case 26:                        /* switch 3 */
                    case 27:                        /* switch 3 */
                    case 29:                        /* switch 3 */
                    case 30:                        /* switch 3 */
                    case 31:                        /* switch 3 */
                    case 32:                        /* switch 3 */
                    case 33:                        /* switch 3 */
                    case 34:                        /* switch 3 */
                    case 35:                        /* switch 3 */
                        if ((u16) *(phi_r31 + (((s8) temp_r15 * 2) + 0x2E)) != 0) {
                            M2C_FIELD(phi_r4, u8 *, 2) = (u8) (M2C_FIELD(phi_r4, u8 *, 2) | temp_r3);
                            M2C_FIELD(phi_r6, u8 *, -1) = (u8) (M2C_FIELD(phi_r6, u8 *, -1) | temp_r3);
                        }
                    }
                    break;
                case 4:                             /* switch 2 */
                    if ((u16) *(phi_r31 + (((s8) M2C_FIELD(phi_r4, u8 *, 1) * 2) + 0x84)) != 0) {
                        M2C_FIELD(phi_r4, u8 *, 2) = (u8) (M2C_FIELD(phi_r4, u8 *, 2) | temp_r3);
                        M2C_FIELD(phi_r6, u8 *, -1) = (u8) (M2C_FIELD(phi_r6, u8 *, -1) | temp_r3);
                    }
                    break;
                case 2:                             /* switch 2 */
                    if ((s32) M2C_FIELD(phi_r4, u8 *, 1) != 1) {
                        M2C_FIELD(phi_r4, u8 *, 2) = (u8) (M2C_FIELD(phi_r4, u8 *, 2) | temp_r3);
                        M2C_FIELD(phi_r6, u8 *, -1) = (u8) (M2C_FIELD(phi_r6, u8 *, -1) | temp_r3);
                    } else if ((s32) M2C_FIELD(spB4, u8 *, 6) == 7) {
                        M2C_FIELD(phi_r4, u8 *, 2) = (u8) (M2C_FIELD(phi_r4, u8 *, 2) | temp_r3);
                        M2C_FIELD(phi_r6, u8 *, -1) = (u8) (M2C_FIELD(phi_r6, u8 *, -1) | temp_r3);
                    }
                    break;
                case 3:                             /* switch 2 */
                    M2C_FIELD(phi_r4, u8 *, 2) = (u8) (M2C_FIELD(phi_r4, u8 *, 2) | temp_r3);
                    M2C_FIELD(phi_r6, u8 *, -1) = (u8) (M2C_FIELD(phi_r6, u8 *, -1) | temp_r3);
                    break;
                case 0:                             /* switch 2 */
                    M2C_FIELD(phi_r4, u8 *, 2) = (u8) (M2C_FIELD(phi_r4, u8 *, 2) | temp_r3);
                    break;
                }
                temp_r3_3 = phi_r3 + 1;
                phi_r4 += 3;
                phi_r6 += 3;
                phi_r3 = temp_r3_3;
            } while (temp_r3_3 < 0x4CU);
        }
        temp_r28 = phi_r28 + 1;
        sp1C += 4;
        sp18 += 1;
        sp20 += 4;
        phi_r28 = temp_r28;
        phi_r31 += 0x74;
        phi_r30 += 0x3C;
        phi_r29 += 2;
    } while (temp_r28 < 4);
}