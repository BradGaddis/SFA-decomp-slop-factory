#pragma ppc_unroll_factor_limit 1
#include "types.h"

typedef struct {
    f32 r, g, b, a;
} Quad;


void fn_801E675C(void * __restrict base, u8 r, u8 g, u8 b) {
    void *self = base;
    Quad *p1;
    Quad *p2;
    Quad q;
    f32 k34;
    f32 k38;
    f32 k3c;
    f32 k40;
    f32 k44;
    f32 k48;
    f32 k50;
    f32 k78;
    f32 k7c;
    f32 k80;
    f32 v0;
    f32 v1;
    f32 x;
    s32 i;

    k34 = 0.5f;
    k38 = 2.017f;
    k3c = -0.392f;
    k40 = 0.0f;
    k44 = -0.813f;
    k48 = 1.596f;
    p1 = (Quad *) ((u8 *) self + 0x1000);
    p2 = (Quad *) ((u8 *) self + 0x2000);
    for (i = 0; i < 0x100; i += 2) {
        p1[0].a = k38 * (f32) (i - 0x80) + k34;
        p1[0].b = k3c * (f32) (i - 0x80) + k34;
        p1[0].g = k40;
        p1[0].r = k40;
        p2[0].a = k40;
        p2[0].b = k44 * (f32) (i - 0x80) + k34;
        p2[0].g = k48 * (f32) (i - 0x80) + k34;
        p2[0].r = k40;
        p1[1].a = k38 * (f32) (i - 0x7f) + k34;
        p1[1].b = k3c * (f32) (i - 0x7f) + k34;
        p1[1].g = k40;
        p1[1].r = k40;
        p2[1].a = k40;
        p2[1].b = k44 * (f32) (i - 0x7f) + k34;
        p2[1].g = k48 * (f32) (i - 0x7f) + k34;
        p2[1].r = k40;
        p1 += 2;
        p2 += 2;
    }
    for (i = 0; i < 9; i++) {
        ((Quad *) self)[i].a = k40;
        ((Quad *) self)[i].b = k40;
        ((Quad *) self)[i].g = k40;
        ((Quad *) self)[i].r = (f32) r;
    }
    k78 = 16.0f;
    k50 = 255.0f;
    k7c = 2.318f;
    for (i = 9; i < 0x86; i++) {
        x = (f32) i - k78;
        if (x < k40) {
            v0 = k40;
        } else if (x > k50) {
            v0 = k50;
        } else {
            v0 = x;
        }
        v1 = k7c * v0 + k34;
        ((Quad *) self)[i].a = v1;
        ((Quad *) self)[i].b = v1;
        ((Quad *) self)[i].g = v1;
        ((Quad *) self)[i].r = (f32) g;
    }
    k80 = 251.0f;
    for (i = 0x86; i < 0x100; i += 2) {
        x = k80 - (f32) i;
        if (x < k40) {
            v0 = k40;
        } else if (x > k50) {
            v0 = k50;
        } else {
            v0 = x;
        }
        v1 = k7c * v0 + k34;
        ((Quad *) self)[i].a = v1;
        ((Quad *) self)[i].b = v1;
        ((Quad *) self)[i].g = v1;
        ((Quad *) self)[i].r = (f32) b;
        x = k80 - (f32) (i + 1);
        if (x < k40) {
            v0 = k40;
        } else if (x > k50) {
            v0 = k50;
        } else {
            v0 = x;
        }
        v1 = k7c * v0 + k34;
        ((Quad *) self)[i + 1].a = v1;
        ((Quad *) self)[i + 1].b = v1;
        ((Quad *) self)[i + 1].g = v1;
        ((Quad *) self)[i + 1].r = (f32) b;
    }
}
