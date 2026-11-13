#include "types.h"
typedef struct { u32 a; u32 b; u32 c; u32 d; } T16;
typedef struct { u8 pad[0x28]; void* f28; void* f2c; u32 unk30; void* f34; } Obj;
typedef struct { void* o0; u32 pad; void* o1; } Q;
typedef void (*Fn54)(T16*, void*, void*, void*);
typedef int (*Fn60)(void*);
typedef int (*Fn28)(void*);
extern void fn_8_27C08(void*, int, T16, int);
extern void fn_8_7634(void*, int);

void fn_8_3258C(void* __restrict self, Obj* __restrict b) {
    void *self_ = self;
    T16 tmp;
    Q* q = (Q*)b->f34;
    void* o1 = q->o1;
    int r;
    (*(Fn54*)(*(u8**)q->o0 + 0x54))(&tmp, q->o0, b->f28, b->f34);
    r = (*(Fn60*)(*(u8**)o1 + 0x60))(o1);
    fn_8_27C08(b->f28, (*(Fn28*)(*(u8**)b->f2c + 0x28))(b->f2c), tmp, r);
    fn_8_7634(self_, 0);
}
