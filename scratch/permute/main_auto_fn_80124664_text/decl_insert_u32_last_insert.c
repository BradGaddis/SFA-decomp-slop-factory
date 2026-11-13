#include "types.h"

M2C_UNK fn_80106FBC(M2C_UNK *);                     /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802B2900;

u32 fn_80124664(u32 arg0) {
    M2C_UNK sp10;
    s32 var_r3;
    u32 *temp_r4;
    u32 b0;

    u32 saved_reg_lr;
    u32 saved_reg_r31;
    u32 sp7C;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -4) = (int) ((unsigned char *)((s32) saved_reg_r31));
    temp_r4 = M2C_FIELD(arg0, u32 **, 0x10);
    if (((u32) M2C_FIELD(arg0, u32 *, 0x298) != (u32) temp_r4) || ((u32) M2C_FIELD(arg0, u32 *, 0x29C) != (u32) *temp_r4)) {
        return fn_8003CFD0((u32) &lbl_802B2900, arg0);
    }
    fn_80106FBC(&sp10);
    var_r3 = sp7C - M2C_FIELD(arg0, s16 *, 0x292);
    if ((var_r3 > 0) && ((s8) M2C_FIELD(arg0, u8 *, 0x295) == 0)) {
        return fn_8003CFD0((u32) &lbl_802B2900, arg0);
    }
    if (var_r3 > 4) {
        var_r3 = fn_8003CFD0((u32) &lbl_802B2900, arg0);
    }
    return (u32) var_r3;
}
