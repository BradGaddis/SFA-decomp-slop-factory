#include "types.h"

extern u32 fn_80181748(u32, u32);

u32 fn_8017CA10(u32 arg0, u32 *arg1) {
    u32 ret;

    ret = fn_80181748(arg0, arg1[7]);
    arg1[7] = 0;
    return ret;
}
