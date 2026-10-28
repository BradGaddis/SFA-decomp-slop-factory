#include "types.h"

extern u32 lbl_80386AA4;
u32 fn_8017D574(u32, u32, u32);
u32 fn_8017CB8C(u32);

u32 fn_8017A648(u32 arg0, u32 arg1) {
    if (fn_8017D574(lbl_80386AA4, arg0, arg1) == 0) {
        return 0U;
    }
    return fn_8017CB8C(arg1) != 0;
}
