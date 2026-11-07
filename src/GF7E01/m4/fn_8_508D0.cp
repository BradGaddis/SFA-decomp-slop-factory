#include "types.h"
struct D { u8 pad[0x94]; s32 f94; };
class C {
public:
    s32 f0;
    u8 f4;
    u8 pad[3];
    virtual void v00();
    virtual void v01();
    virtual void v02();
};
extern "C" bool fn_8_508D0(C* a0, D* a1) { if (a0->f0 == a1->f94) { a0->v01(); if (!a0->f4) return 1; } return 0; }
