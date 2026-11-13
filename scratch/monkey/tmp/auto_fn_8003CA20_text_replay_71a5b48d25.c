#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8020A448;
extern u32 lbl_80385B1C;
extern u32 lbl_80385B20;
extern u32 lbl_80385B24;
extern s32 lbl_80385B28;
extern s32 lbl_80385D28;
extern u32 lbl_80385D2C;
extern u32 lbl_80385D30;

void fn_8003CA20(u32 arg0) {
    M2C_UNK (*temp_r12)(u32);
    s32 temp_r3;
    u32 temp_r3_2;
    u32 temp_ret;
    u32 var_r30;
    u8 temp_r31;

    var_r30 = arg0;
    if (var_r30 != 0) {
        temp_r31 = M2C_FIELD(var_r30, u8 *, 0xD);
loop_2:
        temp_r12 = M2C_FIELD(var_r30, M2C_UNK (**)(u32), 0x2C);
        if ((temp_r12 != NULL) && (M2C_FIELD(var_r30, u16 *, 6) & 1)) {
            temp_r12(var_r30);
            temp_ret = fn_801752A4();
            temp_r3 = temp_ret;
            if (temp_r3 > (s32) lbl_80385D28) {
                lbl_80385B28 = lbl_80385D28;
                lbl_80385D28 = temp_r3;
                if ((u32) lbl_80385B1C != 0U) {
                    if ((u32) lbl_80385D2C != 0U) {
                        lbl_80385D2C = 0U;
                    } else {
                        temp_r3_2 = lbl_80385D30 + 1;
                        lbl_80385D30 = temp_r3_2;
                        if (temp_r3_2 >= (u32) lbl_80385B20) {
                            lbl_80385B1C = 0U;
                            lbl_80385D30 = 0U;
                        }
                    }
                }
            }
            if ((u32) temp_r3 < (u32) lbl_80385B24) {
                lbl_80385B1C = 1U;
                lbl_80385D2C = 1U;
                if (temp_r3 < 0) {

                }
                fn_801F75F0((u32) &lbl_8020A448, (*( f32 *)(void *)&(temp_ret)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            }
            lbl_80385D28 = temp_r3;
        }
        var_r30 = M2C_FIELD(var_r30, u32 *, 0x18);
        if ((var_r30 != 0) && ((s32) temp_r31 < (s32) M2C_FIELD(var_r30, u8 *, 0xD))) {
            goto loop_2;
        }
    }
}
