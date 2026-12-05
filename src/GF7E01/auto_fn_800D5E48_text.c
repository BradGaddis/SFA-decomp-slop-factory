#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    f32 a, b, c;
} V3B;

typedef struct {
    f32 m[12];
} Mat;

extern u8 lbl_802D28E4[];
extern s8 lbl_803861C8;
extern const f32 lbl_80389474;

extern void fn_800134B4(Mat *out, void *arg1, Mat *arg2);

#define SUB(self, idx)                                                       \
    (*(u8 *) (*(u8 **) ((self) + 0x6c) + (idx))                              \
         ? ((self) + 0x6c + *(u8 *) (*(u8 **) ((self) + 0x6c) + (idx)))       \
         : (u8 *) 0)

void fn_800D5E48(u8 *self) {
    f32 *a;
    f32 *b;
    f32 *g;
    Mat *m;
    Mat mv;
    Mat out;
    Vec3 w1;
    Vec3 w2;
    Vec3 v1;
    Vec3 v2;
    f32 *p;

    if (lbl_803861C8 == 0) {
        lbl_803861C8 = 1;
    }
    if (*(u16 *) (self + 0x44) & 0x80) {
        a = *(f32 **) (self + 0xe0);
        b = *(f32 **) (self + 0xe4);
        ((f32 *) lbl_802D28E4)[0] = a[0];
        ((f32 *) lbl_802D28E4)[1] = a[1];
        ((f32 *) lbl_802D28E4)[2] = a[2];
        ((f32 *) lbl_802D28E4)[3] = a[3];
        ((f32 *) lbl_802D28E4)[4] = a[4];
        ((f32 *) lbl_802D28E4)[5] = a[5];
        ((f32 *) lbl_802D28E4)[6] = a[6];
        ((f32 *) lbl_802D28E4)[7] = a[7];
        ((f32 *) lbl_802D28E4)[8] = a[8];
        ((f32 *) lbl_802D28E4)[9] = b[0];
        ((f32 *) lbl_802D28E4)[10] = b[1];
        ((f32 *) lbl_802D28E4)[11] = b[2];
    } else {
        a = *(f32 **) (self + 0xe0);
        b = *(f32 **) (self + 0xe4);
        ((f32 *) lbl_802D28E4)[0] = a[0];
        ((f32 *) lbl_802D28E4)[1] = a[1];
        ((f32 *) lbl_802D28E4)[2] = a[2];
        ((f32 *) lbl_802D28E4)[3] = a[4];
        ((f32 *) lbl_802D28E4)[4] = a[5];
        ((f32 *) lbl_802D28E4)[5] = a[6];
        ((f32 *) lbl_802D28E4)[6] = a[8];
        ((f32 *) lbl_802D28E4)[7] = a[9];
        ((f32 *) lbl_802D28E4)[8] = a[10];
        ((f32 *) lbl_802D28E4)[9] = b[0];
        ((f32 *) lbl_802D28E4)[10] = b[1];
        ((f32 *) lbl_802D28E4)[11] = b[2];
    }
    if (*(u8 *) (self + 0x46) & 4) {
        ((f32 *) lbl_802D28E4)[10] = ((f32 *) lbl_802D28E4)[10] * lbl_80389474;
    }
    if (*(u16 *) (self + 0x44) & 0x800) {
        m = (Mat *) lbl_802D28E4;
    } else {
        fn_800134B4(&out, SUB(self, 9), (Mat *) lbl_802D28E4);
        mv = out;
        m = &mv;
    }
    *(Mat *) SUB(self, 7) = *m;
    if (*(u8 *) (self + 0x47) & 0x80) {
        if (*(u8 *) (self + 0x47) & 1) {
            p = (f32 *) SUB(self, 7);
            v1.x = p[0] * *(f32 *) (self + 0x104) + p[3] * *(f32 *) (self + 0x108) +
                   p[6] * *(f32 *) (self + 0x10c);
            v1.y = p[1] * *(f32 *) (self + 0x104) + p[4] * *(f32 *) (self + 0x108) +
                   p[7] * *(f32 *) (self + 0x10c);
            v1.z = p[2] * *(f32 *) (self + 0x104) + p[5] * *(f32 *) (self + 0x108) +
                   p[8] * *(f32 *) (self + 0x10c);
            *(V3B *) &w1 = *(V3B *) &v1;
            ((f32 *) (self + 0x110))[0] = w1.x;
            ((f32 *) (self + 0x110))[1] = w1.y;
            ((f32 *) (self + 0x110))[2] = w1.z;
        }
        if (*(u8 *) (self + 0x47) & 2) {
            p = (f32 *) SUB(self, 7);
            v2.x = p[0] * *(f32 *) (self + 0x11c) + p[3] * *(f32 *) (self + 0x120) +
                   p[6] * *(f32 *) (self + 0x124);
            v2.y = p[1] * *(f32 *) (self + 0x11c) + p[4] * *(f32 *) (self + 0x120) +
                   p[7] * *(f32 *) (self + 0x124);
            v2.z = p[2] * *(f32 *) (self + 0x11c) + p[5] * *(f32 *) (self + 0x120) +
                   p[8] * *(f32 *) (self + 0x124);
            *(V3B *) &w2 = *(V3B *) &v2;
            ((f32 *) (self + 0x128))[0] = w2.x;
            ((f32 *) (self + 0x128))[1] = w2.y;
            ((f32 *) (self + 0x128))[2] = w2.z;
        }
    }
}
