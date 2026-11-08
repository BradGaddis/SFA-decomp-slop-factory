#include "types.h"

typedef struct {
    u32 a, b, c, d;
} Q;

extern void *fn_80169320(u32 arg0);
extern void fn_801672D8(void *p, u32 a, Q q);

void fn_80162468(u32 arg0, u32 arg1, Q *__restrict arg2)
{
    void *p;

    p = fn_80169320(arg0);
    if (p != 0) {
        fn_801672D8(p, arg1, *arg2);
    }
}
