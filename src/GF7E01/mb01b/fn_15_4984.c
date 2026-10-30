#include "types.h"

extern void fn_8001FD28(void *);
extern void fn_8015D214(void *);
extern void fn_801621B0(void *, f32);
extern void fn_8001FCF0(void *);

void fn_15_4984(u8 *self) {
    fn_8001FD28(self);
    fn_8015D214(self + 0x40);
    fn_801621B0(*(void **)(self + 0xA8), *(f32 *)(self + 0x100));
    fn_8001FCF0(self);
}
