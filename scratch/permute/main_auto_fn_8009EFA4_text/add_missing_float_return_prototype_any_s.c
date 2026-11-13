#include "types.h"

M2C_UNK fn_801819CC(M2C_UNK *);                     /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80235098;
__declspec(section ".data") extern M2C_UNK lbl_802FA170;
extern f32 lbl_80386908;
extern f32 lbl_8038690C;
extern f32 lbl_80386910;
extern f32 lbl_80386914;
extern f32 lbl_80386918;
extern f32 lbl_8038691C;
extern void *__restrict lbl_803869E0;
extern const f32 lbl_80388A5C;

u32 fn_8009EFA4(u32 arg0) {
    M2C_UNK sp20;
    s8 sp1F;
    s8 sp1E;
    u8 sp1D;
    u8 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 var_f1;
    u32 temp_r30;
    u32 temp_r29;
    u32 temp_r28;
    u8 var_r3;

    if ((u8) M2C_FIELD(lbl_803869E0, u8 *, 0x18) != 0) {
        var_r3 = fn_80141898(arg0) == 0;
    } else {
        var_r3 = 1;
    }
    fn_801891D4((u32) var_r3, lbl_8038691C, lbl_80386918, lbl_80386914, lbl_80386910, lbl_8038690C, lbl_80386908, M2C_ERROR(/* Read from unset register $f7 */));
    /* add `extern f32 fn_801EFB1C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r28 = fn_801EFB1C(lbl_80386910, M2C_ERROR(/* Read from unset register $f2 */));
    temp_r29 = fn_801EFB1C(lbl_80386914, M2C_ERROR(/* Read from unset register $f2 */));
    temp_r30 = fn_801EFB1C(lbl_80386918, M2C_ERROR(/* Read from unset register $f2 */));
    fn_80189314(fn_801EFB1C(lbl_8038691C, M2C_ERROR(/* Read from unset register $f2 */)), temp_r30, temp_r29, temp_r28);
    fn_801884DC((u32) &lbl_802FA170, 1U);
    fn_8017F550(0, 0x100005E2, 0, 0);
    sp8 = 0x3C;
    fn_80188110(0U, 0x3CU, 0x3CU, 0x3CU, 0x3CU, 0x3CU, 0x3CU, 0x3CU);
    fn_80181D70(0U);
    fn_80182604(1U, 1U, 1U, 0U, 0U, M2C_ERROR(/* Read from unset register $r8 */));
    fn_80182218(0U, 1U, 4U, 0U, 0x7DU);
    fn_801862C0(0U, 0U, 0U, 4U, 0xFFU, 0xFFU, 0xFFU);
    fn_801849A4(4U, 0U, 0U, 0U, 0U, 0U, 2U, M2C_ERROR(/* Read from unset register $r10 */));
    fn_801849A4(5U, 0U, 0U, 0U, 0U, 0U, 2U, M2C_ERROR(/* Read from unset register $r10 */));
    fn_801861BC(7U, 0U, 0U, 7U, 0U);
    fn_8018507C(0U, 0U, 0U);
    fn_80184F1C(1U, 4U, 5U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
    fn_801819CC(&lbl_80235098);
    if (M2C_FIELD(arg0, s32 *, 0x40) & 4) {
        fn_8016F308((u32) &sp1C, arg0 + 0x30);
    } else {
        sp1F = 0xFF;
        sp1E = 0xFF;
        sp1D = 0xFF;
        sp1C = 0xFF;
    }
    sp18 = (s32) sp1C;
    fn_80184810(4U);
    if (M2C_FIELD(arg0, s32 *, 0x40) & 0x01000000) {
        sp8 = 1;
        spC = 0;
        fn_80185370(0U, 0xFU, 0xFU, 0xFU, 0xAU, 0U, 0U, 0U);
        sp8 = 1;
        spC = 0;
        sp10 = 0;
        sp14 = 0;
        var_f1 = M2C_BITWISE(f32, fn_801855BC(0U, 7U, 7U, 7U, 4U, 0U, 0U, 0U));
    } else {
        sp8 = 1;
        spC = 0;
        fn_80185370(0U, 0xFU, 0xAU, 9U, 0xFU, 0U, 0U, 0U);
        sp8 = 1;
        spC = 0;
        sp10 = 0;
        sp14 = 0;
        var_f1 = M2C_BITWISE(f32, fn_801855BC(0U, 7U, 7U, 7U, 6U, 0U, 0U, 0U));
    }
    fn_8013ACD8(var_f1, M2C_ERROR(/* Read from unset register $f2 */));
    fn_80187990((u32) &sp20, 0U, 1U, M2C_ERROR(/* Read from unset register $r6 */));
    fn_8013AE04(M2C_FIELD(arg0, f32 *, 0x20), M2C_FIELD(arg0, f32 *, 0x24), lbl_80388A5C);
    return fn_80187260((u32) &sp20, 0U);
}
