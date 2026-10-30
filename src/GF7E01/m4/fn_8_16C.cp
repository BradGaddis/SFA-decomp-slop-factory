#include "types.h"

class Inner {
public:
    virtual s32 v00();
    virtual s32 v01();
    virtual s32 v02();
    virtual s32 v03();
    virtual s32 v04();
    virtual s32 v05();
    virtual s32 v06();
    virtual s32 v07();
    virtual s32 v08();
    virtual s32 v09();
    virtual s32 v10();
    virtual s32 v11();
    virtual s32 v12();
};

extern "C" void fn_8_16C(u8 *self) {
    Inner *o = *(Inner **) (self + 0xc);
    *(s32 *) (self + 0x18) = o->v12();
}
