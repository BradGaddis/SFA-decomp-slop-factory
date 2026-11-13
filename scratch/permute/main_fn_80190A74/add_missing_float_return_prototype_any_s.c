#include "types.h"

extern M2C_UNK fn_801FBB0C(...);
extern M2C_UNK memset(...);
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
extern f32 lbl_8038B080;
extern f32 lbl_8038B084;
extern f32 lbl_8038B088;

extern M2C_UNK fn_801FA6C0(...);
extern M2C_UNK fn_80190498(...);
extern M2C_UNK fn_801FA700(...);
extern M2C_UNK fn_80190534(...);
extern M2C_UNK fn_801904D4(...);
extern M2C_UNK fn_801F7320(...);
extern M2C_UNK fn_801FA9B8(...);
extern M2C_UNK fn_80190500(...);
extern M2C_UNK fn_801905F4(...);
extern M2C_UNK fn_80190450(...);
u32 fn_80190A74(u32 arg0) {
    M2C_UNK sp18;
    M2C_UNK sp8;
    M2C_UNK *var_r26;
    M2C_UNK *var_r26_2;
    M2C_UNK *var_r27;
    f32 *var_r27_2;
    f32 *var_r28;
    f32 var_f1;
    s16 temp_r3_2;
    s32 temp_ret_10;
    s32 temp_ret_4;
    s32 temp_ret_8;
    s32 var_r23;
    s32 var_r25;
    s32 var_r27_3;
    s32 var_r30;
    s32 var_r6;
    u32 temp_r3;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_5;
    u32 temp_ret_6;
    u32 temp_ret_7;
    u32 temp_ret_9;
    u32 var_r4;
    u8 *temp_r24;
    u8 temp_r5;

    fn_80190450((s32) &sp18, (s32) arg0, (s32) &lbl_802165F8);
    memset(&lbl_803326A0, 0, 0x200);
    memset((u8 *)&lbl_803326A0 + 0x200, 0, 0x1100);
    var_f1 = memset((u8 *)&lbl_803326A0 + 0x1300, 0, 0x100);
    var_r30 = 0;
    var_r27 = &lbl_803326A0;
loop_1:
    fn_801F7320((u32) &sp8, (u32) &lbl_8038B050, var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_ret = fn_801904D4((u32) &sp18);
    var_f1 = M2C_BITWISE(f32, temp_ret);
    if (temp_ret != 0) {
        temp_r3 = fn_80190534((u32) &sp18, (u32) &sp8, 0U);
        if (var_r30 == 0) {
            if (fn_801FA700(temp_r3, (u32) &lbl_8038B058, ((s32)0), ((s32)0)) != 0) {
                fn_80190498((s32) &sp18, -1);
                return 0x80000004U;
            }
            M2C_FIELD(var_r27, s16 *, 4) = -1;
            goto block_13;
        }
        if (fn_801FA700(temp_r3, (u32) &lbl_8038B058, ((s32)0), ((s32)0)) == 0) {
            M2C_FIELD(var_r27, s16 *, 4) = -1;
            goto block_13;
        }
        if (fn_801FA6C0(temp_r3, (u32) &lbl_8038B060, 3U) != 0) {
            fn_80190498((s32) &sp18, -1);
            return 0x80000005U;
        }
        M2C_FIELD(var_r27, s16 *, 4) = fn_801FBB0C(temp_r3 + 3);
        temp_r3_2 = M2C_FIELD(var_r27, s16 *, 4);
        if ((temp_r3_2 < 0) || (temp_r3_2 >= 0x20)) {
            fn_80190498((s32) &sp18, -1);
            return 0x80000005U;
        }
block_13:
        M2C_FIELD(var_r27, f32 *, 8) = (f32) ((f32) fn_801905F4((u32) &sp18, (u32) &sp8, 1U) / lbl_8038B064);
        M2C_FIELD(var_r27, s16 *, 0xC) = fn_801905F4((u32) &sp18, (u32) &sp8, 2U);
        temp_r3_3 = fn_80190534((u32) &sp18, (u32) &sp8, 3U);
        if (var_r30 == 0) {
            temp_ret_2 = fn_801FA6C0(temp_r3_3, (u32) &lbl_8038B058, 4U);
            var_f1 = M2C_BITWISE(f32, temp_ret_2);
            if (temp_ret_2) {
                fn_80190498((s32) &sp18, -1);
                return 0x80000006U;
            }
            M2C_FIELD(var_r27, s16 *, 0xE) = -1;
            goto block_20;
        }
        temp_ret_3 = fn_801FA6C0(temp_r3_3, (u32) &lbl_8038B068, 2U);
        var_f1 = M2C_BITWISE(f32, temp_ret_3);
        if (!temp_ret_3) {
            temp_ret_4 = fn_801FBB0C(temp_r3_3 + 2);
            var_f1 = M2C_BITWISE(f32, temp_ret_4);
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
        var_r26 = &lbl_803326A0;
        do {
            temp_r24 = (unsigned char *) (var_r26 + 0x200);
            fn_801F7320((u32) &sp8, (u32) &lbl_8038B06C, var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            temp_ret_5 = fn_801904D4((u32) &sp18);
            var_f1 = M2C_BITWISE(f32, temp_ret_5);
            if (temp_ret_5 != 0) {
                temp_ret_6 = fn_80190500((u32) &sp18);
                var_f1 = M2C_BITWISE(f32, temp_ret_6);
                *((s32 *) &temp_r3_4) = temp_ret_6;
                var_r27_2 = (float *) (8 + temp_r24);
                var_r23 = 0;
                M2C_FIELD(temp_r24, s32 *, 4) = (s32) (temp_r3_4 * 4);
                var_r28 = var_r27_2;
loop_36:
                if (var_r23 < (s32) temp_r3_4) {
                    temp_ret_7 = fn_80190534((u32) &sp18, (u32) &sp8, (u32) var_r23);
                    var_r6 = 0;
                    var_r4 = temp_ret_7;
loop_31:
                    temp_r5 = M2C_FIELD(var_r4, M2C_UNK *, 0);
                    switch ((s8) temp_r5) {         /* irregular */
                    case 0x0:
                        break;
                    case 0x66:
                    case 0x2E:
                        var_r6 = 1;
                        break;
                    default:
                        var_r4 += 1;
                        goto loop_31;
                    }
                    if (var_r6 != 0) {
                        var_f1 = M2C_BITWISE(f32, fn_801FA9B8(M2C_BITWISE(f32, temp_ret_7), ((s32)0)));
                        *var_r27_2 = (f32) var_f1;
                    } else {
                        temp_ret_8 = fn_801FBB0C();
                        var_f1 = M2C_BITWISE(f32, temp_ret_8);
                        *var_r28 = temp_ret_8;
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
        var_r26_2 = &lbl_803326A0;
        do {
            fn_801F7320((u32) &sp8, (u32) &lbl_8038B074, var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            temp_ret_9 = fn_801904D4((u32) &sp18);
            var_f1 = M2C_BITWISE(f32, temp_ret_9);
            if (temp_ret_9) {
                M2C_FIELD(var_r26_2, s32 *, 0x1300) = 1;
                fn_80190534((u32) &sp18, (u32) &sp8, 0U);
                /* add `extern f32 fn_801FBB0C(s32);` at file scope if retail shows a bare `bl` with no conversion */
                temp_ret_10 = fn_801FBB0C();
                var_f1 = M2C_BITWISE(f32, temp_ret_10);
                M2C_FIELD((var_r26_2 + 0x1300), s32 *, 4) = temp_ret_10;
            } else {
                M2C_FIELD(var_r26_2, s32 *, 0x1300) = 0;
            }
            var_r27_3 += 1;
            var_r26_2 += 8;
        } while (var_r27_3 < 0x20);
        if (fn_801904D4((u32) &sp18) != 0) {
            M2C_FIELD(&lbl_803326A0, f32 *, 0x1400) = (f32) M2C_BITWISE(f64, fn_801FA9B8(M2C_BITWISE(f32, fn_80190534((u32) &sp18, (u32) ((u8 *)&lbl_802165F8 + 0xC), 0U)), ((s32)0)));
        } else {
            M2C_FIELD(&lbl_803326A0, f32 *, 0x1400) = (f32) lbl_8038B07C;
        }
        if (fn_801904D4((u32) &sp18) != 0) {
            M2C_FIELD(&lbl_803326A0, f32 *, 0x1404) = (f32) M2C_BITWISE(f64, fn_801FA9B8(M2C_BITWISE(f32, fn_80190534((u32) &sp18, (u32) ((u8 *)&lbl_802165F8 + 0x20), 0U)), ((s32)0)));
        } else {
            M2C_FIELD(&lbl_803326A0, f32 *, 0x1404) = (f32) lbl_8038B080;
        }
        if (fn_801904D4((u32) &sp18) != 0) {
            M2C_FIELD(&lbl_803326A0, f32 *, 0x1408) = (f32) M2C_BITWISE(f64, fn_801FA9B8(M2C_BITWISE(f32, fn_80190534((u32) &sp18, (u32) ((u8 *)&lbl_802165F8 + 0x2C), 0U)), ((s32)0)));
        } else {
            M2C_FIELD(&lbl_803326A0, f32 *, 0x1408) = (f32) lbl_8038B07C;
        }
        if (fn_801904D4((u32) &sp18) != 0) {
            M2C_FIELD(&lbl_803326A0, f32 *, 0x140C) = (f32) M2C_BITWISE(f64, fn_801FA9B8(M2C_BITWISE(f32, fn_80190534((u32) &sp18, (u32) ((u8 *)&lbl_802165F8 + 0x40), 0U)), ((s32)0)));
        } else {
            M2C_FIELD(&lbl_803326A0, f32 *, 0x140C) = (f32) lbl_8038B084;
        }
        if (fn_801904D4((u32) &sp18) != 0) {
            M2C_FIELD(&lbl_803326A0, f32 *, 0x1410) = (f32) M2C_BITWISE(f64, fn_801FA9B8(M2C_BITWISE(f32, fn_80190534((u32) &sp18, (u32) ((u8 *)&lbl_802165F8 + 0x54), 0U)), ((s32)0)));
        } else {
            M2C_FIELD(&lbl_803326A0, f32 *, 0x1410) = (f32) lbl_8038B088;
        }
        if (fn_801904D4((u32) &sp18) != 0) {
            M2C_FIELD(&lbl_803326A0, f32 *, 0x1414) = (f32) M2C_BITWISE(f64, fn_801FA9B8(M2C_BITWISE(f32, fn_80190534((u32) &sp18, (u32) ((u8 *)&lbl_802165F8 + 0x68), 0U)), ((s32)0)));
        } else {
            M2C_FIELD(&lbl_803326A0, f32 *, 0x1414) = (f32) lbl_8038B07C;
        }
        fn_80190498((s32) &sp18, -1);
        return 0U;
    }
    goto loop_1;
}
