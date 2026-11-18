#include "types.h"

typedef struct S_fn_80190A74_0 {
    s32 f_000;
    u8 pad_004[0x13FC];
    f32 f_1400;
    f32 f_1404;
    f32 f_1408;
    f32 f_140C;
    f32 f_1410;
    f32 f_1414;
} S_fn_80190A74_0;
extern f32 fn_801FA9B8();
extern s32 fn_801904D4();
extern s32 fn_80190500();
extern s32 fn_80190534();
extern s32 fn_801905F4();
extern s32 fn_801FA700();
extern s32 fn_801FBB0C();
extern s32 memset();
extern s32 strncmp();
extern void fn_80190450();
extern void fn_80190498();
extern void fn_801F7320();
extern const f32 lbl_8038B050;
extern const f32 lbl_8038B058;
extern const f32 lbl_8038B060;
extern const f32 lbl_8038B064;
extern const f32 lbl_8038B068;
extern const f32 lbl_8038B06C;
extern const f32 lbl_8038B07C;
extern const f32 lbl_8038B080;
extern const f32 lbl_8038B084;
extern const f32 lbl_8038B088;
extern const f64 lbl_8038B074;
extern const f64 lbl_8038B090;
extern u8 lbl_802165F8[];
extern u8 lbl_803326A0[];

s32 fn_80190A74(S_fn_80190A74_0 *arg0, f32 farg0, f32 farg1) {
    M2C_UNK sp18;
    u8 sp8;
    f32 var_f1;
    s16 temp_r3_2;
    s32 temp_r3;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r3_5;
    s32 temp_ret;
    s32 temp_ret_2;
    s32 temp_ret_3;
    s32 temp_ret_4;
    s32 temp_ret_5;
    s32 temp_ret_6;
    s32 temp_ret_7;
    s32 temp_ret_8;
    s32 temp_ret_9;
    s32 var_r23;
    s32 var_r25;
    s32 var_r27_3;
    s32 var_r30;
    u8 *var_r4;
    s32 var_r6;
    u8 *temp_r24;
    u8 *var_r26;
    u8 *var_r26_2;
    u8 *var_r27;
    u8 *var_r27_2;
    u8 *var_r28;
    u8 temp_r5;

    f32 __m2c_bw1;
    fn_80190450((u32) &sp18, (u32) arg0, (u32) lbl_802165F8);
    memset(a = (s32) lbl_803326A0;   /* once, before the first call that uses it */, 0, 0x200);
    memset((s32) (lbl_803326A0 + 0x200), 0, 0x1100);
    __m2c_bw1 = (memset((s32) (lbl_803326A0 + 0x1300), 0, 0x100));
    var_f1 = (*( f32 *)(void *)&__m2c_bw1);
    var_r30 = 0;
    var_r27 = lbl_803326A0;
loop_1:
    fn_801F7320(&sp8, (s8 *) &lbl_8038B050);
    temp_ret = fn_801904D4((s32) &sp18, (s32) &sp8);
    var_f1 = (*( f32 *)(void *)&(temp_ret));
    if (temp_ret != 0) {
        temp_r3 = fn_80190534((u32) &sp18, (u32) &sp8, 0U);
        if (var_r30 == 0) {
            if (fn_801FA700((u32) temp_r3, (u32) &lbl_8038B058) != 0) {
                fn_80190498((u32) &sp18, -1U);
                return 0x80000004;
            }
            M2C_FIELD(var_r27, s16 *, 4) = -1;
            goto block_13;
        }
        if (fn_801FA700((u32) temp_r3, (u32) &lbl_8038B058) == 0) {
            M2C_FIELD(var_r27, s16 *, 4) = -1;
            goto block_13;
        }
        if (strncmp((u8 *) temp_r3, (u8 *) &lbl_8038B060, 3) != 0) {
            fn_80190498((u32) &sp18, -1U);
            return 0x80000005;
        }
        M2C_FIELD(var_r27, s16 *, 4) = fn_801FBB0C(temp_r3 + 3);
        temp_r3_2 = M2C_FIELD(var_r27, s16 *, 4);
        if ((temp_r3_2 < 0) || (temp_r3_2 >= 0x20)) {
            fn_80190498((u32) &sp18, -1U);
            return 0x80000005;
        }
block_13:
        M2C_FIELD(var_r27, f32 *, 8) = (f32) ((f32) fn_801905F4((u32) &sp18, (u32) &sp8, 1U) / lbl_8038B064);
        M2C_FIELD(var_r27, s16 *, 0xC) = fn_801905F4((u32) &sp18, (u32) &sp8, 2U);
        temp_r3_3 = fn_80190534((u32) &sp18, (u32) &sp8, 3U);
        if (var_r30 == 0) {
            temp_ret_2 = strncmp((u8 *) temp_r3_3, (u8 *) &lbl_8038B058, 4);
            var_f1 = (*( f32 *)(void *)&(temp_ret_2));
            if (temp_ret_2 != 0) {
                fn_80190498((u32) &sp18, -1U);
                return 0x80000006;
            }
            M2C_FIELD(var_r27, s16 *, 0xE) = -1;
            goto block_20;
        }
        temp_ret_3 = strncmp((u8 *) temp_r3_3, (u8 *) &lbl_8038B068, 2);
        var_f1 = (*( f32 *)(void *)&(temp_ret_3));
        if (temp_ret_3 == 0) {
            temp_ret_4 = fn_801FBB0C(temp_r3_3 + 2);
            var_f1 = (*( f32 *)(void *)&(temp_ret_4));
            M2C_FIELD(var_r27, s16 *, 0xE) = (s16) (temp_ret_4 - 1);
        } else {
            M2C_FIELD(var_r27, s16 *, 0xE) = -1;
        }
block_20:
        M2C_FIELD(var_r27, s32 *, 0) = 1;
        goto block_22;
    }
    M2C_FIELD(var_r27, s32 *, 0) = 0;
block_22:
    var_r30 += 1;
    var_r27 += 0x10;
    if (var_r30 >= 0x20) {
        var_r25 = 0;
        var_r26 = lbl_803326A0;
        do {
            temp_r24 = var_r26 + 0x200;
            fn_801F7320(&sp8, (s8 *) &lbl_8038B06C, var_r25 + 1);
            temp_ret_5 = fn_801904D4((s32) &sp18, (s32) &sp8);
            var_f1 = (*( f32 *)(void *)&(temp_ret_5));
            if (temp_ret_5 != 0) {
                temp_ret_6 = fn_80190500((s32) &sp18, (s32) &sp8);
                var_f1 = (*( f32 *)(void *)&(temp_ret_6));
                temp_r3_4 = temp_ret_6;
                var_r27_2 = temp_r24 + 8;
                var_r23 = 0;
                M2C_FIELD(temp_r24, s32 *, 4) = (s32) (temp_r3_4 * 4);
                var_r28 = var_r27_2;
loop_36:
                if (var_r23 < temp_r3_4) {
                    temp_r3_5 = fn_80190534((u32) &sp18, (u32) &sp8, (u32) var_r23);
                    var_r6 = 0;
                    var_r4 = (unsigned char *)(temp_r3_5);
loop_31:
                    temp_r5 = *var_r4;
                    if ((s8) temp_r5 != 0) {
                        if (((s8) temp_r5 == 0x66) || ((s8) temp_r5 == 0x2E)) {
                            var_r6 = 1;
                        } else {
                            var_r4 += 1;
                            goto loop_31;
                        }
                    }
                    if (var_r6 != 0) {
                        var_f1 = fn_801FA9B8(temp_r3_5);
                        *var_r27_2 = (f32) var_f1;
                    } else {
                        temp_ret_7 = fn_801FBB0C(temp_r3_5);
                        var_f1 = (*( f32 *)(void *)&(temp_ret_7));
                        *var_r28 = temp_ret_7;
                    }
                    var_r27_2 += 4;
                    var_r28 += 4;
                    var_r23 += 1;
                    goto loop_36;
                }
                M2C_FIELD(var_r26, s32 *, 0x200) = 1;
            } else {
                M2C_FIELD(var_r26, s32 *, 0x200) = 0;
            }
            var_r25 += 1;
            var_r26 += 0x88;
        } while (var_r25 < 0x20);
        var_r27_3 = 0;
        var_r26_2 = lbl_803326A0;
        do {
            fn_801F7320(&sp8, (s8 *) &lbl_8038B074);
            temp_ret_8 = fn_801904D4((s32) &sp18, (s32) &sp8);
            var_f1 = (*( f32 *)(void *)&(temp_ret_8));
            if (temp_ret_8 != 0) {
                M2C_FIELD(var_r26_2, s32 *, 0x1300) = 1;
                temp_ret_9 = fn_801FBB0C(fn_80190534((u32) &sp18, (u32) &sp8, 0U));
                var_f1 = (*( f32 *)(void *)&(temp_ret_9));
                M2C_FIELD((var_r26_2 + 0x1300), s32 *, 4) = temp_ret_9;
            } else {
                M2C_FIELD(var_r26_2, s32 *, 0x1300) = 0;
            }
            var_r27_3 += 1;
            var_r26_2 += 8;
        } while (var_r27_3 < 0x20);
        if (fn_801904D4((s32) &sp18, (s32) (lbl_802165F8 + 0xC)) != 0) {
            M2C_FIELD(lbl_803326A0, f32 *, 0x1400) = (f32) fn_801FA9B8(fn_80190534((u32) &sp18, (u32) (lbl_802165F8 + 0xC), 0U));
        } else {
            M2C_FIELD(lbl_803326A0, f32 *, 0x1400) = (f32) lbl_8038B07C;
        }
        if (fn_801904D4((s32) &sp18, (s32) (lbl_802165F8 + 0x20)) != 0) {
            M2C_FIELD(lbl_803326A0, f32 *, 0x1404) = (f32) fn_801FA9B8(fn_80190534((u32) &sp18, (u32) (lbl_802165F8 + 0x20), 0U));
        } else {
            M2C_FIELD(lbl_803326A0, f32 *, 0x1404) = (f32) lbl_8038B080;
        }
        if (fn_801904D4((s32) &sp18, (s32) (lbl_802165F8 + 0x2C)) != 0) {
            M2C_FIELD(lbl_803326A0, f32 *, 0x1408) = (f32) fn_801FA9B8(fn_80190534((u32) &sp18, (u32) (lbl_802165F8 + 0x2C), 0U));
        } else {
            M2C_FIELD(lbl_803326A0, f32 *, 0x1408) = (f32) lbl_8038B07C;
        }
        if (fn_801904D4((s32) &sp18, (s32) (lbl_802165F8 + 0x40)) != 0) {
            M2C_FIELD(lbl_803326A0, f32 *, 0x140C) = (f32) fn_801FA9B8(fn_80190534((u32) &sp18, (u32) (lbl_802165F8 + 0x40), 0U));
        } else {
            M2C_FIELD(lbl_803326A0, f32 *, 0x140C) = (f32) lbl_8038B084;
        }
        if (fn_801904D4((s32) &sp18, (s32) (lbl_802165F8 + 0x54)) != 0) {
            M2C_FIELD(lbl_803326A0, f32 *, 0x1410) = (f32) fn_801FA9B8(fn_80190534((u32) &sp18, (u32) (lbl_802165F8 + 0x54), 0U));
        } else {
            M2C_FIELD(lbl_803326A0, f32 *, 0x1410) = (f32) lbl_8038B088;
        }
        if (fn_801904D4((s32) &sp18, (s32) (lbl_802165F8 + 0x68)) != 0) {
            M2C_FIELD(lbl_803326A0, f32 *, 0x1414) = (f32) fn_801FA9B8(fn_80190534((u32) &sp18, (u32) (lbl_802165F8 + 0x68), 0U));
        } else {
            M2C_FIELD(lbl_803326A0, f32 *, 0x1414) = (f32) lbl_8038B07C;
        }
        fn_80190498((u32) &sp18, -1U);
        return 0;
    }
    goto loop_1;
}
