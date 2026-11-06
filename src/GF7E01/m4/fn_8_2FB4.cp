#include "types.h"

extern "C" void fn_801EF1DC(void *, void *, s32, s32);
extern "C" void fn_801778A0(void *);
extern "C" void fn_8_3120(void);

class CObj {
public:
    virtual void f0(void *);
    virtual void f1(void *);
    virtual void f2(void *);
    virtual void f3(void *);
    virtual void f4(void *);
    virtual void f5(void *);
    virtual void f6(void *);
    virtual void f7(void *);
};

extern "C" u8 *fn_8_2FB4(u8 *obj, s16 n) {
    u8 *p;
    u8 *e;
    void *x;
    if (obj) {
        x = *(void **)(obj + 0xE4);
        if (x) {
            CObj *c = *(CObj **)(obj + 0xD0);
            c->f5(x);
        }
        if (&obj[8]) {
            fn_801EF1DC(obj + 0x64, (void *)fn_8_3120, 12, 9);
            if (&obj[0x58]) {
                e = *(u8 **)(obj + 0x5C);
                for (p = *(u8 **)(obj + 0x58); p != e; p += 4) { }
            }
            if (&obj[0x4C]) {
                e = *(u8 **)(obj + 0x50);
                for (p = *(u8 **)(obj + 0x4C); p != e; p += 4) { }
            }
            if (&obj[0x40]) {
                e = *(u8 **)(obj + 0x44);
                for (p = *(u8 **)(obj + 0x40); p != e; p += 4) { }
            }
            if (&obj[0x34]) {
                e = *(u8 **)(obj + 0x38);
                for (p = *(u8 **)(obj + 0x34); p != e; p += 12) { }
            }
            if (&obj[0x28]) {
                e = *(u8 **)(obj + 0x2C);
                for (p = *(u8 **)(obj + 0x28); p != e; p += 8) { }
            }
            if (&obj[0x1C]) {
                e = *(u8 **)(obj + 0x20);
                for (p = *(u8 **)(obj + 0x1C); p != e; p += 40) { }
            }
            if (&obj[0x10]) {
                e = *(u8 **)(obj + 0x14);
                for (p = *(u8 **)(obj + 0x10); p != e; p += 12) { }
            }
        }
        if (n > 0) fn_801778A0(obj);
    }
    return obj;
}
