#include "types.h"

extern f32 fn_8_2DA58();          /* extern */
void *fn_8_3A884(void **, void *);                  /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern M2C_UNK *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern s32 lbl_8_bss_24;
extern M2C_UNK *lbl_8_bss_28;
extern M2C_UNK *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1030;
__declspec(section ".data") extern M2C_UNK lbl_8_data_FF0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

s32 fn_8_2F4A8(void **arg0, void *arg1, void *arg2) {
    M2C_UNK *spC;
    void **sp8;
    M2C_UNK **temp_r4;
    M2C_UNK **temp_r4_4;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r0_2;
    M2C_UNK *temp_r3;
    M2C_UNK *temp_r3_3;
    M2C_UNK *temp_r4_2;
    M2C_UNK *temp_r4_3;
    M2C_UNK *temp_r4_5;
    M2C_UNK *temp_r4_6;
    M2C_UNK *temp_r5;
    M2C_UNK *temp_r5_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_ret;
    s32 temp_r0_3;
    s32 temp_r4_7;
    s32 var_r6;
    s32 var_r6_2;
    u32 temp_r7;
    u32 temp_r7_2;
    u32 var_r4;
    u8 var_r0;
    void **temp_r3_4;
    void **temp_r3_5;
    void **temp_r3_7;
    void *temp_r28;
    u8 *temp_r3_2;
    void *temp_r3_6;
    void *temp_ret_2;

    temp_r5 = M2C_FIELD(arg2, M2C_UNK **, 4);
    spC = temp_r5;
    sp8 = M2C_FIELD(arg2, void ***, 0);
    if (temp_r5 == NULL) {
        goto block_2;
    }
    *temp_r5 += 1;
block_2:
    temp_ret = fn_8_2DA58(arg0, arg1, &sp8);
    temp_f1 = temp_ret;
    if (spC == NULL) {
        goto block_30;
    }
    temp_r0 = *spC - 1;
    *spC = temp_r0;
    if (temp_r0 != NULL) {
        goto block_29;
    }
    if (spC == NULL) {
        goto block_27;
    }
    temp_r3 = spC - 0x10;
    if (!((s32) temp_r3 & 0xF)) {
        goto block_7;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_27;
block_7:
    if ((s32) M2C_FIELD(temp_r3, s32 *, 0xC) == 0) {
        goto block_9;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_27;
block_9:
    if (spC < (u32) lbl_8_bss_10) {
        goto block_11;
    }
    if (spC < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_12;
    }
block_11:
    fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_27;
block_12:
    temp_r4 = M2C_FIELD(temp_r3, M2C_UNK ***, 4);
    if (temp_r4 == NULL) {
        goto block_14;
    }
    *temp_r4 = M2C_FIELD(temp_r3, M2C_UNK **, 0);
block_14:
    temp_r4_2 = M2C_FIELD(temp_r3, M2C_UNK **, 0);
    if (temp_r4_2 == NULL) {
        goto block_16;
    }
    M2C_FIELD(temp_r4_2, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3, M2C_UNK ***, 4);
block_16:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3) {
        goto block_18;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3, M2C_UNK **, 0);
block_18:
    temp_r7 = M2C_FIELD(temp_r3, u32 *, 8);
    var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_20;
    }
    var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
block_20:
    if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3 + var_r6)) {
        goto block_22;
    }
    lbl_8_bss_18 = temp_r3;
    lbl_8_bss_1C += var_r6;
    goto block_27;
block_22:
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_26;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_25;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3;
block_25:
    M2C_FIELD(temp_r3, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3, M2C_UNK **, 0) = lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3;
    goto block_27;
block_26:
    M2C_FIELD(temp_r3, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3, u32 *, 8) * 4)) = temp_r3;
block_27:
    if (sp8 == NULL) {
        goto block_29;
    }
    M2C_FIELD(*sp8, M2C_UNK (**)(M2C_UNK), 8)(1);
block_29:
    spC = NULL;
    sp8 = NULL;
block_30:
    if ((*( u8 *)(void *)&(temp_ret)) == 0) {
        goto block_32;
    }
    return 1;
block_32:
    temp_ret_2 = fn_8_3A884(arg0 + 8, arg1);
    temp_f1_2 = (*( f32 *)(void *)&(temp_ret_2));
    temp_r3_2 = temp_ret_2;
    temp_r28 = temp_r3_2 + 0x10;
    if (temp_r28 == arg2) {
        goto block_63;
    }
    temp_r4_3 = M2C_FIELD(temp_r28, M2C_UNK **, 4);
    if (temp_r4_3 == NULL) {
        goto block_61;
    }
    temp_r0_2 = *temp_r4_3 - 1;
    *temp_r4_3 = temp_r0_2;
    if (temp_r0_2 != NULL) {
        goto block_60;
    }
    temp_r5_2 = M2C_FIELD(temp_r28, M2C_UNK **, 4);
    if (temp_r5_2 == NULL) {
        goto block_58;
    }
    temp_r3_3 = temp_r5_2 - 0x10;
    if (!((s32) temp_r3_3 & 0xF)) {
        goto block_38;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_58;
block_38:
    if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0xC) == 0) {
        goto block_40;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_58;
block_40:
    if (temp_r5_2 < (u32) lbl_8_bss_10) {
        goto block_42;
    }
    if (temp_r5_2 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_43;
    }
block_42:
    fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_58;
block_43:
    temp_r4_4 = M2C_FIELD(temp_r3_3, M2C_UNK ***, 4);
    if (temp_r4_4 == NULL) {
        goto block_45;
    }
    *temp_r4_4 = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
block_45:
    temp_r4_5 = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
    if (temp_r4_5 == NULL) {
        goto block_47;
    }
    M2C_FIELD(temp_r4_5, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_3, M2C_UNK ***, 4);
block_47:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_3) {
        goto block_49;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
block_49:
    temp_r7_2 = M2C_FIELD(temp_r3_3, u32 *, 8);
    var_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_51;
    }
    var_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
block_51:
    if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3_3 + var_r6_2)) {
        goto block_53;
    }
    lbl_8_bss_18 = temp_r3_3;
    lbl_8_bss_1C += var_r6_2;
    goto block_58;
block_53:
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_57;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_56;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_3;
block_56:
    M2C_FIELD(temp_r3_3, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3_3;
    goto block_58;
block_57:
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_2 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_3, u32 *, 8) * 4)) = temp_r3_3;
block_58:
    temp_r3_4 = M2C_FIELD(temp_r3_2, void ***, 0x10);
    if (temp_r3_4 == NULL) {
        goto block_60;
    }
    M2C_FIELD(*temp_r3_4, M2C_UNK (**)(M2C_UNK), 8)(1);
block_60:
    M2C_FIELD(temp_r28, M2C_UNK **, 4) = NULL;
    M2C_FIELD(temp_r3_2, void ***, 0x10) = NULL;
block_61:
    M2C_FIELD(temp_r3_2, void ***, 0x10) = (void **) M2C_FIELD(arg2, void ***, 0);
    M2C_FIELD(temp_r28, M2C_UNK **, 4) = (M2C_UNK *) M2C_FIELD(arg2, M2C_UNK **, 4);
    temp_r4_6 = M2C_FIELD(temp_r28, M2C_UNK **, 4);
    if (temp_r4_6 == NULL) {
        goto block_63;
    }
    *temp_r4_6 += 1;
block_63:
    temp_r3_5 = M2C_FIELD(arg2, void ***, 0);
    temp_r3_6 = M2C_FIELD(*temp_r3_5, void *(**)(void **), 0x2C)(temp_r3_5);
    if (temp_r3_6 == NULL) {
        goto block_78;
    }
    temp_r4_7 = M2C_FIELD(temp_r3_6, s32 *, 0x98);
    if (temp_r4_7 == -1) {
        goto block_67;
    }
    temp_r0_3 = M2C_FIELD(arg1, s32 *, 4);
    if (temp_r0_3 == -1) {
        goto block_67;
    }
    var_r0 = temp_r4_7 == temp_r0_3;
    goto block_74;
block_67:
    if (temp_r4_7 == -1) {
        goto block_70;
    }
    if ((s32) M2C_FIELD(arg1, s32 *, 4) != -1) {
        goto block_70;
    }
    var_r0 = 0;
    goto block_74;
block_70:
    if (temp_r4_7 != -1) {
        goto block_73;
    }
    if ((s32) M2C_FIELD(arg1, s32 *, 4) == -1) {
        goto block_73;
    }
    var_r0 = 0;
    goto block_74;
block_73:
    var_r0 = M2C_FIELD(temp_r3_6, s32 *, 0xA0) == M2C_FIELD(arg1, s32 *, 0xC);
block_74:
    if (var_r0 == 0) {
        goto block_78;
    }
    var_r4 = fn_801EF850((u32) M2C_FIELD(arg2, void ***, 0), 0U, (u32) &lbl_8_data_1030, (u32) &lbl_8_data_FF0, 0U);
    if (var_r4 != 0) {
        goto block_77;
    }
    temp_r3_7 = M2C_FIELD(arg2, void ***, 0);
    var_r4 = M2C_FIELD(*temp_r3_7, u32 (**)(void **), 0x30)(temp_r3_7);
block_77:
    M2C_FIELD(*arg0, M2C_UNK (**)(void **, u32), 0x34)(arg0, var_r4);
block_78:
    return 1;
}