#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802234D0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802D7E28;
__declspec(section ".data") extern M2C_UNK lbl_802D7E38;
extern volatile s32 lbl_80385B14;
extern f32 lbl_803862D8;
extern volatile f32 lbl_803862DC;
extern f32 lbl_80389C54;
extern f32 lbl_80389C6C;
extern f32 lbl_80389C70;
extern f32 lbl_80389C7C;
extern const f32 lbl_80389C98;
extern f32 lbl_80389CA0;
extern const f32 lbl_80389D18;
extern const f32 lbl_80389D1C;
extern f32 lbl_80389D20;
extern f32 lbl_80389D24;
extern f32 lbl_80389D28;
extern const f32 lbl_80389D2C;
extern const f32 lbl_80389D30;
extern const f32 lbl_80389D34;
extern volatile f32 lbl_80389D38;
extern const f32 lbl_80389D3C;

u32 fn_800FC718(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 var_f4;
    f32 var_f4_2;
    f32 var_f4_3;
    f32 var_f4_4;
    f32 var_f4_5;
    f32 var_f4_6;
    f32 var_f9;
    s32 temp_r0;
    s32 temp_r30;
    u32 var_r31;
    void *__restrict temp_r8;

    var_f9 = lbl_80389C54;
    temp_r8 = (void *)(arg0 + ((lbl_80385B14 * 0x70) + 0x40));
    if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) == 2)) {
        *((s32 *) &var_f9) = lbl_80389C7C;
    }
    switch ((s32) arg1) {                           /* irregular */
    default:
    case 1:
        var_r31 = arg0 + 0x2B0;
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
            var_f4 = lbl_80389D18 * farg0;
            if ((var_f4 > lbl_80389C54) && (var_f4 < lbl_80389C98)) {
                *((s32 *) &var_f4) = lbl_80389C98;
            }
            sp8 = lbl_80389C98;
            temp_r0 = lbl_80385B14 * 4;
            spC = lbl_80389C54;
            sp10 = lbl_80389C54;
            sp14 = lbl_80389C98;
            sp18 = lbl_80389C98;
            fn_800FAE3C(lbl_80389D1C + (lbl_803862D8 + *((u8 *)&lbl_802D7E28 + temp_r0)), lbl_80389D20 + (var_f9 + (lbl_803862DC + *((u8 *)&lbl_802D7E38 + temp_r0))), lbl_80389C6C, var_f4, lbl_80389C70, lbl_80389C54, lbl_80389C54, lbl_80389C98);
        } else if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) == 1) || ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) == 2)) {
            var_f4_2 = lbl_80389D24 * farg0;
            if ((var_f4_2 > lbl_80389C54) && (var_f4_2 < lbl_80389C98)) {
                var_f4_2 = lbl_80389C98;
            }
            sp8 = lbl_80389C98;
            spC = M2C_FIELD(temp_r8, f32 *, 0x40);
            sp10 = M2C_FIELD(temp_r8, f32 *, 0x44);
            sp14 = M2C_FIELD(temp_r8, f32 *, 0x48);
            sp18 = M2C_FIELD(temp_r8, f32 *, 0x4C);
            fn_800FAE3C(lbl_803862D8 + lbl_80389D28, lbl_80389D2C + (lbl_803862DC + var_f9), lbl_80389C6C, var_f4_2, lbl_80389CA0, lbl_80389C54, lbl_80389C54, lbl_80389C98);
        } else if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x18) || ((u8) (M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) - 0x19) <= 1U) || ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x1E)) {
            var_f4_3 = lbl_80389D24 * farg0;
            if ((var_f4_3 > lbl_80389C54) && (var_f4_3 < lbl_80389C98)) {
                var_f4_3 = lbl_80389C98;
            }
            sp8 = lbl_80389C98;
            spC = M2C_FIELD(temp_r8, f32 *, 0x40);
            sp10 = M2C_FIELD(temp_r8, f32 *, 0x44);
            sp14 = M2C_FIELD(temp_r8, f32 *, 0x48);
            sp18 = M2C_FIELD(temp_r8, f32 *, 0x4C);
            fn_800FAE3C(lbl_80389D28 + lbl_803862D8, lbl_80389D2C + (lbl_803862DC + var_f9), lbl_80389C6C, var_f4_3, lbl_80389CA0, lbl_80389C54, lbl_80389C54, lbl_80389C98);
        } else {
            var_f4_4 = lbl_80389D30 * farg0;
            if ((var_f4_4 > lbl_80389C54) && (var_f4_4 < lbl_80389C98)) {
                var_f4_4 = lbl_80389C98;
            }
            sp8 = lbl_80389C98;
            spC = lbl_80389C54;
            sp10 = lbl_80389C54;
            sp14 = lbl_80389C98;
            sp18 = lbl_80389C98;
            fn_800FAE3C(lbl_80389D34 + lbl_803862D8, lbl_80389D38 + (var_f9 + lbl_803862DC), lbl_80389C6C, var_f4_4, lbl_80389CA0, lbl_80389C54, lbl_80389C54, lbl_80389C98);
        }
        break;
    case 0:
        var_r31 = arg0 + 0x260;
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
            var_f4_5 = lbl_80389D18 * farg0;
            if ((var_f4_5 > lbl_80389C54) && (var_f4_5 < lbl_80389C98)) {
                var_f4_5 = lbl_80389C98;
            }
            sp8 = lbl_80389C98;
            temp_r30 = lbl_80385B14 * 4;
            spC = M2C_FIELD(temp_r8, f32 *, 0x40);
            sp10 = M2C_FIELD(temp_r8, f32 *, 0x44);
            sp14 = M2C_FIELD(temp_r8, f32 *, 0x48);
            sp18 = M2C_FIELD(temp_r8, f32 *, 0x4C);
            fn_800FAE3C(lbl_80389D1C + (lbl_803862D8 + *((u8 *)&lbl_802D7E28 + temp_r30)), lbl_80389D3C + (var_f9 + (lbl_803862DC + *((u8 *)&temp_r30 + lbl_802D7E38))), lbl_80389C6C, var_f4_5, lbl_80389C70, lbl_80389C54, lbl_80389C54, *((u8 *)&lbl_802234D0 + (M2C_FIELD(((u8 *)&lbl_802A2B60 + lbl_80385B14), u8 *, 0x143) * 4)));
        } else if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) != 1) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) != 0x18) && ((u8) (M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) - 0x19) > 1U) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) != 0x1E)) {
            var_f4_6 = lbl_80389D24 * farg0;
            if ((var_f4_6 > lbl_80389C54) && (var_f4_6 < lbl_80389C98)) {
                var_f4_6 = lbl_80389C98;
            }
            sp8 = lbl_80389C98;
            spC = M2C_FIELD(temp_r8, f32 *, 0x40);
            sp10 = M2C_FIELD(temp_r8, f32 *, 0x44);
            sp14 = M2C_FIELD(temp_r8, f32 *, 0x48);
            sp18 = M2C_FIELD(temp_r8, f32 *, 0x4C);
            fn_800FAE3C(lbl_80389D28 + lbl_803862D8, lbl_80389D2C + (lbl_803862DC + var_f9), lbl_80389C6C, var_f4_6, lbl_80389CA0, lbl_80389C54, lbl_80389C54, lbl_80389C98);
        }
        break;
    }
    return fn_8016F89C(var_r31);
}
