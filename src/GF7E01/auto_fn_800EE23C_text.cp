#include "types.h"

extern "C" {
extern f32 lbl_803898F0;
}

class UnkClass {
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

extern "C" void fn_800EE23C(void *arg0) {
    ((UnkClass *)arg0)->v1C();
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) lbl_803898F0;
}
