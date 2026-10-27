#include "types.h"

typedef struct { f32 x, y, z; } Vec;
typedef struct {
    u8 pad0[0x80];
    Vec pos;
    u8 pad1[0x100 - 0x8C];
    u16 bits;
} Obj;

extern const f32 lbl_8038A8B0;
extern const f32 lbl_8038A8B8;
extern const f32 lbl_8038A8E4;
f32 fn_80070B80(f32);
f32 fn_80070C78(Vec *, f32, f32);

void fn_8012610C(Obj *self) {
    Vec v;

    self->bits &= ~0x1000;
    v.x = self->pos.x;
    v.y = self->pos.y;
    v.z = self->pos.z;
    if (!(fn_80070B80(fn_80070C78(&v, lbl_8038A8E4, lbl_8038A8B8)) <= lbl_8038A8B0)) {
        self->bits |= 0x1000;
    }
}
