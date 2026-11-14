#include "types.h"

extern M2C_UNK fn_801819CC();                        /* extern */
extern M2C_UNK memcpy();        /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8025B5B8;
__declspec(section ".data") extern M2C_UNK lbl_802D6DC0;
__declspec(section ".data") extern M2C_UNK lbl_802D7A40;
extern u32 lbl_803862CC;
extern const f32 lbl_80389B4C;
extern const f32 lbl_80389B50;
extern const f32 lbl_80389B54;
extern const f64 lbl_80389B58;
extern f32 lbl_80389B60;
extern const f32 lbl_80389B64;

u32 fn_800F587C(u32 arg0, f32 farg0, f32 farg1) {
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    M2C_UNK *var_r27_2;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_5;
    f32 temp_f30;
    f32 var_f0_2;
    f64 temp_f1_4;
    f64 var_f0;
    s32 temp_r6;
    s32 var_r26;
    s32 var_r28;
    s8 var_r0_2;
    u32 temp_ret;
    u32 var_r26_2;
    u32 var_r27;
    u32 var_r3;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 var_r0;
    u8 var_r3_2;
    void *temp_r27;

    var_r0 = 0;
    M2C_FIELD(arg0, u16 *, 0xA) = (u16) (M2C_FIELD(arg0, u16 *, 0xA) & 0xFF73);
    if ((M2C_FIELD(arg0, f32 *, 0xAC) != lbl_80389B4C) || (M2C_FIELD(arg0, f32 *, 0xB0) != lbl_80389B4C) || (M2C_FIELD(arg0, f32 *, 0xB4) != lbl_80389B4C)) {
        var_r0 = 1;
    }
    if (var_r0 != 0) {
        M2C_FIELD(arg0, u16 *, 0xA) = (u16) (M2C_FIELD(arg0, u16 *, 0xA) | 1);
    } else {
        M2C_FIELD(arg0, u16 *, 0xA) = (u16) (M2C_FIELD(arg0, u16 *, 0xA) & 0xFFFE);
    }
    if ((s32) (M2C_FIELD(arg0, u8 *, 0x70) + 1) > 2) {
        var_r3 = M2C_FIELD(arg0, u8 *, 0x70) / 11;
        var_r0_2 = var_r3 + 2;
    } else {
        var_r3 = M2C_FIELD(arg0, u8 *, 0x85) != 0;
        var_r0_2 = var_r3 + 1;
    }
    M2C_FIELD(arg0, s8 *, 0x76) = var_r0_2;
    M2C_FIELD(arg0, u8 *, 0xEE) = 0U;
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x80);
    if (lbl_80389B4C == temp_f1) {
        var_r28 = 1;
    } else if (lbl_80389B50 == temp_f1) {
        var_r28 = 2;
    } else {
        var_r28 = 3;
    }
    temp_f30 = lbl_80389B54;
    var_r27 = arg0;
    var_r26 = 0;
loop_22:
    if (var_r26 < var_r28) {
        temp_r0 = M2C_FIELD(arg0, u8 *, 0xEE);
        temp_f1_2 = M2C_FIELD(var_r27, f32 *, 0x88) * temp_f30;
        temp_f0 = M2C_FIELD(var_r27, f32 *, 0x8C) * temp_f30;
        temp_f1_3 = (temp_f1_2 * temp_f1_2) + (temp_f0 * temp_f0);
        if ((f32) (temp_r0 * temp_r0) < temp_f1_3) {
            if (lbl_80389B4C == temp_f1_3) {
                var_f0 = lbl_80389B58;
            } else {
                var_f0 = (f64) temp_f1_3 * __frsqrte(temp_f1_3);
            }
            temp_ret = fn_801FF45C(var_r3, (f32) fabs((f32) var_f0));
            temp_f1_4 = (*( f64 *)(void *)&(temp_ret));
            var_r3 = temp_ret;
            M2C_FIELD(arg0, u8 *, 0xEE) = (u8) (s32) (f32) temp_f1_4;
        }
        var_r27 += 0xC;
        var_r26 += 1;
        goto loop_22;
    }
    temp_r0_2 = M2C_FIELD(arg0, u8 *, 0x71);
    if ((temp_r0_2 == 4) || (temp_r0_2 == 5) || (temp_r0_2 == 6)) {
        var_f0_2 = lbl_80389B60;
        temp_f1_5 = (f32) M2C_FIELD(arg0, u8 *, 0x79);
        if (temp_f1_5 < var_f0_2) {

        } else {
            var_f0_2 = lbl_80389B64;
            if (temp_f1_5 > var_f0_2) {

            } else {
                var_f0_2 = temp_f1_5;
            }
        }
        M2C_FIELD(arg0, u8 *, 0x79) = (u8) (s32) var_f0_2;
    }
    var_r3_2 = 0;
    if (((u8) M2C_FIELD(arg0, u8 *, 0x71) == 2) && ((u8) M2C_FIELD(arg0, u8 *, 0x72) == 4)) {
        var_r3_2 = 1;
    }
    if (var_r3_2 != 0) {
        M2C_FIELD(arg0, u16 *, 0xA) = (u16) (M2C_FIELD(arg0, u16 *, 0xA) | 0x10);
    } else {
        M2C_FIELD(arg0, u16 *, 0xA) = (u16) (M2C_FIELD(arg0, u16 *, 0xA) & 0xFFFFFFEF);
    }
    fn_80181810((s32) &lbl_802D7A40, 0x140);
    if ((s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x64), s32 *, 0x2C) == 0) {
        fn_80181D70(0U);
        fn_801819CC((u8 *)&lbl_8025B5B8 + 0x15C);
        sp8 = 0x3C;
        fn_80188110(0, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, M2C_ERROR(/* Unable to find stack arg 0x0 in block */));
        fn_80182604(0U, 1U, 1U, 0U, 0U);
        fn_801862C0(0, 0xFF, 0xFF, 4, 0xFF, 0xFF, 0xFF);
        fn_801850C4(0U, 4U);
        fn_801849A4(4U, 0U, 0U, 1U, 0U, 0U, 2U);
        sp8 = 1;
        spC = 0;
        sp10 = 0;
        sp14 = 0;
        fn_801855BC(0U, 7U, 7U, 7U, 5U, 0U, 0U, 0U);
        temp_r0_3 = M2C_FIELD(arg0, u8 *, 0x74);
        if ((s32) temp_r0_3 != 1) {
            if ((s32) temp_r0_3 < 1) {
                if ((s32) temp_r0_3 < 0) {

                } else {
                    fn_80184F1C(1U, 4U, 5U, 0U);
                }
            }
        } else {
            fn_80184F1C(1U, 4U, 1U, 0U);
        }
        fn_8018507C(1, 3, 0);
        fn_801861BC(7U, 0U, 0U, 7U, 0U);
    } else {
        fn_80181D70(0U);
        fn_801819CC((u8 *)&lbl_8025B5B8 + 0x1B4);
        sp8 = 0x3C;
        fn_80188110(0, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, M2C_ERROR(/* Unable to find stack arg 0x0 in block */));
        fn_801849A4(4U, 0U, 0U, 1U, 0U, 0U, 2U);
        fn_801849A4(5U, 0U, 0U, 0U, 0U, 0U, 2U);
        fn_80182604(1U, 1U, 1U, 0U, 0U);
        fn_80182218(0U, 1U, 4U, 0U, 0x7DU);
        fn_801862C0(0, 0, 0, 4, 0xFF, 0xFF, 0xFF);
        if ((u8) M2C_FIELD(arg0, u8 *, 0x75) != 0) {
            sp8 = 1;
            spC = 0;
            fn_80185370(0U, 0xFU, 9U, 0xDU, 0xAU, 0U, 2U, 1U);
        } else {
            sp8 = 1;
            spC = 0;
            fn_80185370(0U, 0xFU, (u32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x64), u8 *, 0x36), 0xAU, 0xFU, 0U, 0U, 0U);
        }
        sp8 = 1;
        spC = 0;
        sp10 = 0;
        sp14 = 0;
        fn_801855BC(0U, 7U, 4U, 5U, 7U, 0U, 0U, 0U);
        temp_r0_4 = M2C_FIELD(arg0, u8 *, 0x74);
        if ((s32) temp_r0_4 != 1) {
            if ((s32) temp_r0_4 < 1) {
                if ((s32) temp_r0_4 < 0) {

                } else {
                    fn_80184F1C(1U, 4U, 5U, 0U);
                }
            }
        } else {
            fn_80184F1C(1U, 4U, 1U, 0U);
        }
        fn_80182458(0);
        fn_8018507C(1, 3, 0);
        fn_801861BC(7U, 0U, 0U, 7U, 0U);
    }
    M2C_FIELD(arg0, u16 *, 0xEC) = fn_80181854();
    var_r27_2 = &lbl_802D6DC0;
    var_r26_2 = 0;
loop_59:
    if (var_r26_2 < (u32) lbl_803862CC) {
        if (memcmp(var_r27_2, &lbl_802D7A40, (s32) M2C_FIELD(arg0, u16 *, 0xEC)) != 0) {
            var_r27_2 += 0x140;
            var_r26_2 += 1;
            goto loop_59;
        }
    }
    if (var_r26_2 == (u32) lbl_803862CC) {
        temp_r6 = var_r26_2 * 0x140;
        temp_r27 = (u8 *)&lbl_802D6DC0 + temp_r6;
        memcpy(temp_r27, &lbl_802D7A40, M2C_FIELD(arg0, u16 *, 0xEC), temp_r6);
        lbl_803862CC += 1;
        DCFlushRange(temp_r27, (s32) M2C_FIELD(arg0, u16 *, 0xEC));
    }
    M2C_FIELD(arg0, void **, 0xE8) = (void *) ((u8 *)&lbl_802D6DC0 + (var_r26_2 * 0x140));
    return (u32) &lbl_802D6DC0;
}
