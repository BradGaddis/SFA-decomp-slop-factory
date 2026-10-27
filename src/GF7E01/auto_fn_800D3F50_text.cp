#include "types.h"

extern "C" u32 fn_800D3E08(void *);

class Item {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    u8 pad[0x20];
};

typedef struct {
    u8 pad00[0x10];
    u32 *f10;
    u8 pad14[0x1C0];
    u16 f1D4;
    u8 f1D6;
    u8 pad1D7;
    u8 *f1D8;
} Obj;

extern "C" s32 fn_800D3F50(Obj *arg0) {
    u32 v = *arg0->f10;
    s32 i;
    if (v != 0xFFFFFFFF) {
        for (i = 0; i < arg0->f1D6; i++) {
            ((Item *) (arg0->f1D8 + arg0->f1D4 * i))->v7();
        }
        v = fn_800D3E08(arg0);
    }
    return v;
}
