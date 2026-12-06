#include "types.h"

typedef struct { f32 m[4][4]; } Mtx;
typedef struct { f64 v[8]; } Blk8;
extern f32 lbl_802FA0B0[16];
void fn_8015D974(Mtx *a) {
    f32 out[16] __attribute__((aligned(16)));
    f32 a00 = a->m[0][0];
    f32 a01 = a->m[0][1];
    f32 a02 = a->m[0][2];
    f32 a03 = a->m[0][3];
    f32 a10 = a->m[1][0];
    f32 a11 = a->m[1][1];
    f32 a12 = a->m[1][2];
    f32 a13 = a->m[1][3];
    f32 a20 = a->m[2][0];
    f32 a21 = a->m[2][1];
    f32 a22 = a->m[2][2];
    f32 a23 = a->m[2][3];
    f32 a30 = a->m[3][0];
    f32 a31 = a->m[3][1];
    f32 a32 = a->m[3][2];
    f32 a33 = a->m[3][3];
    out[0] = a00 * lbl_802FA0B0[0] + a01 * lbl_802FA0B0[4] + a02 * lbl_802FA0B0[8] + a03 * lbl_802FA0B0[12];
    out[4] = a10 * lbl_802FA0B0[0] + a11 * lbl_802FA0B0[4] + a12 * lbl_802FA0B0[8] + a13 * lbl_802FA0B0[12];
    out[8] = a20 * lbl_802FA0B0[0] + a21 * lbl_802FA0B0[4] + a22 * lbl_802FA0B0[8] + a23 * lbl_802FA0B0[12];
    out[12] = a30 * lbl_802FA0B0[0] + a31 * lbl_802FA0B0[4] + a32 * lbl_802FA0B0[8] + a33 * lbl_802FA0B0[12];
    out[1] = a00 * lbl_802FA0B0[1] + a01 * lbl_802FA0B0[5] + a02 * lbl_802FA0B0[9] + a03 * lbl_802FA0B0[13];
    out[5] = a10 * lbl_802FA0B0[1] + a11 * lbl_802FA0B0[5] + a12 * lbl_802FA0B0[9] + a13 * lbl_802FA0B0[13];
    out[9] = a20 * lbl_802FA0B0[1] + a21 * lbl_802FA0B0[5] + a22 * lbl_802FA0B0[9] + a23 * lbl_802FA0B0[13];
    out[13] = a30 * lbl_802FA0B0[1] + a31 * lbl_802FA0B0[5] + a32 * lbl_802FA0B0[9] + a33 * lbl_802FA0B0[13];
    out[2] = a00 * lbl_802FA0B0[2] + a01 * lbl_802FA0B0[6] + a02 * lbl_802FA0B0[10] + a03 * lbl_802FA0B0[14];
    out[6] = a10 * lbl_802FA0B0[2] + a11 * lbl_802FA0B0[6] + a12 * lbl_802FA0B0[10] + a13 * lbl_802FA0B0[14];
    out[10] = a20 * lbl_802FA0B0[2] + a21 * lbl_802FA0B0[6] + a22 * lbl_802FA0B0[10] + a23 * lbl_802FA0B0[14];
    out[3] = a00 * lbl_802FA0B0[3] + a01 * lbl_802FA0B0[7] + a02 * lbl_802FA0B0[11] + a03 * lbl_802FA0B0[15];
    out[7] = a10 * lbl_802FA0B0[3] + a11 * lbl_802FA0B0[7] + a12 * lbl_802FA0B0[11] + a13 * lbl_802FA0B0[15];
    out[11] = a20 * lbl_802FA0B0[3] + a21 * lbl_802FA0B0[7] + a22 * lbl_802FA0B0[11] + a23 * lbl_802FA0B0[15];
    out[14] = a30 * lbl_802FA0B0[2] + a31 * lbl_802FA0B0[6] + a32 * lbl_802FA0B0[10] + a33 * lbl_802FA0B0[14];
    out[15] = a30 * lbl_802FA0B0[3] + a31 * lbl_802FA0B0[7] + a32 * lbl_802FA0B0[11] + a33 * lbl_802FA0B0[15];
    *(Blk8 *)lbl_802FA0B0 = *(Blk8 *)out;
}
