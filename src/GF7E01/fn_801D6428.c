#include "types.h"

extern void fn_801CEA24(void *);
extern void fn_801CEA04(void *);

u32 fn_801D6428(u32 arg0) {
    u32 sp8[2];
    s32 var_r3;
    u8 *temp_r4;
    s32 temp_r5;
    s32 i;
    u8 *var_r31;

    fn_801CEA24(sp8);
    temp_r4 = M2C_FIELD(arg0, void **, 0x1FB8);
    var_r3 = 0;
    temp_r5 = M2C_FIELD(temp_r4, s32 *, 0x178);
    var_r31 = temp_r4 + 0x180;
    for (i = 0; i < temp_r5; i++) {
        if (M2C_FIELD(var_r31, s32 *, 0) == 0 && M2C_FIELD(var_r31, s32 *, 4) == 0) {
            M2C_FIELD(var_r31, s32 *, 0) = 1;
            break;
        }
        var_r3 += 1;
        var_r31 += 0xE0;
    }
    if (var_r3 == temp_r5) {
        var_r31 = NULL;
    }
    fn_801CEA04(sp8);
    return (u32) var_r31;
}
