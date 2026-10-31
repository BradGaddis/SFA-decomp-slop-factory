#include "types.h"

class T {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual s32 v08();
};

struct A1 {
    u8 pad[0x28];
    s32 f28;
    T* f2c;
    u8 pad2[4];
    s32* f34;
};

extern "C" s32 fn_8_47244(s32, s32, s32, s32, s32);
extern "C" s32 fn_8_4AB4(s32);
extern "C" s32 fn_8_4EA0C(s32, s32);
extern "C" void fn_8_4EA1C(s32, s32, s32);
extern "C" void fn_8_7634(s32, s32);
extern "C" void* fn_801EF850(s32, s32, void*, void*, s32);
extern u8 lbl_8_data_1464[];
extern u8 lbl_8_data_FF0[];

extern "C" void fn_8_4714C(s32 a0, A1* a1, s32 a2, s32 a3) {
    s32 r;
    s32 t = a1->f2c->v08();
    if (a2 == 0) {
        r = fn_8_4AB4(0x2C);
        if (r != 0) {
            r = fn_8_47244(r, a1->f28, fn_8_4EA0C(t, a3), 0, 0);
        }
        fn_8_7634(a0, r);
        return;
    }
    u8* p = (u8*)fn_801EF850(*a1->f34, 0, lbl_8_data_1464, lbl_8_data_FF0, 0);
    if (p == 0) {
        fn_8_4EA1C(t, a3, -1);
    } else {
        fn_8_4EA1C(t, a3, *(s32*)(p + 0x1C));
    }
    fn_8_7634(a0, 0);
}
