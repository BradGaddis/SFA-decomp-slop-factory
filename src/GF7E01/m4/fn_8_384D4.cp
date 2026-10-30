#include "types.h"

class Operand {
public:
    virtual u32 v00();
    virtual u32 v01();
    virtual u32 v02();
    virtual u32 v03();
    virtual u32 v04();
    virtual u32 v05();
    virtual u32 v06();
    virtual u32 v07();
    virtual u32 v08();
    virtual u32 v09();
    virtual u32 v10();
    virtual u32 v11();
    virtual u32 v12();
    virtual u32 v13();
    virtual u32 v14();
    virtual u32 v15();
    virtual u32 v16();
    virtual u32 v17();
    virtual u32 v18();
    virtual u32 v19();
    virtual u32 v20();
    virtual u32 v21();
    virtual u32 v22();
    virtual u32 v23();
    virtual u32 v24();
    virtual u32 v25();
    virtual u32 v26();
    virtual u32 v27();
    virtual u32 v28();
    virtual u32 v29();
    virtual u32 v30();
    virtual u32 v31();
};

struct Accumulator {
    u8 gap[8];
    u32 value;
};

extern "C" void fn_8_384D4(Accumulator* self, Operand* other) {
    self->value = self->value * other->v22();
}
