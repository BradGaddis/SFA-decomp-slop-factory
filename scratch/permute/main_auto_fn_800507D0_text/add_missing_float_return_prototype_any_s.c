#include "types.h"

extern f32 lbl_80385B00;
extern const f32 lbl_8038780C;
extern f32 lbl_80387818;
extern f32 lbl_80387854;
extern f32 lbl_80387864;
extern f32 lbl_8038789C;
extern f32 lbl_80387910;
extern const f32 lbl_80387914;

u32 fn_800507D0(u32 arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f0_7;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 var_f1;
    f32 var_f3;
    f32 var_f4;
    f32 var_f4_2;
    u32 var_r3;
    u32 var_r4;
    u8 temp_r0;
    u8 temp_r0_2;

    var_r3 = arg0;
    var_r4 = 0;
    M2C_FIELD(var_r3, s8 *, 0x1F6) = 0;
    temp_r0 = M2C_FIELD(var_r3, u8 *, 0x334);
    if ((s32) temp_r0 == 2) {
        goto block_28;
    }
    if ((s32) temp_r0 >= 2) {
        goto block_5;
    }
    if ((s32) temp_r0 == 0) {
        goto block_7;
    }
    if ((s32) temp_r0 >= 0) {
        goto block_8;
    }
    return var_r3;
block_5:
    if ((s32) temp_r0 >= 4) {
        goto block_55;
    }
    goto block_50;
block_7:
    M2C_FIELD(var_r3, f32 *, 0x330) = (f32) lbl_80387818;
    return fn_8004A6E8(var_r3, -1U, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */));
block_8:
    M2C_FIELD(var_r3, s8 *, 0x1F6) = 1;
    if ((u8) M2C_FIELD(var_r3, u8 *, 0x336) == 3) {
        goto block_10;
    }
    M2C_FIELD(var_r3, u8 *, 0x336) = 3U;
    var_r4 = (u32) (u64) fn_800421E4((s32) M2C_FIELD(var_r3, u8 *, 0xE6), 3, 6);
block_10:
    if ((u8) M2C_FIELD(var_r3, u8 *, 0x12C) != 1) {
        goto block_12;
    }
    var_f1 = fn_8003C180(0, (s32) var_r4, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
    goto block_23;
block_12:
    var_f1 = lbl_80387854 * M2C_FIELD(var_r3, f32 *, 0x114);
block_13:
    temp_f4 = M2C_FIELD(var_r3, f32 *, 0x110);
    if (!(temp_f4 > var_f1)) {
        goto block_18;
    }
    M2C_FIELD(var_r3, f32 *, 0x110) = (f32) -((lbl_80387854 * (M2C_FIELD(var_r3, f32 *, 0x124) * lbl_80385B00)) - temp_f4);
    temp_f0 = M2C_FIELD(var_r3, f32 *, 0x110);
    if (!(var_f1 > temp_f0)) {
        goto block_16;
    }
    goto block_17;
block_16:
    var_f1 = temp_f0;
block_17:
    M2C_FIELD(var_r3, f32 *, 0x110) = var_f1;
    fn_8004817C((void *) var_r3);
    goto block_13;
block_18:
    if (!(temp_f4 < var_f1)) {
        goto block_23;
    }
    M2C_FIELD(var_r3, f32 *, 0x110) = (f32) ((lbl_80387854 * (M2C_FIELD(var_r3, f32 *, 0x120) * lbl_80385B00)) + temp_f4);
    temp_f0_2 = M2C_FIELD(var_r3, f32 *, 0x110);
    if (!(temp_f0_2 > var_f1)) {
        goto block_21;
    }
    goto block_22;
block_21:
    var_f1 = temp_f0_2;
block_22:
    M2C_FIELD(var_r3, f32 *, 0x110) = var_f1;
    fn_80048190((void *) var_r3);
block_23:
    M2C_FIELD(var_r3, f32 *, 0x330) = (f32) -((lbl_80387910 * lbl_80385B00) - M2C_FIELD(var_r3, f32 *, 0x330));
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(var_r3, f32 *, 0x330) != lbl_8038780C) {
        goto block_25;
    }
    M2C_FIELD(var_r3, u8 *, 0x334) = 2U;
    M2C_FIELD(var_r3, f32 *, 0x330) = (f32) lbl_8038780C;
    M2C_FIELD(var_r3, s8 *, 0x335) = 1;
block_25:
    temp_f2 = M2C_FIELD(var_r3, f32 *, 0x330);
    if (!(temp_f2 > (lbl_80387864 * lbl_80385B00))) {
        goto block_27;
    }
    return fn_8004A6E8(var_r3, -1U, lbl_80387864, temp_f2);
block_27:
    return fn_8004A6E8(var_r3, 0U, lbl_80387864, temp_f2);
block_28:
    M2C_FIELD(var_r3, s8 *, 0x1F6) = 1;
    temp_r0_2 = M2C_FIELD(var_r3, u8 *, 0x336);
    if (temp_r0_2 != 3) {
        goto block_30;
    }
    M2C_FIELD(var_r3, u8 *, 0x336) = 0U;
    fn_800421E4((s32) M2C_FIELD(var_r3, u8 *, 0xE6), 0, 1, M2C_ERROR(/* Read from unset register $r6 */));
    goto block_33;
block_30:
    if (temp_r0_2 == 1) {
        goto block_32;
    }
    if (temp_r0_2 != 2) {
        goto block_39;
    }
block_32:
    M2C_FIELD(var_r3, u8 *, 0x336) = 0U;
    fn_800421E4((s32) M2C_FIELD(var_r3, u8 *, 0xE6), 0, 6, M2C_ERROR(/* Read from unset register $r6 */));
block_33:
    if ((u8) M2C_FIELD(var_r3, u8 *, 0x2D0) == 0) {
        goto block_35;
    }
    var_f4 = lbl_80387914 * (lbl_80387854 * M2C_FIELD(var_r3, f32 *, 0x118));
    goto block_36;
block_35:
    var_f4 = lbl_80387854 * M2C_FIELD(var_r3, f32 *, 0x118);
block_36:
    temp_f3 = M2C_FIELD(var_r3, f32 *, 0x110);
    if (!(temp_f3 > var_f4)) {
        goto block_41;
    }
    M2C_FIELD(var_r3, f32 *, 0x110) = (f32) -((lbl_80387854 * (M2C_FIELD(var_r3, f32 *, 0x124) * lbl_80385B00)) - temp_f3);
    temp_f0_3 = M2C_FIELD(var_r3, f32 *, 0x110);
    if (!(var_f4 > temp_f0_3)) {
    goto block_66;
    }
    goto block_40;
block_39:
    var_f4 = temp_f0_3;
block_40:
    M2C_FIELD(var_r3, f32 *, 0x110) = var_f4;
    fn_8004817C((void *) var_r3);
    goto block_46;
block_41:
    if (!(temp_f3 < var_f4)) {
        goto block_46;
    }
    M2C_FIELD(var_r3, f32 *, 0x110) = (f32) ((lbl_80387854 * (M2C_FIELD(var_r3, f32 *, 0x120) * lbl_80385B00)) + temp_f3);
    temp_f0_4 = M2C_FIELD(var_r3, f32 *, 0x110);
    if (!(temp_f0_4 > var_f4)) {
        goto block_44;
    }
    goto block_45;
block_44:
    var_f4 = temp_f0_4;
block_45:
    M2C_FIELD(var_r3, f32 *, 0x110) = var_f4;
    fn_80048190((void *) var_r3);
block_46:
    var_f3 = lbl_80387818;
    M2C_FIELD(var_r3, f32 *, 0x330) = (f32) ((lbl_80387864 * lbl_80385B00) + M2C_FIELD(var_r3, f32 *, 0x330));
    temp_f0_5 = M2C_FIELD(var_r3, f32 *, 0x330);
    if (!(temp_f0_5 > var_f3)) {
        goto block_48;
    }
    goto block_49;
block_48:
    var_f3 = temp_f0_5;
block_49:
    M2C_FIELD(var_r3, f32 *, 0x330) = var_f3;
    return fn_8004A6E8(var_r3, 0U, lbl_80385B00, lbl_80387864);
block_50:
    M2C_FIELD(var_r3, f32 *, 0x1A4) = (f32) lbl_8038789C;
    if ((u8) M2C_FIELD(var_r3, u8 *, 0x336) != 1) {
        goto block_53;
    }
    if (!(M2C_FIELD(var_r3, f32 *, 0x338) < lbl_8038780C)) {
        goto block_53;
    }
    M2C_FIELD(var_r3, u8 *, 0x336) = 2U;
    fn_800421E4((s32) M2C_FIELD(var_r3, u8 *, 0xE6), 2, 1, M2C_ERROR(/* Read from unset register $r6 */));
block_53:
    if ((u8) M2C_FIELD(var_r3, u8 *, 0x2D0) == 0) {
        goto block_69;
    }
    var_f4_2 = lbl_80387914 * (lbl_80387854 * M2C_FIELD(var_r3, f32 *, 0x11C));
    goto block_56;
block_55:
    var_f4_2 = lbl_80387854 * M2C_FIELD(var_r3, f32 *, 0x11C);
block_56:
    temp_f3_2 = M2C_FIELD(var_r3, f32 *, 0x110);
    if (!(temp_f3_2 > var_f4_2)) {
        goto block_61;
    }
    M2C_FIELD(var_r3, f32 *, 0x110) = (f32) -((lbl_80387854 * (M2C_FIELD(var_r3, f32 *, 0x124) * lbl_80385B00)) - temp_f3_2);
    temp_f0_6 = M2C_FIELD(var_r3, f32 *, 0x110);
    if (!(var_f4_2 > temp_f0_6)) {
        goto block_59;
    }
    goto block_60;
block_59:
    var_f4_2 = temp_f0_6;
block_60:
    M2C_FIELD(var_r3, f32 *, 0x110) = var_f4_2;
        goto block_33;
block_61:
    if (!(temp_f3_2 < var_f4_2)) {
        goto block_66;
    }
    M2C_FIELD(var_r3, f32 *, 0x110) = (f32) ((lbl_80387854 * (M2C_FIELD(var_r3, f32 *, 0x120) * lbl_80385B00)) + temp_f3_2);
    temp_f0_7 = M2C_FIELD(var_r3, f32 *, 0x110);
    if (!(temp_f0_7 > var_f4_2)) {
        goto block_64;
    }
    goto block_65;
block_64:
    var_f4_2 = temp_f0_7;
block_65:
    M2C_FIELD(var_r3, f32 *, 0x110) = var_f4_2;
block_66:
    fn_80048190((void *) var_r3);
    M2C_FIELD(var_r3, f32 *, 0x330) = (f32) -((lbl_80387914 * lbl_80385B00) - M2C_FIELD(var_r3, f32 *, 0x330));
    temp_f1 = M2C_FIELD(var_r3, f32 *, 0x330);
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (temp_f1 != lbl_8038780C) {
        goto block_68;
    }
    M2C_FIELD(var_r3, u8 *, 0x334) = 2U;
    M2C_FIELD(var_r3, f32 *, 0x330) = (f32) lbl_8038780C;
block_68:
    /* add `extern f32 fn_8004A6E8(s32);` at file scope if retail shows a bare `bl` with no conversion */
    /* add `extern f32 fn_8004A6E8(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3 = fn_8004A6E8(var_r3, 1U, temp_f1, lbl_80385B00);
block_69:
    return var_r3;
}
