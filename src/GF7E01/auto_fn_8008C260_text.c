#include "types.h"

void fn_80019BE0();
void fn_80019A1C(s32);
u32 fn_80019C50(u32);
void fn_80019808(s32, u32, u32);
u32 fn_80019898(s32, s32);

u32 fn_8008C260(u32 arg0, u32 arg1, u32 arg2, s32 arg3) {
    u32 var_r31;
    u32 var_r30;
    u32 var_r29;
    s32 i;
    s32 var_r28;
    u32 var_r3;

    var_r31 = arg0;
    var_r30 = arg1;
    var_r29 = arg2;
    var_r28 = arg3;
    fn_80019BE0();
    fn_80019A1C(0);
    fn_80019A1C(1);
    if (var_r28 > 2) {
        var_r28 = 2;
    }
    var_r3 = fn_80019C50(var_r29);
    for (i = 0; i < var_r28; i++, var_r31 += 0x18, var_r30 += 0xC) {
        fn_80019808(i, var_r30, var_r31);
        var_r3 = fn_80019898(i, 1);
    }
    while (i < 2) {
        var_r3 = fn_80019898(i, 0);
        i += 1;
    }
    return var_r3;
}
