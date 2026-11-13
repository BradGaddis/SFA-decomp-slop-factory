#include "types.h"




#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" M2C_UNK strlen(M2C_UNK, M2C_UNK);

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8001CFEC();
extern "C" M2C_UNK fn_8001D1C4();
extern "C" M2C_UNK fn_80110754(M2C_UNK);
extern "C" M2C_UNK fn_80110780(M2C_UNK);
extern "C" M2C_UNK fn_801FBB0C(M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_802D2510;
extern "C" void *lbl_80386118;
extern "C" s32 lbl_80386124;
extern "C" f32 lbl_80388FE4;

extern "C" s32 fn_800C25B8(s32 arg0) {
    s32 spC;
    s32 sp8;
    s32 temp_r0_3;
    s32 var_r30_2;
    s32 var_r3_2;
    s32 var_r4_3;
    s32 var_r5;
    s32 var_r7_3;
    s32 var_r7_4;
    s32 var_r8;
    s32 var_r8_3;
    u16 temp_r9;
    u32 temp_r0;
    u32 temp_r5;
    u32 temp_r5_2;
    u32 temp_r5_3;
    u32 var_ctr;
    u32 var_ctr_2;
    u32 var_ctr_3;
    u32 var_ctr_4;
    u8 temp_r0_2;
    u8 temp_r0_4;
    u8 temp_r3;
    u8 temp_r6;
    void **var_r4;
    void **var_r4_2;
    void **var_r6;
    void **var_r7_2;
    u8 *var_r30;
    u8 *var_r31;
    u8 *var_r3;
    u8 *var_r6_2;
    u8 *var_r7;
    u8 *var_r8_2;
    u8 *var_r9;

    var_r7 = (unsigned char *) (lbl_80386118);
    if (var_r7 != NULL) {
        goto block_2;
    }
    return -1;
block_2:
    temp_r6 = M2C_FIELD(var_r7, u8 *, 0x68);
    var_r4 = (void **) (var_r7 + 0x40);
    var_r5 = 0;
    goto loop_8;
block_3:
    temp_r0 = M2C_FIELD(var_r7, u32 *, 0x58);
    var_r31 = (unsigned char *) (*var_r4);
    var_ctr = temp_r0;
    if (temp_r0 <= 0U) {
        goto block_7;
    }
loop_4:
    if ((s32) M2C_FIELD(var_r31, u16 *, 4) != arg0) {
        goto block_6;
    }
    goto block_10;
block_6:
    var_r31 += 0x20;
    var_ctr -= 1;
    if (var_ctr != 0U) {
        goto loop_4;
    }
block_7:
    var_r7 += 4;
    var_r5 += 1;
    var_r4 += 4;
loop_8:
    if (var_r5 < (s32) temp_r6) {
        goto block_3;
    }
    var_r31 = (u8 *) 0;
block_10:
    if (var_r31 != NULL) {
        goto block_12;
    }
    return -2;
block_12:
    if (fn_8001D1C4() != 0) {
        goto block_14;
    }
    if (fn_8001CFEC() == 0) {
        goto block_16;
    }
block_14:
    if ((u8) M2C_FIELD(var_r31, u8 *, 0xA) == 0xC) {
        goto block_16;
    }
    return -0xB;
block_16:
    var_r3 = (unsigned char *) (lbl_80386118);
    if ((s32) M2C_FIELD(var_r3, s32 *, 0x38C) != 0) {
        goto block_72;
    }
    var_r4_2 = (void **) (var_r3 + 0x40);
    temp_r0_2 = M2C_FIELD(var_r3, u8 *, 0x68);
    var_r7_2 = var_r4_2;
    var_r9 = var_r3;
    var_r8 = 0;
    goto loop_23;
block_18:
    temp_r5 = M2C_FIELD(var_r9, u32 *, 0x58);
    var_r30 = (unsigned char *) (*var_r7_2);
    var_ctr_2 = temp_r5;
    if (temp_r5 <= 0U) {
        goto block_22;
    }
loop_19:
    if ((s32) M2C_FIELD(var_r30, u16 *, 4) != (s32) M2C_FIELD(var_r31, u16 *, 4)) {
        goto block_21;
    }
    goto block_25;
block_21:
    var_r30 += 0x20;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0U) {
        goto loop_19;
    }
block_22:
    var_r9 += 4;
    var_r8 += 1;
    var_r7_2 += 4;
loop_23:
    if (var_r8 < (s32) temp_r0_2) {
        goto block_18;
    }
    var_r30 = (u8 *) 0;
block_25:
    if (var_r30 == NULL) {
        goto block_48;
    }
    temp_r9 = M2C_FIELD(var_r30, u16 *, 6);
    if (temp_r9 == 0) {
        goto block_35;
    }
    var_r6 = var_r4_2;
    var_r8_2 = var_r3;
    var_r7_3 = 0;
    goto loop_33;
block_28:
    temp_r5_2 = M2C_FIELD(var_r8_2, u32 *, 0x58);
    var_r30 = (unsigned char *) (*var_r6);
    var_ctr_3 = temp_r5_2;
    if (temp_r5_2 <= 0U) {
        goto block_32;
    }
loop_29:
    if ((s32) M2C_FIELD(var_r30, u16 *, 4) != (s32) temp_r9) {
        goto block_31;
    }
    goto block_35;
block_31:
    var_r30 += 0x20;
    var_ctr_3 -= 1;
    if (var_ctr_3 != 0U) {
        goto loop_29;
    }
block_32:
    var_r8_2 += 4;
    var_r7_3 += 1;
    var_r6 += 4;
loop_33:
    if (var_r7_3 < (s32) temp_r0_2) {
        goto block_28;
    }
    var_r30 = (u8 *) 0;
block_35:
    if (var_r30 == NULL) {
        goto block_48;
    }
    var_r8_3 = 0;
    goto loop_44;
block_37:
    temp_r5_3 = M2C_FIELD(var_r3, u32 *, 0x58);
    var_r7_4 = 0;
    var_r6_2 = (unsigned char *) (*var_r4_2);
    var_ctr_4 = temp_r5_3;
    if (temp_r5_3 <= 0U) {
        goto block_43;
    }
loop_38:
    if ((s32) M2C_FIELD(var_r6_2, u16 *, 4) != (s32) M2C_FIELD(var_r30, u16 *, 4)) {
        goto block_42;
    }
    if (&sp8 == NULL) {
        goto block_41;
    }
    sp8 = var_r8_3;
block_41:
    spC = var_r7_4;
    goto block_45;
block_42:
    var_r7_4 += 1;
    var_r6_2 += 0x20;
    var_ctr_4 -= 1;
    if (var_ctr_4 != 0U) {
        goto loop_38;
    }
block_43:
    var_r3 += 4;
    var_r8_3 += 1;
    var_r4_2 += 4;
loop_44:
    if (var_r8_3 < (s32) temp_r0_2) {
        goto block_37;
    }
block_45:
    if ((s16) M2C_FIELD(var_r30, s16 *, 0x12) != 0) {
        goto block_47;
    }
    var_r3_2 = -1;
    goto block_49;
block_47:
    /* add `extern f32 fn_801FBB0C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3_2 = fn_801FBB0C(M2C_FIELD(var_r30, s32 *, 0) + (strlen(M2C_FIELD(var_r30, s32 *, 0), (s32) var_r4_2) - 2));
    goto block_49;
block_48:
    var_r3_2 = -1;
block_49:
    var_r30_2 = 0;
    if (var_r3_2 < 2) {
        goto block_72;
    }
    if (var_r3_2 > 4) {
        goto block_72;
    }
    if (var_r3_2 == 3) {
        goto block_61;
    }
    if (var_r3_2 >= 3) {
        goto block_55;
    }
    if (var_r3_2 >= 2) {
        goto block_57;
    }
    goto block_69;
block_55:
    if (var_r3_2 >= 5) {
        goto block_69;
    }
    goto block_65;
block_57:
    if (fn_80110754(1) == 0) {
        goto block_59;
    }
    M2C_FIELD(var_r31, u8 *, 0xD) = 5U;
    return -3;
block_59:
    if (fn_80110780(1) != 1) {
        goto block_69;
    }
    var_r30_2 = 1;
    goto block_69;
block_61:
    if (fn_80110754(3) == 0) {
        goto block_63;
    }
    M2C_FIELD(var_r31, u8 *, 0xD) = 5U;
    return -3;
block_63:
    if (fn_80110780(3) != 1) {
        goto block_69;
    }
    var_r30_2 = 1;
    goto block_69;
block_65:
    if (fn_80110754(2) == 0) {
        goto block_67;
    }
    M2C_FIELD(var_r31, u8 *, 0xD) = 5U;
    return -3;
block_67:
    if (fn_80110780(2) != 1) {
        goto block_69;
    }
    var_r30_2 = 1;
block_69:
    if (var_r30_2 != 1) {
        goto block_72;
    }
    if ((s32) M2C_FIELD(M2C_FIELD(var_r31, void **, 0), u8 *, 9) == 0x39) {
        goto block_72;
    }
    M2C_FIELD(var_r31, u8 *, 0xD) = 0U;
    return -4;
block_72:
    if ((u8) M2C_FIELD(var_r31, u8 *, 0xD) != 0) {
        goto block_84;
    }
    if ((s32) lbl_80386124 < 0x20) {
        goto block_75;
    }
    var_r4_3 = -1;
    goto block_76;
block_75:
    temp_r0_3 = lbl_80386124 * 4;
    lbl_80386124 += 1;
    var_r4_3 = 0;
    *((u8 *)&lbl_802D2510 + temp_r0_3) = (unsigned char) (var_r31);
block_76:
    if (var_r4_3 != 0) {
        goto block_84;
    }
    M2C_FIELD(var_r31, u8 *, 0xD) = 1U;
    temp_r0_4 = M2C_FIELD(var_r31, u8 *, 0xA);
    if (temp_r0_4 != 9) {
        goto block_81;
    }
    temp_r3 = M2C_FIELD(var_r31, u8 *, 0xB);
    ((s32)0);
    if ((f32) temp_r3 >= lbl_80388FE4) {
        goto block_80;
    }
    M2C_FIELD(var_r31, f32 *, 0x14) = (f32) temp_r3;
    goto block_83;
block_80:
    M2C_FIELD(var_r31, f32 *, 0x14) = (f32) lbl_80388FE4;
    goto block_83;
block_81:
    if (temp_r0_4 != 8) {
        goto block_83;
    }
    M2C_FIELD(var_r31, f32 *, 0x14) = (f32) lbl_80388FE4;
block_83:
    return 1;
block_84:
    return 0;
}
