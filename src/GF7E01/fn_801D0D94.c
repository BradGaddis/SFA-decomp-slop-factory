#include "types.h"

M2C_UNK fn_801CEA04(M2C_UNK *);                     /* extern */
M2C_UNK fn_801CEA24(M2C_UNK *);                     /* extern */

u32 fn_801D0D94(u32 arg0, u32 arg1) {
    M2C_UNK sp8;
    u32 var_r31;
    void *temp_r31;

    fn_801CEA24(&sp8);
    temp_r31 = M2C_FIELD(arg0, void **, 0x1FB8);
    if ((s32) M2C_FIELD(arg1, s32 *, -8) != 1) {
        var_r31 = fn_801CEB3C(arg0, 0xFF000F0EU);
    } else if ((u32) M2C_FIELD(temp_r31, u32 *, 0x70) != fn_801D65C0(arg0, arg1)) {
        var_r31 = fn_801CEB3C(arg0, 0xFF000F0FU);
    } else {
        M2C_FIELD(arg1, s32 *, -8) = 0;
        fn_801D63C0(M2C_FIELD(temp_r31, u32 *, 0x70));
        var_r31 = 0;
    }
    fn_801CEA04(&sp8);
    return var_r31;
}
