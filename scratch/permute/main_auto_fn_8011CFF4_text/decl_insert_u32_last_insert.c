#include "types.h"

u64 fn_8015D214(void *);                            /* extern */
extern const f32 lbl_8038A6D8;
extern f32 lbl_8038A6DC;
extern const f32 lbl_8038A768;
extern f32 lbl_8038A76C;

u32 fn_8011CFF4(u32 arg0) {
    f32 temp_f31;
    s32 var_r29;
    s32 var_r30;
    u32 temp_r28;
    u32 var_r3;
    u8 *var_r31;
    u32 b0;

    var_r3 = arg0;
    temp_r28 = var_r3;
    var_r30 = 0;
    var_r31 = M2C_FIELD(var_r3, void **, 0xC0);
loop_1:
    if (var_r30 == 2) {
        goto block_10;
    }
    if ((var_r30 >= 2) != 0) {
        goto block_6;
    }
    if (var_r30 == 0) {
        goto block_8;
    }
    if ((var_r30 >= 0) != 0) {
        goto block_9;
    }
    goto block_13;
block_6:
    if (var_r30 >= 4) {
        goto block_13;
    }
    goto block_11;
block_8:
    var_r29 = 0x1D66;
    goto block_12;
block_9:
    var_r29 = 0x1D68;
    goto block_12;
block_10:
    var_r29 = 0x1DA0;
    goto block_12;
block_11:
    var_r29 = 0x1DA2;
block_12:
    temp_f31 = M2C_BITWISE(f32, fn_80070990(M2C_FIELD(var_r31, u32 *, 0xA8), (u32) (var_r31 + 0x40), lbl_8038A6DC, M2C_ERROR(/* Read from unset register $f2 */)));
    var_r3 = fn_801621B0(var_r29, (s32) (u32) fn_8015D214(var_r31 + 0x40));
block_13:
    var_r30 += 1;
    var_r31 += 0xC0;
    if (var_r30 < 9) {
        goto loop_1;
    }
    if ((s8) M2C_FIELD(temp_r28, u8 *, 0x154) != 0) {
        goto block_16;
    }
    fn_8015D1C4();
    var_r3 = fn_801621B0(0x1D45, (s32) (u32) (u64) fn_8015D840(lbl_8038A6D8, lbl_8038A768, lbl_8038A76C, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
block_16:
    return var_r3;
}
