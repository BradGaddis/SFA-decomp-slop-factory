#include "types.h"

u32 fn_801D946C(void *, u32);

s32 fn_801D7320(u32 arg0, s32 arg1, s32 arg2) {
    void *var_r31;
    u32 var_r3;

    var_r31 = (void *) (arg0 + 0x950);
    M2C_FIELD(arg0, s32 *, 0x954) += arg1;
    var_r3 = fn_801D946C((void *) arg0, 0x25);
    if (var_r3 != 0U) {
        return ((s32 (*)(u32, s32, void *)) var_r3)(arg0, arg2, var_r31);
    }
    return var_r3;
}
