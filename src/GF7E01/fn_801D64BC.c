#include "types.h"

extern void fn_801CEA24(void *);
extern void fn_801CEA04(void *);

u32 fn_801D64BC(u32 arg0) {
    u32 sp8[2];
    s32 var_r31;
    u8 *temp_r3;
    s32 *var_r4;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 i;
    fn_801CEA24(sp8);
    temp_r3 = M2C_FIELD(arg0, void **, 0x1FB8);
    var_r31 = 0;
    temp_r0 = M2C_FIELD(temp_r3, s32 *, 0x178);
    var_r4 = (s32 *) (temp_r3 + 0x180);
    for (i = 0; i < temp_r0; i++) {
        temp_r0_2 = *var_r4;
        if (temp_r0_2 == 2 || temp_r0_2 == 4) {
            var_r31 += 1;
        }
        var_r4 += 0x38;
    }
    if (M2C_FIELD(temp_r3, s32 *, 0x7C) == 1 && var_r31 == 0) {
        var_r31 = -1;
    }
    fn_801CEA04(sp8);
    return (u32) var_r31;
}
