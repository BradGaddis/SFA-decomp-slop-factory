#include "types.h"

typedef struct {
    u8 pad0[0x40];
    f32 a;
    f32 b;
    f32 c;
    f32 d;
    u8 pad1[0x08];
    f32 e;
    f32 f;
    f32 g;
    f32 h;
    u8 pad2[0x54];
    f32 i;
    f32 j;
    f32 k;
    f32 l;
} Mat;

typedef struct {
    f32 v[6];
} S6;

extern u8 lbl_8_data_2638[];
extern const f32 lbl_8_rodata_F18;

void fn_8_4E864(Mat *m, f32 *out1, f32 *out2) {
    S6 sp = *(S6 *)lbl_8_data_2638;
    f32 t1, t2, t3, t4, u1, u2, u3, u4, v1, v2, v3, p, det;
    f32 gA, gB, gC, gD;
    f32 x0, x1;
    f32 ee, ff, gg, hh;

    t1 = m->j * m->d;
    t2 = m->l * m->d;
    t3 = m->j * m->c;
    t4 = m->l * m->c;
    t1 = m->i * m->b + t1;
    t2 = m->k * m->b + t2;
    t3 = m->i * m->a + t3;
    t4 = m->k * m->a + t4;
    gg = m->g;
    hh = m->h;
    u1 = t1 * gg;
    u2 = t1 * hh;
    ee = m->e;
    ff = m->f;
    u3 = t2 * gg;
    u4 = t2 * hh;
    v1 = t3 * ff + u2;
    v2 = t4 * ee + u3;
    u1 = t3 * ee + u1;
    v3 = t4 * ff + u4;
    p = v1 * v2;
    det = u1 * v3 - p;

    sp.v[0] = *out1;
    sp.v[1] = *out2;
    if (lbl_8_rodata_F18 != det) {
        gA = v3 / det;
        gB = -v1 / det;
        gC = -v2 / det;
        gD = u1 / det;
    }
    x1 = sp.v[1];
    x0 = sp.v[0];
    *out1 = x1 * gC + x0 * gA;
    *out2 = x1 * gD + x0 * gB;
}
