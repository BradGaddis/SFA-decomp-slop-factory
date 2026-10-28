#include "types.h"

extern u32 fn_8001DB04();
extern void fn_80047C0C();

typedef struct {
    u8 a : 1;
    u8 b : 1;
    u8 c : 1;
    u8 d : 1;
    u8 e : 1;
    u8 f : 3;
} flags_t;

typedef struct {
    u8 pad;
    flags_t f;
} buf_t;

u8 fn_80123AE4(u32 arg0) {
    buf_t sp8;
    u8 var_r31;
    u32 v;

    var_r31 = 0;
    v = fn_8001DB04(arg0);
    if (v != 0) {
        fn_80047C0C(v, &sp8);
        if (sp8.f.e) {
            var_r31 |= 1;
        }
        if (sp8.f.d) {
            var_r31 |= 2;
        }
    }
    return var_r31;
}
