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
};
extern "C" void fn_8_261C(s32, s32, void *);

extern "C" void fn_8_4E9A8(u8 *self, s32 i) {
    s32 id = ((s32 *) (self + 0xfc))[i];
    if (id != -1) {
        Inner *p = *(Inner **) (self + 0x10);
        fn_8_261C(p->v08(), id, self);
    }
}
