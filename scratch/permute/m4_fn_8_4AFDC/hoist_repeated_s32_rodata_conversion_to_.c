#include "types.h"

extern M2C_UNK memcpy();                /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern M2C_UNK *lbl_8_bss_18;
__declspec(section ".data") extern u32 lbl_8_bss_1C;
__declspec(section ".data") extern u32 lbl_8_bss_20;
__declspec(section ".data") extern u8 lbl_8_bss_24[];
extern M2C_UNK *lbl_8_bss_28;
extern M2C_UNK *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern s32 lbl_8_bss_34;
__declspec(section ".data") extern u8 lbl_8_data_2632;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_284;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_2A0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_2D0;

void fn_8_4AFDC(void * __restrict arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    void *self = arg0;
    M2C_UNK **temp_r4;
    M2C_UNK *temp_r4_2;
    M2C_UNK *var_r4;
    M2C_UNK *var_r6;
    M2C_UNK *var_r8;
    s32 temp_r31;
    s32 temp_r5;
    s32 temp_r7;
    s32 temp_r7_2;
    s32 var_r3;
    s32 var_r7;
    u32 temp_r0;
    u32 temp_r11;
    u32 temp_r6;
    u32 temp_r7_3;

    var_r3 = 0;
    M2C_FIELD(self, M2C_UNK **, 8) = NULL;
    M2C_FIELD(self, s32 *, 0) = 0;
    M2C_FIELD(self, s32 *, 4) = 0;
    if (arg1 == arg2) {
        goto block_40;
    }
    temp_r31 = arg2 - arg1;
    M2C_FIELD(self, s32 *, 4) = (s32) ((temp_r31 + 3) - (temp_r31 & 3));
    temp_r5 = M2C_FIELD(self, s32 *, 4) + 1;
    if (temp_r5 != 0) {
        goto block_3;
    }
    fn_801F75F0((u32) &lbl_8_rodata_284, farg0, farg1, farg2, farg3, farg4, farg5, farg6, farg7);
    var_r6 = NULL;
    goto block_39;
block_3:
    temp_r0 = (u32) (temp_r5 - 1) >> lbl_8_bss_30;
    if (temp_r0 != 0) {
        goto block_5;
    }
    goto block_7;
block_5:
    var_r3 = 0x1F - CLZ(temp_r0);
    if (var_r3 < a = (s32) lbl_8_bss_34;   /* once, before the first call that uses it */) {
        goto block_7;
    }
    var_r3 = -1;
block_7:
    if (var_r3 == -1) {
        goto block_13;
    }
    temp_r7 = var_r3 * 4;
    var_r4 = (int *) (M2C_FIELD(lbl_8_bss_24 + temp_r7, M2C_UNK *, 0));
    if (var_r4 == NULL) {
        goto block_13;
    }
    if ((u32) var_r4 < (u32) (unsigned int) lbl_8_bss_10) {
        goto block_11;
    }
    if ((u32) var_r4 < (u32) (lbl_8_bss_10 + (unsigned int) lbl_8_bss_14)) {
        goto block_12;
    }
block_11:
    fn_801F75F0((u32) &lbl_8_rodata_2A0, farg0, farg1, farg2, farg3, farg4, farg5, farg6, farg7);
    var_r6 = NULL;
    goto block_39;
block_12:
    *(lbl_8_bss_24 + temp_r7) = M2C_FIELD(var_r4, M2C_UNK *, 0);
    goto block_33;
block_13:
  var_r7 = 1 << (lbl_8_bss_30 + (var_r3 + 1));
   var_r4 = lbl_8_bss_18;
    if (var_r3 != -1) {
        goto block_15;
    }
    var_r7 = (temp_r5 + 0xF) & 0xFFFFFFF0;
block_15:
    temp_r11 = var_r7 + 0x10;
    if (temp_r11 <= (u32) lbl_8_bss_1C) {
        goto block_31;
    }
    var_r8 = lbl_8_bss_28;
    goto loop_28;
block_17:
  temp_r6 = (((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10) - temp_r11;
     temp_r7_2 = M2C_FIELD(var_r8, s32 *, 8);
    if (temp_r6 != 0U) {
        goto block_25;
    }
    temp_r4 = M2C_FIELD(var_r8, M2C_UNK ***, 4);
    if (temp_r4 == NULL) {
        goto block_20;
    }
    *temp_r4 = M2C_FIELD(var_r8, M2C_UNK **, 0);
block_20:
    temp_r4_2 = M2C_FIELD(var_r8, M2C_UNK **, 0);
    if (temp_r4_2 == NULL) {
        goto block_22;
    }
    M2C_FIELD(temp_r4_2, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(var_r8, M2C_UNK ***, 4);
block_22:
    if ((M2C_UNK *) lbl_8_bss_28 != var_r8) {
        goto block_24;
    }
    lbl_8_bss_28 = M2C_FIELD(var_r8, M2C_UNK **, 0);
block_24:
    var_r4 = var_r8;
    goto block_29;
block_25:
    if (temp_r6 <= 0x10U) {
        goto block_27;
    }
    var_r4 = var_r8 + temp_r6;
    M2C_FIELD(var_r8, s32 *, 8) = (s32) (temp_r7_2 - temp_r11);
    goto block_29;
block_27:
    var_r8 = M2C_FIELD(var_r8, M2C_UNK **, 0);
loop_28:
    if (var_r8 != NULL) {
        goto block_17;
    }
block_29:
    if (var_r8 != NULL) {
        goto block_33;
    }
    fn_801F75F0((u32) &lbl_8_rodata_2D0, farg0, farg1, farg2, farg3, farg4, farg5, farg6, farg7);
    var_r6 = NULL;
    goto block_39;
block_31:
    temp_r7_3 = lbl_8_bss_1C - temp_r11;
    lbl_8_bss_1C = temp_r7_3;
    lbl_8_bss_18 += temp_r11;
    if (temp_r7_3 >= (u32) lbl_8_bss_20) {
        goto block_33;
    }
    lbl_8_bss_20 = temp_r7_3;
block_33:
    if (var_r3 != -1) {
        goto block_35;
    }
    M2C_FIELD(var_r4, s32 *, 8) = temp_r5;
    goto block_36;
block_35:
    M2C_FIELD(var_r4, s32 *, 8) = var_r3;
block_36:
    M2C_FIELD(var_r4, s32 *, 4) = 0;
    if ((M2C_UNK *) lbl_8_bss_2C == NULL) {
        goto block_38;
    }
    M2C_FIELD(lbl_8_bss_2C, M2C_UNK **, 4) = var_r4;
block_38:
    var_r6 = var_r4 + 0x10;
    M2C_FIELD(var_r4, M2C_UNK **, 0) = lbl_8_bss_2C;
    lbl_8_bss_2C = var_r4;
    M2C_FIELD(var_r4, s32 *, 0xC) = 0;
block_39:
    M2C_FIELD(self, M2C_UNK **, 8) = var_r6;
    memcpy(M2C_FIELD(self, M2C_UNK **, 8), arg1, temp_r31);
    M2C_FIELD(self, s32 *, 0) = temp_r31;
    *(M2C_FIELD(self, M2C_UNK **, 8) + temp_r31) = lbl_8_data_2632;
block_40:
    return;
}
