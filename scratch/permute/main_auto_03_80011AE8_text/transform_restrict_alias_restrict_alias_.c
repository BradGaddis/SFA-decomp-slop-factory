#include "types.h"

extern const f32 lbl_80386CAC;
extern f32 lbl_80386CB0;

u32 fn_80011AE8(f32 * __restrict dst, f32 * __restrict dst2, f32 * __restrict src) {
    f32 *self = dst;
    f32 t0;
    f32 t1;
    f32 *p = src + 12;
    t0 = src[0];
    t1 = src[1];
    self[0] = t0;
    t0 = src[2];
    self[1] = t1;
    t1 = src[4];
    self[2] = t0;
    t0 = src[5];
    self[3] = t1;
    t1 = src[6];
    self[4] = t0;
    t0 = src[8];
    self[5] = t1;
    t1 = src[9];
    self[6] = t0;
    t0 = src[10];
    self[7] = t1;
    self[8] = t0;
    if (dst2 != 0) {
        t0 = p[0];
        t1 = p[1];
        dst2[0] = t0;
        t0 = p[2];
        dst2[1] = t1;
        dst2[2] = t0;
    }
    return (u32) self;
}

u32 fn_80011B58(f32 *self, f32 *src, f32 *src2) {
    f32 t0;
    f32 t1;
    f32 *p = self + 12;
    t0 = src[0];
    t1 = src[1];
    self[0] = t0;
    t0 = src[2];
    self[1] = t1;
    t1 = lbl_80386CAC;
    self[2] = t0;
    t0 = src[3];
    self[3] = t1;
    t1 = src[4];
    self[4] = t0;
    t0 = src[5];
    self[5] = t1;
    t1 = lbl_80386CAC;
    self[6] = t0;
    t0 = src[6];
    self[7] = t1;
    t1 = src[7];
    self[8] = t0;
    t0 = src[8];
    self[9] = t1;
    t1 = lbl_80386CAC;
    self[10] = t0;
    self[11] = t1;
    if (src2 != 0) {
        t0 = src2[0];
        t1 = src2[1];
        p[0] = t0;
        t0 = src2[2];
        p[1] = t1;
        p[2] = t0;
        p[3] = lbl_80386CB0;
    } else {
        p[0] = lbl_80386CAC;
        p[1] = lbl_80386CAC;
        p[2] = lbl_80386CAC;
        p[3] = lbl_80386CB0;
    }
    return (u32) self;
}

u32 fn_80011BF8(f32 *self, f32 *dst2, f32 *src) {
    f32 t0;
    f32 t1;
    f32 *p = src + 9;
    t0 = src[0];
    t1 = src[1];
    self[0] = t0;
    t0 = src[2];
    self[1] = t1;
    t1 = src[3];
    self[2] = t0;
    t0 = src[4];
    self[3] = t1;
    t1 = src[5];
    self[4] = t0;
    t0 = src[6];
    self[5] = t1;
    t1 = src[7];
    self[6] = t0;
    t0 = src[8];
    self[7] = t1;
    self[8] = t0;
    if (dst2 != 0) {
        t0 = p[0];
        t1 = p[1];
        dst2[0] = t0;
        t0 = p[2];
        dst2[1] = t1;
        dst2[2] = t0;
    }
    return (u32) self;
}

void fn_80011C68(f32 *self, f32 *src) {
    f32 t0;
    f32 t1;
    t0 = src[0];
    t1 = src[1];
    self[0] = t0;
    t0 = src[2];
    self[1] = t1;
    t1 = src[4];
    self[2] = t0;
    t0 = src[5];
    self[3] = t1;
    t1 = src[6];
    self[4] = t0;
    t0 = src[8];
    self[5] = t1;
    t1 = src[9];
    self[6] = t0;
    t0 = src[10];
    self[7] = t1;
    t1 = src[12];
    self[8] = t0;
    t0 = src[13];
    self[9] = t1;
    t1 = src[14];
    self[10] = t0;
    self[11] = t1;
}

void fn_80011CCC(f32 *self, f32 *src) {
    f32 t0;
    f32 t1;
    t0 = src[0];
    t1 = src[1];
    self[0] = t0;
    t0 = src[2];
    self[1] = t1;
    t1 = lbl_80386CAC;
    self[2] = t0;
    t0 = src[3];
    self[3] = t1;
    t1 = src[4];
    self[4] = t0;
    t0 = src[5];
    self[5] = t1;
    t1 = lbl_80386CAC;
    self[6] = t0;
    t0 = src[6];
    self[7] = t1;
    t1 = src[7];
    self[8] = t0;
    t0 = src[8];
    self[9] = t1;
    t1 = lbl_80386CAC;
    self[10] = t0;
    t0 = src[9];
    self[11] = t1;
    t1 = src[10];
    self[12] = t0;
    t0 = src[11];
    self[13] = t1;
    t1 = lbl_80386CAC;
    self[14] = t0;
    t0 = lbl_80386CB0;
    self[15] = t1;
    self[15] = t0;
}
