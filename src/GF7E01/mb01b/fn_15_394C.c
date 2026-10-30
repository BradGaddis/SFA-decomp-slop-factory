#include "types.h"

extern void fn_8015D214(void *);
extern void fn_80011CCC(void *, void *);
extern void fn_8015D974(void *);
extern void fn_8003D8A8(void *);
extern void fn_80025C58(void *);

void fn_15_394C(u8 *self) {
    u8 *p;
    u8 *q;
    u8 buf[0x40] __attribute__((aligned(16)));

    p = *(u8 **)(self + 0x10);
    q = *(u8 **)(p + 0x10);
    fn_8015D214(p + 0x40);
    fn_80011CCC(buf, *(u8 **)(p + 0x134) + 0x60);
    fn_8015D974(buf);
    fn_8003D8A8(self + 0x40);
    if (*(u8 *)(q + 0x12E) != 0) {
        *(u16 *)(self + 6) |= 2;
        fn_80025C58(self);
    } else {
        *(u16 *)(self + 6) &= ~2;
    }
}
