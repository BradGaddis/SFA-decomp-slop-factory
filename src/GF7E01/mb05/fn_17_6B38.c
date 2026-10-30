#include "types.h"

extern void fn_80162610(s32);
extern void fn_800932F4(void *, void *, s32, void *, void *);

void fn_17_6B38(u8 *p) {
    fn_80162610(0);
    fn_800932F4(*(void **)(p + 0xA8), p + 0x40, *(s16 *)(p + 0x118),
                p + 0x138, (u8 *)*(void **)(p + 0x110) + 0x38);
}
