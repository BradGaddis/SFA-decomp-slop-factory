#include "types.h"

struct Self;

extern "C" void fn_8_2ADC(void* a, void* b, void* c, void* d);

struct Self {
    void* f0;
    u8 pad[0x4];
    void* f8;
    u8 pad2[0x8];
    u8* cur;
    void* f18;
};

static inline u32 rd32(Self* s) {
    u8* p = s->cur;
    u32 v = p[0] | (p[1] << 8) | (p[2] << 16) | (p[3] << 24);
    s->cur = p + 4;
    return v;
}

extern "C" void fn_8_20C(Self* s) {
    u32 v = rd32(s);
    u8* q = s->cur;
    s->cur = q + v;
    fn_8_2ADC(s->f0, q, s->f18, s->f8);
}
