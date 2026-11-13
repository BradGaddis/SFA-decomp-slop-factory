#include "types.h"

f32 fn_8018AA20();                                  /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80326960;
__declspec(section ".data") extern M2C_UNK lbl_80327A60;
extern s32 lbl_80385A50;
extern s32 lbl_80385A54;

s32 fn_8018D25C(void) {
    M2C_UNK *var_r4;
    M2C_UNK *var_r5;
    f32 temp_f1;
    s32 var_ctr;

    temp_f1 = fn_8018AA20();
    if ((0 < 0x80) != 0) {
        var_r4 = &lbl_80327A60;
        var_r5 = &lbl_80326960;
        var_ctr = 0x10;
        do {
            M2C_FIELD(var_r4, s32 *, 0) = -1;
            M2C_FIELD(var_r4, s32 *, 4) = 0;
            M2C_FIELD(var_r4, s32 *, 8) = 0;
            M2C_FIELD(var_r4, s32 *, 0xC) = -1;
            M2C_FIELD(var_r4, s32 *, 0x10) = 0;
            M2C_FIELD(var_r4, s32 *, 0x14) = 0;
            M2C_FIELD(var_r4, s32 *, 0x18) = -1;
            M2C_FIELD(var_r4, s32 *, 0x1C) = 0;
            M2C_FIELD(var_r4, s32 *, 0x20) = 0;
            M2C_FIELD(var_r4, s32 *, 0x24) = -1;
            M2C_FIELD(var_r4, s32 *, 0x28) = 0;
            M2C_FIELD(var_r4, s32 *, 0x2C) = 0;
            M2C_FIELD(var_r4, s32 *, 0x30) = -1;
            M2C_FIELD(var_r4, s32 *, 0x34) = 0;
            M2C_FIELD(var_r4, s32 *, 0x38) = 0;
            M2C_FIELD(var_r4, s32 *, 0x3C) = -1;
            M2C_FIELD(var_r5, s16 *, 0) = 0;
            M2C_FIELD(var_r4, s32 *, 0x40) = 0;
            M2C_FIELD(var_r5, s16 *, 2) = 0;
            M2C_FIELD(var_r4, s32 *, 0x44) = 0;
            M2C_FIELD(var_r5, s16 *, 4) = 0;
            M2C_FIELD(var_r4, s32 *, 0x48) = -1;
            M2C_FIELD(var_r5, s16 *, 6) = 0;
            M2C_FIELD(var_r4, s32 *, 0x4C) = 0;
            M2C_FIELD(var_r5, s16 *, 8) = 0;
            M2C_FIELD(var_r4, s32 *, 0x50) = 0;
            M2C_FIELD(var_r5, s16 *, 0xA) = 0;
            M2C_FIELD(var_r4, s32 *, 0x54) = -1;
            M2C_FIELD(var_r5, s16 *, 0xC) = 0;
            M2C_FIELD(var_r4, s32 *, 0x58) = 0;
            M2C_FIELD(var_r4, s32 *, 0x5C) = 0;
            var_r4 += 0x60;
            M2C_FIELD(var_r5, s16 *, 0xE) = 0;
            var_r5 += 0x10;
            var_ctr -= 1;
        } while (var_ctr != 0);
        lbl_80385A54 = lbl_80385A50;
    }
    fn_8018CE8C(temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    return 0;
}
