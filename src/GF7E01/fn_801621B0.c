#include "types.h"

u32 fn_80169320(u32);
u32 fn_801626CC(u32, u32, f32);

u32 fn_801621B0(u32 arg0, f32 farg0) {
    u32 r = fn_80169320(arg0);

    if (r == 0 ? 0 : 1) {
        return fn_801626CC(r, 0, farg0);
    }
    return r;
}
