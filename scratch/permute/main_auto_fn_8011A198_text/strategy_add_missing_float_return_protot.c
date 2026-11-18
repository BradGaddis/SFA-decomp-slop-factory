#include "types.h"

M2C_UNK fn_801818A4();                              /* extern */
M2C_UNK fn_801819CC(M2C_UNK *);                     /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80215A98;
__declspec(section ".data") extern M2C_UNK lbl_80215AA4;
__declspec(section ".data") extern M2C_UNK lbl_8025F748;
__declspec(section ".data") extern M2C_UNK lbl_802FA1F0;
__declspec(section ".data") extern M2C_UNK lbl_802FA2B0;
extern void *__restrict lbl_80385190;
extern volatile s32 lbl_80386440;
extern void *__restrict lbl_80386AF0;
extern const f32 lbl_8038A5D4;
extern const f32 lbl_8038A5D8;
extern const f32 lbl_8038A6A4;

u32 fn_8011A198(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    s32 sp38;
    s32 sp34;
    f32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 *var_r3_2;
    f32 temp_f1;
    s32 var_r4;
    f32 var_f0;
    s32 var_ctr;
    f32 temp_f3;
    s8 *temp_r5;
    s8 *temp_r5_2;
    s8 *temp_r5_3;
    s8 *temp_r5_4;
    s8 *temp_r5_5;
    s8 *temp_r5_6;
    s8 *temp_r5_7;
    s8 *temp_r5_8;
    s8 *temp_r5_9;
    u32 temp_r31;
    u32 temp_ret;
    u32 var_r3;

    var_r3 = arg0;
    temp_r31 = var_r3;
    if ((s32) M2C_FIELD(var_r3, u8 *, 0xEC) != 1) {
        goto block_10;
    }
    if (lbl_8038A5D8 != M2C_FIELD(temp_r31, f32 *, 0x21C)) {
        goto block_3;
    }
    return var_r3;
block_3:
  sp40 = M2C_FIELD(&lbl_80215A98, f32 *, 4);
     sp3C = M2C_FIELD(&lbl_80215A98, f32 *, 0);
    sp44 = M2C_FIELD(&lbl_80215A98, f32 *, 8);
    sp3C = M2C_FIELD(temp_r31, f32 *, 0x80);
    temp_f3 = M2C_FIELD(lbl_80385190, f32 *, 4);
    sp40 = temp_f3;
    sp44 = M2C_FIELD(temp_r31, f32 *, 0x88);
    temp_ret = fn_80070B80(M2C_BITWISE(f32, fn_80070BD0(lbl_8038A5D4, lbl_8038A5D4, temp_f3, farg3, M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */))));
    temp_f1 = M2C_BITWISE(f32, temp_ret);
    var_r3 = temp_ret;
    if (lbl_8038A5D8 == temp_f1) {
        goto block_10;
    }
    sp28 = fn_8017528C();
    fn_80181D70(0U);
    fn_801819CC(&lbl_8025F748);
    sp8 = 0x3C;
    fn_80188110(0U, 0x3CU, 0x3CU, 0x3CU, 0x3CU, 0x3CU, 0x3CU, 0x3CU);
    fn_80182604(0U, 1U, 1U, 0U, 0U, M2C_ERROR(/* Read from unset register $r8 */));
    fn_801862C0(0U, 0xFFU, 0xFFU, 4U, 0xFFU, 0xFFU, 5U);
    fn_801849A4(4U, 0U, 0U, 1U, 0U, 0U, 2U, M2C_ERROR(/* Read from unset register $r10 */));
    sp8 = 1;
    spC = 0;
    fn_80185370(0U, 0xFU, 0xFU, 0xFU, 0xAU, 0U, 0U, 0U);
    sp8 = 1;
    spC = 0;
    sp10 = 0;
    sp14 = 0;
    fn_801855BC(0U, 7U, 7U, 7U, 5U, 0U, 0U, 0U);
    fn_801861BC(7U, 0U, 0U, 7U, 0U);
    fn_80184F1C(1U, 4U, 1U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
    fn_8018507C(1U, 3U, 1U);
    sp24 = lbl_80386440;
    fn_80184CB0(0U, (u32) &sp24, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_8038A5D8, lbl_8038A5D8, lbl_8038A5D8, lbl_8038A5D8, M2C_ERROR(/* Read from unset register $f5 */));
    fn_801884DC((u32) &lbl_802FA1F0, 0U);
    fn_8018898C((u32) &lbl_802FA2B0, 0U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
    temp_r5 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    var_r3_2 = &sp30;
    var_r4 = 0;
    sp30 = M2C_FIELD(&lbl_80215AA4, f32 *, 0);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5 + 1);
    *temp_r5 = 0xB0;
    sp34 = M2C_FIELD(&lbl_80215AA4, s32 *, 4);
    temp_r5_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    sp38 = M2C_FIELD(&lbl_80215AA4, s32 *, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5_2 + 2);
    sp30 = M2C_FIELD(temp_r31, f32 *, 0x74);
    *temp_r5_2 = 3;
    var_ctr = 3;
loop_5:
    sp20 = M2C_FIELD(temp_r31, f32 *, 0x70);
    temp_r5_3 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    sp18 = M2C_FIELD(temp_r31, f32 *, 0x78);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5_3 + 4);
    *temp_r5_3 = sp20;
    sp1C = *var_r3_2;
    temp_r5_4 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5_4 + 4);
    *temp_r5_4 = sp1C;
    temp_r5_5 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5_5 + 4);
    *temp_r5_5 = sp18;
    if (!(var_r4 < 2)) {
        goto block_7;
    }
    var_f0 = lbl_8038A6A4 * (M2C_FIELD(temp_r31, f32 *, 0x21C) * temp_f1);
    goto block_8;
block_7:
    var_f0 = lbl_8038A5D8;
block_8:
    temp_r5_6 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    var_r3_2 += 4;
    var_r4 += 1;
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5_6 + 1);
    *temp_r5_6 = -1;
    temp_r5_7 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5_7 + 1);
    *temp_r5_7 = 0;
    temp_r5_8 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5_8 + 1);
    *temp_r5_8 = 0;
    temp_r5_9 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5_9 + 1);
    *temp_r5_9 = (s8) var_f0;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_5;
    }
    fn_801818A4();
    sp2C = fn_8017528C() - sp28;
    /* add `extern f32 fn_80176A14(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3 = fn_80176A14((u32) &sp28, 1U, 1U, lbl_8038A5D4);
block_10:
    return var_r3;
}
