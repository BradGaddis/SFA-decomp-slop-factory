#include "types.h"
struct S { u32 f0; u32 len; u8* buf; };
extern "C" void fn_8_4B95C(S*, u8*, u32, void*);
extern "C" void fn_8_4A140(S*, u8*, u8*);
extern "C" void fn_8_3CB5C(S* self, u32 n, void* c) {
    if (n > self->len) fn_8_4B95C(self, self->buf + self->len, n - self->len, c);
    else if (n < self->len) fn_8_4A140(self, self->buf + n, self->buf + self->len);
}
