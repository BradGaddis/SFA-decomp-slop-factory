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
    s32 temp_r23_2;
    s32 temp_r23_3;
    s32 temp_r23_4;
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

    __typeof__(fn_800147C0(fn_8001475C((u8 *)&lbl_802B2CD0 + 0x59D8, temp_r23), ((s32)0), ((s32)0), ((s32)0), ((s32)0))) __m2c_bw1;
    __typeof__(fn_800147C0(fn_80011C68((u8 *)&lbl_802B2CD0 + 0x59D8), ((s32)0), ((s32)0), ((s32)0), ((s32)0))) __m2c_bw2;
    __typeof__(fn_80063654((u32) &sp14, (u32) &sp8, M2C_FIELD(temp_r6, u32 *, 0x4C), M2C_FIELD(temp_r6, u32 *, 0x58), farg0, farg1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))) __m2c_bw3;
    if (arg2 == 0) {
        goto block_58;
    }
    temp_r0 = M2C_FIELD(arg2, s16 *, 0);
    if (temp_r0 < 0) {
        goto block_58;
    }
    if (temp_r0 >= (s16) lbl_80385D80) {
        goto block_58;
    }
    M2C_FIELD(((u8 *)&lbl_802B2CD0 + 0x59A0), s32 *, 0x14) = (s32) ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    temp_r5 = (u8 *)&lbl_802B2CD0 + 0xDA0;
    temp_r4 = arg4 & M2C_FIELD((temp_r5 + (*((u8 *)&lbl_802B2CD0 + 0x55A0 + (temp_r0 * 2)) * 0x24)), s16 *, 0x1A);
    if (arg3 == 0) {
        goto block_5;
    }
    if ((u32) M2C_FIELD((temp_r5 + (temp_r0 * 0x24)), u32 *, 0xC) == arg3) {
        goto block_36;
    }
block_5:
    if (temp_r4 & 0x3000) {
        goto block_36;
    }
    if (!(temp_r4 & 0xFFF)) {
        goto block_36;
    }
    temp_r3 = (u8 *)&lbl_802B2CD0 + 0xDA0 + (temp_r0 * 0x24);
    temp_r23 = M2C_FIELD(temp_r3, u32 *, 4);
    sp14 = M2C_FIELD(arg0, f32 *, 0);
    sp18 = M2C_FIELD(arg0, f32 *, 4);
    sp1C = M2C_FIELD(arg0, f32 *, 8);
    sp8 = M2C_FIELD(arg1, f32 *, 0);
    spC = M2C_FIELD(arg1, f32 *, 4);
    sp10 = M2C_FIELD(arg1, f32 *, 8);
    if (temp_r23 == 0U) {
        goto block_9;
    }
    __m2c_bw1 = (fn_800147C0(fn_8001475C((u8 *)&lbl_802B2CD0 + 0x59D8, temp_r23), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
    temp_f1 = (*( f32 *)(void *)&__m2c_bw1);
    lbl_80385DA4 = 1;
    fn_80013454(temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_800131C4(&sp8, (void *) arg1, (u8 *)&lbl_802B2CD0 + 0x5A08);
    goto block_12;
block_9:
    if ((u32) M2C_FIELD(temp_r3, u32 *, 8) == 0U) {
        goto block_11;
    }
    __m2c_bw2 = (fn_800147C0(fn_80011C68((u8 *)&lbl_802B2CD0 + 0x59D8), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
    temp_f1_2 = (*( f32 *)(void *)&__m2c_bw2);
    lbl_80385DA4 = 1;
    fn_80013454(temp_f1_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_800131C4(&sp8, (void *) arg1, (u8 *)&lbl_802B2CD0 + 0x5A08);
    goto block_12;
block_11:
    fn_80014854((u8 *)&lbl_802B2CD0 + 0x59D8);
    fn_80014854((u8 *)&lbl_802B2CD0 + 0x5A08);
    lbl_80385DA4 = 0;
block_12:
    temp_r6 = (void *) (*((u8 *)&lbl_802B2CD0 + 0xDA0 + (M2C_FIELD(arg2, s16 *, 0) * 0x24)));
    __m2c_bw3 = (fn_80063654((u32) &sp14, (u32) &sp8, M2C_FIELD(temp_r6, u32 *, 0x4C), M2C_FIELD(temp_r6, u32 *, 0x58), farg0, farg1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
    if (!((*( f32 *)(void *)&__m2c_bw3) < farg1)) {
        goto block_14;
    }
    ((s32)0);
    return 1U;
block_14:
    fn_80016560(3U, 1U, -0xF78U);
    var_r25 = 0;
    var_r22 = (short *) ((u8 *)&lbl_802B2CD0 + 0x55A0);
    var_r24_3 = 0;
    goto loop_27;
block_15:
    temp_r23_2 = *var_r22;
    lbl_80385D84 = -1;
    var_r3 = 0;
    lbl_80385D88 = -1;
    lbl_80385D8C = -1;
    if (temp_r23_2 < 0) {
        goto block_22;
    }
    if (temp_r23_2 >= 0x200) {
        goto block_22;
    }
    temp_r5_2 = (u8 *)&lbl_802B2CD0 + 0xDA0 + (temp_r23_2 * 0x24);
    if (arg3 == 0) {
        goto block_19;
    }
    if ((u32) M2C_FIELD(temp_r5_2, u32 *, 0xC) == arg3) {
        goto block_22;
    }
block_19:
    temp_r4_2 = M2C_FIELD(temp_r5_2, s16 *, 0x1A) & arg4;
    if (temp_r4_2 & 0x3000) {
        goto block_22;
    }
    if (!(temp_r4_2 & 0xFFF)) {
        goto block_22;
    }
    var_r3 = fn_80061478((u32) M2C_FIELD(temp_r5_2, s16 *, 0x18), M2C_FIELD(temp_r5_2, u32 *, 4), M2C_FIELD(temp_r5_2, u32 *, 8), arg0, arg1, 0U, farg0, farg1, ((s32)0), ((s32)0), ((s32)0));
block_22:
    if ((s32) var_r3 == 0) {
        goto block_24;
    }
    lbl_80385D84 = (s32) temp_r23_2;
block_24:
    if ((s32) var_r3 == 0) {
        goto block_26;
    }
    var_r25 = 1;
    goto block_28;
block_26:
    var_r22 += 2;
    var_r24_3 += 1;
loop_27:
    if (var_r24_3 < (s16) lbl_80385D80) {
        goto block_15;
    }
block_28:
    if (arg2 == 0) {
        goto block_35;
    }
    M2C_FIELD(arg2, s16 *, 0) = (s16) lbl_80385D84;
    M2C_FIELD(arg2, s16 *, 4) = (s16) lbl_80385D88;
    if ((s32) lbl_80385D84 < 0) {
        goto block_32;
    }
    if ((s32) lbl_80385D84 >= 0x200) {
        goto block_32;
    }
    temp_r4_3 = lbl_80385D84 * 0x24;
    temp_r3_2 = (u8 *)&lbl_802B2CD0 + 0xDA0;
    if ((u32) *(temp_r3_2 + temp_r4_3) != 0U) {
        goto block_33;
    }
block_32:
    var_r0 = -1;
    goto block_34;
block_33:
    var_r0 = M2C_FIELD((temp_r3_2 + temp_r4_3), s16 *, 0x20);
block_34:
    M2C_FIELD(arg2, s16 *, 2) = var_r0;
block_35:
    fn_80016388(3U, 1U, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    return var_r25;
block_36:
    fn_80016560(3U, 1U, -0xF78U);
    var_r24 = 0;
    var_r22_2 = (short *) ((u8 *)&lbl_802B2CD0 + 0x55A0);
    var_r25_2 = 0;
    goto loop_49;
block_37:
    temp_r23_3 = *var_r22_2;
    lbl_80385D84 = -1;
    var_r3_2 = 0;
    lbl_80385D88 = -1;
    lbl_80385D8C = -1;
    if (temp_r23_3 < 0) {
        goto block_44;
    }
    if (temp_r23_3 >= 0x200) {
        goto block_44;
    }
    temp_r5_3 = (u8 *)&lbl_802B2CD0 + 0xDA0 + (temp_r23_3 * 0x24);
    if (arg3 == 0) {
        goto block_41;
    }
    if ((u32) M2C_FIELD(temp_r5_3, u32 *, 0xC) == arg3) {
        goto block_44;
    }
block_41:
    temp_r4_4 = M2C_FIELD(temp_r5_3, s16 *, 0x1A) & arg4;
    if (temp_r4_4 & 0x3000) {
        goto block_44;
    }
    if (!(temp_r4_4 & 0xFFF)) {
        goto block_44;
    }
    /* add `extern f32 fn_80061478(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3_2 = fn_80061478((u32) M2C_FIELD(temp_r5_3, s16 *, 0x18), M2C_FIELD(temp_r5_3, u32 *, 4), M2C_FIELD(temp_r5_3, u32 *, 8), arg0, arg1, 0U, farg0, farg1, ((s32)0), ((s32)0), ((s32)0));
block_44:
    if ((s32) var_r3_2 == 0) {
        goto block_46;
    }
    lbl_80385D84 = (s32) temp_r23_3;
block_46:
    if ((s32) var_r3_2 == 0) {
        goto block_48;
    }
    var_r24 = 1;
    goto block_50;
block_48:
    var_r22_2 += 2;
    var_r25_2 += 1;
loop_49:
    if (var_r25_2 < (s16) lbl_80385D80) {
        goto block_37;
    }
block_50:
    if (arg2 == 0) {
        goto block_57;
    }
    M2C_FIELD(arg2, s16 *, 0) = (s16) lbl_80385D84;
    M2C_FIELD(arg2, s16 *, 4) = (s16) lbl_80385D88;
    if ((s32) lbl_80385D84 < 0) {
        goto block_54;
    }
    if ((s32) lbl_80385D84 >= 0x200) {
        goto block_54;
    }
    temp_r4_5 = lbl_80385D84 * 0x24;
    temp_r3_3 = (u8 *)&lbl_802B2CD0 + 0xDA0;
    if ((u32) *(temp_r3_3 + temp_r4_5) != 0U) {
        goto block_55;
    }
block_54:
    var_r0_2 = -1;
    goto block_56;
block_55:
    var_r0_2 = M2C_FIELD((temp_r3_3 + temp_r4_5), s16 *, 0x20);
block_56:
    M2C_FIELD(arg2, s16 *, 2) = var_r0_2;
block_57:
    fn_80016388(3U, 1U, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    return var_r24;
block_58:
    fn_80016560(3U, 1U, -0xF78U);
    var_r24_2 = 0;
    var_r22_3 = (short *) ((u8 *)&lbl_802B2CD0 + 0x55A0);
    var_r25_3 = 0;
    goto loop_71;
block_59:
    temp_r23_4 = *var_r22_3;
    lbl_80385D84 = -1;
    var_r3_3 = 0;
    lbl_80385D88 = -1;
    lbl_80385D8C = -1;
    if (temp_r23_4 < 0) {
        goto block_66;
    }
    if (temp_r23_4 >= 0x200) {
        goto block_66;
    }
    temp_r5_4 = (u8 *)&lbl_802B2CD0 + 0xDA0 + (temp_r23_4 * 0x24);
    if (arg3 == 0) {
        goto block_63;
    }
    if ((u32) M2C_FIELD(temp_r5_4, u32 *, 0xC) == arg3) {
        goto block_66;
    }
block_63:
    temp_r4_6 = M2C_FIELD(temp_r5_4, s16 *, 0x1A) & arg4;
    if (temp_r4_6 & 0x3000) {
        goto block_66;
    }
    if (!(temp_r4_6 & 0xFFF)) {
        goto block_66;
    }
    var_r3_3 = fn_80061478((u32) M2C_FIELD(temp_r5_4, s16 *, 0x18), M2C_FIELD(temp_r5_4, u32 *, 4), M2C_FIELD(temp_r5_4, u32 *, 8), arg0, arg1, 0U, farg0, farg1, ((s32)0), ((s32)0), ((s32)0));
block_66:
    if ((s32) var_r3_3 == 0) {
        goto block_68;
    }
    lbl_80385D84 = (s32) temp_r23_4;
block_68:
    if ((s32) var_r3_3 == 0) {
        goto block_70;
    }
    var_r24_2 = 1;
    goto block_72;
block_70:
    var_r22_3 += 2;
    var_r25_3 += 1;
loop_71:
    if (var_r25_3 < (s16) lbl_80385D80) {
        goto block_59;
    }
block_72:
    if (arg2 == 0) {
        goto block_79;
    }
    M2C_FIELD(arg2, s16 *, 0) = (s16) lbl_80385D84;
    M2C_FIELD(arg2, s16 *, 4) = (s16) lbl_80385D88;
    if ((s32) lbl_80385D84 < 0) {
        goto block_76;
    }
    if ((s32) lbl_80385D84 >= 0x200) {
        goto block_76;
    }
    temp_r4_7 = lbl_80385D84 * 0x24;
    temp_r3_4 = (u8 *)&lbl_802B2CD0 + 0xDA0;
    if ((u32) *(temp_r3_4 + temp_r4_7) != 0U) {
        goto block_77;
    }
block_76:
    var_r0_3 = -1;
    goto block_78;
block_77:
    var_r0_3 = M2C_FIELD((temp_r3_4 + temp_r4_7), s16 *, 0x20);
block_78:
    M2C_FIELD(arg2, s16 *, 2) = var_r0_3;
block_79:
    fn_80016388(3U, 1U, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    return var_r24_2;
}
