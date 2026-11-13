#include "types.h"

extern f32 fn_8_4C4E4();                     /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern M2C_UNK *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern s32 lbl_8_bss_24;
extern M2C_UNK *lbl_8_bss_28;
extern M2C_UNK *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

void fn_8_42C08(void *arg0, M2C_UNK **arg1) {
    M2C_UNK **temp_r4;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r3;
    M2C_UNK *temp_r3_3;
    M2C_UNK *temp_r4_2;
    M2C_UNK *temp_r5;
    M2C_UNK *var_r3;
    f32 temp_f1;
    s32 temp_r3_2;
    s32 var_r6;
    u32 temp_r7;

    temp_r3 = *arg1;
    if (temp_r3 != (M2C_UNK *) M2C_FIELD(arg0, M2C_UNK **, 0xC)) {
        goto block_11;
    }
    var_r3 = M2C_FIELD(temp_r3, M2C_UNK **, 4);
    if (var_r3 == NULL) {
        goto loop_8;
    }
    goto loop_4;
block_3:
    var_r3 = temp_r0;
loop_4:
    temp_r0 = *var_r3;
    if (temp_r0 != NULL) {
        goto block_3;
    }
    *arg1 = var_r3;
    goto block_10;
block_7:
    *arg1 = (M2C_UNK *) temp_r3_2;
loop_8:
    temp_r5 = *arg1;
    temp_r3_2 = M2C_FIELD(temp_r5, s32 *, 8) & 0xFFFFFFFE;
    if (temp_r5 != (u32) *temp_r3_2) {
        goto block_7;
    }
    *arg1 = (M2C_UNK *) temp_r3_2;
block_10:
    M2C_FIELD(arg0, M2C_UNK **, 0xC) = (M2C_UNK *) *arg1;
block_11:
    temp_f1 = fn_8_4C4E4(temp_r3, M2C_FIELD(arg0, s32 *, 4));
    if (temp_r3 == NULL) {
        goto block_34;
    }
    temp_r3_3 = temp_r3 - 0x10;
    if (!((s32) temp_r3_3 & 0xF)) {
        goto block_14;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_34;
block_14:
    if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0xC) == 0) {
        goto block_16;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_34;
block_16:
    if (temp_r3 < (u32) lbl_8_bss_10) {
        goto block_18;
    }
    if (temp_r3 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_19;
    }
block_18:
    fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_34;
block_19:
    temp_r4 = M2C_FIELD(temp_r3_3, M2C_UNK ***, 4);
    if (temp_r4 == NULL) {
        goto block_21;
    }
    *temp_r4 = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
block_21:
    temp_r4_2 = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
    if (temp_r4_2 == NULL) {
        goto block_23;
    }
    M2C_FIELD(temp_r4_2, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_3, M2C_UNK ***, 4);
block_23:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_3) {
        goto block_25;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
block_25:
    temp_r7 = M2C_FIELD(temp_r3_3, u32 *, 8);
    var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_27;
    }
    var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
block_27:
    if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3_3 + var_r6)) {
        goto block_29;
    }
    lbl_8_bss_18 = temp_r3_3;
    lbl_8_bss_1C += var_r6;
    goto block_34;
block_29:
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_33;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_32;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_3;
block_32:
    M2C_FIELD(temp_r3_3, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3_3;
    goto block_34;
block_33:
    M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_3, u32 *, 8) * 4)) = temp_r3_3;
block_34:
    M2C_FIELD(arg0, s32 *, 0) = (s32) (M2C_FIELD(arg0, s32 *, 0) - 1);
    return;
}