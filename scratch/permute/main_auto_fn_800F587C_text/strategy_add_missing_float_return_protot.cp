#include "types.h"






#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" M2C_UNK DCFlushRange(void *, M2C_UNK);

extern "C" M2C_UNK memcmp(void *, void *, M2C_UNK);

extern "C" M2C_UNK fabs(f32);

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80181810(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80181854();
extern "C" M2C_UNK fn_80181D70(M2C_UNK);
extern "C" M2C_UNK fn_80182218(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80182458(M2C_UNK);
extern "C" M2C_UNK fn_80182604(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801849A4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80184F1C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8018507C(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801850C4(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80185370(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801855BC(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801861BC(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801862C0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80188110(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801FF45C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, f32);

extern "C" M2C_UNK fn_801819CC(void *);                        /* extern */
extern "C" M2C_UNK memcpy(void *, void *, M2C_UNK, M2C_UNK);        /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8025B5B8;
__declspec(section ".data") extern M2C_UNK lbl_802D6DC0;
__declspec(section ".data") extern M2C_UNK lbl_802D7A40;
extern "C" u32 lbl_803862CC;
extern "C" const f32 lbl_80389B4C;
extern "C" const f32 lbl_80389B50;
extern "C" const f32 lbl_80389B54;
extern "C" const f64 lbl_80389B58;
extern "C" f32 lbl_80389B60;
extern "C" const f32 lbl_80389B64;

extern "C" u32 fn_800F587C(u32 arg0, f32 farg0, f32 farg1) {
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    u8 *var_r27_2;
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
    u8 var_r4;
    void *temp_r27;

    var_r0 = 0;
    M2C_FIELD(arg0, u16 *, 0xA) = (u16) (M2C_FIELD(arg0, u16 *, 0xA) & 0xFF73);
    if (M2C_FIELD(arg0, f32 *, 0xAC) != lbl_80389B4C) {
        goto block_3;
    }
    if (M2C_FIELD(arg0, f32 *, 0xB0) != lbl_80389B4C) {
        goto block_3;
    }
    if (M2C_FIELD(arg0, f32 *, 0xB4) == lbl_80389B4C) {
        goto block_4;
    }
block_3:
    var_r0 = 1;
block_4:
    if (var_r0 == 0) {
        goto block_6;
    }
    M2C_FIELD(arg0, u16 *, 0xA) = (u16) (M2C_FIELD(arg0, u16 *, 0xA) | 1);
    goto block_7;
block_6:
    M2C_FIELD(arg0, u16 *, 0xA) = (u16) (M2C_FIELD(arg0, u16 *, 0xA) & 0xFFFE);
block_7:
    var_r4 = M2C_FIELD(arg0, u8 *, 0x70);
    if ((s32) (var_r4 + 1) <= 2) {
        goto block_9;
    }
    var_r3 = M2C_FIELD(arg0, u8 *, 0x70) / 11;
    var_r0_2 = var_r3 + 2;
    goto block_10;
block_9:
    var_r3 = M2C_FIELD(arg0, u8 *, 0x85) != 0;
    var_r0_2 = var_r3 + 1;
block_10:
    M2C_FIELD(arg0, s8 *, 0x76) = var_r0_2;
    M2C_FIELD(arg0, u8 *, 0xEE) = 0U;
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x80);
    if (lbl_80389B4C != temp_f1) {
        goto block_12;
    }
    var_r28 = 1;
    goto block_15;
block_12:
    if (lbl_80389B50 != temp_f1) {
        goto block_14;
    }
    var_r28 = 2;
    goto block_15;
block_14:
    var_r28 = 3;
block_15:
    temp_f30 = lbl_80389B54;
    var_r27 = arg0;
    var_r26 = 0;
    goto loop_22;
block_16:
    temp_r0 = M2C_FIELD(arg0, u8 *, 0xEE);
    temp_f1_2 = M2C_FIELD(var_r27, f32 *, 0x88) * temp_f30;
    temp_f0 = M2C_FIELD(var_r27, f32 *, 0x8C) * temp_f30;
    temp_f1_3 = (temp_f1_2 * temp_f1_2) + (temp_f0 * temp_f0);
    if (!((f32) (temp_r0 * temp_r0) < temp_f1_3)) {
        goto block_21;
    }
    if (lbl_80389B4C != temp_f1_3) {
        goto block_19;
    }
    var_f0 = lbl_80389B58;
    goto block_20;
block_19:
    var_f0 = (f64) temp_f1_3 * __frsqrte(temp_f1_3);
block_20:
    /* add `extern f32 fn_801FF45C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    /* add `extern f32 fn_801FF45C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_801FF45C(var_r3, (u32) var_r4, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), (f32) fabs((f32) var_f0));
    temp_f1_4 = (*( f64 *)(void *)&(temp_ret));
    var_r3 = temp_ret;
    var_r4 = (u8) (u32) (u64) temp_ret;
    M2C_FIELD(arg0, u8 *, 0xEE) = (u8) (s32) (f32) temp_f1_4;
block_21:
    var_r27 += 0xC;
    var_r26 += 1;
loop_22:
    if ((var_r26 < var_r28) != 0) {
        goto block_16;
    }
    temp_r0_2 = M2C_FIELD(arg0, u8 *, 0x71);
    if (temp_r0_2 == 4) {
        goto block_26;
    }
    if (temp_r0_2 == 5) {
        goto block_26;
    }
    if (temp_r0_2 != 6) {
        goto block_32;
    }
block_26:
    var_f0_2 = lbl_80389B60;
    temp_f1_5 = (f32) M2C_FIELD(arg0, u8 *, 0x79);
    if (!(temp_f1_5 < var_f0_2)) {
        goto block_28;
    }
    goto block_31;
block_28:
    var_f0_2 = lbl_80389B64;
    if (!(temp_f1_5 > var_f0_2)) {
        goto block_30;
    }
    goto block_31;
block_30:
    var_f0_2 = temp_f1_5;
block_31:
    M2C_FIELD(arg0, u8 *, 0x79) = (u8) (s32) var_f0_2;
block_32:
    var_r3_2 = 0;
    if ((u8) M2C_FIELD(arg0, u8 *, 0x71) != 2) {
        goto block_35;
    }
    if ((u8) M2C_FIELD(arg0, u8 *, 0x72) != 4) {
        goto block_35;
    }
    var_r3_2 = 1;
block_35:
    if (var_r3_2 == 0) {
        goto block_37;
    }
    M2C_FIELD(arg0, u16 *, 0xA) = (u16) (M2C_FIELD(arg0, u16 *, 0xA) | 0x10);
    goto block_38;
block_37:
    M2C_FIELD(arg0, u16 *, 0xA) = (u16) (M2C_FIELD(arg0, u16 *, 0xA) & 0xFFFFFFEF);
block_38:
    fn_80181810((s32) &lbl_802D7A40, 0x140);
    if ((s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x64), s32 *, 0x2C) != 0) {
        goto block_46;
    }
    fn_80181D70(0U);
    fn_801819CC((void *)((u8 *)&lbl_8025B5B8 + 0x15C));
    sp8 = 0x3C;
    fn_80188110(0, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, M2C_ERROR(/* Unable to find stack arg 0x0 in block */));
    fn_80182604(0U, 1U, 1U, 0U, 0U, M2C_ERROR(/* Read from unset register $r8 */));
    fn_801862C0(0, 0xFF, 0xFF, 4, 0xFF, 0xFF, 0xFF);
    fn_801850C4(0U, 4U);
    fn_801849A4(4U, 0U, 0U, 1U, 0U, 0U, 2U, M2C_ERROR(/* Read from unset register $r10 */));
    sp8 = 1;
    spC = 0;
    sp10 = 0;
    sp14 = 0;
    fn_801855BC(0U, 7U, 7U, 7U, 5U, 0U, 0U, 0U);
    temp_r0_3 = M2C_FIELD(arg0, u8 *, 0x74);
    if ((s32) temp_r0_3 == 1) {
        goto block_44;
    }
    if ((s32) temp_r0_3 >= 1) {
        goto block_45;
    }
    if ((s32) temp_r0_3 >= 0) {
        goto block_43;
    }
    goto block_45;
block_43:
    fn_80184F1C(1U, 4U, 5U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
    goto block_45;
block_44:
    fn_80184F1C(1U, 4U, 1U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
block_45:
    fn_8018507C(1, 3, 0);
    fn_801861BC(7U, 0U, 0U, 7U, 0U);
    goto block_56;
block_46:
    fn_80181D70(0U);
    fn_801819CC((void *)((u8 *)&lbl_8025B5B8 + 0x1B4));
    sp8 = 0x3C;
    fn_80188110(0, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, 0x3C, M2C_ERROR(/* Unable to find stack arg 0x0 in block */));
    fn_801849A4(4U, 0U, 0U, 1U, 0U, 0U, 2U, M2C_ERROR(/* Read from unset register $r10 */));
    fn_801849A4(5U, 0U, 0U, 0U, 0U, 0U, 2U, M2C_ERROR(/* Read from unset register $r10 */));
    fn_80182604(1U, 1U, 1U, 0U, 0U, M2C_ERROR(/* Read from unset register $r8 */));
    fn_80182218(0U, 1U, 4U, 0U, 0x7DU);
    fn_801862C0(0, 0, 0, 4, 0xFF, 0xFF, 0xFF);
    if ((u8) M2C_FIELD(arg0, u8 *, 0x75) == 0) {
        goto block_48;
    }
    sp8 = 1;
    spC = 0;
    fn_80185370(0U, 0xFU, 9U, 0xDU, 0xAU, 0U, 2U, 1U);
    goto block_49;
block_48:
  spC = 0;
     sp8 = 1;
    fn_80185370(0U, 0xFU, (u32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x64), u8 *, 0x36), 0xAU, 0xFU, 0U, 0U, 0U);
block_49:
    sp8 = 1;
    spC = 0;
    sp10 = 0;
    sp14 = 0;
    fn_801855BC(0U, 7U, 4U, 5U, 7U, 0U, 0U, 0U);
    temp_r0_4 = M2C_FIELD(arg0, u8 *, 0x74);
    if ((s32) temp_r0_4 == 1) {
        goto block_54;
    }
    if ((s32) temp_r0_4 >= 1) {
        goto block_55;
    }
    if ((s32) temp_r0_4 >= 0) {
        goto block_53;
    }
    goto block_55;
block_53:
    fn_80184F1C(1U, 4U, 5U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
    goto block_55;
block_54:
    fn_80184F1C(1U, 4U, 1U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
block_55:
    fn_80182458(0);
    fn_8018507C(1, 3, 0);
    fn_801861BC(7U, 0U, 0U, 7U, 0U);
block_56:
    M2C_FIELD(arg0, u16 *, 0xEC) = fn_80181854();
    var_r27_2 = (u8 *)(&lbl_802D6DC0);
    var_r26_2 = 0;
    goto loop_59;
block_57:
    if (memcmp((void *)((void *)(M2C_UNK)(var_r27_2)),(void *)(&lbl_802D7A40),(s32) M2C_FIELD(arg0, u16 *, 0xEC)) == 0) {
        goto block_60;
    }
    var_r27_2 += 0x140;
    var_r26_2 += 1;
loop_59:
    if (var_r26_2 < (u32) lbl_803862CC) {
        goto block_57;
    }
block_60:
    if (var_r26_2 != (u32) lbl_803862CC) {
        goto block_62;
    }
    temp_r6 = var_r26_2 * 0x140;
    temp_r27 = (u8 *)&lbl_802D6DC0 + temp_r6;
    memcpy((void *)((void *)(M2C_UNK)(temp_r27)),(void *)(&lbl_802D7A40),M2C_FIELD(arg0, u16 *, 0xEC),temp_r6);
    lbl_803862CC += 1;
    DCFlushRange((void *)((void *)(M2C_UNK)(temp_r27)),(s32) M2C_FIELD(arg0, u16 *, 0xEC));
block_62:
    M2C_FIELD(arg0, void **, 0xE8) = (void *) ((u8 *)&lbl_802D6DC0 + (var_r26_2 * 0x140));
    return (u32) &lbl_802D6DC0;
}
