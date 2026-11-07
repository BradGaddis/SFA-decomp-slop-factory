#include "types.h"

extern void fn_801BC994(void *, u32, void *, void *, void *);
extern void fn_801BC320(void *, void *, u32);

void fn_801BCB34(u8 *arg0) {
    u32 sp8[2];
    u8 *q = arg0 + 0x264;
    u8 *p = arg0 + 0x110;

    fn_801BC994(arg0, *(u32 *)(arg0 + 0x118), sp8, q, arg0 + 0x2EC);
    fn_801BC994(arg0, *(u32 *)(p + 0xC), sp8, q + 0x10, arg0 + 0x310);
    *(u32 *)(arg0 + 0x124) = *(u32 *)(arg0 + 0x294) + sp8[0];
    *(u32 *)(arg0 + 0x12C) = *(u32 *)(arg0 + 0x298) + sp8[0];
    *(u32 *)(arg0 + 0x134) = *(u32 *)(arg0 + 0x29C) + sp8[1];
    *(u32 *)(arg0 + 0x13C) = *(u32 *)(arg0 + 0x134) + 8;
    *(u32 *)(arg0 + 0x144) =
        *(u32 *)(arg0 + 0x134) + (*(s16 *)(arg0 + 0x2A2) << 3);
    *(u32 *)(arg0 + 0x14C) = *(u32 *)(arg0 + 0x144) + 8;
    fn_801BC320(p, arg0 + 0x120, *(u32 *)(arg0 + 0x348));
}
