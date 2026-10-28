#include "types.h"

#define WGPIPE8 (*(volatile u8 *)0xCC008000)
#define WGPIPE32 (*(volatile u32 *)0xCC008000)

extern u32 __GXData;
void fn_80158570(u8 a, u32 b) {
    u32 gx = __GXData;
    *(u32 *)(gx + 0x7C) = __rlwimi(*(u32 *)(gx + 0x7C), a, 8, 16, 23);
    *(u32 *)(gx + 0x7C) = __rlwimi(*(u32 *)(gx + 0x7C), b, 19, 10, 12);
    WGPIPE8 = 0x61;
    WGPIPE32 = *(u32 *)(gx + 0x7C);
    *(volatile u16 *)(gx + 2) = 0;
}
