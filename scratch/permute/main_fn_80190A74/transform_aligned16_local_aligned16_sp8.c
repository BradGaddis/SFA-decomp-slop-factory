#include "types.h"

extern M2C_UNK memset();        /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802165F8;
__declspec(section ".data") extern M2C_UNK lbl_803326A0;
extern const M2C_UNK lbl_8038B050;
extern const M2C_UNK lbl_8038B058;
extern const M2C_UNK lbl_8038B060;
extern f32 lbl_8038B064;
extern M2C_UNK lbl_8038B068;
extern M2C_UNK lbl_8038B06C;
extern const M2C_UNK lbl_8038B074;
extern const f32 lbl_8038B07C;
extern const f32 lbl_8038B080;
extern const f32 lbl_8038B084;
extern f32 lbl_8038B088;

extern f32 fn_801FA9B8();
u32 fn_80190A74(u32 arg0) {
    M2C_UNK sp18;
    M2C_UNK __attribute__((aligned(16))) sp8;
    M2C_UNK *var_r26;
    M2C_UNK *var_r26_2;
    M2C_UNK *var_r27;
    f32 *var_r27_2;
    f32 *var_r28;
    s16 temp_r3_2;
    s32 temp_r3_4;
    s32 var_r23;
    s32 var_r25;
    s32 var_r27_3;
    s32 var_r30;
    s32 var_r6;
    u32 temp_r3;
    u32 temp_r3_3;
    u32 temp_r3_5;
    u8 temp_r5;
    u32 var_r4;
    u8 *temp_r24;

    f64 __m2c_bw1;
    f64 __m2c_bw2;
    f64 __m2c_bw3;
    f64 __m2c_bw4;
    f64 __m2c_bw5;
    f64 __m2c_bw6;
    f64 __m2c_bw7;
    fn_80190450((s32) &sp18, (s32) arg0, (s32) &lbl_802165F8);
    memset(&lbl_803326A0, 0, 0x200);
    memset((u8 *)&lbl_803326A0 + 0x200, 0, 0x1100);
    memset((u8 *)&lbl_803326A0 + 0x1300, 0, 0x100);
    var_r30 = 0;
    var_r27 = &lbl_803326A0;
loop_1:
    fn_801F7320((u32) &sp8, (u32) &lbl_8038B050);
    if (fn_801904D4((s32) &sp18) == 0) {
        goto block_21;
    }
    temp_r3 = fn_80190534((s32) &sp18, (s32) &sp8, 0);
    if (var_r30 != 0) {
        goto block_6;
    }
    if (fn_801FA700(temp_r3, (u32) &lbl_8038B058) == 0) {
        goto block_5;
    }
    fn_80190498((s32) &sp18, -1);
    return 0x80000004U;
block_5:
    M2C_FIELD(var_r27, s16 *, 4) = -1;
    goto block_13;
block_6:
    if (fn_801FA700(temp_r3, (u32) &lbl_8038B058) != 0) {
        goto block_8;
    }
    M2C_FIELD(var_r27, s16 *, 4) = -1;
    goto block_13;
block_8:
    if (strncmp((void *) temp_r3, &lbl_8038B060, 3) == 0) {
        goto block_10;
    }
    fn_80190498((s32) &sp18, -1);
    return 0x80000005U;
block_10:
    M2C_FIELD(var_r27, s16 *, 4) = fn_801FBB0C(temp_r3 + 3);
    temp_r3_2 = M2C_FIELD(var_r27, s16 *, 4);
    if (temp_r3_2 < 0) {
        goto block_12;
    }
    if (temp_r3_2 < 0x20) {
        goto block_13;
    }
block_12:
    fn_80190498((s32) &sp18, -1);
    return 0x80000005U;
block_13:
    M2C_FIELD(var_r27, f32 *, 8) = (f32) ((f32) fn_801905F4((u32) &sp18, (u32) &sp8, 1U) / lbl_8038B064);
    M2C_FIELD(var_r27, s16 *, 0xC) = fn_801905F4((u32) &sp18, (u32) &sp8, 2U);
    temp_r3_3 = fn_80190534((s32) &sp18, (s32) &sp8, 3);
    if (var_r30 != 0) {
        goto block_17;
    }
    if (strncmp((void *) temp_r3_3, &lbl_8038B058, 4) == 0) {
        goto block_16;
    }
    fn_80190498((s32) &sp18, -1);
    return 0x80000006U;
block_16:
    M2C_FIELD(var_r27, s16 *, 0xE) = -1;
    goto block_20;
block_17:
    if (strncmp((void *) temp_r3_3, &lbl_8038B068, 2) != 0) {
        goto block_19;
    }
    M2C_FIELD(var_r27, s16 *, 0xE) = (s16) (fn_801FBB0C(temp_r3_3 + 2) - 1);
    goto block_20;
block_19:
    M2C_FIELD(var_r27, s16 *, 0xE) = -1;
block_20:
    M2C_FIELD(var_r27, s32 *, 0) = 1;
    goto block_22;
block_21:
    M2C_FIELD(var_r27, s32 *, 0) = 0;
block_22:
    var_r30 += 1;
    var_r27 += 0x10;
    if (var_r30 < 0x20) {
        goto loop_1;
    }
    var_r25 = 0;
    var_r26 = &lbl_803326A0;
loop_24:
    temp_r24 = (unsigned char *) (var_r26 + 0x200);
    fn_801F7320((u32) &sp8, (u32) &lbl_8038B06C);
    if (fn_801904D4((s32) &sp18) == 0) {
        goto block_38;
    }
    temp_r3_4 = fn_80190500((s32) &sp18);
    var_r27_2 = (float *) (temp_r24 + 8);
    var_r23 = 0;
    M2C_FIELD(temp_r24, s32 *, 4) = (s32) (temp_r3_4 * 4);
    var_r28 = var_r27_2;
    goto loop_36;
block_26:
    temp_r3_5 = fn_80190534((s32) &sp18, (s32) &sp8, var_r23);
    var_r6 = 0;
    var_r4 = temp_r3_5;
    goto loop_31;
block_27:
    if ((s8) temp_r5 == 0x66) {
        goto block_29;
    }
    if ((s8) temp_r5 != 0x2E) {
        goto block_30;
    }
block_29:
    var_r6 = 1;
    goto block_32;
block_30:
    var_r4 += 1;
loop_31:
    temp_r5 = M2C_FIELD(var_r4, M2C_UNK *, 0);
    if ((s8) temp_r5 != 0) {
        goto block_27;
    }
block_32:
    if (!var_r6) {
        goto block_34;
    }
    __m2c_bw1 = (fn_801FA9B8());
    *var_r27_2 = (f32) (*( f64 *)(void *)&__m2c_bw1);
    goto block_35;
block_34:
    *var_r28 = fn_801FBB0C((s32) temp_r3_5);
block_35:
    var_r27_2 += 4;
    var_r28 += 4;
    var_r23 += 1;
loop_36:
    if (var_r23 < temp_r3_4) {
        goto block_26;
    }
    M2C_FIELD(var_r26, s32 *, 0x200) = 1;
    goto block_39;
block_38:
    M2C_FIELD(var_r26, s32 *, 0x200) = 0;
block_39:
    var_r25 += 1;
    var_r26 += 0x88;
    if (var_r25 < 0x20) {
        goto loop_24;
    }
    var_r27_3 = 0;
    var_r26_2 = &lbl_803326A0;
loop_41:
    fn_801F7320((u32) &sp8, (u32) &lbl_8038B074);
    if (fn_801904D4((s32) &sp18) == 0) {
        goto block_43;
    }
    M2C_FIELD(var_r26_2, s32 *, 0x1300) = 1;
    M2C_FIELD((var_r26_2 + 0x1300), s32 *, 4) = fn_801FBB0C(fn_80190534((s32) &sp18, (s32) &sp8, 0));
    goto block_44;
block_43:
    M2C_FIELD(var_r26_2, s32 *, 0x1300) = 0;
block_44:
    var_r27_3 += 1;
    var_r26_2 += 8;
    if (var_r27_3 < 0x20) {
        goto loop_41;
    }
    if (fn_801904D4((s32) &sp18) == 0) {
        goto block_47;
    }
    fn_80190534((s32) &sp18, (s32) ((u8 *)&lbl_802165F8 + 0xC), 0);
    __m2c_bw2 = (fn_801FA9B8());
    M2C_FIELD(&lbl_803326A0, f32 *, 0x1400) = (f32) (*( f64 *)(void *)&__m2c_bw2);
    goto block_48;
block_47:
    M2C_FIELD(&lbl_803326A0, f32 *, 0x1400) = (f32) lbl_8038B07C;
block_48:
    if (fn_801904D4((s32) &sp18) == 0) {
        goto block_50;
    }
    fn_80190534((s32) &sp18, (s32) ((u8 *)&lbl_802165F8 + 0x20), 0);
    __m2c_bw3 = (fn_801FA9B8());
    M2C_FIELD(&lbl_803326A0, f32 *, 0x1404) = (f32) (*( f64 *)(void *)&__m2c_bw3);
    goto block_51;
block_50:
    M2C_FIELD(&lbl_803326A0, f32 *, 0x1404) = (f32) lbl_8038B080;
block_51:
    if (fn_801904D4((s32) &sp18) == 0) {
        goto block_53;
    }
    fn_80190534((s32) &sp18, (s32) ((u8 *)&lbl_802165F8 + 0x2C), 0);
    __m2c_bw4 = (fn_801FA9B8());
    M2C_FIELD(&lbl_803326A0, f32 *, 0x1408) = (f32) (*( f64 *)(void *)&__m2c_bw4);
    goto block_54;
block_53:
    M2C_FIELD(&lbl_803326A0, f32 *, 0x1408) = (f32) lbl_8038B07C;
block_54:
    if (fn_801904D4((s32) &sp18) == 0) {
        goto block_56;
    }
    fn_80190534((s32) &sp18, (s32) ((u8 *)&lbl_802165F8 + 0x40), 0);
    __m2c_bw5 = (fn_801FA9B8());
    M2C_FIELD(&lbl_803326A0, f32 *, 0x140C) = (f32) (*( f64 *)(void *)&__m2c_bw5);
    goto block_57;
block_56:
    M2C_FIELD(&lbl_803326A0, f32 *, 0x140C) = (f32) lbl_8038B084;
block_57:
    if (fn_801904D4((s32) &sp18) == 0) {
        goto block_59;
    }
    fn_80190534((s32) &sp18, (s32) ((u8 *)&lbl_802165F8 + 0x54), 0);
    __m2c_bw6 = (fn_801FA9B8());
    M2C_FIELD(&lbl_803326A0, f32 *, 0x1410) = (f32) (*( f64 *)(void *)&__m2c_bw6);
    goto block_60;
block_59:
    M2C_FIELD(&lbl_803326A0, f32 *, 0x1410) = (f32) lbl_8038B088;
block_60:
    if (fn_801904D4((s32) &sp18) == 0) {
        goto block_62;
    }
    fn_80190534((s32) &sp18, (s32) ((u8 *)&lbl_802165F8 + 0x68), 0);
    __m2c_bw7 = (fn_801FA9B8());
    M2C_FIELD(&lbl_803326A0, f32 *, 0x1414) = (f32) (*( f64 *)(void *)&__m2c_bw7);
    goto block_63;
block_62:
    M2C_FIELD(&lbl_803326A0, f32 *, 0x1414) = (f32) lbl_8038B07C;
block_63:
    fn_80190498((s32) &sp18, -1);
    return 0U;
}
