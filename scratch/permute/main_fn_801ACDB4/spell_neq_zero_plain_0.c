#include "types.h"

extern M2C_UNK fn_801AD0B4();                              /* extern */
extern M2C_UNK memset();        /* extern */
__declspec(section ".data") extern s32 lbl_803636A0;
__declspec(section ".data") extern M2C_UNK lbl_80364774;

void fn_801ACDB4(void) {
    M2C_UNK *var_r28;
    M2C_UNK *var_r30;
    s32 temp_r0;
    s32 var_r27;
    s32 var_r31;
    void **temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r4;

    temp_r0 = lbl_803636A0 - 1;
    lbl_803636A0 = temp_r0;
    if (temp_r0) {
        goto block_16;
    }
    var_r27 = 0;
    var_r28 = &lbl_80364774;
loop_2:
    if ((s32) M2C_FIELD(var_r28, u8 *, 0) != 1) {
        goto block_14;
    }
    if (var_r28 == NULL) {
        goto block_14;
    }
    fn_801AC1C4((u32) var_r28, 0U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
    fn_801AC364((u32) var_r28, 0U);
    var_r30 = var_r28;
    var_r31 = 0;
    goto loop_12;
block_5:
    temp_r3 = M2C_FIELD(var_r30, void ***, 0x38);
    if (temp_r3 == NULL) {
        goto block_7;
    }
    temp_r4 = *temp_r3;
    M2C_FIELD(temp_r4, M2C_UNK (**)(void *), 0xC)(temp_r4);
block_7:
    temp_r3_2 = M2C_FIELD(var_r30, void **, 0x10);
    if (temp_r3_2 == NULL) {
        goto block_9;
    }
    fn_801ACF98(temp_r3_2);
block_9:
    fn_801AB718();
    temp_r3_3 = M2C_FIELD(var_r30, void **, 8);
    if (temp_r3_3 == NULL) {
        goto block_11;
    }
    fn_8014CB88(temp_r3_3);
    fn_801461C4((s32) M2C_FIELD(var_r30, void **, 8));
block_11:
    fn_801AB6F8();
    var_r30 += 4;
    var_r31 += 1;
loop_12:
    if (var_r31 < (s8) M2C_FIELD(var_r28, u8 *, 2)) {
        goto block_5;
    }
    memset(var_r28, 0, 0xE8);
block_14:
    var_r27 += 1;
    var_r28 += 0xE8;
    if (var_r27 < 0x10) {
        goto loop_2;
    }
    memset(&lbl_80364774, 0, 0xE80);
    fn_801AD0B4();
block_16:
    return;
}
