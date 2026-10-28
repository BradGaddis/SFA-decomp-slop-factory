#include "types.h"

extern "C" {

class CBase {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
};

extern "C" M2C_UNK fn_800D6E48(void *, s32);

void fn_800D8D5C(u8 *arg0) {
    ((CBase *) arg0)->v1C();
    if (M2C_FIELD(arg0, s32 *, 0x1C) & 0x10000) {
        fn_800D6E48(arg0 + 0x14, M2C_FIELD(arg0, s32 *, 0x10));
    }
}

}
