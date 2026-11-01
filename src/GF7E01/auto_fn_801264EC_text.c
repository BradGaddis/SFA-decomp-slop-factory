#include "types.h"

typedef struct { f32 x, y, z; } Vec;

typedef struct {
    u8 pad0[0x40];
    f32 f_40;
    f32 f_44;
    f32 f_48;
    u8 pad1[0x50 - 0x4C];
    u32 f_50;
    u32 f_54;
    u32 f_58;
    f32 f_5C;
} Obj;

extern const f32 lbl_8038A8F0;
extern const f32 lbl_8038A8F4;
extern const f32 lbl_8038A8F8;
extern const f32 lbl_8038A8FC;
extern const f32 lbl_8038A900;

void *fn_8003E944(s32);
void fn_80012900(void *, void *, s32);
void fn_800131C4(void *, void *, void *);
f32 fn_8015EFD0(s32);
f32 fn_8015F068(s32);

s32 fn_801264EC(Vec *p, f32 a) {
    Obj *o = fn_8003E944(0);
    u16 pos[3];
    u8 out1[0x20];
    Vec d;
    f32 t;
    s32 n;
    f32 c, s, r, t1, t2, x;

    if (o == NULL) {
        return 1;
    }
    pos[0] = o->f_50;
    pos[1] = o->f_54;
    pos[2] = o->f_58;
    fn_80012900(out1, pos, 4);
    d.x = p->x - o->f_40;
    d.y = p->y - o->f_44;
    d.z = p->z - o->f_48;
    fn_800131C4(&d, &d, out1);
    if (lbl_8038A8F8 == a) {
        t = lbl_8038A8F4 * o->f_5C;
    } else {
        t = lbl_8038A8F4 * a;
    }
    n = (s32)(lbl_8038A8F0 * t / lbl_8038A8FC);
    c = fn_8015EFD0(n);
    r = fn_8015F068(n) / c;
    t1 = -d.z;
    t1 *= r;
    t2 = lbl_8038A900 * t1;
    x = (float)__fabs((double)d.x);
    if (x < t1) {
        if ((float)__fabs((double)d.y) < t2) {
            return -1;
        }
    }
    return 1;
}
