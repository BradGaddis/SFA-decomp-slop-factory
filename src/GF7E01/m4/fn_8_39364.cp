#include "types.h"

class Iface {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual u32 v05();
};

extern "C" bool fn_8_39364(Iface *a, Iface *b) {
    u32 x = a->v05();
    u32 y = b->v05();
    return y == x;
}
