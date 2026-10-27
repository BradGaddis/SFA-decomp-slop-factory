#include "types.h"

class CBase {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
};

extern "C" void fn_800D5654(u8 *arg0, u32 arg1) {
    s32 i;

    if (arg1 != 0) {
        for (i = 0; i < *(u8 *)(arg0 + 0x1D6); i++) {
            CBase *obj = (CBase *)(*(u32 *)(arg0 + 0x1D8) + *(u16 *)(arg0 + 0x1D4) * i);
            obj->v7();
        }
    }
}
