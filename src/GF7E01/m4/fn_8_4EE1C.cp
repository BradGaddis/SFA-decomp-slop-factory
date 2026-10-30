#include "types.h"

class Inner {
public:
    virtual s32 v00(s32);
    virtual s32 v01(s32);
    virtual s32 v02(s32);
    virtual s32 v03(s32);
    virtual s32 v04(s32);
    virtual s32 v05(s32);
    virtual s32 v06(s32);
    virtual s32 v07(s32);
    virtual s32 v08(s32);
    virtual s32 v09(s32);
};

extern "C" void fn_8_4EE1C(u8 *self) {
    Inner *p = *(Inner **) (self + 0x10);
    u8 *it = *(u8 **) (self + 0xb8);
    p->v09(*(s32 *) (it + 0x4));
    *(u8 **) (self + 0xb8) = it + 8;
}
