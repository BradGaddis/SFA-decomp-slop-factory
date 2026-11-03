#include "types.h"
struct N { N* f0; N* f4; u32 f8; };
struct S { N* f0; };

extern "C" void fn_8_42020(S* self) {
    N* p = self->f0->f4;
    if (p != 0) {
        while (p->f0 != 0) p = p->f0;
        self->f0 = p;
        return;
    }
    N* r;
    N* q;
    goto L54;
L50:
    self->f0 = r;
L54:
    q = self->f0;
    r = (N*)(q->f8 & ~1);
    if (q != r->f0) goto L50;
    self->f0 = r;
}
