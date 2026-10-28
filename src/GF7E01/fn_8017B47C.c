#include "types.h"

s32 fn_8017D0CC();                                  /* extern */
extern u32 lbl_80386AA4;

u32 fn_8017B47C(u32 arg0) {
    s32 n;
    s32 i;
    u32 t;

    n = fn_8017D0CC();
    if (n != 0) {
        i = 0;
        while (i < n) {
            t = fn_8017D054(arg0, (u32) i);
            fn_8017E630(lbl_80386AA4, t);
            fn_8017E8DC(lbl_80386AA4, t);
            i += 1;
        }
        return (u32) fn_8017CF04(arg0);
    }
    return (u32) n;
}
