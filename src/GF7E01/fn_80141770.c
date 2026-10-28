#include "types.h"

extern u8 lbl_802DE7A8[];
extern s32 OSDisableInterrupts();
extern void OSRestoreInterrupts(s32);
extern void fn_80140898();

void fn_80141770(u32 a) {
    u8 *base = lbl_802DE7A8;
    u8 *p;
    s32 state;

    state = OSDisableInterrupts();
    *(u32 *)(base + 0x130) = a;
    p = *(u8 **)(base + 0x144);
    fn_80140898(*(u16 *)(base + 0xFA), *(u16 *)(base + 0xF6), p[0],
                *(u16 *)(p + 2), *(u16 *)(p + 4), *(u16 *)(p + 6),
                *(u16 *)(p + 8), *(u16 *)(p + 0xA), *(u32 *)(base + 0x130));
    OSRestoreInterrupts(state);
}
