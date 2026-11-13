#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2F30;
__declspec(section ".data") extern M2C_UNK lbl_802B3A70;
extern u32 lbl_80385D84;
extern s32 lbl_80385D88;
extern u32 lbl_80385D8C;
extern s16 lbl_80385D98;
extern const f32 lbl_80387DA0;
extern const f32 lbl_80387DA4;
extern const f32 lbl_80387DB4;

u32 fn_80065554(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1, f32 farg2) {
    f32 temp_f30;
    f32 temp_f3;
    f32 var_f1;
    f32 var_f31;
    s32 temp_r0;
    s16 var_r0;
    s16 var_r0_2;
    s32 temp_r3;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 var_r0_3;
    void *temp_r5;
    void *temp_r5_2;
    void *temp_r5_3;

    f32 __m2c_bw1;
    var_f1 = farg0;
    temp_f30 = var_f1;
  var_f31 = lbl_80387DB4;
     lbl_80385D84 = -1U;
    lbl_80385D88 = -1;
    lbl_80385D8C = -1U;
    if (arg0 < 0) {
        goto block_7;
    }
    if ((s32) arg0 >= 0x200) {
        goto block_7;
    }
    temp_r5 = (u8 *)&lbl_802B3A70 + (arg0 * 0x24);
    if (arg3 == 0) {
        goto block_4;
    }
    if ((u32) M2C_FIELD(temp_r5, u32 *, 0xC) == arg3) {
        goto block_7;
    }
block_4:
    temp_r3 = M2C_FIELD(temp_r5, s16 *, 0x1A) & arg4;
    if (temp_r3 & 0x3000) {
        goto block_7;
    }
    if (!(temp_r3 & 0xFFF)) {
        goto block_7;
    }
    __m2c_bw1 = (fn_80065840((u32) M2C_FIELD(temp_r5, s16 *, 0x18), M2C_FIELD(temp_r5, u32 *, 4), M2C_FIELD(temp_r5, u32 *, 8), arg1, 0U, temp_f30, farg1, farg2));
    var_f1 = (*( f32 *)(void *)&__m2c_bw1);
    var_f31 = var_f1;
block_7:
    if (!(var_f31 >= lbl_80387DA4)) {
        goto block_9;
    }
    lbl_80385D84 = arg0;
block_9:
    if (arg2 == 0) {
        goto block_40;
    }
    M2C_FIELD(arg2, s16 *, 0) = (s16) lbl_80385D84;
    M2C_FIELD(arg2, s16 *, 4) = (s16) lbl_80385D88;
    if ((s32) lbl_80385D84 < 0) {
        goto block_13;
    }
    if (a = (s32) lbl_80385D84;   /* once, before the first call that uses it */ >= 0x200) {
        goto block_13;
    }
    temp_r4 = lbl_80385D84 * 0x24;
    if ((u32) *((u8 *)&lbl_802B3A70 + temp_r4) != 0U) {
        goto block_14;
    }
block_13:
    var_r0 = -1;
    goto block_15;
block_14:
    var_r0 = M2C_FIELD(((u8 *)&lbl_802B3A70 + temp_r4), s16 *, 0x20);
block_15:
    M2C_FIELD(arg2, s16 *, 2) = var_r0;
    if ((s32) lbl_80385D84 < 0) {
        goto block_17;
    }
    if ((s32) lbl_80385D84 < 0x200) {
        goto block_18;
    }
block_17:
    var_r0_2 = lbl_80385D98;
    goto block_27;
block_18:
    temp_r0 = M2C_FIELD(((u8 *)&lbl_802B3A70 + (lbl_80385D84 * 0x24)), s16 *, 0x18);
    if (temp_r0 < 0) {
        goto block_20;
    }
    if (temp_r0 < 0x2D0) {
        goto block_21;
    }
block_20:
    var_r0_2 = lbl_80385D98;
    goto block_27;
block_21:
    temp_r5_2 = (void *) (*((u8 *)&lbl_802B2F30 + (temp_r0 * 4)));
    if (temp_r5_2 != NULL) {
        goto block_23;
    }
    var_r0_2 = lbl_80385D98;
    goto block_27;
block_23:
    if ((s32) lbl_80385D88 < 0) {
        goto block_25;
    }
    if ((s32) lbl_80385D88 < (s16) M2C_FIELD(temp_r5_2, s16 *, 0x20)) {
        goto block_26;
    }
block_25:
    var_r0_2 = lbl_80385D98;
    goto block_27;
block_26:
    var_r0_2 = (s16) (s8) *(M2C_FIELD(temp_r5_2, u8 ***, 0x50) + ((lbl_80385D88 * 0x10) + 8));
block_27:
    M2C_FIELD(arg2, s16 *, 6) = var_r0_2;
    if ((s32) lbl_80385D84 < 0) {
        goto block_30;
    }
    if ((s32) lbl_80385D84 >= 0x200) {
        goto block_30;
    }
    temp_r5_3 = (u8 *)&lbl_802B3A70 + (lbl_80385D84 * 0x24);
    if ((u32) M2C_FIELD(temp_r5_3, u32 *, 0) != 0U) {
        goto block_31;
    }
block_30:
    M2C_FIELD(arg2, f32 *, 8) = (f32) lbl_80387DA4;
    M2C_FIELD(arg2, f32 *, 0xC) = (f32) lbl_80387DA0;
    M2C_FIELD(arg2, f32 *, 0x10) = (f32) lbl_80387DA4;
    goto block_32;
block_31:
    fn_800672D8((u32) M2C_FIELD(temp_r5_3, s16 *, 0x18), M2C_FIELD(temp_r5_3, u32 *, 4), M2C_FIELD(temp_r5_3, u32 *, 8), (u32) lbl_80385D88, arg2 + 8, lbl_80385D8C, arg1, var_f1);
block_32:
    if (!(var_f31 >= lbl_80387DA4)) {
        goto block_34;
    }
    temp_f3 = temp_f30 - var_f31;
    M2C_FIELD(arg2, f32 *, 0x14) = (f32) -((temp_f3 * M2C_FIELD(arg2, f32 *, 8)) - M2C_FIELD(arg1, f32 *, 0));
    M2C_FIELD(arg2, f32 *, 0x18) = (f32) -((temp_f3 * M2C_FIELD(arg2, f32 *, 0xC)) - M2C_FIELD(arg1, f32 *, 4));
    M2C_FIELD(arg2, f32 *, 0x1C) = (f32) -((temp_f3 * M2C_FIELD(arg2, f32 *, 0x10)) - M2C_FIELD(arg1, f32 *, 8));
block_34:
    M2C_FIELD(arg2, f32 *, 0x2C) = var_f31;
    fn_80066F38(arg2 + 0x20, (s32) lbl_80385D84);
    if ((s32) lbl_80385D84 < 0) {
        goto block_37;
    }
    if ((s32) lbl_80385D84 >= 0x200) {
        goto block_37;
    }
    temp_r4_2 = lbl_80385D84 * 0x24;
    if ((u32) *((u8 *)&lbl_802B3A70 + temp_r4_2) != 0U) {
        goto block_38;
    }
block_37:
    var_r0_3 = 0;
    goto block_39;
block_38:
    var_r0_3 = M2C_FIELD(((u8 *)&lbl_802B3A70 + temp_r4_2), s32 *, 0xC);
block_39:
    M2C_FIELD(arg2, s32 *, 0x30) = var_r0_3;
block_40:
    return (*( u32 *)(void *)&(var_f31));
}
