#include "types.h"

typedef struct {
    u8 pad0[2];
    s8 f2;
    u8 pad3[5];
    u32 f8;
    u8 padC[0x78];
    s32 f84;
} Obj;

u32 fn_8014CBA8(u32, s32);
u32 fn_801AB6F8();
u32 fn_801AB718();

u32 fn_801AB81C(u32 arg0, u32 arg1) {
    u32 *var_r31;
    s32 var_r30;
    s32 var_r29;
    Obj *temp_r28;
    u32 var_r3;
    s32 temp_r0;

    var_r3 = arg0;
    temp_r28 = (Obj *) var_r3;
    if (temp_r28 != 0) {
        var_r30 = -0x3E7;
        temp_r0 = arg1 & ((s32) arg1 >> 0x1F);
        if (temp_r0 > -0x3E7) {
            var_r30 = temp_r0;
        }
        if (var_r30 != temp_r28->f84) {
            temp_r28->f84 = var_r30;
            var_r31 = (u32 *) temp_r28;
            var_r29 = 0;
            while (var_r29 < temp_r28->f2) {
                fn_801AB718();
                if (var_r31[2] != 0U) {
                    fn_8014CBA8(var_r31[2], var_r30);
                }
                var_r3 = fn_801AB6F8();
                var_r29 += 1;
                var_r31 += 1;
            }
        }
    }
    return var_r3;
}
