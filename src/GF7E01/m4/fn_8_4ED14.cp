#define fn_8_fn_8_4ED14 fn_8_4ED14
#include "types.h"

struct Unk4 { u32 x; };
class Dyn : public Unk4 {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02(u32 v);
    virtual void v03(u32 v);
    virtual void v04(u32 v);
    virtual void v05(u32 v);
    virtual void v06(u32 v);
    virtual void v07(u32 v);
};
struct Obj { u8 pad[0xd8]; Dyn* fD8; };
struct A { u8* f0; u8 pad[0x1c]; u8* f20; };
struct Node { u32 f0; u32 f4; };
struct Self { u8 pad0[0xc]; Obj* in; u8 pad1[0x10]; A* a; u8 pad2[0x94]; Node* cur; };

extern "C" void fn_8_fn_8_4ED14(Self* self) {
    Node* cur = self->cur;
    Obj* in = self->in;
    A* a = self->a;
    u8* base = a->f0;
    u32 off = *(u32*)(a->f20 + cur->f4 * 8 + 4);
    Dyn* d = in->fD8;
    if (d != 0) {
        d->v02(*(u32*)(base + off));
    }
    self->cur = cur + 1;
}
