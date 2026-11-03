#include "types.h"

struct Msg {
    u8 pad[0x99];
    u8 f99;
    u8 f9a;
    u8 pad2;
    u32 f9c;
};

struct Self {
    u8 pad[0x14];
    u8* cur;
    Msg* msg;
};

static inline u32 rd32(Self* s) {
    u8* p = s->cur;
    u32 v = p[0] | (p[1] << 8) | (p[2] << 16) | (p[3] << 24);
    s->cur = p + 4;
    return v;
}

extern "C" u32 fn_8_50610(Msg* m, u32 v);

extern "C" void fn_8_1630(Self* self) {
    u32 v = rd32(self);
    Msg* m = self->msg;
    if (m == 0) {
        return;
    }
    m->f9a = 1;
    m->f9c = fn_8_50610(m, v);
    m->f99 = 0;
}
