#include "types.h"

extern void fn_80162610(u32);
extern void fn_800932F4(void *, void *, s32, void *, void *);

void fn_14_13E8(u8 *self) {
    fn_80162610(0);
    fn_800932F4(*(void **)(self + 0xA8), self + 0x40, *(s16 *)(self + 0xD4),
                self + 0xF4, (u8 *)*(u32 *)(self + 0xC0) + 0x38);
}
