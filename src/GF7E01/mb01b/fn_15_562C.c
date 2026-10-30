#include "types.h"

extern void fn_8015D214(void *);
extern void fn_80011CCC(void *, void *);
extern void fn_8015D974(void *);
extern void fn_8003D8A8(void *);

void fn_15_562C(u8 *self) {
    u8 *p;
    u8 buf[0x40] __attribute__((aligned(16)));

    p = *(u8 **)(self + 0x10);
    fn_8015D214(p + 0x40);
    fn_80011CCC(buf, *(u8 **)(p + 0x134) + 0xF0);
    fn_8015D974(buf);
    fn_8003D8A8(self + 0x40);
}
