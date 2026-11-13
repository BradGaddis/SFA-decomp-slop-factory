#include "types.h"

extern u8 *lbl_4_bss_270;
__declspec(section ".data") extern f32 lbl_4_rodata_130;
extern M2C_UNK lbl_802A2E40;

s32 fn_4_37E0(void * __restrict arg0, void * __restrict arg1, s32 * __restrict arg2, s32 arg3) {
    void *self = arg0;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r31;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r3;
    s32 var_r3_2;
    s32 var_r3_3;
    s32 var_r3_4;
    s32 var_r3_5;
    u8 *temp_r30;
    void *temp_r6_3;

    if ((void *) lbl_4_bss_270 == NULL) {
        goto block_4;
    }
    if (arg3 < 0) {
        goto block_4;
    }
    if (arg3 >= (s32) M2C_FIELD(lbl_4_bss_270, s32 *, 0x44)) {
        goto block_4;
    }
    if (M2C_FIELD(&lbl_802A2E40, u8 *, 6) & 0xE) {
        goto block_5;
    }
block_4:
    M2C_FIELD(self, f32 *, 8) = (f32) lbl_4_rodata_130;
    M2C_FIELD(self, f32 *, 4) = (f32) lbl_4_rodata_130;
    M2C_FIELD(self, f32 *, 0) = (f32) lbl_4_rodata_130;
    M2C_FIELD(arg1, s32 *, 8) = 0;
    M2C_FIELD(arg1, s32 *, 4) = 0;
    M2C_FIELD(arg1, s32 *, 0) = 0;
    *arg2 = 0;
    return -1;
block_5:
    temp_r31 = arg3 * 0x10;
    temp_r30 = lbl_4_bss_270 + M2C_FIELD(lbl_4_bss_270, s32 *, 0x14);
    *arg2 = (s32) M2C_FIELD((temp_r30 + temp_r31), s16 *, 0xE);
    temp_r0 = *arg2;
    if (temp_r0 != 6) {
        goto block_50;
    }
    var_r3 = fn_800203E4(2);
    temp_r4 = M2C_FIELD(&lbl_802A2E40, u8 *, 6) & 4;
    temp_r5 = M2C_FIELD(&lbl_802A2E40, u8 *, 6) & 8;
    temp_r6 = M2C_FIELD(&lbl_802A2E40, u8 *, 6) & 2;
    if (var_r3 < 3) {
        goto block_8;
    }
    var_r3 = 0;
block_8:
    if (var_r3 == 1) {
        goto block_16;
    }
    if (var_r3 >= 1) {
        goto block_12;
    }
    if (var_r3 >= 0) {
        goto block_14;
    }
    goto block_20;
block_12:
    if (var_r3 >= 3) {
        goto block_20;
    }
    goto block_18;
block_14:
    if (temp_r4 == 0) {
        goto block_20;
    }
    var_r0 = 1;
    goto block_49;
block_16:
    if (temp_r5 == 0) {
        goto block_20;
    }
    var_r0 = 2;
    goto block_49;
block_18:
    if (temp_r6 == 0) {
        goto block_20;
    }
    var_r0 = 3;
    goto block_49;
block_20:
    var_r3_2 = var_r3 + 1;
    if (var_r3_2 < 3) {
        goto block_22;
    }
    var_r3_2 = 0;
block_22:
    if (var_r3_2 == 1) {
        goto block_30;
    }
    if (var_r3_2 >= 1) {
        goto block_26;
    }
    if (var_r3_2 >= 0) {
        goto block_28;
    }
    goto block_34;
block_26:
    if (var_r3_2 >= 3) {
        goto block_34;
    }
    goto block_32;
block_28:
    if (temp_r4 == 0) {
        goto block_34;
    }
    var_r0 = 1;
    goto block_49;
block_30:
    if (temp_r5 == 0) {
        goto block_34;
    }
    var_r0 = 2;
    goto block_49;
block_32:
    if (temp_r6 == 0) {
        goto block_34;
    }
    var_r0 = 3;
    goto block_49;
block_34:
    var_r3_3 = var_r3_2 + 1;
    if (var_r3_3 < 3) {
        goto block_36;
    }
    var_r3_3 = 0;
block_36:
    if (var_r3_3 == 1) {
        goto block_44;
    }
    if (var_r3_3 >= 1) {
        goto block_40;
    }
    if (var_r3_3 >= 0) {
        goto block_42;
    }
    goto block_48;
block_40:
    if (var_r3_3 >= 3) {
        goto block_48;
    }
    goto block_46;
block_42:
    if (temp_r4 == 0) {
        goto block_48;
    }
    var_r0 = 1;
    goto block_49;
block_44:
    if (temp_r5 == 0) {
        goto block_48;
    }
    var_r0 = 2;
    goto block_49;
block_46:
    if (temp_r6 == 0) {
        goto block_48;
    }
    var_r0 = 3;
    goto block_49;
block_48:
    var_r0 = 0;
block_49:
    *arg2 = var_r0;
    goto block_83;
block_50:
    if (temp_r0 != 1) {
        goto block_81;
    }
    var_r3_4 = fn_800203E4(1);
    temp_r4_2 = M2C_FIELD(&lbl_802A2E40, u8 *, 6) & 4;
    temp_r5_2 = M2C_FIELD(&lbl_802A2E40, u8 *, 6) & 8;
    temp_r6_2 = M2C_FIELD(&lbl_802A2E40, u8 *, 6) & 2;
    if (var_r3_4 < 2) {
        goto block_53;
    }
    var_r3_4 = 0;
block_53:
    if (var_r3_4 == 1) {
        goto block_61;
    }
    if (var_r3_4 >= 1) {
        goto block_57;
    }
    if (var_r3_4 >= 0) {
        goto block_59;
    }
    goto block_65;
block_57:
    if (var_r3_4 >= 3) {
        goto block_65;
    }
    goto block_63;
block_59:
    if (temp_r4_2 == 0) {
        goto block_65;
    }
    var_r0_2 = 1;
    goto block_80;
block_61:
    if (temp_r5_2 == 0) {
        goto block_65;
    }
    var_r0_2 = 2;
    goto block_80;
block_63:
    if (temp_r6_2 == 0) {
        goto block_65;
    }
    var_r0_2 = 3;
    goto block_80;
block_65:
    var_r3_5 = var_r3_4 + 1;
    if (var_r3_5 < 2) {
        goto block_67;
    }
    var_r3_5 = 0;
block_67:
    if (var_r3_5 == 1) {
        goto block_75;
    }
    if (var_r3_5 >= 1) {
        goto block_71;
    }
    if (var_r3_5 >= 0) {
        goto block_73;
    }
    goto block_79;
block_71:
    if (var_r3_5 >= 3) {
        goto block_79;
    }
    goto block_77;
block_73:
    if (temp_r4_2 == 0) {
        goto block_79;
    }
    var_r0_2 = 1;
    goto block_80;
block_75:
    if (temp_r5_2 == 0) {
        goto block_79;
    }
    var_r0_2 = 2;
    goto block_80;
block_77:
    if (temp_r6_2 == 0) {
        goto block_79;
    }
    var_r0_2 = 3;
    goto block_80;
block_79:
    var_r0_2 = 0;
block_80:
    *arg2 = var_r0_2;
    goto block_83;
block_81:
    if (M2C_FIELD(&lbl_802A2E40, u8 *, 6) & 2) {
        goto block_83;
    }
    *arg2 = 0;
block_83:
    if ((s32) *arg2 == 0) {
        goto block_85;
    }
    temp_r6_3 = temp_r30 + temp_r31;
    M2C_FIELD(self, f32 *, 0) = (f32) *(temp_r30 + temp_r31);
    M2C_FIELD(self, f32 *, 4) = (f32) M2C_FIELD(temp_r6_3, f32 *, 4);
    M2C_FIELD(self, f32 *, 8) = (f32) M2C_FIELD(temp_r6_3, f32 *, 8);
    M2C_FIELD(arg1, s32 *, 0) = 0;
    temp_r0_2 = M2C_FIELD(temp_r6_3, s16 *, 0xC) << 0x10;
    temp_r0_3 = (s32) (MULT_HI(0x49F49F49, temp_r0_2) - temp_r0_2) >> 8;
    M2C_FIELD(arg1, s32 *, 4) = (s32) (temp_r0_3 + ((u32) temp_r0_3 >> 0x1FU));
    M2C_FIELD(arg1, s32 *, 8) = 0;
    return 0;
block_85:
    return -1;
}