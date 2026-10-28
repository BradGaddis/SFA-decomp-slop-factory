#include "types.h"

extern void fn_8015D25C(void *);
extern void fn_8015CDF8(void);
extern void fn_8015D840(f32, f32, f32);
extern void fn_80170E7C(void *);
extern void fn_8015D214(void *);

void fn_80170E18(f32 *p) {
    u8 __attribute__((aligned(16))) mtx[0x40];

    fn_8015D25C(mtx);
    fn_8015CDF8();
    fn_8015D840(p[0], p[1], p[2]);
    fn_80170E7C(p);
    fn_8015D214(mtx);
}
