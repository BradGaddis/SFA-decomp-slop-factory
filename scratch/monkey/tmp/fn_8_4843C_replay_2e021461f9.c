#include "types.h"

extern f32 fn_8_48750(); /* extern */
extern M2C_UNK fn_8_7634();               /* extern */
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

void fn_8_4843C(void ***arg0, void *arg1) {
    s32 sp4C;
    s32 sp48;
    s32 sp44;
    s32 sp40;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp10;
    M2C_UNK *spC;
    void **sp8;
    M2C_UNK **temp_r4_3;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r3;
    M2C_UNK *temp_r4_4;
    f32 temp_f1;
    s32 var_r6;
    s8 var_r29;
    u32 temp_r7;
    void ***var_r28;
    void **temp_r27;
    void **temp_r4;
    void **temp_r4_2;
    void *temp_r6;

    var_r29 = 0;
    if ((s32) M2C_FIELD(arg1, s32 *, 0x30) != 4) {
        goto block_2;
    }
    var_r28 = M2C_FIELD(arg1, void **, 0x34) + 0x18;
    goto block_3;
block_2:
    fn_8_7634(&sp8, 0);
    var_r29 = 1;
    var_r28 = &sp8;
block_3:
    temp_r6 = M2C_FIELD(arg1, void **, 0x34);
    temp_r4 = M2C_FIELD(temp_r6, void ***, 8);
    temp_r27 = M2C_FIELD(temp_r6, void ***, 0x10);
    M2C_FIELD(*temp_r4, M2C_UNK (**)(s32 *, void **, s32, void *), 0x54)(&sp10, temp_r4, M2C_FIELD(arg1, s32 *, 0x28), temp_r6);
    sp20 = sp10;
    sp24 = sp14;
    sp28 = sp18;
    sp2C = sp1C;
    temp_r4_2 = M2C_FIELD(M2C_FIELD(arg1, void **, 0x34), void ***, 0);
    M2C_FIELD(*temp_r4_2, M2C_UNK (**)(s32 *, void **, s32, s32), 0x54)(&sp30, temp_r4_2, M2C_FIELD(arg1, s32 *, 0x28), sp10);
    sp40 = sp30;
    sp44 = sp34;
    sp48 = sp38;
    sp4C = sp3C;
    temp_f1 = fn_8_48750(M2C_FIELD(arg1, s32 *, 0x28), M2C_FIELD(arg1, s32 *, 0x2C), &sp40, &sp20, M2C_FIELD(*temp_r27, s32 (**)(void **, s32, s32, s32), 0x60)(temp_r27, sp38, sp34, sp30), var_r28);
    if (var_r29 == 0) {
        goto block_32;
    }
    if (spC == NULL) {
        goto block_32;
    }
    temp_r0 = *spC - 1;
    *spC = temp_r0;
    if (temp_r0 != NULL) {
        goto block_31;
    }
    if (spC == NULL) {
        goto block_29;
    }
    temp_r3 = spC - 0x10;
    if (!((s32) temp_r3 & 0xF)) {
        goto block_9;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_29;
block_9:
    if ((s32) M2C_FIELD(temp_r3, s32 *, 0xC) == 0) {
        goto block_11;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_29;
block_11:
    if (spC < (u32) lbl_8_bss_10) {
        goto block_13;
    }
    if (spC < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_14;
    }
block_13:
    fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_29;
block_14:
    temp_r4_3 = M2C_FIELD(temp_r3, M2C_UNK ***, 4);
    if (temp_r4_3 == NULL) {
        goto block_16;
    }
    *temp_r4_3 = M2C_FIELD(temp_r3, M2C_UNK **, 0);
block_16:
    temp_r4_4 = M2C_FIELD(temp_r3, M2C_UNK **, 0);
    if (temp_r4_4 == NULL) {
        goto block_18;
    }
    M2C_FIELD(temp_r4_4, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3, M2C_UNK ***, 4);
block_18:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3) {
        goto block_20;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3, M2C_UNK **, 0);
block_20:
    temp_r7 = M2C_FIELD(temp_r3, u32 *, 8);
    var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_22;
    }
    var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
block_22:
    if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3 + var_r6)) {
        goto block_24;
    }
    lbl_8_bss_18 = temp_r3;
    lbl_8_bss_1C += var_r6;
    goto block_29;
block_24:
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_28;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_27;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3;
block_27:
    M2C_FIELD(temp_r3, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3, M2C_UNK **, 0) = lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3;
    goto block_29;
block_28:
    M2C_FIELD(temp_r3, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3, u32 *, 8) * 4)) = temp_r3;
block_29:
    if (sp8 == NULL) {
        goto block_31;
    }
    M2C_FIELD(*sp8, M2C_UNK (**)(M2C_UNK), 8)(1);
block_31:
    spC = NULL;
    sp8 = NULL;
block_32:
    fn_8_7634(arg0, 0);
    return;
}