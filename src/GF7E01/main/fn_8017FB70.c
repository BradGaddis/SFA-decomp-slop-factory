#include "types.h"

extern void fn_8015D25C(void *);
extern void fn_8015D1C4();
extern void fn_8017FC58();
extern void fn_8015D214(void *);

void fn_8017FB70(u32 a, u32 b, u32 c) {
    __declspec(align(16)) u8 buf[0x40];

    fn_8015D25C(buf);
    fn_8015D1C4();
    fn_8017FC58(a, b, c);
    fn_8015D214(buf);
}
