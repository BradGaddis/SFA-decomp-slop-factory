#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8001747C();
extern "C" M2C_UNK fn_8008F8FC(M2C_UNK);
extern "C" M2C_UNK fn_8018DC98(M2C_UNK);
extern "C" M2C_UNK fn_8018E0AC(M2C_UNK);
extern "C" M2C_UNK fn_8018E1B8(M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern "C" u32 lbl_80385B04;
extern "C" s16 lbl_80385F14;

extern "C" u32 fn_8008F624(u32 arg0) {
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r0_4;
    s16 temp_r0_5;
    s32 var_r27;
    s32 var_r3;
    u32 var_r28;
    u32 var_r29;
    void *temp_r28;
    void *temp_r30;
    void *temp_r3;
    void *temp_r3_2;

    fn_8008F8FC(arg0);
    temp_r0 = M2C_FIELD(arg0, s16 *, 0x46);
    if (temp_r0 == 0xB) {
        goto block_24;
    }
    if (temp_r0 >= 0xB) {
        goto block_37;
    }
    if (temp_r0 == 8) {
        goto block_17;
    }
    keep the source, add -opt nocse so 8 is reloaded per chain {
        goto block_37;
    }
    if (temp_r0 >= 7) {
        goto block_7;
    }
    goto block_37;
block_7:
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) == 0) {
        goto block_37;
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) < 7U) {
        goto block_37;
    }
    temp_r28 = M2C_FIELD((arg0 + (lbl_80385F14 * 4)), void **, 0x38);
    if (temp_r28 == NULL) {
        goto block_37;
    }
    temp_r0_2 = M2C_FIELD(temp_r28, s16 *, 0x3E);
    if (temp_r0_2 != 5) {
        goto block_37;
    }
    if (temp_r28 == NULL) {
        goto block_37;
    }
    if (temp_r0_2 != 5) {
        goto block_14;
    }
    fn_8018E1B8((u32) M2C_FIELD(temp_r28, s16 *, 0x38), 0x7D0U);
    M2C_FIELD(temp_r28, s16 *, 0x3E) = 7;
    if (M2C_FIELD(temp_r28, s16 *, 0x3E)) M2C_FIELD(temp_r28, s32 *, 0x44) = 0x1FFE0;
    goto block_37;
block_14:
    if (temp_r0_2 == 7) {
        goto block_37;
    }
    if (temp_r28 == NULL) {
        goto block_37;
    }
    M2C_FIELD(temp_r28, s16 *, 0x3E) = 0;
    goto block_37;
block_17:
    if ((u32) M2C_FIELD((arg0 + ((1 - lbl_80385F14) * 4)), u32 *, 0x38) != 0U) {
        goto block_22;
    }
    temp_r3 = M2C_FIELD((arg0 + (lbl_80385F14 * 4)), void **, 0x38);
    if (temp_r3 == NULL) {
        goto block_22;
    }
    temp_r0_3 = M2C_FIELD(temp_r3, s16 *, 0x3E);
    if (temp_r0_3 == 2) {
        goto block_21;
    }
    if (temp_r0_3 != 5) {
        goto block_22;
    }
block_21:
    M2C_FIELD(arg0, s16 *, 0x46) = 9;
    goto block_37;
block_22:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x54) > 0) {
        goto block_37;
    }
    M2C_FIELD(arg0, s16 *, 0x46) = 9;
    goto block_37;
block_24:
    if ((u32) M2C_FIELD((arg0 + ((1 - lbl_80385F14) * 4)), u32 *, 0x38) != 0U) {
        goto block_35;
    }
    temp_r30 = M2C_FIELD((arg0 + (lbl_80385F14 * 4)), void **, 0x38);
    if (temp_r30 == NULL) {
        goto block_30;
    }
    temp_r0_4 = M2C_FIELD(temp_r30, s16 *, 0x3E);
    if (temp_r0_4 == 2) {
        goto block_28;
    }
    if (temp_r0_4 != 1) {
        goto block_29;
    }
block_28:
    fn_8018E0AC((u32) M2C_FIELD(temp_r30, s16 *, 0x38));
    var_r3 = 0;
    M2C_FIELD(temp_r30, s16 *, 0x3E) = 3;
    goto block_31;
block_29:
    fn_8001747C();
    var_r3 = -1;
    goto block_31;
block_30:
    var_r3 = -2;
block_31:
    if (var_r3 != 0) {
        goto block_33;
    }
    M2C_FIELD(arg0, s16 *, 0x46) = 7;
    goto block_37;
block_33:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x54) > 0) {
        goto block_37;
    }
    M2C_FIELD(arg0, s16 *, 0x46) = 7;
    goto block_37;
block_35:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x54) > 0) {
        goto block_37;
    }
    M2C_FIELD(arg0, s16 *, 0x46) = 7;
block_37:
    var_r29 = arg0;
    var_r28 = arg0;
    var_r27 = 0;
loop_38:
    if ((s16) M2C_FIELD(var_r29, s16 *, 0x40) != 1) {
        goto block_46;
    }
    temp_r3_2 = M2C_FIELD(var_r28, void **, 0x38);
    if (temp_r3_2 == NULL) {
        goto block_46;
    }
    temp_r0_5 = M2C_FIELD(temp_r3_2, s16 *, 0x3E);
    if (temp_r0_5 != 5) {
        goto block_43;
    }
    if ((s32) M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) == 0) {
        goto block_43;
    }
    M2C_FIELD(temp_r3_2, s16 *, 0x3E) = 6;
    fn_8018DC98((u32) M2C_FIELD(temp_r3_2, s16 *, 0x38));
    goto block_46;
block_43:
    if (temp_r0_5 != 6) {
        goto block_46;
    }
    if ((s32) M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) != 0) {
        goto block_46;
    }
    M2C_FIELD(temp_r3_2, s16 *, 0x3E) = 5;
    fn_8018DC98((u32) M2C_FIELD(temp_r3_2, s16 *, 0x38));
block_46:
    var_r27 += 1;
    var_r28 += 4;
    var_r29 += 2;
    if (var_r27 < 2) {
        goto loop_38;
    }
    M2C_FIELD(arg0, s32 *, 0x54) = (s32) (M2C_FIELD(arg0, s32 *, 0x54) - lbl_80385B04);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x54) >= 0) {
        goto block_49;
    }
    M2C_FIELD(arg0, s32 *, 0x54) = 0;
block_49:
    if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 0x100)) {
        goto block_51;
    }
    M2C_FIELD(arg0, s32 *, 0x54) = 0x50000;
block_51:
    M2C_FIELD(arg0, s16 *, 0x48) = 0;
    return lbl_80385B04;
}
