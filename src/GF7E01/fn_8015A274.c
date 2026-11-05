#include "types.h"

extern void *__restrict __GXData;

s32 fn_8015A274(s32 arg0) {
    s32 temp_r0;

    temp_r0 = M2C_FIELD(__GXData, s32 *, 0x4CC);
    M2C_FIELD(__GXData, s32 *, 0x4CC) = arg0;
    return temp_r0;
}
