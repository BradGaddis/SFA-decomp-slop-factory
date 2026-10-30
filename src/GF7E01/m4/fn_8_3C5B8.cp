#include "types.h"

struct S { u32 f0; u32 len; u32* buf; };

extern "C" void fn_8_3B7DC(S*, u32*, u32, void*);
extern "C" void fn_8_4A1C4(S*, u32*, u32*);

extern "C" void fn_8_3C5B8(S* self, u32 n, void* c) {
    if (n > self->len) fn_8_3B7DC(self, self->buf + self->len, n - self->len, c);
    else if (n < self->len) fn_8_4A1C4(self, self->buf + n, self->buf + self->len);
}
