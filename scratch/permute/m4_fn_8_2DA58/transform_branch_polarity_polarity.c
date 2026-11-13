#include "types.h"

__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern M2C_UNK *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern u8 lbl_8_bss_24[];
extern M2C_UNK *lbl_8_bss_28;
extern M2C_UNK *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

s32 fn_8_2DA58(void *arg0, s32 arg1, void *arg2) {
    M2C_UNK *spC;
    void **sp8;
    M2C_UNK **temp_r4_2;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r3_2;
    M2C_UNK *temp_r4;
    M2C_UNK *temp_r4_3;
    f32 temp_f1;
    f32 temp_ret;
    s32 var_r6;
    u32 temp_r7;
    void **temp_r3;

    if ((void **) M2C_FIELD(arg0, void ***, 4) == NULL) {
        goto block_33;
    }
    temp_r4 = M2C_FIELD(arg2, M2C_UNK **, 4);
    spC = temp_r4;
    sp8 = M2C_FIELD(arg2, void ***, 0);
    if (!(temp_r4 == NULL)) {
        return 1;
    }
        goto block_3;
        }
        *temp_r4 += 1;
        block_3:
        temp_r3 = M2C_FIELD(arg0, void ***, 4);
        temp_ret = M2C_FIELD(*temp_r3, f32 (**)(void **, void *, s32, void ***), 0xB8)(temp_r3, arg0, arg1, &sp8);
        *((s32 *) &temp_f1) = temp_ret;
        if (spC == NULL) {
        goto block_31;
        }
        temp_r0 = (int *) (*spC - 1);
        *spC = (int) temp_r0;
        if (temp_r0 != NULL) {
        goto block_30;
        }
        if (spC == NULL) {
        goto block_28;
        }
        temp_r3_2 = spC - 0x10;
        if (!((s32) temp_r3_2 & 0xF)) {
        goto block_8;
        }
        fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1);
        goto block_28;
        block_8:
        if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xC) == 0) {
        goto block_10;
        }
        fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1);
        goto block_28;
        block_10:
        if ((u32) spC < (u32) (unsigned int) lbl_8_bss_10) {
        goto block_12;
        }
        if ((u32) spC < (u32) (lbl_8_bss_10 + (unsigned int) lbl_8_bss_14)) {
        goto block_13;
        }
        block_12:
        fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1);
        goto block_28;
        block_13:
        temp_r4_2 = M2C_FIELD(temp_r3_2, M2C_UNK ***, 4);
        if (temp_r4_2 == NULL) {
        goto block_15;
        }
        *temp_r4_2 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
        block_15:
        temp_r4_3 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
        if (temp_r4_3 == NULL) {
        goto block_17;
        }
        M2C_FIELD(temp_r4_3, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_2, M2C_UNK ***, 4);
        block_17:
        if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_2) {
        goto block_19;
        }
        lbl_8_bss_2C = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
        block_19:
        temp_r7 = M2C_FIELD(temp_r3_2, u32 *, 8);
        var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
        if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_21;
        }
        var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
        block_21:
        if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3_2 + var_r6)) {
        goto block_23;
        }
        lbl_8_bss_18 = temp_r3_2;
        lbl_8_bss_1C += var_r6;
        goto block_28;
        block_23:
        if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_27;
        }
        if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_26;
        }
        M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_2;
        block_26:
        M2C_FIELD(temp_r3_2, M2C_UNK ***, 4) = NULL;
        M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = lbl_8_bss_28;
        lbl_8_bss_28 = temp_r3_2;
        goto block_28;
        block_27:
        M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = (int *) (M2C_FIELD(lbl_8_bss_24 + (temp_r7 * 4), M2C_UNK *, 0));
        *(lbl_8_bss_24 + (M2C_FIELD((u32) temp_r3_2, u32 *, 8) * 4)) = (unsigned char) (temp_r3_2);
        block_28:
        if (sp8 == NULL) {
        goto block_30;
        }
        M2C_FIELD(*sp8, M2C_UNK (**)(M2C_UNK), 8)(1);
        block_30:
        spC = NULL;
        sp8 = NULL;
        block_31:
        if ((*( u8 *)(void *)&(temp_ret)) == 0) {
        goto block_33;
block_33:
    return 0;
}
