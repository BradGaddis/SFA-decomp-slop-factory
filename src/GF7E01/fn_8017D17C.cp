#include "types.h"

class CBase {
public:
    virtual void fn00();
    virtual void fn01();
    virtual void fn02();
    virtual void fn03();
    virtual void fn04();
    virtual void fn05();
    virtual void fn06();
};

typedef struct {
    u8 pad00[0x24];
    CBase *field_24;
} Obj;

extern CBase *lbl_80386AC8;

extern "C" void fn_8017D17C(Obj *arg0, CBase *arg1) {
    if (arg1 == 0) {
        arg1 = lbl_80386AC8;
    }
    arg0->field_24->fn06();
    arg0->field_24 = arg1;
    arg0->field_24->fn05();
}
