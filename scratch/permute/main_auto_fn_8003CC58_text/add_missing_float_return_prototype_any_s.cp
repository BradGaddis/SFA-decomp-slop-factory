#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8020A448;
extern u32 lbl_80385B1C;
extern u32 lbl_80385B20;
extern u32 lbl_80385B24;
extern s32 lbl_80385B28;
extern s32 lbl_80385D28;
extern u32 lbl_80385D2C;
extern u32 lbl_80385D30;

u32 fn_8003CC58(u32 arg0, u32 arg1) {
    M2C_UNK (*temp_r12_3)(u32);
    M2C_UNK (*temp_r12_4)(void *);
    u32 (*temp_r12)(u32);
    u32 (*temp_r12_2)(u32);
    u32 temp_r28;
    u32 temp_ret;
    u32 var_r29;
    u32 var_r3;
    u8 temp_r28_2;
    u8 temp_r31;
    void *var_r29_2;

    var_r3 = arg0;
    var_r29 = var_r3;
    if (var_r29 == 0) {
        goto block_33;
    }
    temp_r31 = M2C_FIELD(var_r29, u8 *, 0xD);
loop_2:
    temp_r12 = M2C_FIELD(var_r29, u32 (**)(u32), 0x20);
    if (temp_r12 == NULL) {
        goto block_6;
    }
    if (M2C_FIELD(var_r29, u16 *, 6) & 0x8000) {
        goto block_6;
    }
    if (arg1 != 0) {
        goto block_6;
    }
    var_r3 = temp_r12(var_r29);
block_6:
    temp_r12_2 = M2C_FIELD(var_r29, u32 (**)(u32), 0x24);
    if (temp_r12_2 == NULL) {
        goto block_8;
    }
    var_r3 = temp_r12_2(var_r29);
block_8:
    temp_r12_3 = M2C_FIELD(var_r29, M2C_UNK (**)(u32), 0x2C);
    if (temp_r12_3 == NULL) {
        goto block_21;
    }
    if (!(M2C_FIELD(var_r29, u16 *, 6) & 1)) {
        goto block_21;
    }
    temp_r12_3(var_r29);
    temp_ret = fn_801752A4();
    var_r3 = temp_ret;
    temp_r28 = var_r3;
    if ((s32) temp_r28 <= (s32) lbl_80385D28) {
        goto block_16;
    }
    lbl_80385B28 = lbl_80385D28;
    lbl_80385D28 = (s32) temp_r28;
    if ((u32) lbl_80385B1C == 0U) {
        goto block_16;
    }
    if ((u32) lbl_80385D2C == 0U) {
        goto block_14;
    }
    lbl_80385D2C = 0U;
    goto block_16;
block_14:
    var_r3 = lbl_80385D30 + 1;
    lbl_80385D30 = var_r3;
    if (var_r3 < (u32) lbl_80385B20) {
        goto block_16;
    }
    lbl_80385B1C = 0U;
    lbl_80385D30 = 0;
block_16:
    if (temp_r28 >= (u32) lbl_80385B24) {
        goto block_20;
    }
    lbl_80385B1C = 1U;
    lbl_80385D2C = 1U;
    if ((s32) temp_r28 >= 0) {
        goto block_19;
    }
block_19:
    /* add `extern f32 fn_801F75F0(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3 = fn_801F75F0((u32) &lbl_8020A448, M2C_BITS_F32(temp_ret), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
block_20:
    lbl_80385D28 = (s32) temp_r28;
block_21:
    if (!(M2C_FIELD(var_r29, u16 *, 6) & 0x4000)) {
        goto block_31;
    }
    var_r3 = var_r29;
    if (var_r29 == 0) {
        goto block_30;
    }
    if ((u16) M2C_FIELD(var_r29, u16 *, 8) == 0) {
        goto block_30;
    }
    temp_r28_2 = M2C_FIELD(var_r29, u8 *, 0xD);
    var_r29_2 = M2C_FIELD(var_r29, void **, 0x18);
    goto loop_28;
block_25:
    temp_r12_4 = M2C_FIELD(var_r29_2, M2C_UNK (**)(void *), 0x24);
    if (temp_r12_4 == NULL) {
        goto block_27;
    }
    temp_r12_4(var_r29_2);
block_27:
    var_r3 = (u32) var_r29_2;
    var_r29_2 = M2C_FIELD(var_r29_2, void **, 0x18);
loop_28:
    if (var_r29_2 == NULL) {
        goto block_30;
    }
    if ((s32) temp_r28_2 < (s32) M2C_FIELD(var_r29_2, u8 *, 0xD)) {
        goto block_25;
    }
block_30:
    var_r29 = var_r3;
block_31:
    var_r29 = M2C_FIELD(var_r29, u32 *, 0x18);
    if (var_r29 == 0) {
        goto block_33;
    }
    if ((s32) temp_r31 < (s32) M2C_FIELD(var_r29, u8 *, 0xD)) {
        goto loop_2;
    }
block_33:
    return var_r3;
}
