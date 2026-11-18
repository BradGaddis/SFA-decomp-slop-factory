#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

__declspec(section ".data") extern M2C_UNK lbl_802C9640;
extern "C" f32 lbl_80385B00;
extern "C" f32 lbl_8038864C;
extern "C" const f32 lbl_80388658;
extern "C" f32 lbl_8038865C;

extern "C" u32 fn_80094654(f32 farg0, f32 farg1, f32 farg2) {
    s32 spC;
    s32 sp8;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f4;
    s16 temp_r0;
    s16 temp_r4;
    s16 temp_r4_2;
    s16 temp_r6_2;
    s16 temp_r7;
    s16 temp_r7_3;
    s16 temp_r8;
    s32 temp_r4_3;
    s32 temp_r5_2;
    s32 var_r5;
    s8 var_r7;
    u32 temp_r5;
    u32 temp_r6;
    u32 temp_r7_2;

    if ((u32) *((u8 *)&lbl_802C9640 + (M2C_FIELD(((u8 *)0), s16 *, 0xA) * 4)) != 0U) {
        goto block_2;
    }
    return -1U;
block_2:
    M2C_FIELD(((u8 *)0), f32 *, 0x18) = (f32) ((farg0 * lbl_80385B00) + M2C_FIELD(((u8 *)0), f32 *, 0x18));
    M2C_FIELD(((u8 *)0), s8 *, 0x22) = 0;
    temp_r6 = *((u8 *)0);
    if (temp_r6 == 0U) {
        goto block_10;
    }
    var_r7 = (s8) M2C_FIELD(((u8 *)0), u8 *, 0x23);
    var_r5 = var_r7 * 2;
    goto block_8;
block_4:
    temp_f2 = (f32) M2C_FIELD(temp_r6 + ((M2C_FIELD(((u8 *)0), s16 *, 6) * 0xC) + var_r5 + 4), M2C_UNK *, 0);
    ((s32)0);
    if (temp_f2 != lbl_80388658) {
        goto block_6;
    }
    var_r5 += 2;
    var_r7 += 1;
    goto loop_9;
block_6:
    ((s32)0);
    if (M2C_FIELD(((u8 *)0), f32 *, 0x18) != temp_f2) {
        goto block_10;
    }
    M2C_FIELD(((u8 *)0), s8 *, 0x23) = (s8) (var_r7 + 1);
    if (M2C_FIELD(((u8 *)0), s8 *, 0x23)) M2C_FIELD(((u8 *)0), u8 *, 0x22) = (u8) M2C_FIELD(((u8 *)0), u8 *, 0x23);
    goto block_10;
block_8:
loop_9:
    if (var_r7 < 3) {
        goto block_4;
    }
block_10:
    M2C_FIELD(((u8 *)0), s8 *, 0x21) = 0;
    temp_f3 = (f32) M2C_FIELD(*((u8 *)&lbl_802C9640 + (M2C_FIELD(((u8 *)0), s16 *, 0xA) * 4)), s16 *, 4);
    ((s32)0);
    if (M2C_FIELD(((u8 *)0), f32 *, 0x18) != temp_f3) {
        goto block_26;
    }
    temp_r5 = *((u8 *)0);
    if (temp_r5 == 0U) {
        goto block_23;
    }
    temp_r4 = M2C_FIELD(((u8 *)0), s16 *, 6);
    if (temp_r4 < 0) {
        goto block_23;
    }
    temp_r7 = M2C_FIELD((temp_r5 + (temp_r4 * 0xC)), s16 *, 2);
    if (temp_r7 < 0) {
        goto block_22;
    }
    M2C_FIELD(((u8 *)0), s8 *, 0x21) = 1;
    if (temp_r7 == (s16) M2C_FIELD(((u8 *)0), s16 *, 6)) {
        goto block_16;
    }
    M2C_FIELD(((u8 *)0), s8 *, 0x20) = 0;
    goto block_17;
block_16:
    M2C_FIELD(((u8 *)0), s8 *, 0x20) = 1;
block_17:
    temp_r6_2 = M2C_FIELD(*((u8 *)0) + (temp_r7 * 0xC), M2C_UNK *, 0);
    temp_r5_2 = temp_r6_2 * 4;
    if ((u32) *((u8 *)&lbl_802C9640 + temp_r5_2) == 0U) {
        goto block_21;
    }
    temp_f3_2 = M2C_FIELD(((u8 *)0), f32 *, 0x18) - temp_f3;
    M2C_FIELD(((u8 *)0), f32 *, 0x18) = (f32) lbl_80388658;
    if (!(temp_f3_2 < (f32) M2C_FIELD(*((u8 *)&lbl_802C9640 + temp_r5_2), s16 *, 4))) {
        goto block_20;
    }
    M2C_FIELD(((u8 *)0), f32 *, 0x18) = temp_f3_2;
block_20:
    M2C_FIELD(((u8 *)0), s16 *, 6) = temp_r7;
    M2C_FIELD(((u8 *)0), s16 *, 0xA) = temp_r6_2;
    M2C_FIELD(((u8 *)0), s8 *, 0x23) = 0;
    M2C_FIELD(((u8 *)0), s8 *, 0x22) = 0;
    goto block_26;
block_21:
    M2C_FIELD(((u8 *)0), s8 *, 0x20) = 1;
    M2C_FIELD(((u8 *)0), f32 *, 0x18) = (f32) lbl_80388658;
    goto block_26;
block_22:
    M2C_FIELD(((u8 *)0), s8 *, 0x20) = 1;
    M2C_FIELD(((u8 *)0), f32 *, 0x18) = (f32) (temp_f3 - lbl_8038865C);
    goto block_26;
block_23:
    M2C_FIELD(((u8 *)0), s8 *, 0x20) = 1;
    temp_f3_3 = M2C_FIELD(((u8 *)0), f32 *, 0x18) - temp_f3;
    if (!(temp_f3_3 < (f32) M2C_FIELD(*((u8 *)&lbl_802C9640 + (M2C_FIELD(((u8 *)0), s16 *, 0xA) * 4)), s16 *, 4))) {
        goto block_25;
    }
    M2C_FIELD(((u8 *)0), f32 *, 0x18) = temp_f3_3;
    goto block_26;
block_25:
    M2C_FIELD(((u8 *)0), f32 *, 0x18) = (f32) lbl_80388658;
block_26:
    temp_f4 = M2C_FIELD(((u8 *)0), f32 *, 0x10);
    if (!(temp_f4 < lbl_8038864C)) {
        goto block_42;
    }
    if ((u32) *((u8 *)&lbl_802C9640 + (M2C_FIELD(((u8 *)0), s16 *, 0xC) * 4)) == 0U) {
        goto block_42;
    }
    M2C_FIELD(((u8 *)0), f32 *, 0x10) = (f32) ((M2C_FIELD(((u8 *)0), f32 *, 0x14) * lbl_80385B00) + temp_f4);
    if (!(M2C_FIELD(((u8 *)0), f32 *, 0x10) < lbl_8038864C)) {
        goto block_41;
    }
    sp8 = 0x43300000;
    M2C_FIELD(((u8 *)0), f32 *, 0x1C) = (f32) ((farg0 * lbl_80385B00) + M2C_FIELD(((u8 *)0), f32 *, 0x1C));
    temp_r0 = M2C_FIELD(*((u8 *)&lbl_802C9640 + (M2C_FIELD(((u8 *)0), s16 *, 0xC) * 4)), s16 *, 4);
    spC = temp_r0 ^ 0x80000000;
    temp_f3_4 = (f32) temp_r0;
    ((s32)0);
    if (M2C_FIELD(((u8 *)0), f32 *, 0x18) != temp_f3_4) {
        goto block_42;
    }
    temp_r7_2 = *((u8 *)0);
    if (temp_r7_2 == 0U) {
        goto block_39;
    }
    temp_r4_2 = M2C_FIELD(((u8 *)0), s16 *, 8);
    if (temp_r4_2 < 0) {
        goto block_39;
    }
    temp_r8 = M2C_FIELD((temp_r7_2 + (temp_r4_2 * 0xC)), s16 *, 2);
    if (temp_r8 < 0) {
        goto block_38;
    }
    temp_r7_3 = M2C_FIELD(temp_r7_2 + (temp_r8 * 0xC), M2C_UNK *, 0);
    temp_r4_3 = temp_r7_3 * 4;
    if ((u32) *((u8 *)&lbl_802C9640 + temp_r4_3) == 0U) {
        goto block_37;
    }
    temp_f1 = M2C_FIELD(((u8 *)0), f32 *, 0x1C) - temp_f3_4;
    M2C_FIELD(((u8 *)0), f32 *, 0x1C) = (f32) lbl_80388658;
    if (!(temp_f1 < (f32) M2C_FIELD(*((u8 *)&lbl_802C9640 + temp_r4_3), s16 *, 4))) {
        goto block_36;
    }
    M2C_FIELD(((u8 *)0), f32 *, 0x1C) = temp_f1;
block_36:
    M2C_FIELD(((u8 *)0), s16 *, 8) = temp_r8;
    M2C_FIELD(((u8 *)0), s16 *, 0xC) = temp_r7_3;
    M2C_FIELD(((u8 *)0), s8 *, 0x23) = 0;
    M2C_FIELD(((u8 *)0), s8 *, 0x22) = 0;
    goto block_42;
block_37:
    M2C_FIELD(((u8 *)0), f32 *, 0x1C) = (f32) lbl_80388658;
    goto block_42;
block_38:
    M2C_FIELD(((u8 *)0), f32 *, 0x1C) = (f32) (temp_f3_4 - lbl_8038865C);
    goto block_42;
block_39:
    temp_f2_2 = M2C_FIELD(((u8 *)0), f32 *, 0x1C) - temp_f3_4;
    M2C_FIELD(((u8 *)0), f32 *, 0x1C) = (f32) lbl_80388658;
    if (!(temp_f2_2 < (f32) M2C_FIELD(*((u8 *)&lbl_802C9640 + (M2C_FIELD(((u8 *)0), s16 *, 0xA) * 4)), s16 *, 4))) {
        goto block_42;
    }
    M2C_FIELD(((u8 *)0), f32 *, 0x1C) = temp_f2_2;
    goto block_42;
block_41:
    M2C_FIELD(((u8 *)0), f32 *, 0x10) = (f32) lbl_8038864C;
    M2C_FIELD(((u8 *)0), f32 *, 0x14) = (f32) lbl_80388658;
    M2C_FIELD(((u8 *)0), s16 *, 8) = 0;
    M2C_FIELD(((u8 *)0), f32 *, 0x1C) = (f32) lbl_80388658;
block_42:
    return 0U;
}
