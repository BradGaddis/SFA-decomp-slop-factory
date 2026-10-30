#include "types.h"

typedef struct N {
    struct N *f0;
    struct N *f4;
} N;

extern u8 lbl_802FB050[];

void fn_80175880(N *n, s32 idx)
{
    N *p = n->f0;
    u8 *base = lbl_802FB050;
    u8 *slot = *(u8 **) (base + 0x20) + idx * 8;
    N *q = *(N **) (slot + 4);

    if (q == 0) {
        *(N **) slot = p;
    } else {
        q->f4 = p;
    }
    n = (N *) ((u8 *) n + 4);
    *(u32 *) ((u8 *) n + 4) = 0;
    *(N **) (slot + 4) = n;
}
