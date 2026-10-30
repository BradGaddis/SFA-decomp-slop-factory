#include "types.h"

extern "C" void fn_8_7634(void *, void *);

struct Self {
    u32 f0;
    s32 f4;
    u32 f8;
    u32 fc;
};

extern "C" void *fn_8_3A7D0(void *p) {
    Self *s = (Self *)p;
    s->f0 = 0;
    s->f4 = -1;
    s->f8 = 0;
    s->fc = 0;
    fn_8_7634((u8 *)p + 0x10, 0);
    return p;
}
