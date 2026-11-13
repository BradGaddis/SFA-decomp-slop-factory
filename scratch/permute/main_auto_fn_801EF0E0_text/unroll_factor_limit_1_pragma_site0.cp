#pragma ppc_unroll_factor_limit 1
#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" {
extern "C" u8 lbl_80298498[];
extern "C" void free(void *);
}
extern "C" s32 fn_801EF0E0(u32 *arg0, s16 arg1) throw() {
    if (arg0 != 0) {
        arg0[0] = (u32)lbl_80298498;
        if (arg1 > 0 && arg0 != 0) {
            free(arg0);
        }
    }
    return (s32)arg0;
}
