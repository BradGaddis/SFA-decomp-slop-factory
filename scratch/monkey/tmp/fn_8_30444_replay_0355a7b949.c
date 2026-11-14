#include "types.h"

extern f32 fn_8_3B174();                       /* extern */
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
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_65C;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_6C0;

s32 fn_8_30444(u8 *arg0, s32 arg1, s32 arg3) {
    M2C_UNK *sp10;
    void **spC;
    void *sp8;
    M2C_UNK **temp_r4;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r3;
    M2C_UNK *temp_r4_2;
    f32 temp_f1;
    f32 temp_f1_2;
    s32 temp_r5;
    s32 temp_r6;
    s32 var_r6;
    u32 temp_r7;

    temp_f1 = fn_8_3B174(&sp8, arg0 + 0x18);
    if ((u32) sp8 == (u32) (arg0 + 0x1C)) {
        goto block_36;
    }
    if ((s32) M2C_FIELD(M2C_FIELD(sp8, void **, 0x1C), s32 *, 4) != 1) {
        goto block_36;
    }
    M2C_FIELD(arg0, s32 *, 0x2C) = arg1;
    M2C_FIELD(arg0, s32 *, 0x30) = 1;
    M2C_FIELD(arg0, s32 *, 0x34) = arg3;
    temp_r6 = M2C_FIELD(arg0, s32 *, 0x30);
    temp_r5 = M2C_FIELD(M2C_FIELD(sp8, void **, 0x1C), s32 *, 8);
    if (temp_r5 >= 0) {
        goto block_5;
    }
    if (temp_r6 >= (s32) -temp_r5) {
        goto block_7;
    }
    fn_801F75F0((u32) &lbl_8_rodata_65C, temp_f1);
    goto block_7;
block_5:
    if (temp_r5 == temp_r6) {
        goto block_7;
    }
    fn_801F75F0((u32) &lbl_8_rodata_6C0, temp_f1);
block_7:
    temp_f1_2 = M2C_FIELD(M2C_FIELD(arg0, void **, 0), f32 (**)(void ***, void *, M2C_UNK, void *), 0xB0)(&spC, arg0, 1, M2C_FIELD(sp8, void **, 0x1C));
    if (sp10 == NULL) {
        goto block_35;
    }
    temp_r0 = (int *) (*sp10 - 1);
    *sp10 = (int) temp_r0;
    if (temp_r0 != NULL) {
        goto block_34;
    }
    if (sp10 == NULL) {
        goto block_32;
    }
    temp_r3 = sp10 - 0x10;
    if (!((s32) temp_r3 & 0xF)) {
        goto block_12;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1_2);
    goto block_32;
block_12:
    if ((s32) M2C_FIELD(temp_r3, s32 *, 0xC) == 0) {
        goto block_14;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1_2);
    goto block_32;
block_14:
    if ((u32) sp10 < (u32) (unsigned int) lbl_8_bss_10) {
        goto block_16;
    }
    if ((u32) sp10 < (u32) (lbl_8_bss_10 + (unsigned int) lbl_8_bss_14)) {
        goto block_17;
    }
block_16:
    fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1_2);
    goto block_32;
block_17:
    temp_r4 = M2C_FIELD(temp_r3, M2C_UNK ***, 4);
    if (temp_r4 == NULL) {
        goto block_19;
    }
    *temp_r4 = M2C_FIELD(temp_r3, M2C_UNK **, 0);
block_19:
    temp_r4_2 = M2C_FIELD(temp_r3, M2C_UNK **, 0);
    if (temp_r4_2 == NULL) {
        goto block_21;
    }
    M2C_FIELD(temp_r4_2, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3, M2C_UNK ***, 4);
block_21:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3) {
        goto block_23;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3, M2C_UNK **, 0);
block_23:
    temp_r7 = M2C_FIELD(temp_r3, u32 *, 8);
    var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_25;
    }
    var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
block_25:
    if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3 + var_r6)) {
        goto block_27;
    }
    lbl_8_bss_18 = temp_r3;
    lbl_8_bss_1C += var_r6;
    goto block_32;
block_27:
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_31;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_30;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3;
block_30:
    M2C_FIELD(temp_r3, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3, M2C_UNK **, 0) = lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3;
    goto block_32;
block_31:
    M2C_FIELD(temp_r3, M2C_UNK **, 0) = (int *) (M2C_FIELD(lbl_8_bss_24 + (temp_r7 * 4), M2C_UNK *, 0));
    *(lbl_8_bss_24 + (M2C_FIELD((u32) temp_r3, u32 *, 8) * 4)) = (unsigned char) (temp_r3);
block_32:
    if (spC == NULL) {
        goto block_34;
    }
    M2C_FIELD(*spC, M2C_UNK (**)(M2C_UNK), 8)(1);
block_34:
    sp10 = NULL;
    spC = NULL;
block_35:
    return 1;
block_36:
    return 0;
}
