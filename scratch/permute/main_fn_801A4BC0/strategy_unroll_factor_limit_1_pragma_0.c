#pragma ppc_unroll_factor_limit 1
#include "types.h"

f32 memset(void *, M2C_UNK, M2C_UNK);               /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80350B84;

u32 fn_801A4BC0(u32 arg0, u32 arg1, u32 arg2) {
    u16 s0;
    M2C_UNK *var_r3;
    f32 temp_f1;
    s32 var_ctr;
    s32 var_r31;
    u8 *temp_r30;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    u8 *temp_r3_5;
    u8 *temp_r3_6;

    var_r3 = &lbl_80350B84;
    var_r31 = 0;
    var_ctr = 2;
loop_1:
    if ((s32) M2C_FIELD(var_r3, s32 *, 0) != 0) {
        var_r31 += 1;
        temp_r3 = (unsigned char *)(var_r3 + 0x3C);
        if ((s32) M2C_FIELD(var_r3, s32 *, 0x3C) != 0) {
            var_r31 += 1;
            temp_r3_2 = temp_r3 + 0x3C;
            if ((s32) M2C_FIELD(temp_r3, s32 *, 0x3C) != 0) {
                var_r31 += 1;
                temp_r3_3 = temp_r3_2 + 0x3C;
                if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0x3C) != 0) {
                    var_r31 += 1;
                    temp_r3_4 = temp_r3_3 + 0x3C;
                    if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0x3C) != 0) {
                        var_r31 += 1;
                        temp_r3_5 = temp_r3_4 + 0x3C;
                        if ((s32) M2C_FIELD(temp_r3_4, s32 *, 0x3C) != 0) {
                            var_r31 += 1;
                            temp_r3_6 = temp_r3_5 + 0x3C;
                            if ((s32) M2C_FIELD(temp_r3_5, s32 *, 0x3C) != 0) {
                                var_r31 += 1;
                                if ((s32) M2C_FIELD(temp_r3_6, s32 *, 0x3C) != 0) {
                                    var_r3 = (int *)(temp_r3_6 + 0x3C + 0x3C);
                                    var_r31 += 1;
                                    var_ctr -= 1;
                                    if (var_ctr != 0) {
                                        goto loop_1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (var_r31 == 0x10) {
        return 0U;
    }
    temp_r30 = (u8 *)&lbl_80350B84 + (var_r31 * 0x3C);
    temp_f1 = memset(temp_r30, 0, 0x3C);
    M2C_FIELD(temp_r30, s32 *, 0) = 1;
    M2C_FIELD(temp_r30, s32 *, 4) = var_r31;
    M2C_FIELD(temp_r30, s32 *, 8) = 0;
    M2C_FIELD(temp_r30, s32 *, 0xC) = 0;
    fn_8019E244(0x1F4U, 0xAC44U, (u32) (temp_r30 + 0x30), (u32) (temp_r30 + 0x32), temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    memset(temp_r30 + 0x28, 0, 8);
    return (u32) temp_r30;
}
