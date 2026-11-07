#include "types.h"

class Node {
public:
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual void d12();
};

struct Self {
    u8* f0;
    u32 f4;
    u8 pad8[4];
    Node* fC;
    u8 pad10[4];
    u8* cur;
    u32 f18;
};

static inline u32 rd32(Self* s) {
    u8* p = s->cur;
    u32 v = p[0] | (p[1] << 8) | (p[2] << 16) | (p[3] << 24);
    s->cur = p + 4;
    return v;
}

extern "C" u32 fn_8_2BD4(void*, s32);
extern "C" u32 fn_8_5039C(u32, s32, s32);

extern "C" void fn_8_14BC(Self* self) {
    u32 v;
    s32 n;
    s32 i;

    n = *self->cur++;
    if (n == 0) {
        self->f18 = self->f4;
    } else {
        self->f18 = self->f4;
        for (i = 0; i < n; i++) {
            v = rd32(self);
            switch (v) {
            case -1:
                self->f18 = *(u32*)(self->f0 + 0xE4);
                break;
            case -2:
                if (self->f18 != 0) {
                    self->f18 = *(u32*)(self->f18 + 0x14);
                }
                break;
            default:
                if (self->f18 != 0) {
                    self->f18 = fn_8_5039C(self->f18, v, 1);
                }
                if (self->f18 == 0) {
                    self->f18 = fn_8_2BD4(self->f0, v);
                }
                break;
            }
        }
    }
    if (self->f18 == 0) {
        self->f18 = self->f4;
    }
    if (self->fC != 0) {
        if (self->f18 == self->f4) {
            self->fC->d12();
        } else {
            self->fC->d9();
        }
    }
}
