#include "types.h"

s32 fn_8017D0CC(void);
u32 fn_8017D054(u32, u32);
void fn_8017E1E0(u32, u32);
void fn_8017E4A4(u32, u32);
s32 fn_8017CF04(u32);
extern u32 lbl_80386AA4;

void fn_8017B3E8(u32 arg0) {
    s32 var_r3;
    s32 var_r30;
    u32 temp_r3;

    var_r3 = fn_8017D0CC();
    if (var_r3 != 0) {
        var_r30 = 0;
        while (var_r30 < var_r3) {
            temp_r3 = fn_8017D054(arg0, (u32) var_r30);
            fn_8017E1E0(lbl_80386AA4, temp_r3);
            fn_8017E4A4(lbl_80386AA4, temp_r3);
            var_r30 += 1;
        }
        fn_8017CF04(arg0);
    }
}
