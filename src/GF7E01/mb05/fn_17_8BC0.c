#include "types.h"

extern void fn_8001FD28(void *);
extern void fn_800932F4(void *, void *, s32, void *, void *);
extern void fn_8001FCF0(void *);

void fn_17_8BC0(u8 *p) {
    fn_8001FD28(p);
    fn_800932F4(*(void **)(p + 0xA8), p + 0x40, *(s16 *)(p + 0x118),
                p + 0x138, (u8 *)*(void **)(p + 0x110) + 0x38);
    fn_8001FCF0(p);
}
