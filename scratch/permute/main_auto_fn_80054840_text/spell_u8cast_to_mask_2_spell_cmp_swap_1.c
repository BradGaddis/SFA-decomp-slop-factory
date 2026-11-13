#include "types.h"

extern const f32 lbl_80385B00;
extern const f32 lbl_80387918;
extern f32 lbl_80387930;
extern const f32 lbl_80387938;
extern f32 lbl_80387944;
extern const f32 lbl_8038794C;
extern f32 lbl_803879B4;

u32 fn_80054840(u32 arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f0_7;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 var_f1;
    f32 var_f3;
    f32 var_f4;
    f32 var_f4_2;
    s16 temp_r0;
    s32 var_r3;

    var_r3 = fn_8001D1C4();
    if (var_r3 == 0) {
        goto block_2;
    }
    var_r3 = 1;
    M2C_FIELD(arg0, f32 *, 0x118) = (f32) M2C_FIELD(arg0, f32 *, 0x114);
    M2C_FIELD(arg0, s16 *, 0x384) = 1;
    M2C_FIELD(arg0, s8 *, 0x386) = 0;
    goto block_20;
block_2:
    if ((u8) M2C_FIELD(arg0, u8 *, 0x12C) != 1) {
        goto block_15;
    }
    if (!(M2C_FIELD(arg0, u16 *, 0x132) & 0x20)) {
        goto block_9;
    }
    if ((s16) M2C_FIELD(arg0, s16 *, 0x384) >= 2) {
        goto block_7;
    }
    M2C_FIELD(arg0, s16 *, 0x384) = 2;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x300), s8 *, 0xA0) = 1;
    var_r3 = (s32) M2C_FIELD(arg0, u8 *, 0xE6);
    if ((u32) var_r3 >= 4U) {
        goto block_8;
    }
    var_r3 = fn_8012632C((u32) var_r3, 1U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
    goto block_8;
block_7:
    M2C_FIELD(arg0, s16 *, 0x384) = 1;
block_8:
    M2C_FIELD(arg0, s8 *, 0x386) = 1;
block_9:
    if (!(M2C_FIELD(arg0, f32 *, 0x140) < lbl_80387944)) {
        goto block_12;
    }
    M2C_FIELD(arg0, u8 *, 0x387) = 0U;
    if ((s16) M2C_FIELD(arg0, s16 *, 0x384) != 0) {
        goto block_20;
    }
    M2C_FIELD(arg0, s16 *, 0x384) = 1;
    M2C_FIELD(arg0, s8 *, 0x386) = 1;
    goto block_20;
block_12:
    if (!(M2C_FIELD(arg0, f32 *, 0x380) > (lbl_803879B4 * lbl_80385B00))) {
        goto block_20;
    }
    if ((u8) M2C_FIELD(arg0, u8 *, 0x387) != 0) {
        goto block_20;
    }
    var_r3 = 0;
    M2C_FIELD(arg0, s16 *, 0x384) = 0;
    M2C_FIELD(arg0, s8 *, 0x386) = 1;
    goto block_20;
block_15:
    if (!(M2C_FIELD(arg0, u16 *, 0x132) & 0x20)) {
        goto block_18;
    }
    if ((s16) M2C_FIELD(arg0, s16 *, 0x384) >= 2) {
        goto block_18;
    }
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x300), s8 *, 0xA0) = 1;
    var_r3 = (s32) M2C_FIELD(arg0, s16 *, 0x384);
    M2C_FIELD(arg0, s16 *, 0x384) = (s16) (var_r3 + 1);
    M2C_FIELD(arg0, s8 *, 0x386) = 1;
block_18:
    if (!(M2C_FIELD(arg0, u16 *, 0x132) & 0x400)) {
        goto block_20;
    }
    var_r3 = 0;
    M2C_FIELD(arg0, s16 *, 0x384) = 0;
    M2C_FIELD(arg0, s8 *, 0x386) = 1;
block_20:
    temp_r0 = M2C_FIELD(arg0, s16 *, 0x384);
    if (temp_r0 == 1) {
        goto block_44;
    }
    if (1 <= temp_r0) {
        goto block_24;
    }
    if (temp_r0 >= 0) {
        goto block_26;
    }
    return (u32) var_r3;
block_24:
    if (temp_r0 >= 3) {
        goto block_71;
    }
    goto block_58;
block_26:
    if ((M2C_FIELD & 0xFF)(arg0, u8 *, 0x12C) != 1) {
        goto block_28;
    }
    var_f1 = M2C_BITWISE(f32, fn_8003C180(0U, lbl_8038794C * M2C_FIELD(arg0, f32 *, 0x118), lbl_8038794C * M2C_FIELD(arg0, f32 *, 0x114), M2C_FIELD(arg0, f32 *, 0x140)));
    goto block_29;
block_28:
    var_f1 = lbl_8038794C * M2C_FIELD(arg0, f32 *, 0x114);
block_29:
    temp_f4 = M2C_FIELD(arg0, f32 *, 0x110);
    if (!(temp_f4 > var_f1)) {
        goto block_34;
    }
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) -((lbl_8038794C * (M2C_FIELD(arg0, f32 *, 0x124) * lbl_80385B00)) - temp_f4);
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x110);
    if (!(var_f1 > temp_f0)) {
        goto block_32;
    }
    goto block_33;
block_32:
    var_f1 = temp_f0;
block_33:
    M2C_FIELD(arg0, f32 *, 0x110) = var_f1;
    fn_8004817C((void *) arg0);
    goto block_39;
block_34:
    if (!(temp_f4 < var_f1)) {
        goto block_39;
    }
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((lbl_8038794C * (M2C_FIELD(arg0, f32 *, 0x120) * lbl_80385B00)) + temp_f4);
    temp_f0_2 = M2C_FIELD(arg0, f32 *, 0x110);
    if (!(temp_f0_2 > var_f1)) {
        goto block_37;
    }
    goto block_38;
block_37:
    var_f1 = temp_f0_2;
block_38:
    M2C_FIELD(arg0, f32 *, 0x110) = var_f1;
    fn_80048190((void *) arg0);
block_39:
    M2C_FIELD(arg0, f32 *, 0x380) = (f32) -((lbl_80387938 * lbl_80385B00) - M2C_FIELD(arg0, f32 *, 0x380));
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x380) != lbl_80387918) {
        goto block_41;
    }
    M2C_FIELD(arg0, s16 *, 0x384) = 1;
    M2C_FIELD(arg0, s8 *, 0x386) = 0;
    M2C_FIELD(arg0, u8 *, 0x387) = 1U;
    M2C_FIELD(arg0, f32 *, 0x380) = (f32) lbl_80387918;
block_41:
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x380);
    if (!(temp_f2 > (lbl_803879B4 * lbl_80385B00))) {
        goto block_43;
    }
    return fn_8004A6E8(arg0, -1U, lbl_803879B4, temp_f2);
block_43:
    return fn_8004A6E8(arg0, 0U, lbl_803879B4, temp_f2);
block_44:
    temp_f3 = M2C_FIELD(arg0, f32 *, 0x110);
    var_f4 = lbl_8038794C * M2C_FIELD(arg0, f32 *, 0x118);
    if (!(temp_f3 > var_f4)) {
        goto block_49;
    }
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) -((lbl_8038794C * (M2C_FIELD(arg0, f32 *, 0x124) * lbl_80385B00)) - temp_f3);
    temp_f0_3 = M2C_FIELD(arg0, f32 *, 0x110);
    if (!(var_f4 > temp_f0_3)) {
        goto block_47;
    }
    goto block_48;
block_47:
    var_f4 = temp_f0_3;
block_48:
    M2C_FIELD(arg0, f32 *, 0x110) = var_f4;
    fn_8004817C((void *) arg0);
    goto block_54;
block_49:
    if (!(temp_f3 < var_f4)) {
        goto block_54;
    }
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((lbl_8038794C * (M2C_FIELD(arg0, f32 *, 0x120) * lbl_80385B00)) + temp_f3);
    temp_f0_4 = M2C_FIELD(arg0, f32 *, 0x110);
    if (!(temp_f0_4 > var_f4)) {
        goto block_52;
    }
    goto block_53;
block_52:
    var_f4 = temp_f0_4;
block_53:
    M2C_FIELD(arg0, f32 *, 0x110) = var_f4;
    fn_80048190((void *) arg0);
block_54:
    var_f3 = lbl_80387930;
    M2C_FIELD(arg0, f32 *, 0x380) = (f32) ((lbl_803879B4 * lbl_80385B00) + M2C_FIELD(arg0, f32 *, 0x380));
    temp_f0_5 = M2C_FIELD(arg0, f32 *, 0x380);
    if (!(temp_f0_5 > var_f3)) {
        goto block_56;
    }
    goto block_57;
block_56:
    var_f3 = temp_f0_5;
block_57:
    M2C_FIELD(arg0, f32 *, 0x380) = var_f3;
    return fn_8004A6E8(arg0, 0U, lbl_80385B00, lbl_803879B4);
block_58:
    temp_f3_2 = M2C_FIELD(arg0, f32 *, 0x110);
    var_f4_2 = lbl_8038794C * M2C_FIELD(arg0, f32 *, 0x11C);
    if (!(temp_f3_2 > var_f4_2)) {
        goto block_63;
    }
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) -((lbl_8038794C * (M2C_FIELD(arg0, f32 *, 0x124) * lbl_80385B00)) - temp_f3_2);
    temp_f0_6 = M2C_FIELD(arg0, f32 *, 0x110);
    if (!(var_f4_2 > temp_f0_6)) {
        goto block_61;
    }
    goto block_62;
block_61:
    var_f4_2 = temp_f0_6;
block_62:
    M2C_FIELD(arg0, f32 *, 0x110) = var_f4_2;
    goto block_68;
block_63:
    if (!(temp_f3_2 < var_f4_2)) {
        goto block_68;
    }
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((lbl_8038794C * (M2C_FIELD(arg0, f32 *, 0x120) * lbl_80385B00)) + temp_f3_2);
    temp_f0_7 = M2C_FIELD(arg0, f32 *, 0x110);
    if (!(temp_f0_7 > var_f4_2)) {
        goto block_66;
    }
    goto block_67;
block_66:
    var_f4_2 = temp_f0_7;
block_67:
    M2C_FIELD(arg0, f32 *, 0x110) = var_f4_2;
block_68:
    fn_80048190((void *) arg0);
    temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x380);
    M2C_FIELD(arg0, f32 *, 0x380) = (f32) (temp_f2_2 - lbl_80385B00);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x380);
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (temp_f1 != lbl_80387918) {
        goto block_70;
    }
    M2C_FIELD(arg0, s16 *, 0x384) = 1;
    M2C_FIELD(arg0, s8 *, 0x386) = 0;
    M2C_FIELD(arg0, f32 *, 0x380) = (f32) lbl_80387918;
block_70:
    var_r3 = fn_8004A6E8(arg0, 1U, temp_f1, temp_f2_2);
block_71:
    return (u32) var_r3;
}
