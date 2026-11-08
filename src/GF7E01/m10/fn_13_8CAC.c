#include "types.h"

extern u8 lbl_13_bss_478[];
extern void fn_8001FD28(void *);
extern void fn_800932F4(u32, u8 *, s32, u8 *, u8 *);
extern void fn_8001FCF0(void *);

void fn_13_8CAC(u8 *arg0)
{
    u8 *base = lbl_13_bss_478;

    fn_8001FD28(arg0);
    fn_800932F4(*(u32 *)(arg0 + 0xA8), arg0 + 0x40,
                *(s16 *)(base + 0x1930),
                base + 0x10EC, base + 0x150C);
    fn_8001FCF0(arg0);
}
