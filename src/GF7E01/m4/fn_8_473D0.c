#include "types.h"

extern void fn_8_4714C(void *a, void *b, void *c, s32 d);

void fn_8_473D0(void *a, void *b, void *c)
{
    void *self = a;

    fn_8_4714C(a, b, c, 0);
    a = self;
}
