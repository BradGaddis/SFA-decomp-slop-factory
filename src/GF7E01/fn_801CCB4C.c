#include "types.h"

M2C_UNK fn_801CEA04(M2C_UNK *);                     /* extern */
M2C_UNK fn_801CEA24(M2C_UNK *);                     /* extern */

u32 fn_801CCB4C(u32 arg0, u32 arg1) {
    M2C_UNK sp8;
    void *temp_r31;
    s32 var_r30;
    s32 temp_r29;
    void **temp_r3;
    void *temp_r5;

    temp_r31 = (void *) (arg0 + (arg1 * 0x74));
    fn_801CEA24(&sp8);
    var_r30 = M2C_FIELD(temp_r31, s32 *, 0x1338);
    temp_r29 = M2C_FIELD(temp_r31, s32 *, 0x133C);
    if ((var_r30 == 0) && (temp_r29 != 0)) {
        temp_r3 = M2C_FIELD(temp_r31, void ***, 0x131C);
        temp_r5 = *temp_r3;
        var_r30 = temp_r29 + M2C_FIELD(temp_r5, s32 (**)(void **, M2C_UNK, void *), 0x24)(temp_r3, 1, temp_r5);
    }
    if (var_r30 < 0) {
        var_r30 = 0x7FFFFFFF;
    }
    fn_801CEA04(&sp8);
    return (u32) var_r30;
}
