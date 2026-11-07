#include "types.h"

typedef struct { f32 x, y, z; } Vec;
typedef struct {
    u8 pad0[0x40];
    Vec pos;
} Cam;
typedef struct {
    u8 pad0[0x70];
    Vec pos;
    u8 pad1[0xE8 - 0x7C];
    f32 f_e8;
} Obj;

extern Cam *lbl_80385B10;
extern const f32 lbl_80386EFC;
extern const f32 lbl_80386F00;
extern const f32 lbl_80386F04;
void fn_80162610(s32, Cam *, f32, f32, f32);
f32 fn_8015ECE4(Vec *);
void fn_8016255C(s32, f32, f32);
void fn_801625C0(f32, f32, f32);

s32 fn_8001FD28(Obj *self) {
    Vec v;
    f32 t;

    if (self->f_e8 > lbl_80386EFC) {
        t = ((lbl_80386F00 * self->f_e8) + lbl_80386F00);
        v.x = self->pos.x - lbl_80385B10->pos.x;
        v.y = self->pos.y - lbl_80385B10->pos.y;
        v.z = self->pos.z - lbl_80385B10->pos.z;
        fn_80162610(1, lbl_80385B10, self->pos.z, self->pos.y, self->f_e8);
        fn_8016255C(0, lbl_80386EFC, lbl_80386F04 * fn_8015ECE4(&v));
        fn_801625C0(t, t, t);
        return 1;
    }
    return 0;
}
