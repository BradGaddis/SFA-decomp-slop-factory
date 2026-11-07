#include "types.h"

M2C_UNK memset(s32, M2C_UNK, M2C_UNK);              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2D0C;
extern s32 lbl_80385C80;

u32 fn_8001CA04(u32 arg0, u32 arg1) {
    s32 temp_r31;
    s32 var_r4;
    s32 var_r5;
    s8 *var_r6;
    u32 var_r3;
    u8 *var_r7;

    var_r3 = arg0;
    if ((s32) var_r3 >= 0) {
        if ((s32) var_r3 >= 0x14) {
            return var_r3;
        }
        temp_r31 = var_r3 * 0x1B4;
        memset(lbl_80385C80 + temp_r31, 0, 0x10);
        var_r4 = 6;
        var_r3 = (u32) &lbl_802A2D0C;
        if ((u8) M2C_FIELD((u32) &lbl_802A2D0C, u8 *, 6) == 1) {
            var_r4 = 0xC;
        }
        var_r7 = (u8 *) arg1;
        var_r5 = 0;
        var_r6 = (s8 *) (lbl_80385C80 + temp_r31);
        goto test;
loop_inc:
        var_r5 += 1;
test:
        if (var_r5 < var_r4) {
            var_r3 = *var_r7;
            var_r7 += 1;
            *var_r6 = (s8) var_r3;
            var_r6 += 1;
            if ((s8) var_r3 != 0) {
                goto loop_inc;
            }
        }
        return var_r3;
    }
    return var_r3;
}
