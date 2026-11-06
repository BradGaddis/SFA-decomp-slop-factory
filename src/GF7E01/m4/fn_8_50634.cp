#include "types.h"

extern "C" u8 lbl_8_data_295C[];
extern "C" u8 lbl_8_data_9A0[];
extern "C" void fn_801778A0(void *);

class CObj {
public:
    virtual void f0(void *);
    virtual void f1(void *);
    virtual void f2(void *);
    virtual void f3(void *);
    virtual void f4();
    virtual void f5(void *);
    virtual void f6(void *);
    virtual void f7(void *);
};

extern "C" u8 *fn_8_50634(u8 *obj, s16 n) {
    u8 *p;
    u8 *e;
    if (obj) {
        *(void **)(obj + 8) = (void *)lbl_8_data_295C;
        p = *(u8 **)(obj + 0xA8);
        while (p) {
            u8 *t = p;
            p = *(u8 **)(p + 0x18);
            (*(CObj **)(obj + 0x10))->f6(t);
        }
        if (*(void **)(obj + 0x110)) {
            (*(CObj **)(obj + 0x110))->f4();
        }
        if (&obj[0x20]) {
            if (&obj[0x34]) {
                e = *(u8 **)(obj + 0x38);
                for (p = *(u8 **)(obj + 0x34); p != e; p += 8) { }
            }
            if (&obj[0x28]) {
                e = *(u8 **)(obj + 0x2C);
                for (p = *(u8 **)(obj + 0x28); p != e; p += 8) { }
            }
        }
        if (obj) {
            *(void **)(obj + 8) = (void *)lbl_8_data_9A0;
        }
        if (n > 0) {
            fn_801778A0(obj);
        }
    }
    return obj;
}
