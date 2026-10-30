#include "types.h"

class Inner {
public:
    virtual u8 v00();
    virtual u8 v01();
    virtual u8 v02();
    virtual u8 v03();
    virtual u8 v04();
    virtual u8 v05();
    virtual u8 v06();
    virtual u8 v07();
    virtual u8 v08();
    virtual u8 v09();
    virtual u8 v10();
    virtual u8 v11();
    virtual u8 v12();
    virtual u8 v13();
    virtual u8 v14();
    virtual u8 v15();
    virtual u8 v16();
    virtual u8 v17();
    virtual u8 v18();
    virtual u8 v19();
    virtual u8 v20();
    virtual u8 v21();
};

extern "C" bool fn_8_38D58(u8 *self, Inner *o) {
    bool r = false;
    if (*(u8 *) (self + 0x8) != 0 && !o->v21()) r = true;
    return r;
}
