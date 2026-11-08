#include "types.h"

struct Base {
    virtual void d0(void);
    virtual void d1(void);
    virtual void d2(void);
    virtual void d3(void);
    virtual void d4(void);
    virtual void d5(void);
    virtual void v0(void*);
};

struct S : Base {
    u8 pad[8];
    u32 fC;
    u32 f10;
    u8 pad2[8];
    void** f1C;
};

extern "C" void* fn_801EF850(void*, s32, void*, void*, s32);
extern "C" u32 lbl_8_data_2624[];
extern "C" u32 lbl_8_data_1ED4[];

extern "C" void fn_8_417B4(S* self) {
    u8* end = (u8*)self->f10 + self->fC;
    u8* p = (u8*) self->f10;
    void** q = self->f1C;
    while (p != end) {
        if ((s8)*p == 0) {
            void* t = fn_801EF850(*q, 8, lbl_8_data_2624, lbl_8_data_1ED4, 0);
            if (t) self->v0(t);
            *q = 0;
        }
        p++;
        q++;
    }
}
