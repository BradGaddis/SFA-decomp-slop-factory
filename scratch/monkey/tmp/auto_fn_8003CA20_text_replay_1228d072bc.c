#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8020A448;
extern u32 lbl_80385B1C;
extern u32 lbl_80385B20;
extern u32 lbl_80385B24;
extern s32 lbl_80385B28;
extern s32 lbl_80385D28;
extern u32 lbl_80385D2C;
extern u32 lbl_80385D30;

u32 fn_8003CA20(u32 arg0) {
    M2C_UNK (*temp_r12)(u32);
    u32 temp_r29;
    u32 temp_ret;
    u32 var_r30;
    u32 var_r3;
    u8 temp_r31;

    var_r3 = arg0;
    var_r30 = var_r3;
    if (var_r30 != 0) {
        temp_r31 = M2C_FIELD(var_r30, u8 *, 0xD);
loop_2:
        temp_r12 = M2C_FIELD(var_r30, M2C_UNK (**)(u32), 0x2C);
        if (temp_r12 != NULL) {
            if (M2C_FIELD(var_r30, u16 *, 6) & 1) {
                temp_r12(var_r30);
                temp_ret = fn_801752A4();
                var_r3 = temp_ret;
                temp_r29 = var_r3;
                if ((s32) temp_r29 > (s32) lbl_80385D28) {
                    lbl_80385B28 = lbl_80385D28;
                    lbl_80385D28 = (s32) temp_r29;
                    if ((u32) lbl_80385B1C != 0U) {
                        if ((u32) lbl_80385D2C != 0U) {
                            lbl_80385D2C = 0U;
                        } else {
                            var_r3 = lbl_80385D30 + 1;
                            lbl_80385D30 = var_r3;
                            if (var_r3 >= (u32) lbl_80385B20) {
                                lbl_80385B1C = 0U;
                                lbl_80385D30 = 0;
                            }
                        }
                    }
                }
                if (temp_r29 < (u32) lbl_80385B24) {
                    lbl_80385B1C = 1U;
                    lbl_80385D2C = 1U;
                    if ((s32) temp_r29 < 0) {

                    }
                    var_r3 = fn_801F75F0((u32) &lbl_8020A448, (*( f32 *)(void *)&(temp_ret)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                }
                lbl_80385D28 = (s32) temp_r29;
            }
        }
        var_r30 = M2C_FIELD(var_r30, u32 *, 0x18);
        if (var_r30 != 0) {
            if ((s32) temp_r31 < (s32) M2C_FIELD(var_r30, u8 *, 0xD)) {
                goto loop_2;
            }
        }
    }
    return var_r3;
}