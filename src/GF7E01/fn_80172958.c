#include "types.h"

extern void fn_8015D25C(void *);
extern void fn_8015CDF8();
extern void fn_801729DC();
extern void fn_8015D214(void *);

void fn_80172958(u32 a, u32 b, u32 c, u32 d) {
    __declspec(align(16)) u8 buf[0x40];

    fn_8015D25C(buf);
    fn_8015CDF8();
    fn_801729DC(a, b, c, d);
    fn_8015D214(buf);
}
