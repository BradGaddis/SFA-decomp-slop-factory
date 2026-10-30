#include "types.h"

extern "C" void fn_8_7634(void *, void *);
extern "C" void fn_8_48020(void *, void *, void *);
extern "C" void fn_8_47DA8(void *, void *, void *);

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
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void* v22();
};

struct Wrap {
    Inner *f0;
};

struct Src {
    u8 pad[0x28];
    void *f28;
    Inner *f2c;
    u8 pad2[4];
    Wrap *f34;
};

extern "C" void fn_8_47CF0(void *dst, Src *a2) {
    void *o = a2->f2c->v08();
    void *q = a2->f34->f0->v08();
    if (q != 0) {
        fn_8_48020(a2->f28, o, q);
    } else {
        fn_8_47DA8(a2->f28, o, a2->f34->f0->v22());
    }
    fn_8_7634(dst, 0);
}
