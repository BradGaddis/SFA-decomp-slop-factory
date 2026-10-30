#include "types.h"

extern void fn_8015D214(void *);
extern void fn_80011CCC(void *, void *);
extern void fn_8015D974(void *);
extern void fn_8003D8A8(void *);

void fn_14_360C(u8 *self) {
    u8 buf[0x40] __attribute__((aligned(16)));

    fn_8015D214(*(u8 **)(self + 0x10) + 0x40);
    fn_80011CCC(buf, *(u8 **)(self + 0x10) + 0x184);
    fn_8015D974(buf);
    fn_8003D8A8(self + 0x40);
}
