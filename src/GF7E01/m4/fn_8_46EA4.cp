#include "types.h"

extern "C" void fn_8_4A440(void *, void *);
extern "C" void fn_8_7634(void *, s32);

struct Evt {
    u8 pad00[0x28];
    u8 *a28;
    u8 pad2c[8];
    u32 a34;
};

extern "C" void fn_8_46EA4(void *self, Evt *e) {
    u32 v = e->a34;
    u32 t[2];
    t[1] = v;
    void *p = e->a28 + 0x160;
    t[0] = v;
    fn_8_4A440(p, &t[1]);
    fn_8_7634(self, 0);
}
