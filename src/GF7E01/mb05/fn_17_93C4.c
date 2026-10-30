#include "types.h"

extern void fn_8015D214(void *);
extern void fn_80011CCC(void *, void *);
extern void fn_8015D974(void *);
extern void fn_8003D8A8(void *);

void fn_17_93C4(u8 *p) {
    u8 *q = *(u8 **)(p + 0x10);
    u8 buf[0x40] __attribute__((aligned(16)));
    fn_8015D214(q + 0x40);
    fn_80011CCC(buf, q + 0x1C8);
    fn_8015D974(buf);
    fn_8003D8A8(p + 0x40);
}
