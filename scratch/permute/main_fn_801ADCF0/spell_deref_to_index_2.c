#include "types.h"

void *fn_801AE134();                                /* extern */
void *fn_801AF2DC(s32, M2C_UNK, M2C_UNK, M2C_UNK);  /* extern */
extern M2C_UNK memset();            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80219D10;
__declspec(section ".data") extern M2C_UNK lbl_803657A0;

u32 fn_801ADCF0(u32 arg0, u32 arg1) {
    s32 *var_r30;
    s32 temp_r3;
    s32 var_ctr;
    void *temp_r28;
    void *temp_r28_2;
    void *temp_r3_2;
    void *temp_r3_3;

    var_r30 = (int *) ((u8 *)&lbl_803657A0 + 0x18);
    var_ctr = M2C_FIELD(&lbl_803657A0, s32 *, 4);
    if ((s32) M2C_FIELD(&lbl_803657A0, s32 *, 4) <= 0) {
        goto block_4;
    }
loop_1:
    if ((s32) var_r30[0] != 0) {
        goto block_3;
    }
    goto block_5;
block_3:
    var_r30 += 0x78;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_1;
    }
block_4:
    var_r30 = NULL;
block_5:
    if (var_r30 != NULL) {
        goto block_7;
    }
    return (u32) var_r30;
block_7:
    if ((s32) ((s32) arg1 >= 0x301F) == 1) {
        goto block_11;
    }
    M2C_FIELD(&lbl_803657A0, s32 *, 0x10) = (s32) (M2C_FIELD(&lbl_803657A0, s32 *, 0x10) + 1);
    if (((M2C_UNK (*)(s32, void *)) M2C_FIELD(&lbl_803657A0, M2C_UNK (**)(s32, void *), 8)) == NULL) {
        goto block_10;
    }
    M2C_FIELD(&lbl_803657A0, M2C_UNK (**)(s32, void *), 8)(M2C_FIELD(&lbl_803657A0, s32 *, 0xC), (u8 *)&lbl_80219D10 + 0x34);
block_10:
    return 0U;
block_11:
    memset(var_r30, 0, 0x78);
    M2C_FIELD(var_r30, s32 *, 4) = 0;
    M2C_FIELD(var_r30, s32 *, 8) = 0x11;
    M2C_FIELD(var_r30, s32 *, 0xC) = 0;
    M2C_FIELD(var_r30, s32 *, 0x10) = 0;
    M2C_FIELD(var_r30, s32 *, 0x2C) = 1;
    M2C_FIELD(var_r30, s32 *, 0x30) = 0;
    M2C_FIELD(var_r30, s32 *, 0x3C) = 0;
    M2C_FIELD(var_r30, s32 *, 0x40) = (s32) ((arg0 + 0x1F) & 0xFFFFFFE0);
    M2C_FIELD(var_r30, s32 *, 0x44) = (s32) (M2C_FIELD(var_r30, s32 *, 0x40) + 0x400);
    M2C_FIELD(var_r30, s32 *, 0x48) = (s32) (M2C_FIELD(var_r30, s32 *, 0x44) + 0x400);
    temp_r3 = M2C_FIELD(var_r30, s32 *, 0x48) + 0x400;
    M2C_FIELD(var_r30, s32 *, 0x4C) = temp_r3;
    M2C_FIELD(var_r30, u32 *, 0x58) = arg0;
    M2C_FIELD(var_r30, u32 *, 0x5C) = arg1;
    M2C_FIELD(var_r30, s32 *, 0x68) = -1;
    M2C_FIELD(var_r30, s32 *, 0x74) = 0;
    M2C_FIELD(var_r30, s32 *, 0) = 1;
    temp_r3_2 = fn_801AF2DC(temp_r3, 1, 0x11, 0);
    if (temp_r3_2 != NULL) {
        goto block_17;
    }
    M2C_FIELD(&lbl_803657A0, s32 *, 0x10) = (s32) (M2C_FIELD(&lbl_803657A0, s32 *, 0x10) + 1);
    if (((M2C_UNK (*)(s32, void *)) M2C_FIELD(&lbl_803657A0, M2C_UNK (**)(s32, void *), 8)) == NULL) {
        goto block_14;
    }
    M2C_FIELD(&lbl_803657A0, M2C_UNK (**)(s32, void *), 8)(M2C_FIELD(&lbl_803657A0, s32 *, 0xC), (u8 *)&lbl_80219D10 + 0x60);
block_14:
    if (var_r30 == NULL) {
        goto block_16;
    }
    temp_r28 = M2C_FIELD(var_r30, void **, 0x34);
    M2C_FIELD(var_r30, s32 *, 0) = 0;
    fn_801AF2B8(M2C_FIELD(var_r30, void **, 0x28));
    fn_801AE110(temp_r28);
    M2C_FIELD(&lbl_803657A0, s32 *, 0) = (s32) (M2C_FIELD(&lbl_803657A0, s32 *, 0) - 1);
block_16:
    return 0U;
block_17:
    M2C_FIELD(var_r30, void **, 0x28) = temp_r3_2;
    temp_r3_3 = fn_801AE134();
    if (temp_r3_3 != NULL) {
        goto block_23;
    }
    M2C_FIELD(&lbl_803657A0, s32 *, 0x10) = (s32) (M2C_FIELD(&lbl_803657A0, s32 *, 0x10) + 1);
    if (((M2C_UNK (*)(s32, void *)) M2C_FIELD(&lbl_803657A0, M2C_UNK (**)(s32, void *), 8)) == NULL) {
        goto block_20;
    }
    M2C_FIELD(&lbl_803657A0, M2C_UNK (**)(s32, void *), 8)(M2C_FIELD(&lbl_803657A0, s32 *, 0xC), (u8 *)&lbl_80219D10 + 0x80);
block_20:
    if (var_r30 == NULL) {
        goto block_22;
    }
    temp_r28_2 = M2C_FIELD(var_r30, void **, 0x34);
    M2C_FIELD(var_r30, s32 *, 0) = 0;
    fn_801AF2B8(M2C_FIELD(var_r30, void **, 0x28));
    fn_801AE110(temp_r28_2);
    M2C_FIELD(&lbl_803657A0, s32 *, 0) = (s32) (M2C_FIELD(&lbl_803657A0, s32 *, 0) - 1);
block_22:
    return 0U;
block_23:
    M2C_FIELD(var_r30, void **, 0x34) = temp_r3_3;
    M2C_FIELD(&lbl_803657A0, s32 *, 0) = (s32) (M2C_FIELD(&lbl_803657A0, s32 *, 0) + 1);
    return (u32) var_r30;
}
