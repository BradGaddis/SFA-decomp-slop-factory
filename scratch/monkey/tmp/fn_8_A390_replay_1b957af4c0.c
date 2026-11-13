#include "types.h"

extern f32 fn_8_39BB0();                    /* extern */
extern M2C_UNK fn_8_A744();                          /* extern */
extern M2C_UNK fn_8_A908();                 /* extern */
extern M2C_UNK fn_8_AAC4();                             /* extern */
extern M2C_UNK fn_8_AACC();                          /* extern */
extern M2C_UNK fn_8_AAF4();                             /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern void *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern s32 lbl_8_bss_24;
extern void *lbl_8_bss_28;
extern void *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

void fn_8_A390(s32 arg0, u8 *arg1) {
    f32 temp_f1;
    s32 var_r6;
    u32 temp_r7;
    void **temp_r4;
    u8 *temp_r28;
    u8 *temp_r28_2;
    u8 *temp_r28_3;
    u8 *temp_r29;
    u8 *temp_r29_2;
    u8 *temp_r29_3;
    u8 *temp_r3;
    void *temp_r4_2;

    temp_r29 = M2C_FIELD(arg1, void **, 0);
    if (temp_r29 == NULL) {
        goto block_14;
    }
    temp_r28 = M2C_FIELD(temp_r29, void **, 0);
    if (temp_r28 == NULL) {
        goto block_7;
    }
    if ((u32) M2C_FIELD(temp_r28, u32 *, 0) == 0U) {
        goto block_4;
    }
    fn_8_A390();
block_4:
    if ((u32) M2C_FIELD(temp_r28, u32 *, 4) == 0U) {
        goto block_6;
    }
    fn_8_A390(arg0);
block_6:
    fn_8_AAF4(arg0);
    fn_8_AACC(temp_r28 + 0xC);
    fn_8_AAC4(arg0);
    fn_8_A908(temp_r28, 1);
block_7:
    temp_r28_2 = M2C_FIELD(temp_r29, void **, 4);
    if (temp_r28_2 == NULL) {
        goto block_13;
    }
    if ((u32) M2C_FIELD(temp_r28_2, u32 *, 0) == 0U) {
        goto block_10;
    }
    fn_8_A390(arg0);
block_10:
    if ((u32) M2C_FIELD(temp_r28_2, u32 *, 4) == 0U) {
        goto block_12;
    }
    fn_8_A390(arg0);
block_12:
    fn_8_AAF4(arg0);
    fn_8_AACC(temp_r28_2 + 0xC);
    fn_8_AAC4(arg0);
    fn_8_A908(temp_r28_2, 1);
block_13:
    fn_8_AAF4(arg0);
    fn_8_39BB0(temp_r29 + 0xC, -1);
    fn_8_AAC4(arg0);
    fn_8_A744(temp_r29);
block_14:
    temp_r28_3 = M2C_FIELD(arg1, void **, 4);
    if (temp_r28_3 == NULL) {
        goto block_28;
    }
    temp_r29_2 = M2C_FIELD(temp_r28_3, void **, 0);
    if (temp_r29_2 == NULL) {
        goto block_21;
    }
    if ((u32) M2C_FIELD(temp_r29_2, u32 *, 0) == 0U) {
        goto block_18;
    }
    fn_8_A390(arg0);
block_18:
    if ((u32) M2C_FIELD(temp_r29_2, u32 *, 4) == 0U) {
        goto block_20;
    }
    fn_8_A390(arg0);
block_20:
    fn_8_AAF4(arg0);
    fn_8_AACC(temp_r29_2 + 0xC);
    fn_8_AAC4(arg0);
    fn_8_A908(temp_r29_2, 1);
block_21:
    temp_r29_3 = M2C_FIELD(temp_r28_3, void **, 4);
    if (temp_r29_3 == NULL) {
        goto block_27;
    }
    if ((u32) M2C_FIELD(temp_r29_3, u32 *, 0) == 0U) {
        goto block_24;
    }
    fn_8_A390(arg0);
block_24:
    if ((u32) M2C_FIELD(temp_r29_3, u32 *, 4) == 0U) {
        goto block_26;
    }
    fn_8_A390(arg0);
block_26:
    fn_8_AAF4(arg0);
    fn_8_AACC(temp_r29_3 + 0xC);
    fn_8_AAC4(arg0);
    fn_8_A908(temp_r29_3, 1);
block_27:
    fn_8_AAF4(arg0);
    fn_8_39BB0(temp_r28_3 + 0xC, -1);
    fn_8_AAC4(arg0);
    fn_8_A744(temp_r28_3);
block_28:
    temp_f1 = fn_8_39BB0(arg1 + 0xC, -1);
    if (arg1 == NULL) {
        goto block_51;
    }
    temp_r3 = arg1 - 0x10;
    if (!((s32) temp_r3 & 0xF)) {
        goto block_31;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    return;
block_31:
    if ((s32) M2C_FIELD(temp_r3, s32 *, 0xC) == 0) {
        goto block_33;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    return;
block_33:
    if (arg1 < (u32) lbl_8_bss_10) {
        goto block_35;
    }
    if (arg1 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_36;
    }
block_35:
    fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    return;
block_36:
    temp_r4 = M2C_FIELD(temp_r3, void ***, 4);
    if (temp_r4 == NULL) {
        goto block_38;
    }
    *temp_r4 = M2C_FIELD(temp_r3, void **, 0);
block_38:
    temp_r4_2 = M2C_FIELD(temp_r3, void **, 0);
    if (temp_r4_2 == NULL) {
        goto block_40;
    }
    M2C_FIELD(temp_r4_2, void ***, 4) = (void **) M2C_FIELD(temp_r3, void ***, 4);
block_40:
    if ((void *) lbl_8_bss_2C != temp_r3) {
        goto block_42;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3, void **, 0);
block_42:
    temp_r7 = M2C_FIELD(temp_r3, u32 *, 8);
    var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_44;
    }
    var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
block_44:
    if ((void *) lbl_8_bss_18 != (void *) (temp_r3 + var_r6)) {
        goto block_46;
    }
    lbl_8_bss_18 = temp_r3;
    lbl_8_bss_1C += var_r6;
    return;
block_46:
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_50;
    }
    if ((void *) lbl_8_bss_28 == NULL) {
        goto block_49;
    }
    M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3;
block_49:
    M2C_FIELD(temp_r3, void ***, 4) = NULL;
    M2C_FIELD(temp_r3, void **, 0) = (void *) lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3;
    return;
block_50:
    M2C_FIELD(temp_r3, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3, u32 *, 8) * 4)) = temp_r3;
block_51:
    return;
}