#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" M2C_UNK memset(M2C_UNK, M2C_UNK, M2C_UNK);                   /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80215128;
extern "C" const f32 lbl_803897F8;
extern "C" const f32 lbl_80389800;

extern "C" u32 fn_800EBD3C(u32 arg0, u32 arg1, f32 farg0, f32 farg1) {
    M2C_UNK *var_r6_2;
    f32 var_f0;
    f32 var_f3;
    s32 var_ctr;
    s32 var_r3;
    s32 var_r8;
    s32 var_r9;
    u16 temp_r0;
    u16 var_r5;
    u8 temp_r0_2;
    u8 var_r0;
    u8 var_r6;
    u8 *temp_r4;
    u8 *temp_r4_2;
    u8 *temp_r4_3;
    u8 *temp_r4_4;
    u8 *temp_r4_5;
    u8 *temp_r4_6;
    u8 *temp_r6;

    var_r0 = 0;
    M2C_FIELD(arg0, u16 *, 0x38) = (u16) arg1;
    if (!(lbl_80389800 != farg0)) {
        return 0U;
    }
        goto block_2;
        }
        if (lbl_80389800 == farg1) {
        goto block_3;
        }
        block_2:
        var_r0 = 1;
        block_3:
        M2C_FIELD(arg0, u8 *, 0x3A) = var_r0;
        if ((u8) M2C_FIELD(arg0, u8 *, 0x3A) == 0) {
        goto block_5;
        }
        M2C_FIELD(arg0, u16 *, 0x38) = (u16) (M2C_FIELD(arg0, u16 *, 0x38) | 0x7B00);
        goto block_6;
        block_5:
        M2C_FIELD(arg0, u16 *, 0x38) = (u16) (M2C_FIELD(arg0, u16 *, 0x38) & 0xFFFFBFFF);
        block_6:
        if (M2C_FIELD(arg0, u16 *, 0x38) & 0x7F00) {
        goto block_8;
block_8:
    var_f3 = lbl_80389800;
    if (var_f3 != farg0) {
        goto block_10;
    }
    goto block_11;
block_10:
    var_f3 = lbl_803897F8 / farg0;
block_11:
    var_f0 = lbl_80389800;
    M2C_FIELD(arg0, f32 *, 0x40) = var_f3;
    if (var_f0 != farg1) {
        goto block_13;
    }
    goto block_14;
block_13:
    var_f0 = lbl_803897F8 / farg1;
block_14:
    M2C_FIELD(arg0, f32 *, 0x44) = var_f0;
    var_r6 = 0;
    if (!(M2C_FIELD(arg0, u16 *, 0x38) & M2C_FIELD(&lbl_80215128, u16 *, 0))) {
        goto block_16;
    }
    var_r6 = M2C_FIELD(&lbl_80215128, u8 *, 2);
block_16:
    temp_r4 = (u8 *)&lbl_80215128 + 4;
    if (!(M2C_FIELD(arg0, u16 *, 0x38) & M2C_FIELD(&lbl_80215128, u16 *, 4))) {
        goto block_18;
    }
    var_r6 += M2C_FIELD(temp_r4, u8 *, 2);
block_18:
    temp_r4_2 = temp_r4 + 4;
    if (!(M2C_FIELD(arg0, u16 *, 0x38) & M2C_FIELD(temp_r4, u16 *, 4))) {
        goto block_20;
    }
    var_r6 += M2C_FIELD(temp_r4_2, u8 *, 2);
block_20:
    temp_r4_3 = temp_r4_2 + 4;
    if (!(M2C_FIELD(arg0, u16 *, 0x38) & M2C_FIELD(temp_r4_2, u16 *, 4))) {
        goto block_22;
    }
    var_r6 += M2C_FIELD(temp_r4_3, u8 *, 2);
block_22:
    temp_r4_4 = temp_r4_3 + 4;
    if (!(M2C_FIELD(arg0, u16 *, 0x38) & M2C_FIELD(temp_r4_3, u16 *, 4))) {
        goto block_24;
    }
    var_r6 += M2C_FIELD(temp_r4_4, u8 *, 2);
block_24:
    temp_r4_5 = temp_r4_4 + 4;
    if (!(M2C_FIELD(arg0, u16 *, 0x38) & M2C_FIELD(temp_r4_4, u16 *, 4))) {
        goto block_26;
    }
    var_r6 += M2C_FIELD(temp_r4_5, u8 *, 2);
block_26:
    temp_r4_6 = temp_r4_5 + 4;
    if (!(M2C_FIELD(arg0, u16 *, 0x38) & M2C_FIELD(temp_r4_5, u16 *, 4))) {
        goto block_28;
    }
    var_r6 += M2C_FIELD(temp_r4_6, u8 *, 2);
block_28:
    if (!(M2C_FIELD(arg0, u16 *, 0x38) & M2C_FIELD(temp_r4_6, u16 *, 4))) {
        goto block_30;
    }
    var_r6 += M2C_FIELD((temp_r4_6 + 4), u8 *, 2);
block_30:
    temp_r0 = M2C_FIELD(arg0, u16 *, 0xA);
    var_r5 = 0x400;
    if (temp_r0 >= 0x400U) {
        goto block_32;
    }
    var_r5 = temp_r0;
block_32:
    M2C_FIELD(arg0, u8 *, 0x3B) = (u8) ((u32) (var_r5 - 0x50) / var_r6);
loop_33:
    var_r6_2 = &lbl_80215128;
    var_r8 = 0x50;
    var_r9 = 0;
    var_ctr = 4;
loop_34:
    if (!(M2C_FIELD(arg0, u16 *, 0x38) & M2C_FIELD(var_r6_2, u16 *, 0))) {
        goto block_36;
    }
    M2C_FIELD(arg0 + (var_r9 + 0x48), M2C_UNK *, 0) = (s8) (var_r8 >> 2);
    var_r8 = (var_r8 + ((M2C_FIELD(arg0, u8 *, 0x3B) * M2C_FIELD(var_r6_2, u8 *, 2)) + 3)) & 0xFFFFFFFC;
    goto block_37;
block_36:
    M2C_FIELD(arg0 + (var_r9 + 0x48), M2C_UNK *, 0) = 0;
block_37:
    temp_r6 = (unsigned char *) (var_r6_2 + 4);
    if (!(M2C_FIELD(arg0, u16 *, 0x38) & M2C_FIELD(var_r6_2, u16 *, 4))) {
        goto block_39;
    }
    M2C_FIELD(arg0 + (var_r9 + 0x49), M2C_UNK *, 0) = (s8) (var_r8 >> 2);
    var_r8 = (var_r8 + ((M2C_FIELD(arg0, u8 *, 0x3B) * M2C_FIELD(temp_r6, u8 *, 2)) + 3)) & 0xFFFFFFFC;
    goto block_40;
block_39:
    M2C_FIELD(arg0 + (var_r9 + 0x49), M2C_UNK *, 0) = 0;
block_40:
    var_r6_2 = (int *) (temp_r6 + 4);
    var_r9 += 2;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_34;
    }
    if (var_r8 <= (s32) var_r5) {
        goto block_43;
    }
    M2C_FIELD(arg0, u8 *, 0x3B) = (u8) (M2C_FIELD(arg0, u8 *, 0x3B) - 1);
    goto loop_33;
block_43:
    var_r3 = 0;
    M2C_FIELD(arg0, s8 *, 0x3C) = 0;
    temp_r0_2 = M2C_FIELD(arg0, u8 *, 0x48);
    if (temp_r0_2 == 0) {
        goto block_45;
    }
    var_r3 = arg0 + ((temp_r0_2 * 4) & 0x3FC);
block_45:
    memset(var_r3, 0, M2C_FIELD(arg0, u8 *, 0x3B));
    return (u32) M2C_FIELD(arg0, u8 *, 0x3B);
}
