#pragma ppc_unroll_factor_limit 1
#include "types.h"

u32 fn_80047C18();                      /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern f32 lbl_80385B00;
extern const f32 lbl_803877E8;
extern const s32 lbl_803877EC;
extern s32 lbl_803877F0;
extern u16 lbl_803877F4;
extern const f32 lbl_80387808;
extern const f32 lbl_8038780C;
extern const f32 lbl_80387828;
extern const f32 lbl_80387854;
extern const f32 lbl_80387880;
extern s32 lbl_8038B688;
extern u16 lbl_8038B68C;

u32 fn_8004C084(u32 arg0) {
    f32 sp74;
    f32 sp70;
    f32 sp6C;
    f32 sp68;
    f32 sp64;
    f32 sp60;
    s32 sp48;
    f32 sp58;
    u16 sp54;
    s32 sp50;
    s32 sp4C;
    s32 sp5C;
    u16 sp44;
    s32 sp40;
    s32 sp3C;
    s32 sp38;
    M2C_UNK sp30;
    s32 sp2C;
    s32 sp28;
    M2C_UNK sp20;
    M2C_UNK sp18;
    s32 sp14;
    s32 sp10;
    M2C_UNK sp8;
    f32 *var_r31;
    s32 temp_r30;
    s32 var_r29;
    u32 var_r3;
    u8 var_r5;
    u8 *temp_r28;

    temp_r28 = M2C_FIELD(arg0, void **, 0x2C0);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x2AC) == 0) {
        if (M2C_FIELD(arg0, s16 *, 0x268) <= 0) {
            return fn_80047C18(9U);
        }
        var_r5 = 0;
        M2C_FIELD(&lbl_802A2B60, s8 *, 0x154) = 0;
        M2C_FIELD(arg0, s8 *, 0x260) = 1;
        M2C_FIELD(arg0, s8 *, 0x334) = 2;
        M2C_FIELD(temp_r28, f32 *, 0xA0) = (f32) lbl_8038780C;
        if (M2C_FIELD(arg0, f32 *, 0x88) > lbl_8038780C) {

        } else {
            var_r5 = 1;
        }
        M2C_FIELD(temp_r28, u8 *, 0xA4) = var_r5;
        M2C_FIELD(temp_r28, s8 *, 0xA5) = 0;
        if (M2C_FIELD(temp_r28, s8 *, 0xA5)) M2C_FIELD(temp_r28, s8 *, 0xA6) = 0;
        M2C_FIELD(arg0, s32 *, 0x2AC) = (s32) (M2C_FIELD(arg0, s32 *, 0x2AC) + 1);
        goto block_7;
    }
block_7:
    var_r29 = 0;
    var_r31 = &sp58;
    do {
        temp_r30 = var_r29 + 0xA5;
        if ((u8) *(temp_r30 + temp_r28) == 0) {
            sp58 = lbl_803877E8;
            sp5C = lbl_803877EC;
            if ((u8) M2C_FIELD(temp_r28, u8 *, 0xA4) == 0) {
                if (M2C_FIELD(arg0, f32 *, 0x88) > (*var_r31 - lbl_80387828)) {
                    sp50 = lbl_803877F0;
                    sp54 = lbl_803877F4;
                    sp48 = 0;
                    sp4C = -1;
                    fn_800D335C((u32) &sp30, (u32) &sp48, arg0, 0x155U, 0U, 0U, 0U, 1U, lbl_80387808);
                    sp28 = sp48;
                    sp2C = sp4C;
                    fn_800D2EF8(&sp28, arg0 + 0x40);
                    sp6C = M2C_FIELD(arg0, f32 *, 0x80);
                    sp70 = M2C_FIELD(arg0, f32 *, 0x84);
                    sp74 = *var_r31;
                    fn_800D335C((u32) &sp20, 0U, 0U, 0x154U, (u32) &sp6C, (u32) &sp50, 4U, 1U, lbl_80387808);
                    *(temp_r28 + temp_r30) = 1;
                }
            } else if (M2C_FIELD(arg0, f32 *, 0x88) < -(*var_r31 - lbl_80387828)) {
                sp40 = lbl_8038B688;
                sp44 = lbl_8038B68C;
                sp38 = 0;
                sp3C = -1;
                fn_800D335C((u32) &sp18, (u32) &sp38, arg0, 0x155U, 0U, 0U, 0U, 1U, lbl_80387808);
                sp10 = sp38;
                sp14 = sp3C;
                fn_800D2EF8(&sp10, arg0 + 0x40);
                sp60 = M2C_FIELD(arg0, f32 *, 0x80);
                sp64 = M2C_FIELD(arg0, f32 *, 0x84);
                sp68 = -*var_r31;
                fn_800D335C((u32) &sp8, 0U, 0U, 0x154U, (u32) &sp60, (u32) &sp40, 4U, 1U, lbl_80387808);
                *(temp_r28 + temp_r30) = 1;
            }
        }
        var_r29 += 1;
        var_r31 += 4;
    } while (var_r29 < 2);
    fn_800507D0(arg0);
    var_r3 = fn_80046ABC(arg0, M2C_BITWISE(f32, fn_8004EC34(arg0, 0U, lbl_8038780C, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
    if (M2C_FIELD(arg0, f32 *, 0x110) < (lbl_80387854 * M2C_FIELD(arg0, f32 *, 0x118))) {
        M2C_FIELD(arg0, f32 *, 0x1A4) = (f32) lbl_8038780C;
    }
    M2C_FIELD(temp_r28, f32 *, 0xA0) = (f32) ((M2C_FIELD(arg0, f32 *, 0x110) * lbl_80385B00) + M2C_FIELD(temp_r28, f32 *, 0xA0));
    if (M2C_FIELD(temp_r28, f32 *, 0xA0) > lbl_80387880) {
        M2C_FIELD(arg0, s8 *, 0x260) = 0;
        /* add `extern f32 fn_80047C18(s32);` at file scope if retail shows a bare `bl` with no conversion */
        var_r3 = fn_80047C18(arg0, 3);
    }
    return var_r3;
}
