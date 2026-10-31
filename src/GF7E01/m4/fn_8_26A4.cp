#include "types.h"

extern "C" void fn_8_25F0(void *dst, u32 a, void *b);

class Base {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void *v08();
};

extern "C" void fn_8_26A4(u8 *self, u32 mask) {
    u8 *end;
    s32 flag = mask & 0x1000;
    s32 lo = mask & 0xff;
    u8 *p = *(u8 **)(self + 0x10);
    u32 bits = mask;

    end = *(u8 **)(self + 0x14);
    for (; p != end; p += 8) {
        u32 id = *(u32 *)p;

        if ((id & bits) == 0) {
            continue;
        }
        if (flag != 0 && (s32)(id & 0xff) != lo) {
            continue;
        }
        fn_8_25F0(((Base *)*(u8 **)(*(u8 **)(self + 0x24) + 0x10))->v08(),
                  *(u32 *)(p + 4), self);
    }
}
