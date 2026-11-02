#include "types.h"

extern void *__GXData;

u32 fn_80159018(u32 arg0) {
    M2C_FIELD(__GXData, s32 *, 0x1EC) = (s32) ((M2C_FIELD(__GXData, s32 *, 0x1EC) & ~0x180) | ((arg0 << 7) & 0x180));
    return arg0;
}
