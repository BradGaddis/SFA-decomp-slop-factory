#include "types.h"

M2C_UNK fn_801818A4();                              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802CF9C0;
extern s32 lbl_80385FC0;
extern const f32 lbl_80388A50;
extern const f32 lbl_80388A58;
extern f32 lbl_80388A60;
extern f32 lbl_80388A78;

u32 fn_8009F308(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, M2C_UNK arg_sp8) {
    f32 var_f1;
    u32 *sp80;
    M2C_UNK *sp7C;
    s32 sp78;
    s32 sp74;
    s32 sp70;
    s32 sp6C;
    void *__restrict sp68;
    f64 sp60;
    f64 sp58;
    f64 sp50;
    f64 sp48;
    f64 sp40;
    s32 sp18;
    f64 sp30;
    f64 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    f64 sp38;
    s32 sp14;
    s32 sp10;
    s32 spC;
    u32 sp8;
    u8 sp84;
    s32 var_r27;
    s32 var_r3;
    u32 temp_r6;
    u32 temp_r7;
    u8 *var_r28;
    u8 temp_r3;
    u8 var_r7;
    void *__restrict temp_r29;
    void *__restrict temp_r30;

    if (M2C_ERROR(/* Read from unset register $cr0_eq */)) {
        goto block_2;
    }
    sp28 = (f64) farg0;
    sp30 = (f64) farg1;
    sp38 = (f64) farg2;
    sp40 = (f64) farg3;
    sp48 = (f64) farg4;
    sp50 = (f64) farg5;
    sp58 = (f64) farg6;
    sp60 = (f64) farg7;
block_2:
    sp8 = arg0;
    spC = M2C_ERROR(/* Read from unset register $r4 */);
    temp_r29 = (u8 *)&lbl_802CF9C0 + 0x2C0;
    var_r27 = 1;
    sp10 = M2C_ERROR(/* Read from unset register $r5 */);
    sp14 = M2C_ERROR(/* Read from unset register $r6 */);
    sp18 = M2C_ERROR(/* Read from unset register $r7 */);
    sp1C = M2C_ERROR(/* Read from unset register $r8 */);
    sp20 = M2C_ERROR(/* Read from unset register $r9 */);
    sp24 = M2C_ERROR(/* Read from unset register $r10 */);
    sp78 = 0x01000000;
    sp7C = &arg_sp8;
    sp80 = &sp8;
    fn_801F7400((u32) &sp84, arg0, (u32) &sp78);
    var_r28 = &sp84;
    temp_r30 = (u8 *)&lbl_802CF9C0 + 0x260;
    goto loop_24;
block_3:
    if ((s32) temp_r3 == 0xD) {
        goto block_23;
    }
    if ((s32) temp_r3 >= 0xD) {
        goto block_7;
    }
    if ((s32) temp_r3 == 0xA) {
        goto block_9;
    }
    goto block_11;
block_7:
    if ((s32) temp_r3 == 0x20) {
        goto block_10;
    }
    goto block_11;
block_9:
    M2C_FIELD(&lbl_802CF9C0, u16 *, 0x2C0) = (u16) M2C_FIELD(temp_r29, s32 *, 4);
    M2C_FIELD(temp_r29, u16 *, 2) = (u16) (M2C_FIELD(temp_r29, u16 *, 2) + 1);
    goto block_23;
block_10:
    M2C_FIELD(&lbl_802CF9C0, u16 *, 0x2C0) = (u16) (M2C_FIELD(&lbl_802CF9C0, u16 *, 0x2C0) + 1);
    goto block_23;
block_11:
    if ((s32) temp_r3 >= 0x20) {
        goto block_13;
    }
    var_r7 = 0x2E;
    goto block_19;
block_13:
    if (!(temp_r3 & 0x80)) {
        goto block_15;
    }
    var_r7 = 0x2E;
    var_r28 += 1;
    goto block_19;
block_15:
    if ((s32) temp_r3 < 0x21) {
        goto block_18;
    }
    if ((s32) temp_r3 > 0x7E) {
        goto block_18;
    }
    var_r7 = temp_r3;
    goto block_19;
block_18:
    var_r7 = -1U;
block_19:
    if ((s32) var_r7 == -1) {
        goto block_23;
    }
    temp_r7 = var_r7 >> 0x1FU;
    temp_r6 = (var_r7 << 0x1C) - temp_r7;
    var_f1 = (f32) M2C_FIELD(temp_r29, u8 *, 0x11) / lbl_80388A60;
    M2C_FIELD(&lbl_802CF9C0, f32 *, 0x260) = (f32) (lbl_80388A58 * (f32) M2C_FIELD(&lbl_802CF9C0, u16 *, 0x2C0));
    M2C_FIELD(temp_r30, f32 *, 4) = (f32) (lbl_80388A58 * (f32) M2C_FIELD(temp_r29, u16 *, 2));
    M2C_FIELD(temp_r30, f32 *, 0x10) = (f32) (lbl_80388A58 * (f32) (((temp_r6 << 4) | (temp_r6 >> 0x1CU)) + temp_r7));
    M2C_FIELD(temp_r30, f32 *, 0x14) = (f32) (lbl_80388A58 * (f32) ((s32) var_r7 / 16));
    M2C_FIELD(temp_r30, f32 *, 0x20) = (f32) ((f32) M2C_FIELD(temp_r29, u16 *, 0xC) * lbl_80388A78 * lbl_80388A50);
    M2C_FIELD(temp_r30, f32 *, 0x24) = (f32) ((f32) M2C_FIELD(temp_r29, u16 *, 0xE) * lbl_80388A78);
    M2C_FIELD(temp_r30, f32 *, 0x30) = (f32) ((f32) M2C_FIELD(temp_r29, u8 *, 0x10) / lbl_80388A60);
    M2C_FIELD(temp_r30, f32 *, 0x34) = var_f1;
    M2C_FIELD(temp_r30, f32 *, 0x38) = (f32) ((f32) M2C_FIELD(temp_r29, u8 *, 0x12) / lbl_80388A60);
    if (var_r27 == 0) {
        goto block_22;
    }
    sp70 = fn_8017528C();
    var_f1 = M2C_BITWISE(f32, fn_8009EFA4((u32) ((u8 *)&lbl_802CF9C0 + 0x260)));
    var_r27 = 0;
block_22:
    fn_8009ECC8(var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
    M2C_FIELD(&lbl_802CF9C0, u16 *, 0x2C0) = (u16) (M2C_FIELD(&lbl_802CF9C0, u16 *, 0x2C0) + 1);
block_23:
    var_r28 += 1;
loop_24:
    temp_r3 = *var_r28;
    if (temp_r3 != 0) {
        goto block_3;
    }
    fn_801818A4();
    var_r3 = fn_8017528C();
    sp74 = var_r3 - sp70;
    if (var_r27) {
        goto block_27;
    }
    sp68 = (u8 *)&lbl_802CF9C0 + 0x2E0;
    sp6C = lbl_80385FC0;
    /* add `extern f32 fn_80176734(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3 = fn_80176734((u32) &sp68, 2U, 2U);
block_27:
    return (u32) var_r3;
}
