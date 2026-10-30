#include "types.h"

class Inner {
public:
    virtual s32 v00();
    virtual s32 v01();
};

extern "C" void fn_8_2648(u8 *self, u8 *arg) {
    *(void **) (self + 0x0) = arg;
    *(s32 *) (self + 0xc) =
        (*(u32 *) (*(u8 **) (arg + 0xc) + 0x28) & 1)
        ? *(s32 *) (arg + 0xdc) : 0;
    Inner *p = *(Inner **) (self + 0xc);
    if (p) p->v01();
}
