#include "types.h"

extern void fn_8_3B7D8(void *, void *);
extern void fn_8_4AFDC(void *, void *, void *, void *, void *);

void *fn_8_3B768(void *a, u8 *__restrict b) {
    u8 sp16[8];
    volatile u8 x[4];
    u8 r8;

    *(s32 *)((u8 *)a + 4) = *(s32 *)(b + 4);
    fn_8_3B7D8(sp16, a);
    {
        u8 *p8;
        u32 n;
        p8 = *(u8 **)(b + 8);
        n = *(u32 *)b;
        r8 = x[0];
        fn_8_4AFDC(a, p8, p8 + n, sp16, &r8);
    }
    return a;
}
