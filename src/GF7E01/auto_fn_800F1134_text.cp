#include "types.h"

class CUnit {
public:
    virtual void v00();
    virtual u32 v04();
};

extern "C" void fn_800D3CE8(void *, f32);

extern f32 lbl_803861BC;
extern const f32 lbl_80389940;
extern const f32 lbl_80389948;
extern const f32 lbl_8038994C;

typedef struct {
    u8 pad00[4];
    void *f04;
    u8 pad08[8];
    f32 f10;
    s32 f14;
    f32 f18;
    f32 f1C;
} CObj;

extern "C" void fn_800F1134(CObj *self) {
    f32 dt;
    u8 *p;
    s32 i;

    dt = lbl_803861BC;
    self->f10 += dt;
    fn_800D3CE8(self->f04, lbl_80389940);
    if (((CUnit *) self)->v04() == 0) {
        return;
    }
    self->f18 += self->f1C * dt;
    while (self->f18 >= lbl_80389948) {
        self->f18 -= lbl_80389948;
    }
    p = (u8 *) self;
    for (i = 0; i < self->f14; i++) {
        f32 *v = (f32 *) (p + 0x30);
        *v = v[1] * dt + *v;
        while (*v >= lbl_8038994C) {
            *v -= lbl_8038994C;
        }
        p += 0x14;
    }
}
