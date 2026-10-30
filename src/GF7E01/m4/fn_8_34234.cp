#include "types.h"

extern "C" void fn_8_7634(void *, void *);
extern "C" void fn_8_4E02C(void *);

class VObj;

class Inner {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void* v08();
};

struct Src {
    u8 pad[0x2C];
    Inner *f2c;
};

struct Obj {
    u8 pad[0x99];
    u8 b99;
    u8 b9A;
    u8 pad2;
    u32 w9C;
};


extern "C" void fn_8_34234(void *dst, Src *a2) {
    Obj *o = (Obj *)a2->f2c->v08();
    fn_8_4E02C(o);
    fn_8_7634(dst, 0);
}
