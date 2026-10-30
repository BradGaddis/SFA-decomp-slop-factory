#include "types.h"

extern void fn_8001FD28(void *);
extern void fn_800932F4(void *, void *, s32, void *, void *);
extern void fn_8001FCF0(void *);

void fn_15_2CAC(u8 *self) {
    fn_8001FD28(self);
    fn_800932F4(*(void **)(self + 0xA8), self + 0x40, *(s16 *)(self + 0x10C),
                *(void **)(self + 0x134), *(void **)(self + 0x130));
    fn_8001FCF0(self);
}
