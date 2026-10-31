#include "types.h"

struct R {
    u8 pad[0x14];
    u32 f14;
};

class T {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual R* v08();
};

struct Arg1 {
    u8 pad[0x28];
    u8* base;
    T* t;
};

struct Arg0 {
    u32 f0;
    u32* f4;
};

extern "C" void* fn_8_47CCC(void* p, u32* q);
extern "C" void fn_8_48410(Arg0* a0, u8* base);

extern "C" void fn_8_48370(Arg0* a0, Arg1* a1) {
    u32 sp8 = a1->t->v08()->f14;
    if (sp8 != 0) {
        u8* p = (u8*)fn_8_47CCC(a1->base + 0x150, &sp8);
        a0->f0 = *(u32*)(p + 0x10);
        a0->f4 = *(u32**)(p + 0x14);
        if (a0->f4) ++*a0->f4;
    } else {
        fn_8_48410(a0, a1->base);
    }
}
