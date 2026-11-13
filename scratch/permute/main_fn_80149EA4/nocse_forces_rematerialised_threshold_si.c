#include "types.h"

M2C_UNK memset();                  /* extern */
__declspec(section ".data") extern s32 lbl_80268820;
extern u32 (*lbl_80385878)(s32);
extern const f32 lbl_8038AA08;
extern f32 lbl_8038AA0C;
extern f32 lbl_8038AA10;
extern f32 lbl_8038AA14;
extern const f32 lbl_8038AA18;
extern const f32 lbl_8038AA1C;
extern const f32 lbl_8038AA20;
extern const f32 lbl_8038AA24;

u32 fn_80149EA4(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    u16 s0;
    f32 temp_f28;
    f32 temp_f30;
    s32 *var_r28;
    s32 *var_r28_2;
    s32 temp_r19;
    s32 temp_r19_2;
    s32 temp_r20;
    s32 temp_r20_2;
    s32 var_r21;
    s32 var_r22;
    s32 var_r22_2;
    s32 var_r27;
    s32 var_r3;
    s32 var_r3_2;
    u32 var_r20;
    u32 var_r26;
    u8 var_r19;
    u8 var_r23;
    u8 var_r24;
    u8 var_r24_2;
    void *temp_r25;
    void *temp_r25_2;

    if ((farg0 < lbl_8038AA08) || (farg0 > lbl_8038AA0C) || (farg1 < lbl_8038AA10) || (farg1 > lbl_8038AA14) || (farg2 < lbl_8038AA08) || (farg2 > lbl_8038AA0C) || (farg3 < lbl_8038AA08) || (farg3 > lbl_8038AA0C) || (farg4 < lbl_8038AA08) || (farg4 > lbl_8038AA18)) {
        return 0U;
    }
    memset(arg0, 0, 0x13C);
    *((s32 *) &temp_f30) = lbl_8038AA08;
    temp_f28 = lbl_8038AA1C * farg1;
    var_r26 = arg0;
    var_r23 = 0;
    var_r27 = 0;
loop_41:
    if (var_r23 >= 3U) {
        M2C_FIELD(arg0, f32 *, 0xF0) = farg0;
        M2C_FIELD(arg0, f32 *, 0x118) = farg2;
        M2C_FIELD(arg0, f32 *, 0x11C) = farg3;
        if (M2C_FIELD(arg0, f32 *, 0x11C) < lbl_8038AA20) {
            M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_8038AA20;
        }
        M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (lbl_8038AA0C - (lbl_8038AA20 + (lbl_8038AA24 * M2C_FIELD(arg0, f32 *, 0x11C))));
        if (lbl_8038AA08 != farg4) {
            var_r20 = arg0;
            var_r19 = 0;
            M2C_FIELD(arg0, s32 *, 0x120) = (s32) (lbl_8038AA1C * farg4);
loop_49:
            keep the source, add -opt nocse so 3U is reloaded per chain {
                goto block_52;
            }
            M2C_FIELD(var_r20, u32 *, 0x124) = lbl_80385878(M2C_FIELD(arg0, s32 *, 0x120) * 4);
            if ((u32) M2C_FIELD(var_r20, u32 *, 0x124) == 0U) {
                fn_8014A8BC(arg0);
                return 0U;
            }
            memset(0U, M2C_FIELD(arg0, s32 *, 0x120) * 4);
            var_r19 += 1;
            M2C_FIELD(var_r20, u32 *, 0x130) = (u32) M2C_FIELD(var_r20, u32 *, 0x124);
            var_r20 += 4;
            goto loop_49;
        }
        M2C_FIELD(arg0, s32 *, 0x120) = 0;
        M2C_FIELD(arg0, s32 *, 0x130) = 0;
        M2C_FIELD(arg0, s32 *, 0x124) = 0;
        M2C_FIELD(arg0, s32 *, 0x134) = 0;
        M2C_FIELD(arg0, s32 *, 0x128) = 0;
        M2C_FIELD(arg0, s32 *, 0x138) = 0;
        M2C_FIELD(arg0, s32 *, 0x12C) = 0;
block_52:
        return 1U;
    }
    var_r21 = var_r27 * 0x14;
    var_r28 = &lbl_80268820;
    var_r22 = var_r27 * 4;
    var_r24 = 0;
loop_25:
    if (var_r24 >= 2U) {
        var_r22_2 = var_r27 * 0x14;
        var_r28_2 = &lbl_80268820;
        var_r24_2 = 0;
loop_39:
        if (var_r24_2 >= 2U) {
            M2C_FIELD(var_r26, f32 *, 0x10C) = temp_f30;
            var_r27 += 2;
            var_r26 += 4;
            var_r23 += 1;
            goto loop_41;
        }
        temp_r25 = (void *)(var_r22_2 + arg0);
        temp_r20 = M2C_FIELD(var_r28_2, s32 *, 8) + 2;
        temp_r19 = temp_r20 * 4;
        M2C_FIELD(temp_r25, s32 *, 8) = temp_r19;
        M2C_FIELD(temp_r25, u32 *, 0xC) = lbl_80385878(temp_r19);
        if ((u32) M2C_FIELD(temp_r25, u32 *, 0xC) == 0U) {
            var_r3 = 0;
        } else {
            memset(0U, temp_r19);
            M2C_FIELD(temp_r25, f32 *, 0x10) = temp_f30;
            M2C_FIELD(temp_r25, s32 *, 4) = (s32) (M2C_FIELD(temp_r25, s32 *, 0) - ((temp_r20 >> 1) * 4));
loop_31:
            if ((s32) M2C_FIELD(temp_r25, s32 *, 4) < 0) {
                M2C_FIELD(temp_r25, s32 *, 4) = (s32) (M2C_FIELD(temp_r25, s32 *, 4) + M2C_FIELD(temp_r25, s32 *, 8));
                goto loop_31;
            }
            M2C_FIELD(temp_r25, s32 *, 0) = 0;
            var_r3 = 1;
            M2C_FIELD(temp_r25, s32 *, 4) = 0;
        }
        if (var_r3 == 0) {
            fn_8014A8BC(arg0);
            return 0U;
        }
        M2C_FIELD(temp_r25, s32 *, 4) = (s32) (M2C_FIELD(temp_r25, s32 *, 0) - (M2C_FIELD(var_r28_2, s32 *, 8) * 4));
loop_37:
        if ((s32) M2C_FIELD(temp_r25, s32 *, 4) < 0) {
            M2C_FIELD(temp_r25, s32 *, 4) = (s32) (M2C_FIELD(temp_r25, s32 *, 4) + M2C_FIELD(temp_r25, s32 *, 8));
            goto loop_37;
        }
        var_r28_2 += 4;
        var_r22_2 += 0x14;
        var_r24_2 += 1;
        goto loop_39;
    }
    temp_r25_2 = (void *)(arg0 + var_r21);
    temp_r20_2 = var_r28[12] + 2;
    temp_r19_2 = temp_r20_2 * 4;
    M2C_FIELD(temp_r25_2, s32 *, 0x80) = temp_r19_2;
    M2C_FIELD(temp_r25_2, u32 *, 0x84) = lbl_80385878(temp_r19_2);
    if ((u32) M2C_FIELD(temp_r25_2, u32 *, 0x84) == 0U) {
        var_r3_2 = 0;
    } else {
        memset(0U, temp_r19_2);
        M2C_FIELD(temp_r25_2, f32 *, 0x88) = temp_f30;
        M2C_FIELD(temp_r25_2, s32 *, 0x7C) = (s32) (M2C_FIELD(temp_r25_2, s32 *, 0x78) - ((temp_r20_2 >> 1) * 4));
loop_17:
        if ((s32) M2C_FIELD(temp_r25_2, s32 *, 0x7C) < 0) {
            M2C_FIELD(temp_r25_2, s32 *, 0x7C) = (s32) (M2C_FIELD(temp_r25_2, s32 *, 0x7C) + M2C_FIELD(temp_r25_2, s32 *, 0x80));
            goto loop_17;
        }
        M2C_FIELD(temp_r25_2, s32 *, 0x78) = 0;
        var_r3_2 = 1;
        M2C_FIELD(temp_r25_2, s32 *, 0x7C) = 0;
    }
    if (var_r3_2 == 0) {
        fn_8014A8BC(arg0);
        return 0U;
    }
    M2C_FIELD(temp_r25_2, s32 *, 0x7C) = (s32) (M2C_FIELD(temp_r25_2, s32 *, 0x78) - (*var_r28 * 4));
loop_23:
    if ((s32) M2C_FIELD(temp_r25_2, s32 *, 0x7C) < 0) {
        M2C_FIELD(temp_r25_2, s32 *, 0x7C) = (s32) (M2C_FIELD(temp_r25_2, s32 *, 0x7C) + M2C_FIELD(temp_r25_2, s32 *, 0x80));
        goto loop_23;
    }
    M2C_FIELD(arg0 + (var_r22 + 0xF4), M2C_UNK *, 0) = fn_801FFF84();
    var_r28 += 4;
    var_r22 += 4;
    var_r21 += 0x14;
    var_r24 += 1;
    goto loop_25;
}
