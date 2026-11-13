#include "types.h"

extern s32 fn_11_33EB8();                      /* extern */
extern M2C_UNK fn_11_34440();
extern M2C_UNK fn_11_35BA4();                /* extern */
extern s32 fn_11_35C78();             /* extern */
extern M2C_UNK lbl_802A2B60;
extern u32 lbl_80386450;

s32 fn_11_3BD3C(u32 arg0, u8 *arg1) {
    s16 temp_r0;
    s32 temp_cr0_eq;
    s32 temp_cr0_eq_2;
    s32 var_r26;
    s32 var_r27;
    s32 var_r28;
    s32 var_r3;
    u8 temp_r4;
    void *temp_r3;
    u8 *var_r29;

    if ((u32) lbl_80386450 != 0U) {
        goto block_2;
    }
    return 1;
block_2:
    temp_cr0_eq = arg1 == NULL;
    if (temp_cr0_eq == 0) {
        goto block_4;
    }
    return 1;
block_4:
    if (temp_cr0_eq == 0) {
        goto block_6;
    }
    var_r3 = 1;
    goto block_9;
block_6:
    if (!(M2C_FIELD(fn_11_34440(M2C_FIELD(arg1, u8 *, 0xE), M2C_FIELD(arg1, s16 *, 0xA)), u8 *, 6) & 1)) {
        goto block_8;
    }
    var_r3 = -1;
    M2C_FIELD(arg1, u8 *, 1) = (u8) (M2C_FIELD(arg1, u8 *, 1) | 1);
    goto block_9;
block_8:
    var_r3 = 1;
block_9:
    if (var_r3 >= 0) {
        goto block_11;
    }
    return -1;
block_11:
    temp_r4 = M2C_FIELD(arg1, u8 *, 0xF);
    if ((s8) temp_r4 == 0) {
        goto block_14;
    }
    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) < (s8) temp_r4) {
        goto block_14;
    }
    return -1;
block_14:
    if (arg0 != 0U) {
        goto block_16;
    }
    return 1;
block_16:
    var_r29 = arg1 + 0x20;
    if ((s16) M2C_FIELD(arg1, s16 *, 2) != 0) {
        goto block_18;
    }
    return 1;
block_18:
    var_r28 = 0;
    goto loop_38;
block_19:
    if ((s16) M2C_FIELD(var_r29, s16 *, 0) != 0x40) {
        goto block_37;
    }
    temp_r0 = M2C_FIELD(var_r29, s16 *, 2);
    if (temp_r0 == 1) {
        goto block_26;
    }
    if (temp_r0 >= 1) {
        goto block_37;
    }
    if (temp_r0 >= 0) {
        goto block_24;
    }
    goto block_37;
block_24:
    if (fn_11_35C78(arg0, (s8) M2C_FIELD(var_r29, u8 *, 7), M2C_FIELD(var_r29, s16 *, 0x18), M2C_FIELD(var_r29, s32 *, 8), (s8) M2C_FIELD(var_r29, u8 *, 0xC)) != 1) {
        goto block_37;
    }
    fn_11_35BA4(var_r29, arg1);
    M2C_FIELD(arg1, u8 *, 1) = (u8) (M2C_FIELD(arg1, u8 *, 1) | 1);
    return -1;
block_26:
    var_r26 = 0;
    var_r27 = 0;
loop_27:
    if (fn_11_33EB8(M2C_FIELD(arg1, u8 *, 0xE), M2C_FIELD(var_r29, s32 *, 0x14), var_r27) < 0) {
        goto block_34;
    }
    temp_r3 = (void *) (fn_11_34440(M2C_FIELD(arg1, u8 *, 0xE)));
    temp_cr0_eq_2 = (M2C_FIELD(temp_r3, u8 *, 4) & 4) == 0;
    if (temp_cr0_eq_2 == 0) {
        goto block_30;
    }
    return 1;
block_30:
    if (temp_cr0_eq_2 != 0) {
        goto block_33;
    }
    if ((M2C_FIELD(temp_r3, s16 *, 0) + (s8) M2C_FIELD(temp_r3, u8 *, 0xA)) != 0) {
        goto block_33;
    }
    var_r26 += 1;
block_33:
    var_r27 += 1;
    goto loop_27;
block_34:
    if (var_r27 == 0) {
        goto block_37;
    }
    if (var_r27 != var_r26) {
        goto block_37;
    }
    fn_11_35BA4(var_r29, arg1);
    return -1;
block_37:
    var_r28 += 1;
    var_r29 += 0x20;
loop_38:
    if (var_r28 < (s16) M2C_FIELD(arg1, s16 *, 2)) {
        goto block_19;
    }
    return 1;
}
