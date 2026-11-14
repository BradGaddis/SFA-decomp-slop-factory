#pragma ppc_unroll_factor_limit 1
#include "types.h"

typedef struct { f32 x; f32 y; f32 z; f32 w; } Vec4;

extern "C" f32 lbl_80385B08;
extern "C" f32 lbl_803897DC;
extern "C" f32 lbl_803897A0;
extern "C" f32 lbl_803897B8;
extern "C" u8 lbl_8025AFE0[];
extern "C" Vec4 lbl_80215100;

typedef struct {
    f32 f00;
    f32 f04;
    u8 pad08[0xC];
    u8 b14;
    u8 b15;
    u8 pad16[0xA];
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    f32 f30;
    f32 f34;
    f32 f38;
    f32 f3C;
    f32 f40;
    f32 f44;
    f32 f48;
    f32 f4C;
} Elem;

extern "C" void fn_800EA548(u8 *base) {
    Elem *e = (Elem *)(base + 0x40);
    s32 i;
    for (i = 0; i < 10; i++, e++) {
        if (e->b14 == 0) continue;
        e->f04 += lbl_80385B08;
        if (e->f04 > e->f00) {
            e->b14 = 0;
            continue;
        }
        {
            f32 r = e->f04 / e->f00;
            f32 thr = e->f00 * lbl_803897DC;
            f32 one = lbl_803897A0;
            f32 d = one - r;
            f32 s;
            Vec4 *c;
            f32 nx, ny, nz;
            f32 k;
            if (e->f04 < thr) {
                s = lbl_803897B8;
            } else {
                s = (e->f04 - thr) / thr;
            }
  nx = one - c->x;
             c = (Vec4 *)(lbl_8025AFE0 + (s8)e->b15 * 16);
            ny = one - c->y;
            nz = one - c->z;
            k = one - s;
            {
                volatile u32 q[4];
                q[0] = *(const u32 *)&lbl_80215100;
                q[1] = *((const u32 *)&lbl_80215100 + 1);
                q[2] = *((const u32 *)&lbl_80215100 + 2);
                q[3] = *((const u32 *)&lbl_80215100 + 3);
                *(volatile f32 *)&q[0] = nx;
                *(volatile f32 *)&q[1] = ny;
                *(volatile f32 *)&q[2] = nz;
            }
            e->f20 = c->x + nx * k;
            e->f24 = c->y + ny * k;
            e->f28 = c->z + nz * k;
            e->f2C = k;
            e->f30 = c->x + nx * s;
            e->f34 = c->y + ny * s;
            e->f38 = c->z + nz * s;
            e->f3C = d;
            e->f40 = c->x;
            e->f44 = c->y;
            e->f48 = c->z;
            e->f4C = d;
        }
    }
}
