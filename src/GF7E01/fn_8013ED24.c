#include "types.h"

extern s32 autoInvalidation_803857F4;

s32 fn_8013ED24(s32 arg0) {
    s32 temp_r0;

    temp_r0 = autoInvalidation_803857F4;
    autoInvalidation_803857F4 = arg0;
    return temp_r0;
}
