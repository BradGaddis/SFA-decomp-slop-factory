#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8025E760;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern s32 lbl_80385B04;
extern f32 lbl_80385B08;
extern f32 lbl_803862D8;
extern f32 lbl_803862DC;
extern f32 lbl_803862E0;
extern f32 lbl_803862E4;
extern const f32 lbl_80389E80;
extern const f32 lbl_80389E84;
extern const f32 lbl_80389E88;
extern f32 lbl_80389E8C;
extern f32 lbl_80389E90;
extern const f32 lbl_80389EE0;
extern const f32 lbl_80389EE4;
extern const f32 lbl_80389EE8;
extern const f32 lbl_80389EEC;
extern f32 lbl_80389EF0;
extern f32 lbl_80389EF4;

extern f32 fn_800317AC();
extern f32 fn_8015F068();
u32 fn_80103C58(u32 arg0) {
    u32 var_r4;
    s32 sp18;
    s32 sp1C;
    s32 sp10;
    u32 temp_r3_2;
    M2C_UNK *var_r29;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f31;
    f32 var_f1;
    s16 temp_r5;
    s32 var_ctr;
    s32 var_r26;
    u32 temp_r25;
    u32 temp_r3;
    M2C_UNK *var_r27;
    u32 var_r3;
    u32 var_r28;
    s32 sp14;
    u8 temp_r4;

    var_r3 = arg0;
    temp_r25 = var_r3;
    if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 4) && (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 1) || (var_r3 = fn_800446B0(), ((!var_r3) != 0)))) {
        if (M2C_FIELD(temp_r25, s16 *, 0x180) == 0) {
            lbl_803862D8 = M2C_BITWISE(f32, fn_800317AC(0x1AEU, lbl_803862D8, lbl_80389E84, lbl_80389E88, ((s32)0), ((s32)0), ((s32)0)));
            temp_f1 = M2C_BITWISE(f32, fn_800317AC(0x1AEU, lbl_803862DC, lbl_80389E84, lbl_80389E88, ((s32)0), ((s32)0), ((s32)0)));
            lbl_803862DC = temp_f1;
            if ((lbl_80389E84 == lbl_803862D8) && (lbl_80389E84 == (f32) temp_f1)) {
                M2C_FIELD(temp_r25, s16 *, 0x180) = 1;
            }
        }
        if (M2C_FIELD(temp_r25, s16 *, 0x182) == 0) {
            lbl_803862E0 = M2C_BITWISE(f32, fn_800317AC(0x1AEU, lbl_803862E0, lbl_80389E84, lbl_80389EE0, ((s32)0), ((s32)0), ((s32)0)));
            temp_f1_2 = M2C_BITWISE(f32, fn_800317AC(0x1AEU, lbl_803862E4, lbl_80389E84, lbl_80389EE0, ((s32)0), ((s32)0), ((s32)0)));
            lbl_803862E4 = temp_f1_2;
            if ((lbl_80389E84 == lbl_803862E0) && (lbl_80389E84 == (f32) temp_f1_2)) {
                M2C_FIELD(temp_r25, s16 *, 0x182) = 1;
            }
        }
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x168) != 0) {
            if ((s16) M2C_FIELD(temp_r25, s16 *, 0x180) == 1) {
                temp_r3 = fn_80031848((u32) (s32) lbl_803862D8, 0x280U, 0x1AEU, 5U);
                sp14 = temp_r3 ^ 0x80000000;
                sp10 = 0x43300000;
                lbl_803862D8 = (f32) temp_r3;
                temp_f2 = (f32) fn_80031848((u32) (s32) lbl_803862DC, 0U, 0x1AEU, 5U);
                lbl_803862DC = temp_f2;
                if ((lbl_80389E8C == lbl_803862D8) && (lbl_80389E84 == temp_f2)) {
                    M2C_FIELD(temp_r25, s16 *, 0x180) = 2;
                }
            }
            if ((s16) M2C_FIELD(temp_r25, s16 *, 0x182) == 1) {
                /* add `extern f32 fn_80031848(s32);` at file scope if retail shows a bare `bl` with no conversion */
                temp_r3_2 = fn_80031848((u32) (s32) lbl_803862E0, -0x280U, 0x1AEU, 5U);
                sp1C = temp_r3_2 ^ 0x80000000;
                sp18 = 0x43300000;
                lbl_803862E0 = (f32) temp_r3_2;
                temp_f2_2 = (f32) fn_80031848((u32) (s32) lbl_803862E4, 0U, 0x1AEU, 5U);
                lbl_803862E4 = temp_f2_2;
                if ((lbl_80389E90 == lbl_803862E0) && (lbl_80389E84 == temp_f2_2)) {
                    M2C_FIELD(temp_r25, s16 *, 0x182) = 2;
                }
            }
        }
        temp_f31 = lbl_80389EE4;
        var_r27 = &lbl_8025E760;
        var_r28 = temp_r25;
        var_r29 = &lbl_802A2B60;
        var_r26 = 0;
        do {
            temp_r5 = M2C_FIELD(var_r29, s16 *, 0x1A);
            var_f1 = lbl_80389E84;
            if (temp_r5 > 0) {
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x14D) != 0)) {
                    var_f1 = (f32) M2C_FIELD(var_r29, s16 *, 0x1C) / (f32) M2C_FIELD(var_r29, s16 *, 0x1E);
                } else {
                    var_f1 = (f32) M2C_FIELD(var_r29, s16 *, 0x18) / (f32) temp_r5;
                }
            }
            if (var_f1 < temp_f31) {
                M2C_FIELD(temp_r25 + (var_r26 + 0xC8), M2C_UNK *, 0) = 4;
            } else if (var_f1 < lbl_80389EE8) {
                M2C_FIELD(temp_r25 + (var_r26 + 0xC8), M2C_UNK *, 0) = 3;
            } else if (var_f1 < lbl_80389E80) {
                M2C_FIELD(temp_r25 + (var_r26 + 0xC8), M2C_UNK *, 0) = 2;
            } else {
                M2C_FIELD(temp_r25 + (var_r26 + 0xC8), M2C_UNK *, 0) = 0;
            }
            temp_r4 = M2C_FIELD(temp_r25 + (var_r26 + 0xC8), M2C_UNK *, 0);
            if (temp_r4 != 0) {
                M2C_FIELD(var_r28, u32 *, 0xCC) = (u32) (M2C_FIELD(var_r28, u32 *, 0xCC) - (temp_r4 * lbl_80385B04));
                M2C_FIELD(var_r27, f32 *, 0xC) = (f32) ((lbl_80389EF0 * (lbl_80389E88 + M2C_BITWISE(f32, fn_8015F068(M2C_FIELD(var_r28, u32 *, 0xCC), (u32) temp_r4, var_f1)))) + lbl_80389EEC);
            } else {
                M2C_FIELD(var_r27, f32 *, 0xC) = (f32) lbl_80389E88;
            }
            var_r26 += 1;
            var_r28 += 4;
            var_r27 += 0x10;
            var_r29 += 0x48;
        } while (var_r26 < 4);
        var_r3 = temp_r25;
        var_r4 = temp_r25;
        var_ctr = 4;
        do {
            if (M2C_FIELD(var_r3, s16 *, 0x128) != 0) {
                if (lbl_80389E84 == M2C_FIELD(var_r4, f32 *, 0x138)) {
                    M2C_FIELD(var_r4, f32 *, 0x138) = (f32) lbl_80389EF4;
                }
                ((s32)0);
                if (M2C_FIELD(var_r4, f32 *, 0x138) == lbl_80389EE4) {
                    M2C_FIELD(var_r3, s16 *, 0x130) = 1;
                } else {
                    M2C_FIELD(var_r3, s16 *, 0x130) = 0;
                }
                M2C_FIELD(var_r4, f32 *, 0x138) = (f32) (M2C_FIELD(var_r4, f32 *, 0x138) - lbl_80385B08);
                ((s32)0);
                if (M2C_FIELD(var_r4, f32 *, 0x138) == lbl_80389E84) {
                    M2C_FIELD(var_r3, s16 *, 0x128) = 0;
                    M2C_FIELD(var_r4, f32 *, 0x138) = (f32) lbl_80389E84;
                }
            } else {
                M2C_FIELD(var_r3, s16 *, 0x130) = 0;
            }
            var_r3 += 2;
            var_r4 += 4;
            var_ctr -= 1;
        } while (var_ctr != 0);
    }
    return var_r3;
}
