#include "types.h"
extern u32 fn_801DF968();

u32 fn_801DFB40(u32 arg0) {
    u32 temp_r31;

    temp_r31 = M2C_FIELD(arg0, u32 *, 0x40);
    fn_801D95B8(temp_r31, 0x4BU, (u32) fn_801DF968);
    return fn_801D95B8(temp_r31, 0x4CU, arg0);
}
