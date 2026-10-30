#include "types.h"

extern void fn_8001FD28(void *);
extern void fn_800932F4(void *, void *, s32, void *, void *);
extern void fn_8001FCF0(void *);

void fn_14_1EEC(u8 *self) {
    fn_8001FD28(self);
    fn_800932F4(*(void **)(self + 0xA8), self + 0x40, *(s16 *)(self + 0x11C),
                *(void **)(self + 0x140), *(void **)(self + 0x13C));
    fn_8001FCF0(self);
}
