#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8025A8C0;
__declspec(section ".data") extern M2C_UNK lbl_8025A910;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern const f32 lbl_80389208;
extern const f32 lbl_8038920C;
extern const f32 lbl_80389218;
extern const f32 lbl_8038921C;
extern f32 lbl_8038922C;
extern const f32 lbl_80389230;
extern const f32 lbl_80389238;
extern f32 lbl_80389258;
extern f32 lbl_8038925C;
extern const f32 lbl_80389260;
extern f32 lbl_80389264;

u32 fn_800C71EC(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    s32 sp8;
    f32 __attribute__((aligned(16))) temp_f0;
    f32 __attribute__((aligned(16))) temp_f0_2;
    f32 __attribute__((aligned(16))) temp_f24;
    f32 __attribute__((aligned(16))) temp_f26;
    f32 __attribute__((aligned(16))) temp_f26_2;
    f32 temp_f26_3;
    f32 temp_f27;
    f32 temp_f27_2;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f31;
    f32 temp_f5;
    f32 temp_f5_2;
    s32 temp_ctr;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r22;
    s32 temp_r22_2;
    s32 temp_r23;
    s32 temp_r24;
    s32 temp_r24_2;
    s32 temp_r25;
    s32 temp_r25_2;
    s32 temp_r26;
    s32 temp_r28;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r6;
    s32 temp_ret;
    u8 *phi_r29;
    s32 temp_ret_3;
    s32 temp_ret_4;
    u32 temp_r0;
    u32 temp_r3_5;
    u32 temp_r4_3;
    u32 temp_r5_2;
    u8 *temp_r3;
    u8 *temp_r5;
    u8 temp_r3_2;
    u8 temp_r4;
    u8 temp_r4_2;
    u8 temp_r6_2;
    s32 phi_r22;
    u8 *phi_r23;
    s32 phi_r4;
    s32 phi_r23_2;
    s32 phi_r22_2;
    u8 *phi_r3;
    s32 phi_ctr;
    s32 phi_r4_2;
    u8 *phi_r5;
    u8 *phi_r5_2;
    s32 temp_ret_2;
    u8 *phi_r3_2;
    s32 phi_r6;
    u32 phi_r25;
    s32 phi_r23_3;
    s32 phi_r22_3;
    M2C_UNK *phi_r26;
    s32 phi_r24;
    u32 phi_r3_3;
    s32 phi_r6_2;

    fn_800C7964(arg0, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), farg0, farg1, farg2, farg3, farg4, farg5, farg6, farg7);
    temp_r22 = *((u8 *)&lbl_8025A8C0 + (M2C_FIELD(&lbl_802A2B60, u8 *, 0x140) * 8));
    temp_r25 = strlen(temp_r22, (s32) &lbl_802A2B60);
    temp_f29 = lbl_8038921C;
    temp_r24 = (s32) lbl_8038925C;
    temp_f27 = lbl_80389230;
    temp_f24 = -((temp_f29 * (f32) temp_r25) - lbl_80389218);
    phi_r22 = 0;
    phi_r23 = (u8 *) temp_r22;
    phi_r4 = 0x01000000;
loop_2:
    if (phi_r22 < temp_r25) {
        temp_f30 = M2C_FIELD(arg0, f32 *, 0x3C);
        temp_ret = fn_800C91A4((s32) *phi_r23);
        temp_f5 = (f32) (temp_ret % 13);
        temp_f0 = (f32) (temp_ret / 13);
        sp8 = 0x01000714;
        phi_r22 += 1;
        phi_r23 += 1;
        phi_r4 = (s32) (u32) (u64) fn_800A1460(0x10003A1DU, (u32) (s32) ((temp_f29 * (f32) phi_r22) + temp_f24), (u32) temp_r24, 0x10U, 0xE4U, 0x84U, 0U, 0U, lbl_8038922C, temp_f30, lbl_80389208, lbl_80389208, temp_f29 * temp_f5, temp_f27 * temp_f0, temp_f29, temp_f27);
        goto loop_2;
    }
    temp_r26 = M2C_FIELD(((u8 *)&lbl_8025A8C0 + (M2C_FIELD(&lbl_802A2B60, u8 *, 0x140) * 8)), s32 *, 4);
    temp_f27_2 = lbl_8038921C;
    temp_f29_2 = lbl_80389218;
    temp_f30_2 = lbl_80389264;
  temp_r28 = (s32) (M2C_FIELD(arg0, f32 *, 0x48) * (f32) strlen(temp_r26, phi_r4));
     temp_f31 = lbl_80389260;
    phi_r23_2 = 0;
    phi_r22_2 = 0;
    phi_r29 = (u8 *) temp_r26;
loop_30:
    if (phi_r23_2 < temp_r28) {
        phi_r3 = (u8 *) temp_r26;
        phi_ctr = phi_r22_2;
        phi_r3_2 = (u8 *) temp_r26;
        if (phi_r22_2 > 0) {
loop_5:
loop_9:
            temp_r4 = *phi_r3;
            if ((s32) temp_r4 == 0xA) {
                temp_r3 = phi_r3 + 1;
                temp_ctr = phi_ctr - 1;
                phi_r3 = temp_r3;
                phi_ctr = temp_ctr;
                phi_r3_2 = temp_r3;
                if (temp_ctr != 0) {
                    goto loop_5;
                }
            } else if ((s8) temp_r4 == 0) {
                phi_r3_2 = NULL;
            } else {
                phi_r3 += 1;
                goto loop_9;
            }
        }
        phi_r4_2 = 0;
        phi_r5 = phi_r3_2;
        phi_r5_2 = phi_r3_2;
loop_18:
        if (phi_r4_2 >= 0) {
            phi_r6 = 0;
            phi_r6_2 = 0;
loop_23:
            temp_r4_2 = *phi_r5_2;
            if ((s8) temp_r4_2) {
                if ((s8) temp_r4_2 == 0xA) {

                } else {
                    temp_r6 = phi_r6_2 + 1;
                    phi_r5_2 += 1;
                    phi_r6 = temp_r6;
                    phi_r6_2 = temp_r6;
                    goto loop_23;
                }
            }
        } else {
loop_16:
            temp_r6_2 = *phi_r5;
            if ((s32) temp_r6_2 == 0xA) {
                temp_r5 = phi_r5 + 1;
                phi_r4_2 += 1;
                phi_r5 = temp_r5;
                phi_r5_2 = temp_r5;
                goto loop_18;
            }
            if ((s8) !temp_r6_2) {
                phi_r6 = 0;
            } else {
                phi_r5 += 1;
                goto loop_16;
            }
        }
        temp_r3_2 = *phi_r29;
        if ((s32) temp_r3_2 == 0xA) {
            phi_r22_2 += 1;
        } else {
            temp_f26 = M2C_FIELD(arg0, f32 *, 0x3C);
            /* add `extern f32 fn_800C91A4(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_ret_2 = fn_800C91A4((s32) temp_r3_2);
            temp_r3_3 = temp_ret_2;
            temp_r0 = temp_ret_2 / 13;
            temp_r4_3 = temp_ret_2 / 13;
            sp8 = 0x01000714;
            temp_r25_2 = (s32) ((temp_f27_2 * (f32) (phi_r29 - phi_r3_2)) + -((temp_f27_2 * (f32) phi_r6) - temp_f29_2));
            temp_r24_2 = (s32) ((temp_f30_2 * (f32) phi_r22_2) + temp_f31);
            fn_800A1460(0x10003A1DU, (u32) temp_r25_2, (u32) temp_r24_2, 0x10U, 0xE4U, 0x84U, 0U, 0U, lbl_8038922C, temp_f26, lbl_80389208, lbl_80389208, lbl_8038921C * (f32) (temp_r3_3 - (temp_r4_3 * 0xD)), lbl_80389230 * (f32) (temp_r0 + (temp_r0 >> 0x1FU)), lbl_8038921C, lbl_80389230);
            if ((M2C_FIELD(arg0, f32 *, 0x48) < lbl_80389208) && (phi_r23_2 >= (s32) (temp_r28 - 1))) {
                temp_f26_2 = M2C_FIELD(arg0, f32 *, 0x3C);
                temp_ret_3 = fn_800C91A4(0x24);
                temp_r3_4 = temp_ret_3;
                temp_r0_2 = MULT_HI(0x4EC4EC4F, temp_r3_4);
                temp_r5_2 = temp_ret_3 / 13;
                sp8 = 0x01000714;
                temp_r0_3 = temp_r0_2 >> 2;
                fn_800A1460(0x10003A1DU, (u32) temp_r25_2, (u32) temp_r24_2, 0x10U, 0xE4U, 0x84U, 0U, 0U, lbl_8038922C, temp_f26_2, lbl_80389208, lbl_80389208, lbl_8038921C * (f32) (temp_r3_4 - ((temp_r5_2 + (temp_r5_2 >> 0x1FU)) * 0xD)), lbl_80389230 * (f32) (temp_r0_3 + ((u32) temp_r0_3 >> 0x1FU)), lbl_8038921C, lbl_80389230);
            }
        }
        phi_r23_2 += 1;
        phi_r29 += 1;
        goto loop_30;
    }
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x48) == lbl_80389208) {
        temp_f26_3 = M2C_FIELD(arg0, f32 *, 0x38);
        temp_ret_4 = fn_800C91A4(0x24);
        temp_f5_2 = lbl_8038921C * (f32) (temp_ret_4 % 13);
        temp_f0_2 = (f32) (temp_ret_4 / 13);
        sp8 = 0x01000714;
        fn_800A1460(0x10003A1DU, (u32) (s32) lbl_80389238, (u32) (s32) ((lbl_80389264 * (f32) (phi_r22_2 + 1)) + lbl_80389260), 0x10U, 0xE4U, 0x84U, 0U, 0U, lbl_8038922C, temp_f26_3, lbl_80389208, lbl_80389208, temp_f5_2, lbl_80389230 * temp_f0_2, lbl_8038921C, lbl_80389230);
    }
    temp_f28 = lbl_80389258;
    phi_r25 = 0x30U;
    phi_r23_3 = 0;
    phi_r26 = &lbl_8025A910;
    do {
        sp8 = 0x01020714;
        fn_800A1460(0x10003A1FU, 0x210U, phi_r25, 0xF8U, 0x50U, 0x30U, 0U, 0U, lbl_8038922C, M2C_FIELD(arg0, f32 *, 0x3C), lbl_80389208, lbl_80389208, temp_f28 * (f32) phi_r23_3, lbl_8038920C, temp_f28, temp_f28);
        phi_r22_3 = 0;
        phi_r24 = 0;
loop_35:
        temp_r3_5 = 1 << phi_r22_3;
        phi_r3_3 = temp_r3_5;
        if (temp_r3_5 & *(phi_r26 + (M2C_FIELD(&lbl_802A2B60, u8 *, 0x140) * 4))) {
            sp8 = 0x01020714;
            phi_r24 += 0x30;
            phi_r3_3 = fn_800A1460(0x10003A1FU, 0x1D8 - phi_r24, phi_r25, 0x18U, 0x8CU, 0xF8U, 0U, 0U, lbl_8038922C, M2C_FIELD(arg0, f32 *, 0x3C), lbl_80389208, lbl_80389208, lbl_80389258 * (f32) (phi_r22_3 + 6), lbl_8038920C, lbl_80389258, lbl_80389258);
        }
  phi_r22_3 = temp_r22_2;
         temp_r22_2 = phi_r22_3 + 1;
        if (temp_r22_2 < 3) {
            goto loop_35;
        }
        temp_r23 = phi_r23_3 + 1;
        phi_r25 += 0x30;
        phi_r23_3 = temp_r23;
        phi_r26 += 1;
    } while (temp_r23 < 4);
    return phi_r3_3;
}
