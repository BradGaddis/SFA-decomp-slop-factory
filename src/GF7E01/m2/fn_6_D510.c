#include "types.h"

extern const f32 lbl_6_rodata_514;
extern void fn_8_4144(u32, s32, s32, s32);
extern void fn_8_4174(u32, s32, s32);

void fn_6_D510(u8 *self, s32 arg)
{
    u32 *p = *(u32 **)(self + 0x1D4);

    if (p == 0)
        return;
    if (p[0] == 0)
        return;
    *(s32 *)(self + 0x98) = arg;
    fn_8_4144(*(u32 *)(*(u32 *)(self + 0x1D4)), 0,
              *(s16 *)(*(u32 *)(*(u32 *)(self + 0x1D4) + 0x10)
                       + *(s32 *)(self + 0x98) * 0x10) - 1, 0);
    fn_8_4174(*(u32 *)(*(u32 *)(self + 0x1D4)), 0, 0);
    *(s32 *)(self + 0x90) = *(s16 *)(*(u32 *)(*(u32 *)(self + 0x1D4) + 0x10)
                                     + *(s32 *)(self + 0x98) * 0x10) - 1;
    *(s32 *)(self + 0x88) = 0;
    if (arg == 0)
        *(f32 *)(self + 0xB8) = lbl_6_rodata_514;
}
