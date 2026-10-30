#include "types.h"

class Inner {
public:
    virtual u32 v00();
    virtual u32 v01();
    virtual u32 v02();
    virtual u32 v03();
    virtual u32 v04();
    virtual u32 v05();
    virtual u32 v06();
    virtual u32 v07();
    virtual u32 v08();
    virtual u32 v09();
    virtual u32 v10();
};

extern "C" void fn_8_1214(u8 *self) {
    Inner *p = *(Inner **) (self + 0xc);
    u32 r = p->v10();
    if (r) *(u32 *) (self + 0x18) = (u32) r;
}
