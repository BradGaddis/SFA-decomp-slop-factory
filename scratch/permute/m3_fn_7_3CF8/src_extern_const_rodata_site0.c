#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_7_data_18C;
__declspec(section ".data") extern const f32 lbl_7_rodata_184;
extern M2C_UNK lbl_802995E0;
extern M2C_UNK lbl_8029E460;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802A2E54;

    extern M2C_UNK jumptable_7_data_41C;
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
    do {
        temp_r3 = 1 << var_r28;
        if (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & temp_r3) {
            temp_r3_2 = (unsigned char *) (fn_8001CAB4(M2C_FIELD(sp20, s32 *, 0xF0)));
            M2C_FIELD(temp_r3_2, s32 *, 0x74) = (s32) (M2C_FIELD(temp_r3_2, s32 *, 0x74) + 1);
            M2C_FIELD(temp_r3_2, s32 *, 0x70) = (s32) ((f32) M2C_FIELD(temp_r3_2, s32 *, 0x70) + M2C_FIELD(sp1C, f32 *, 0x18));
            if ((var_r28 != 0) && (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 << 0))) {
                temp_r5 = (M2C_FIELD(arg0, s32 *, 0xF0) * 4) + 0x78;
                *(temp_r3_2 + temp_r5) = *(temp_r3_2 + temp_r5) + M2C_FIELD(var_r31, u16 *, 0x7C);
            }
            temp_r7 = (unsigned char *) (var_r31 + 2);
            if ((var_r28 != 1) && (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 2))) {
                temp_r5_2 = (M2C_FIELD(arg0, s32 *, 0xF4) * 4) + 0x78;
                *(temp_r3_2 + temp_r5_2) = *(temp_r3_2 + temp_r5_2) + M2C_FIELD(temp_r7, u16 *, 0x7C);
            }
            temp_r7_2 = temp_r7 + 2;
            if ((var_r28 != 2) && (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 4))) {
                temp_r5_3 = (M2C_FIELD(arg0, s32 *, 0xF8) * 4) + 0x78;
                *(temp_r3_2 + temp_r5_3) = *(temp_r3_2 + temp_r5_3) + M2C_FIELD(temp_r7_2, u16 *, 0x7C);
            }
            if ((var_r28 != 3) && (M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 * 8))) {
                temp_r5_4 = (M2C_FIELD(arg0, s32 *, 0xFC) * 4) + 0x78;
                *(temp_r3_2 + temp_r5_4) = *(temp_r3_2 + temp_r5_4) + M2C_FIELD((temp_r7_2 + 2), u16 *, 0x7C);
            }
            var_r20 = (float *) (temp_r3_2 + 0xF0);
            var_r19 = 0U;
            spB0 = (float *) (sp1C + 0x18);
            var_r22 = 0;
            spAC = (unsigned char *) (sp18 + 0x10);
            spA8 = (unsigned short *) (var_r31 + 0x96);
            spA4 = (unsigned short *) (var_r31 + 0x2E);
            spA0 = (unsigned short *) (var_r31 + 0x32);
            sp9C = (unsigned short *) (var_r31 + 0x30);
            sp98 = (unsigned short *) (var_r31 + 0x34);
            sp94 = (unsigned short *) (var_r31 + 0x3E);
            sp90 = (unsigned short *) (var_r31 + 0x40);
            sp8C = (unsigned short *) (var_r31 + 0x3C);
            sp88 = (unsigned short *) (var_r31 + 0x46);
            sp84 = (unsigned short *) (var_r31 + 0x42);
            sp80 = (unsigned short *) (var_r31 + 0x4A);
            sp7C = (unsigned short *) (var_r31 + 0x38);
            sp78 = (unsigned short *) (var_r31 + 0x3A);
            sp74 = (unsigned short *) (var_r31 + 0x36);
            sp70 = (unsigned short *) (var_r31 + 0x4C);
            sp6C = (unsigned short *) (var_r31 + 0x44);
            sp68 = (unsigned short *) (var_r31 + 0x4E);
            sp64 = (unsigned short *) (var_r31 + 0x52);
            sp60 = (unsigned short *) (var_r31 + 0x50);
            sp5C = (unsigned short *) (var_r31 + 0x54);
            sp58 = (unsigned short *) (var_r31 + 0x56);
            sp54 = (unsigned short *) (var_r31 + 0x5A);
            sp50 = (unsigned short *) (var_r31 + 0x58);
            sp4C = (unsigned short *) (var_r31 + 0x60);
            sp48 = (unsigned short *) (var_r31 + 0x64);
            sp44 = (unsigned short *) (var_r31 + 0x62);
            sp40 = (unsigned short *) (var_r31 + 0x66);
            sp3C = (unsigned short *) (var_r31 + 0x68);
            sp38 = (unsigned short *) (var_r31 + 0x6C);
            sp34 = (unsigned short *) (var_r31 + 0x6A);
            sp30 = (unsigned short *) (var_r31 + 0x6E);
            sp2C = (unsigned short *) (var_r31 + 0x5C);
            sp28 = (unsigned short *) (var_r31 + 0x70);
            do {
                if (var_r19 <= 0x30U) {
                    switch (*((u8 *)&jumptable_7_data_41C + var_r22)) { /* switch 1; unable to parse jump table */
                    case 0:                         /* switch 1 */
                        temp_f1 = *var_r20 + *spB0;
                        *var_r20 = temp_f1;
                        if (temp_f1 > lbl_7_rodata_184) {
                            *var_r20 = lbl_7_rodata_184;
                        }
                        break;
                    case 1:                         /* switch 1 */
                        temp_r21 = M2C_BITWISE(s32, *var_r20) + 1;
                        *var_r20 = M2C_BITWISE(f32, temp_r21);
                        if (temp_r21 > 0x98967F) {
                            *var_r20 = 1.4012983e-38f;
                        }
                        break;
                    case 2:                         /* switch 1 */
                        if ((u8) *spAC == 0) {
                            temp_r21_2 = M2C_BITWISE(s32, *var_r20) + 1;
                            *var_r20 = M2C_BITWISE(f32, temp_r21_2);
                            if (temp_r21_2 > 0x98967F) {
                                *var_r20 = 1.4012983e-38f;
                            }
                        }
                        break;
                    case 3:                         /* switch 1 */
                        *var_r20 = M2C_BITWISE(f32, (M2C_BITWISE(s32, *var_r20) + *spA8));
                        break;
                    case 4:                         /* switch 1 */
                        if ((s8) M2C_FIELD(var_r30, u8 *, 0x121) == 0) {
                            *var_r20 = M2C_BITWISE(f32, (M2C_BITWISE(s32, *var_r20) + 1));
                        }
                        break;
                    case 5:                         /* switch 1 */
                        if ((s32) M2C_FIELD(var_r30, u8 *, 0x121) == 1) {
                            *var_r20 = M2C_BITWISE(f32, (M2C_BITWISE(s32, *var_r20) + 1));
                        }
                        break;
                    case 6:                         /* switch 1 */
                        if ((s32) M2C_FIELD(var_r30, u8 *, 0x121) == 2) {
                            *var_r20 = M2C_BITWISE(f32, (M2C_BITWISE(s32, *var_r20) + 1));
                        }
                        break;
                    case 7:                         /* switch 1 */
                        if ((s32) M2C_FIELD(var_r30, u8 *, 0x121) == 3) {
                            *var_r20 = M2C_BITWISE(f32, (M2C_BITWISE(s32, *var_r20) + 1));
                        }
                        break;
                    case 8:                         /* switch 1 */
                        if ((s32) M2C_FIELD(var_r30, u8 *, 0x121) == 4) {
                            *var_r20 = M2C_BITWISE(f32, (M2C_BITWISE(s32, *var_r20) + 1));
                        }
                        break;
                    case 9:                         /* switch 1 */
                        if ((s32) M2C_FIELD(var_r30, u8 *, 0x121) == 5) {
                            *var_r20 = M2C_BITWISE(f32, (M2C_BITWISE(s32, *var_r20) + 1));
                        }
                        break;
                    case 10:                        /* switch 1 */
                        if (var_r28 != 0) {
                            *var_r20 = M2C_BITWISE(f32, (M2C_BITWISE(s32, *var_r20) + M2C_FIELD(var_r31, u16 *, 0x7C)));
                        }
                        temp_r21_3 = (unsigned char *) (var_r31 + 2);
                        if (var_r28 != 1) {
                            *var_r20 = M2C_BITWISE(f32, (M2C_BITWISE(s32, *var_r20) + M2C_FIELD(temp_r21_3, u16 *, 0x7C)));
                        }
                        temp_r21_4 = temp_r21_3 + 2;
                        if (var_r28 != 2) {
                            *var_r20 = M2C_BITWISE(f32, (M2C_BITWISE(s32, *var_r20) + M2C_FIELD(temp_r21_4, u16 *, 0x7C)));
                        }
                        if (var_r28 != 3) {
                            *var_r20 = M2C_BITWISE(f32, (M2C_BITWISE(s32, *var_r20) + M2C_FIELD((temp_r21_4 + 2), u16 *, 0x7C)));
                        }
                        break;
                    case 11:                        /* switch 1 */
                        if (var_r28 != 0) {
                            *var_r20 = M2C_BITWISE(f32, (M2C_BITWISE(s32, *var_r20) + M2C_FIELD(var_r29, u16 *, 0x7C)));
                        }
                        temp_r21_5 = (unsigned char *) (var_r29 + 0x74);
                        if (var_r28 != 1) {
                            *var_r20 = M2C_BITWISE(f32, (M2C_BITWISE(s32, *var_r20) + M2C_FIELD(temp_r21_5, u16 *, 0x7C)));
                        }
                        temp_r21_6 = temp_r21_5 + 0x74;
                        if (var_r28 != 2) {
                            *var_r20 = M2C_BITWISE(f32, (M2C_BITWISE(s32, *var_r20) + M2C_FIELD(temp_r21_6, u16 *, 0x7C)));
                        }
                        if (var_r28 != 3) {
                            *var_r20 = M2C_BITWISE(f32, (M2C_BITWISE(s32, *var_r20) + M2C_FIELD((temp_r21_6 + 0x74), u16 *, 0x7C)));
                        }
                        break;
                    case 13:                        /* switch 1 */
                        *var_r20 = M2C_BITWISE(f32, (M2C_BITWISE(s32, *var_r20) + *spA4));
                        break;
                    case 14:                        /* switch 1 */
                        *var_r20 = M2C_BITWISE(f32, (*sp9C + (*spA0 + *sp98 + M2C_BITWISE(s32, *var_r20))));
                        break;
                    case 15:                        /* switch 1 */
                        *var_r20 = M2C_BITWISE(f32, (M2C_BITWISE(s32, *var_r20) + *sp94));
                        break;
                    case 16:                        /* switch 1 */
                        *var_r20 = M2C_BITWISE(f32, (M2C_BITWISE(s32, *var_r20) + *sp90));
                        break;
                    case 17:                        /* switch 1 */
                        *var_r20 = M2C_BITWISE(f32, (M2C_BITWISE(s32, *var_r20) + *sp8C));
                        break;
                    case 18:                        /* switch 1 */
                        *var_r20 = M2C_BITWISE(f32, (M2C_BITWISE(s32, *var_r20) + *sp88));
                        break;
                    case 19:                        /* switch 1 */
                        *var_r20 = M2C_BITWISE(f32, (M2C_BITWISE(s32, *var_r20) + *sp84));
                        break;
                    case 20:                        /* switch 1 */
                        *var_r20 = M2C_BITWISE(f32, (M2C_BITWISE(s32, *var_r20) + *sp80));
                        break;
                    case 21:                        /* switch 1 */
                        *var_r20 = M2C_BITWISE(f32, (M2C_BITWISE(s32, *var_r20) + *sp7C));
                        break;
                    case 22:                        /* switch 1 */
                        *var_r20 = M2C_BITWISE(f32, (M2C_BITWISE(s32, *var_r20) + *sp78));
                        break;
                    case 23:                        /* switch 1 */
                        *var_r20 = M2C_BITWISE(f32, (M2C_BITWISE(s32, *var_r20) + *sp74));
                        break;
                    case 24:                        /* switch 1 */
                        *var_r20 = M2C_BITWISE(f32, (M2C_BITWISE(s32, *var_r20) + *sp70));
                        break;
                    case 25:                        /* switch 1 */
                        *var_r20 = M2C_BITWISE(f32, (M2C_BITWISE(s32, *var_r20) + *sp6C));
                        break;
                    case 26:                        /* switch 1 */
                        *var_r20 = M2C_BITWISE(f32, (M2C_BITWISE(s32, *var_r20) + *sp68));
                        break;
                    case 27:                        /* switch 1 */
                        *var_r20 = M2C_BITWISE(f32, (*sp60 + (*sp64 + *sp5C + *sp58 + M2C_BITWISE(s32, *var_r20))));
                        break;
                    case 28:                        /* switch 1 */
                        *var_r20 = M2C_BITWISE(f32, (*sp50 + (*sp54 + M2C_BITWISE(s32, *var_r20))));
                        break;
                    case 29:                        /* switch 1 */
                        *var_r20 = M2C_BITWISE(f32, (M2C_BITWISE(s32, *var_r20) + *sp4C));
                        break;
                    case 30:                        /* switch 1 */
                        *var_r20 = M2C_BITWISE(f32, (*sp44 + (*sp48 + *sp40 + *sp3C + M2C_BITWISE(s32, *var_r20))));
                        break;
                    case 31:                        /* switch 1 */
                        *var_r20 = M2C_BITWISE(f32, (*sp34 + (*sp38 + M2C_BITWISE(s32, *var_r20))));
                        break;
                    case 32:                        /* switch 1 */
                        *var_r20 = M2C_BITWISE(f32, (*sp2C + (*sp30 + M2C_BITWISE(s32, *var_r20))));
                        break;
                    case 33:                        /* switch 1 */
                        *var_r20 = M2C_BITWISE(f32, (M2C_FIELD(var_r31, u16 *, 0x5E) + (*sp28 + M2C_BITWISE(s32, *var_r20))));
                        break;
                    case 34:                        /* switch 1 */
                        *var_r20 = M2C_BITWISE(f32, (M2C_BITWISE(s32, *var_r20) + M2C_FIELD(var_r31, u16 *, 0x72)));
                        break;
                    case 35:                        /* switch 1 */
                        *var_r20 = M2C_BITWISE(f32, (M2C_BITWISE(s32, *var_r20) + M2C_FIELD(var_r31, u16 *, 0x74)));
                        break;
                    case 36:                        /* switch 1 */
                        *var_r20 = M2C_BITWISE(f32, (M2C_FIELD(var_r31, u16 *, 0x76) + (M2C_FIELD(var_r31, u16 *, 0x78) + M2C_BITWISE(s32, *var_r20))));
                        break;
                    case 37:                        /* switch 1 */
                        *var_r20 = M2C_BITWISE(f32, (M2C_BITWISE(s32, *var_r20) + M2C_FIELD(var_r31, u16 *, 0x7A)));
                        break;
                    case 39:                        /* switch 1 */
                        *var_r20 = M2C_BITWISE(f32, (M2C_BITWISE(s32, *var_r20) + M2C_FIELD(var_r31, u16 *, 0x84)));
                        break;
                    case 40:                        /* switch 1 */
                        *var_r20 = M2C_BITWISE(f32, (M2C_BITWISE(s32, *var_r20) + M2C_FIELD(var_r31, u16 *, 0x86)));
                        break;
                    case 41:                        /* switch 1 */
                        *var_r20 = M2C_BITWISE(f32, (M2C_BITWISE(s32, *var_r20) + M2C_FIELD(var_r31, u16 *, 0x88)));
                        break;
                    case 42:                        /* switch 1 */
                        *var_r20 = M2C_BITWISE(f32, (M2C_BITWISE(s32, *var_r20) + M2C_FIELD(var_r31, u16 *, 0x8A)));
                        break;
                    case 43:                        /* switch 1 */
                        *var_r20 = M2C_BITWISE(f32, (M2C_BITWISE(s32, *var_r20) + M2C_FIELD(var_r31, u16 *, 0x8C)));
                        break;
                    case 44:                        /* switch 1 */
                        *var_r20 = M2C_BITWISE(f32, (M2C_BITWISE(s32, *var_r20) + M2C_FIELD(var_r31, u16 *, 0x8E)));
                        break;
                    case 45:                        /* switch 1 */
                        *var_r20 = M2C_BITWISE(f32, (M2C_BITWISE(s32, *var_r20) + M2C_FIELD(var_r31, u16 *, 0x90)));
                        break;
                    case 46:                        /* switch 1 */
                        *var_r20 = M2C_BITWISE(f32, (M2C_BITWISE(s32, *var_r20) + M2C_FIELD(var_r31, u16 *, 0x92)));
                        break;
                    case 47:                        /* switch 1 */
                        *var_r20 = M2C_BITWISE(f32, (M2C_BITWISE(s32, *var_r20) + M2C_FIELD(var_r31, u16 *, 0x94)));
                        break;
                    case 48:                        /* switch 1 */
                        *var_r20 += M2C_FIELD(var_r31, f32 *, 0x98);
                        break;
                    }
                }
                var_r19 += 1;
                var_r20 += 4;
                var_r22 += 4;
            } while ((s32) var_r19 < 0x31);
            var_r6 = &lbl_7_data_18C;
            sp24 = (unsigned short *) (var_r31 + 0x30);
            var_r4 = &lbl_7_data_18C;
            var_r3 = 0U;
            do {
                temp_r0 = M2C_FIELD(var_r4, u8 *, 0);
                switch ((s8) temp_r0) {             /* switch 2; irregular */
                case 5:                             /* switch 2 */
                    temp_r15 = M2C_FIELD(var_r4, u8 *, 1);
                    switch ((s8) temp_r15) {        /* switch 3 */
                    case 1:                         /* switch 3 */
                        if (((u16) *sp24 != 0) || ((u16) M2C_FIELD(var_r31, u16 *, 0x32) != 0) || ((u16) M2C_FIELD(var_r31, u16 *, 0x34) != 0)) {
                            M2C_FIELD(var_r4, u8 *, 2) = (u8) (M2C_FIELD(var_r4, u8 *, 2) | temp_r3);
                            M2C_FIELD(var_r6, u8 *, -1) = (u8) (M2C_FIELD(var_r6, u8 *, -1) | temp_r3);
                        }
                        break;
                    case 19:                        /* switch 3 */
                        if (((u16) M2C_FIELD(var_r31, u16 *, 0x50) != 0) || ((u16) M2C_FIELD(var_r31, u16 *, 0x52) != 0) || ((u16) M2C_FIELD(var_r31, u16 *, 0x54) != 0) || ((u16) M2C_FIELD(var_r31, u16 *, 0x56) != 0)) {
                            M2C_FIELD(var_r4, u8 *, 2) = (u8) (M2C_FIELD(var_r4, u8 *, 2) | temp_r3);
                            M2C_FIELD(var_r6, u8 *, -1) = (u8) (M2C_FIELD(var_r6, u8 *, -1) | temp_r3);
                        }
                        break;
                    case 28:                        /* switch 3 */
                        if (((u16) M2C_FIELD(var_r31, u16 *, 0x62) != 0) || ((u16) M2C_FIELD(var_r31, u16 *, 0x64) != 0) || ((u16) M2C_FIELD(var_r31, u16 *, 0x66) != 0) || ((u16) M2C_FIELD(var_r31, u16 *, 0x68) != 0)) {
                            M2C_FIELD(var_r4, u8 *, 2) = (u8) (M2C_FIELD(var_r4, u8 *, 2) | temp_r3);
                            M2C_FIELD(var_r6, u8 *, -1) = (u8) (M2C_FIELD(var_r6, u8 *, -1) | temp_r3);
                        }
                        break;
                    case 23:                        /* switch 3 */
                        if (((u16) M2C_FIELD(var_r31, u16 *, 0x5C) != 0) || ((u16) M2C_FIELD(var_r31, u16 *, 0x6E) != 0)) {
                            M2C_FIELD(var_r4, u8 *, 2) = (u8) (M2C_FIELD(var_r4, u8 *, 2) | temp_r3);
                            M2C_FIELD(var_r6, u8 *, -1) = (u8) (M2C_FIELD(var_r6, u8 *, -1) | temp_r3);
                        }
                        break;
                    case 24:                        /* switch 3 */
                        if (((u16) M2C_FIELD(var_r31, u16 *, 0x5E) != 0) || ((u16) M2C_FIELD(var_r31, u16 *, 0x70) != 0)) {
                            M2C_FIELD(var_r4, u8 *, 2) = (u8) (M2C_FIELD(var_r4, u8 *, 2) | temp_r3);
                            M2C_FIELD(var_r6, u8 *, -1) = (u8) (M2C_FIELD(var_r6, u8 *, -1) | temp_r3);
                        }
                        break;
                    case 36:                        /* switch 3 */
                        if (((u16) M2C_FIELD(var_r31, u16 *, 0x76) != 0) || ((u16) M2C_FIELD(var_r31, u16 *, 0x78) != 0)) {
                            M2C_FIELD(var_r4, u8 *, 2) = (u8) (M2C_FIELD(var_r4, u8 *, 2) | temp_r3);
                            M2C_FIELD(var_r6, u8 *, -1) = (u8) (M2C_FIELD(var_r6, u8 *, -1) | temp_r3);
                        }
                        break;
                    default:                        /* switch 3 */
                        if ((u16) *(var_r31 + (((s8) temp_r15 * 2) + 0x2E)) != 0) {
                            M2C_FIELD(var_r4, u8 *, 2) = (u8) (M2C_FIELD(var_r4, u8 *, 2) | temp_r3);
                            M2C_FIELD(var_r6, u8 *, -1) = (u8) (M2C_FIELD(var_r6, u8 *, -1) | temp_r3);
                        }
                        break;
                    }
                    break;
                case 4:                             /* switch 2 */
                    if ((u16) *(var_r31 + (((s8) M2C_FIELD(var_r4, u8 *, 1) * 2) + 0x84)) != 0) {
                        M2C_FIELD(var_r4, u8 *, 2) = (u8) (M2C_FIELD(var_r4, u8 *, 2) | temp_r3);
                        M2C_FIELD(var_r6, u8 *, -1) = (u8) (M2C_FIELD(var_r6, u8 *, -1) | temp_r3);
                    }
                    break;
                case 2:                             /* switch 2 */
                    if ((s32) M2C_FIELD(var_r4, u8 *, 1) != 1) {
                        M2C_FIELD(var_r4, u8 *, 2) = (u8) (M2C_FIELD(var_r4, u8 *, 2) | temp_r3);
                        M2C_FIELD(var_r6, u8 *, -1) = (u8) (M2C_FIELD(var_r6, u8 *, -1) | temp_r3);
                    } else if ((s32) M2C_FIELD(spB4, u8 *, 6) == 7) {
                        M2C_FIELD(var_r4, u8 *, 2) = (u8) (M2C_FIELD(var_r4, u8 *, 2) | temp_r3);
                        M2C_FIELD(var_r6, u8 *, -1) = (u8) (M2C_FIELD(var_r6, u8 *, -1) | temp_r3);
                    }
                    break;
                case 3:                             /* switch 2 */
                    M2C_FIELD(var_r4, u8 *, 2) = (u8) (M2C_FIELD(var_r4, u8 *, 2) | temp_r3);
                    M2C_FIELD(var_r6, u8 *, -1) = (u8) (M2C_FIELD(var_r6, u8 *, -1) | temp_r3);
                    break;
                case 0:                             /* switch 2 */
                    M2C_FIELD(var_r4, u8 *, 2) = (u8) (M2C_FIELD(var_r4, u8 *, 2) | temp_r3);
                    break;
                }
                var_r3 += 1;
                var_r4 += 3;
                var_r6 += 3;
            } while (var_r3 < 0x4CU);
        }
        var_r28 += 1;
        var_r31 += 0x74;
        var_r30 += 0x3C;
        sp1C += 4;
        var_r29 += 2;
        sp18 += 1;
        sp20 += 4;
    } while (var_r28 < 4);
}
