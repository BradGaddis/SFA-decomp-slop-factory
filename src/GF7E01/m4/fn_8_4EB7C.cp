#include "types.h"

typedef struct Node Node;

class A {
public:
    virtual void v0();
    virtual void v1();
    virtual u32 v2(u32);
    virtual void v3(u32, Node *);
    virtual void v4();
    virtual void v5();
    virtual void v6(u32);
    virtual Node *v7(u32);
};

typedef struct Arg {
    u8 pad[4];
    u32 f4;
    s32 f8;
} Arg;

typedef struct P {
    u8 *f0;
    u8 pad[0x1C];
    u8 *f20;
} P;

struct Node {
    Arg *f0;
    u32 f4;
    u8 pad[0x1C];
    void *f24;
    Node *f28;
    Node *f2c;
};

typedef struct Self {
    u8 pad[0x10];
    A *f10;
    u8 pad2[0xC];
    P *f20;
    u8 pad3[0x8C];
    Node *fb0;
    Node *fb4;
} Self;

extern u8 lbl_8_data_2760[];
extern u8 lbl_8_data_2774[];

extern "C" u32 fn_801EF850(u32, s32, u8 *, u8 *, s32);

extern "C" void fn_8_4EB7C(Self *self, u32 arg1, Arg *a, u32 arg3) {
    P *p;
    u8 *q;
    s32 inner;
    u32 r = self->f10->v2(a->f4);
    p = self->f20;
    q = p->f0;
    inner = *(s32 *)(p->f20 + a->f8 * 8 + 4);
    r = fn_801EF850(r, 8, lbl_8_data_2774, lbl_8_data_2760, 0);
    if (r != 0) {
        self->f10->v6(r);
    }
    Node *node = self->f10->v7(*(u32 *)(q + inner));
    if (node != NULL) {
        node->f0 = a;
        node->f4 = arg3;
        node->f24 = self;
        self->f10->v3(a->f4, node);
        node->f28 = 0;
        node->f2c = self->fb4;
        if (self->fb4 != 0) {
            self->fb4->f28 = node;
        }
        self->fb4 = node;
        if (self->fb0 == 0) {
            self->fb0 = self->fb4;
        }
    }
}
