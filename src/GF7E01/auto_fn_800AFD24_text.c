#include "types.h"

extern void fn_8015CD34(void);
extern void fn_8015D214(u32);
extern void fn_8015D974(u32);
extern void fn_8015D25C(u32);
extern u32 fn_8015CD98(void);

u32 fn_800AFD24(u32 n, u32 arg1, u32 arg2) {
    u32 a;
    u32 b;
    s32 i;

    fn_8015CD34();
    b = arg1;
    a = arg2;
    for (i = 0; i < (s32)n; i++) {
        fn_8015D214(a);
        fn_8015D974(b);
        fn_8015D25C(a);
        a += 0x40;
        b += 0x40;
    }
    return fn_8015CD98();
}
