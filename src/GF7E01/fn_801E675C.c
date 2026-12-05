#include "types.h"

extern M2C_UNK lbl_8021BF78;

typedef struct {
    f32 r, g, b, a;
} Quad;

#define K34 M2C_FIELD(&lbl_8021BF78, f32 *, 0x34)
#define K38 M2C_FIELD(&lbl_8021BF78, f32 *, 0x38)
#define K3C M2C_FIELD(&lbl_8021BF78, f32 *, 0x3C)
#define K40 M2C_FIELD(&lbl_8021BF78, f32 *, 0x40)
#define K44 M2C_FIELD(&lbl_8021BF78, f32 *, 0x44)
#define K48 M2C_FIELD(&lbl_8021BF78, f32 *, 0x48)
#define K50 M2C_FIELD(&lbl_8021BF78, f32 *, 0x50)
#define K78 M2C_FIELD(&lbl_8021BF78, f32 *, 0x78)
#define K7C M2C_FIELD(&lbl_8021BF78, f32 *, 0x7C)
#define K80 M2C_FIELD(&lbl_8021BF78, f32 *, 0x80)

 void fn_801E675C(void * __restrict base, u8 r, u8 g, u8 b) {
    void *self = base;
    Quad *p1;
    Quad *p2;
    f32 x;
    f32 v0;
    f32 v1;
    s32 i;

    p1 = (Quad *) ((u8 *) self + 0x1000);
    p2 = (Quad *) ((u8 *) self + 0x2000);
    for (i = 0; i < 0x100; i += 2) {
        p1[0].a = K38 * (f32) (i - 0x80) + K34;
        p1[0].b = K3C * (f32) (i - 0x80) + K34;
        p1[0].g = K40;
        p1[0].r = K40;
        p2[0].a = K40;
        p2[0].b = K44 * (f32) (i - 0x80) + K34;
        p2[0].g = K48 * (f32) (i - 0x80) + K34;
        p2[0].r = K40;
        p1[1].a = K38 * (f32) (i - 0x7f) + K34;
        p1[1].b = K3C * (f32) (i - 0x7f) + K34;
        p1[1].g = K40;
        p1[1].r = K40;
        p2[1].a = K40;
        p2[1].b = K44 * (f32) (i - 0x7f) + K34;
        p2[1].g = K48 * (f32) (i - 0x7f) + K34;
        p2[1].r = K40;
        p1 += 2;
        p2 += 2;
    }
    for (i = 0; i < 9; i++) {
        ((Quad *) self)[i].a = K40;
        ((Quad *) self)[i].b = K40;
        ((Quad *) self)[i].g = K40;
        ((Quad *) self)[i].r = (f32) r;
    }
    for (i = 9; i < 0x86; i++) {
        x = (f32) i - K78;
        if (x < K40) {
            v0 = K40;
        } else if (x > K50) {
            v0 = K50;
        } else {
            v0 = x;
        }
        v1 = K7C * v0 + K34;
        ((Quad *) self)[i].a = v1;
        ((Quad *) self)[i].b = v1;
        ((Quad *) self)[i].g = v1;
        ((Quad *) self)[i].r = (f32) g;
    }
    for (i = 0x86; i < 0x100; i += 2) {
        x = K80 - (f32) i;
        if (x < K40) {
            v0 = K40;
        } else if (x > K50) {
            v0 = K50;
        } else {
            v0 = x;
        }
        v1 = K7C * v0 + K34;
        ((Quad *) self)[i].a = v1;
        ((Quad *) self)[i].b = v1;
        ((Quad *) self)[i].g = v1;
        ((Quad *) self)[i].r = (f32) b;
        x = K80 - (f32) (i + 1);
        if (x < K40) {
            v0 = K40;
        } else if (x > K50) {
            v0 = K50;
        } else {
            v0 = x;
        }
        v1 = K7C * v0 + K34;
        ((Quad *) self)[i + 1].a = v1;
        ((Quad *) self)[i + 1].b = v1;
        ((Quad *) self)[i + 1].g = v1;
        ((Quad *) self)[i + 1].r = (f32) b;
    }
}
