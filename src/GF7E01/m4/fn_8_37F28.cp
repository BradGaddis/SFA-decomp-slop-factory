#include "types.h"

class Operand {
public:
    virtual f64 v00();
    virtual f64 v01();
    virtual f64 v02();
    virtual f64 v03();
    virtual f64 v04();
    virtual f64 v05();
    virtual f64 v06();
    virtual f64 v07();
    virtual f64 v08();
    virtual f64 v09();
    virtual f64 v10();
    virtual f64 v11();
    virtual f64 v12();
    virtual f64 v13();
    virtual f64 v14();
    virtual f64 v15();
    virtual f64 v16();
    virtual f64 v17();
    virtual f64 v18();
    virtual f64 v19();
    virtual f64 v20();
    virtual f64 v21();
    virtual f64 v22();
    virtual f64 v23();
    virtual f64 v24();
    virtual f64 v25();
    virtual f64 v26();
    virtual f64 v27();
    virtual f64 v28();
    virtual f64 v29();
    virtual f64 v30();
    virtual f64 v31();
};

struct Accumulator {
    u8 gap[8];
    f64 value;
};

extern "C" void fn_8_37F28(Accumulator* self, Operand* other) {
    self->value = self->value + other->v23();
}
