#include "types.h"

typedef struct Buf {
    u8 *begin;
    u8 *end;
    u32 n;
} Buf;

typedef struct Obj {
    u8 *a;
    u8 *b;
    Buf s0;
    Buf s1;
} Obj;

static inline void assign(Buf *b, u8 *p, u32 n) {
    u8 *q;
    u8 *e;
    u8 *t;

    e = b->end;
    q = b->begin;
    while (q != e) {
        q += 8;
    }
    b->begin = p;
    b->end = p;
    b->n = n;
    t = b->end;
    b->end = b->begin + b->n * 8;
    if (t > b->end) {
        for (q = b->end; q != t; q += 8) {
        }
    }
}

void fn_8_35D8(Obj *self, u8 *a, u8 *b) {
    self->a = a;
    self->b = b;
    self->s0.begin = 0;
    self->s0.end = 0;
    self->s0.n = 0;
    self->s1.begin = 0;
    self->s1.end = 0;
    self->s1.n = 0;

    assign(&self->s0, (u8 *)*(u32 *)self->a + *(u32 *)(self->b + 0xc),
           *(u32 *)(self->b + 0x10));
    assign(&self->s1, (u8 *)*(u32 *)self->a + *(u32 *)(self->b + 4),
           *(u32 *)(self->b + 8));
}
