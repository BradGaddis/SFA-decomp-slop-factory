#include "types.h"

class Base {
public:
    virtual u32 v0();
    virtual u32 v1();
    virtual u32 v2();
    virtual u32 v3();
    virtual u32 v4();
    virtual u32 v5();
    virtual u32 v6();
    virtual u32 f24();
    virtual ~Base();
};

class Obj : public Base {
public:
    u8 pad[0x20];
    Obj *sub;
    u8 pad2[8];
    s32 f30;
};

extern "C" Obj *fn_8017B568(u32);

extern "C" u32 fn_8017F968(u32 arg0) {
    Obj *o = fn_8017B568(arg0);
    Obj *s;

    if (o->f24() != 0) {
        return 0;
    }
    s = o->sub;
    if (s->f24() != 0) {
        switch (o->f30) {
        case 0xC:
            return 0xC;
        default:
            return 0;
        }
    }
    switch (*(s32 *)((u8 *)s + 4)) {
    case 0:
        return 0xE;
    case 3:
        return 0xD;
    default:
        return 0;
    }
}
