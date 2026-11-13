#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern const f32 lbl_80386CAC;
extern f32 lbl_80386CB0;

u32 fn_80011AE8(f32 *dst, f32 *dst2, f32 *src) {
    f32 t0;
    f32 t1;
    f32 *p = src + 12;
    t0 = src[0];
    t1 = src[1];
    dst[0] = t0;
    t0 = src[2];
    dst[1] = t1;
    t1 = src[4];
    dst[2] = t0;
    t0 = src[5];
    dst[3] = t1;
    t1 = src[6];
    dst[4] = t0;
    t0 = src[8];
    dst[5] = t1;
    t1 = src[9];
    dst[6] = t0;
    t0 = src[10];
    dst[7] = t1;
    dst[8] = t0;
    if (dst2 != 0) {
        t0 = p[0];
        t1 = p[1];
        dst2[0] = t0;
        t0 = p[2];
        dst2[1] = t1;
        dst2[2] = t0;
    }
    return (u32) dst;
}

u32 fn_80011B58(f32 *dst, f32 *src, f32 *src2) {
    f32 t0;
    f32 t1;
    f32 *p = dst + 12;
    t0 = src[0];
    t1 = src[1];
    dst[0] = t0;
    t0 = src[2];
    dst[1] = t1;
    t1 = lbl_80386CAC;
    dst[2] = t0;
    t0 = src[3];
    dst[3] = t1;
    t1 = src[4];
    dst[4] = t0;
    t0 = src[5];
    dst[5] = t1;
    t1 = lbl_80386CAC;
    dst[6] = t0;
    t0 = src[6];
    dst[7] = t1;
    t1 = src[7];
    dst[8] = t0;
    t0 = src[8];
    dst[9] = t1;
    t1 = lbl_80386CAC;
    dst[10] = t0;
    dst[11] = t1;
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
    return (u32) dst;
}

u32 fn_80011BF8(f32 *dst, f32 *dst2, f32 *src) {
    f32 t0;
    f32 t1;
    f32 *p = src + 9;
    t0 = src[0];
    t1 = src[1];
    dst[0] = t0;
    t0 = src[2];
    dst[1] = t1;
    t1 = src[3];
    dst[2] = t0;
    t0 = src[4];
    dst[3] = t1;
    t1 = src[5];
    dst[4] = t0;
    t0 = src[6];
    dst[5] = t1;
    t1 = src[7];
    dst[6] = t0;
    t0 = src[8];
    dst[7] = t1;
    dst[8] = t0;
    if (dst2 != 0) {
        t0 = p[0];
        t1 = p[1];
        dst2[0] = t0;
        t0 = p[2];
        dst2[1] = t1;
        dst2[2] = t0;
    }
    return (u32) dst;
}

void fn_80011C68(f32 *dst, f32 *src) {
    f32 t0;
    f32 t1;
    t0 = src[0];
    t1 = src[1];
    dst[0] = t0;
    t0 = src[2];
    dst[1] = t1;
    t1 = src[4];
    dst[2] = t0;
    t0 = src[5];
    dst[3] = t1;
    t1 = src[6];
    dst[4] = t0;
    t0 = src[8];
    dst[5] = t1;
    t1 = src[9];
    dst[6] = t0;
    t0 = src[10];
    dst[7] = t1;
    t1 = src[12];
    dst[8] = t0;
    t0 = src[13];
    dst[9] = t1;
    t1 = src[14];
    dst[10] = t0;
    dst[11] = t1;
}

void fn_80011CCC(f32 *dst, f32 *src) {
    f32 t0;
    f32 t1;
    t0 = src[0];
    t1 = src[1];
    dst[0] = t0;
    t0 = src[2];
    dst[1] = t1;
    t1 = lbl_80386CAC;
    dst[2] = t0;
    t0 = src[3];
    dst[3] = t1;
    t1 = src[4];
    dst[4] = t0;
    t0 = src[5];
    dst[5] = t1;
    t1 = lbl_80386CAC;
    dst[6] = t0;
    t0 = src[6];
    dst[7] = t1;
    t1 = src[7];
    dst[8] = t0;
    t0 = src[8];
    dst[9] = t1;
    t1 = lbl_80386CAC;
    dst[10] = t0;
    t0 = src[9];
    dst[11] = t1;
    t1 = src[10];
    dst[12] = t0;
    t0 = src[11];
    dst[13] = t1;
    t1 = lbl_80386CAC;
    dst[14] = t0;
    t0 = lbl_80386CB0;
    dst[15] = t1;
    dst[15] = t0;
}
