#include "types.h"

extern u32 __GXData;
void fn_801585F8(u32 a) {
    u32 gx = __GXData;
    u32 v = __rlwinm(a, 31, 31, 31);
    v = __rlwimi(v, a, 1, 30, 30);
    *(u32 *)(gx + 0x204) = __rlwimi(*(u32 *)(gx + 0x204), v, 14, 16, 17);
    *(u32 *)(gx + 0x5AC) = *(u32 *)(gx + 0x5AC) | 4;
}
