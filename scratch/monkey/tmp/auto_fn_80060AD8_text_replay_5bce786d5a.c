#include "types.h"

extern f32 fn_80011C68();                            /* extern */
extern f32 fn_8001475C();                       /* extern */
extern M2C_UNK fn_80014854();                        /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802B2CD0;
extern s16 lbl_80385D80;
extern s32 lbl_80385D84;
extern s32 lbl_80385D88;
extern s32 lbl_80385D8C;
extern s16 lbl_80385DA4;

u32 fn_80060AD8(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1) {
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    s16 *var_r22;
    s16 *var_r22_2;
    s16 *var_r22_3;
    s16 temp_r0;
    s16 temp_r23_2;
    s16 temp_r23_3;
    s16 temp_r23_4;
    s16 var_r0;
    s16 var_r0_2;
    s16 var_r0_3;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 temp_r4_4;
    s32 temp_r4_5;
    s32 temp_r4_6;
    s32 temp_r4_7;
    s32 var_r24_3;
    s32 var_r25_2;
    s32 var_r25_3;
    u32 temp_r23;
    u32 var_r24;
    u32 var_r24_2;
    u32 var_r25;
    u32 var_r3;
    u32 var_r3_2;
    u32 var_r3_3;
    void *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    u8 *temp_r5;
    void *temp_r5_2;
    void *temp_r5_3;
    void *temp_r5_4;
    void *temp_r6;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    if (arg2 != 0) {
        temp_r0 = M2C_FIELD(arg2, s16 *, 0);
        if ((temp_r0 >= 0) && (temp_r0 < (s16) lbl_80385D80)) {
            M2C_FIELD(((u8 *)&lbl_802B2CD0 + 0x59A0), s32 *, 0x14) = (s32) ((s32)0);
            ((s32)0);
            ((s32)0);
            ((s32)0);
            temp_r5 = (u8 *)&lbl_802B2CD0 + 0xDA0;
            temp_r4 = arg4 & M2C_FIELD((temp_r5 + (*((u8 *)&lbl_802B2CD0 + 0x55A0 + (temp_r0 * 2)) * 0x24)), s16 *, 0x1A);
            if (((arg3 == 0) || ((u32) M2C_FIELD((temp_r5 + (temp_r0 * 0x24)), u32 *, 0xC) != arg3)) && !(temp_r4 & 0x3000) && (temp_r4 & 0xFFF)) {
                temp_r3 = (u8 *)&lbl_802B2CD0 + 0xDA0 + (temp_r0 * 0x24);
                temp_r23 = M2C_FIELD(temp_r3, u32 *, 4);
                sp14 = M2C_FIELD(arg0, f32 *, 0);
                sp18 = M2C_FIELD(arg0, f32 *, 4);
                sp1C = M2C_FIELD(arg0, f32 *, 8);
                sp8 = M2C_FIELD(arg1, f32 *, 0);
                spC = M2C_FIELD(arg1, f32 *, 4);
                sp10 = M2C_FIELD(arg1, f32 *, 8);
                if (temp_r23 != 0U) {
                    __m2c_bw1 = (fn_800147C0(fn_8001475C((u8 *)&lbl_802B2CD0 + 0x59D8, temp_r23)));
                    temp_f1 = (*( f32 *)(void *)&__m2c_bw1);
                    lbl_80385DA4 = 1;
                    fn_80013454(temp_f1);
                    fn_800131C4(&sp8, (void *) arg1, (u8 *)&lbl_802B2CD0 + 0x5A08);
                } else if ((u32) M2C_FIELD(temp_r3, u32 *, 8) != 0U) {
                    __m2c_bw2 = (fn_800147C0(fn_80011C68((u8 *)&lbl_802B2CD0 + 0x59D8)));
                    temp_f1_2 = (*( f32 *)(void *)&__m2c_bw2);
                    lbl_80385DA4 = 1;
                    fn_80013454(temp_f1_2);
                    fn_800131C4(&sp8, (void *) arg1, (u8 *)&lbl_802B2CD0 + 0x5A08);
                } else {
                    fn_80014854((u8 *)&lbl_802B2CD0 + 0x59D8);
                    fn_80014854((u8 *)&lbl_802B2CD0 + 0x5A08);
                    lbl_80385DA4 = 0;
                }
                temp_r6 = (void *) (*((u8 *)&lbl_802B2CD0 + 0xDA0 + (M2C_FIELD(arg2, s16 *, 0) * 0x24)));
                __m2c_bw3 = (fn_80063654((u32) &sp14, (u32) &sp8, M2C_FIELD(temp_r6, u32 *, 0x4C), M2C_FIELD(temp_r6, u32 *, 0x58), farg0, farg1));
                if ((*( f32 *)(void *)&__m2c_bw3) < farg1) {
                    ((s32)0);
                    return 1U;
                }
                fn_80016560(3U, 1U, -0xF78U);
                var_r25 = 0;
                var_r22 = (short *) ((u8 *)&lbl_802B2CD0 + 0x55A0);
                var_r24_3 = 0;
loop_27:
                if (var_r24_3 < (s16) lbl_80385D80) {
                    temp_r23_2 = *var_r22;
                    lbl_80385D84 = -1;
                    var_r3 = 0;
                    lbl_80385D88 = -1;
                    lbl_80385D8C = -1;
                    if ((temp_r23_2 >= 0) && (temp_r23_2 < 0x200) && ((temp_r5_2 = (u8 *)&lbl_802B2CD0 + 0xDA0 + (temp_r23_2 * 0x24), ((arg3 == 0) != 0)) || ((u32) M2C_FIELD(temp_r5_2, u32 *, 0xC) != arg3))) {
                        temp_r4_2 = M2C_FIELD(temp_r5_2, s16 *, 0x1A) & arg4;
                        if (!(temp_r4_2 & 0x3000) && (temp_r4_2 & 0xFFF)) {
                            var_r3 = fn_80061478((u32) M2C_FIELD(temp_r5_2, s16 *, 0x18), M2C_FIELD(temp_r5_2, u32 *, 4), M2C_FIELD(temp_r5_2, u32 *, 8), arg0, arg1, 0U, farg0, farg1);
                        }
                    }
                    if ((s32) var_r3 != 0) {
                        lbl_80385D84 = (s32) temp_r23_2;
                    }
                    if ((s32) var_r3 != 0) {
                        var_r25 = 1;
                    } else {
                        var_r22 += 2;
                        var_r24_3 += 1;
                        goto loop_27;
                    }
                }
                if (arg2 != 0) {
                    M2C_FIELD(arg2, s16 *, 0) = (s16) lbl_80385D84;
                    M2C_FIELD(arg2, s16 *, 4) = (s16) lbl_80385D88;
                    if (((s32) lbl_80385D84 < 0) || ((s32) lbl_80385D84 >= 0x200) || (temp_r4_3 = lbl_80385D84 * 0x24, temp_r3_2 = (u8 *)&lbl_802B2CD0 + 0xDA0, (((u32) *(temp_r3_2 + temp_r4_3) == 0U) != 0))) {
                        var_r0 = -1;
                    } else {
                        var_r0 = M2C_FIELD((temp_r3_2 + temp_r4_3), s16 *, 0x20);
                    }
                    M2C_FIELD(arg2, s16 *, 2) = var_r0;
                }
                fn_80016388(3U, 1U);
                return var_r25;
            }
            fn_80016560(3U, 1U, -0xF78U);
            var_r24_2 = 0;
            var_r22_2 = (short *) ((u8 *)&lbl_802B2CD0 + 0x55A0);
            var_r25_2 = 0;
loop_49:
            if (var_r25_2 < (s16) lbl_80385D80) {
                temp_r23_3 = *var_r22_2;
                lbl_80385D84 = -1;
                var_r3_2 = 0;
                lbl_80385D88 = -1;
                lbl_80385D8C = -1;
                if ((temp_r23_3 >= 0) && (temp_r23_3 < 0x200) && ((temp_r5_3 = (u8 *)&lbl_802B2CD0 + 0xDA0 + (temp_r23_3 * 0x24), ((arg3 == 0) != 0)) || ((u32) M2C_FIELD(temp_r5_3, u32 *, 0xC) != arg3))) {
                    temp_r4_4 = M2C_FIELD(temp_r5_3, s16 *, 0x1A) & arg4;
                    if (!(temp_r4_4 & 0x3000) && (temp_r4_4 & 0xFFF)) {
                        var_r3_2 = fn_80061478((u32) M2C_FIELD(temp_r5_3, s16 *, 0x18), M2C_FIELD(temp_r5_3, u32 *, 4), M2C_FIELD(temp_r5_3, u32 *, 8), arg0, arg1, 0U, farg0, farg1);
                    }
                }
                if ((s32) var_r3_2 != 0) {
                    lbl_80385D84 = (s32) temp_r23_3;
                }
                if ((s32) var_r3_2 != 0) {
                    var_r24_2 = 1;
                } else {
                    var_r22_2 += 2;
                    var_r25_2 += 1;
                    goto loop_49;
                }
            }
            if (arg2 != 0) {
                M2C_FIELD(arg2, s16 *, 0) = (s16) lbl_80385D84;
                M2C_FIELD(arg2, s16 *, 4) = (s16) lbl_80385D88;
                if (((s32) lbl_80385D84 < 0) || ((s32) lbl_80385D84 >= 0x200) || (temp_r4_5 = lbl_80385D84 * 0x24, temp_r3_3 = (u8 *)&lbl_802B2CD0 + 0xDA0, (((u32) *(temp_r3_3 + temp_r4_5) == 0U) != 0))) {
                    var_r0_2 = -1;
                } else {
                    var_r0_2 = M2C_FIELD((temp_r3_3 + temp_r4_5), s16 *, 0x20);
                }
                M2C_FIELD(arg2, s16 *, 2) = var_r0_2;
            }
            fn_80016388(3U, 1U);
            return var_r24_2;
        }
    }
    fn_80016560(3U, 1U, -0xF78U);
    var_r24 = 0;
    var_r22_3 = (short *) ((u8 *)&lbl_802B2CD0 + 0x55A0);
    var_r25_3 = 0;
loop_71:
    if (var_r25_3 < (s16) lbl_80385D80) {
        temp_r23_4 = *var_r22_3;
        lbl_80385D84 = -1;
        var_r3_3 = 0;
        lbl_80385D88 = -1;
        lbl_80385D8C = -1;
        if ((temp_r23_4 >= 0) && (temp_r23_4 < 0x200) && ((temp_r5_4 = (u8 *)&lbl_802B2CD0 + 0xDA0 + (temp_r23_4 * 0x24), ((arg3 == 0) != 0)) || ((u32) M2C_FIELD(temp_r5_4, u32 *, 0xC) != arg3))) {
            temp_r4_6 = M2C_FIELD(temp_r5_4, s16 *, 0x1A) & arg4;
            if (!(temp_r4_6 & 0x3000) && (temp_r4_6 & 0xFFF)) {
                var_r3_3 = fn_80061478((u32) M2C_FIELD(temp_r5_4, s16 *, 0x18), M2C_FIELD(temp_r5_4, u32 *, 4), M2C_FIELD(temp_r5_4, u32 *, 8), arg0, arg1, 0U, farg0, farg1);
            }
        }
        if ((s32) var_r3_3 != 0) {
            lbl_80385D84 = (s32) temp_r23_4;
        }
        if ((s32) var_r3_3 != 0) {
            var_r24 = 1;
        } else {
            var_r22_3 += 2;
            var_r25_3 += 1;
            goto loop_71;
        }
    }
    if (arg2 != 0) {
        M2C_FIELD(arg2, s16 *, 0) = (s16) lbl_80385D84;
        M2C_FIELD(arg2, s16 *, 4) = (s16) lbl_80385D88;
        if (((s32) lbl_80385D84 < 0) || ((s32) lbl_80385D84 >= 0x200) || (temp_r4_7 = lbl_80385D84 * 0x24, temp_r3_4 = (u8 *)&lbl_802B2CD0 + 0xDA0, (((u32) *(temp_r3_4 + temp_r4_7) == 0U) != 0))) {
            var_r0_3 = -1;
        } else {
            var_r0_3 = M2C_FIELD((temp_r3_4 + temp_r4_7), s16 *, 0x20);
        }
        M2C_FIELD(arg2, s16 *, 2) = var_r0_3;
    }
    fn_80016388(3U, 1U);
    return var_r24;
}
