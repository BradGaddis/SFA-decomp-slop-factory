#include "types.h"

struct V {
    virtual u32 v0(u32);
    virtual void v1();
    virtual u32 v2(u32);
    virtual u32 v3(u32);
};

struct W {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fC;
    u32 f10;
};

struct S {
    u8 pad[0x10];
    V* f10;
    u8 pad14[0xa4];
    W* fB8;
};

extern "C" void* fn_801EF850(void*, s32, void*, void*, s32);
extern "C" u32 lbl_8_data_2774[];
extern "C" u32 lbl_8_data_2760[];

extern "C" void fn_8_4ED90(S* self) {
    W* p = self->fB8;
    u32 r = self->f10->v2(p->f4);
    u32* t = (u32*) (void*) fn_801EF850((void*) r, 8, lbl_8_data_2774, lbl_8_data_2760, 0);
    if (t) t[(p->f8) + 63] = p->fC;
    self->fB8 = (W*) ((u8*) p + 0x10);
}
