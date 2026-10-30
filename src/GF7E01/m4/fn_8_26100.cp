#include "types.h"

class B {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
};

struct T { u8 pad[8]; B* f8; };
struct S { u8 pad[0x144]; u32 f144; T* f148; };

extern "C" void fn_8_39790(void*, void*, void*);

extern "C" void fn_8_26100(S* self) {
    void* tmp = self->f148;
    u32 out;
    fn_8_39790(&out, (u8*)self + 0x144, &tmp);
    self->f148->f8->v08();
}
