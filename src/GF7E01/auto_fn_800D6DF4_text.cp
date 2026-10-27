#include "types.h"

extern const f32 lbl_80389470;

class Obj {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(s32, s32, s32, s32);
    s32 f4;
    s32 f8;
    f32 fC;
};

extern "C" void fn_800D6DF4(Obj *arg0, s32 arg1) {
    arg0->f4 = arg1;
    arg0->fC = lbl_80389470;
    arg0->v5(0xFF, 0xFF, 0xFF, 0xFF);
}
