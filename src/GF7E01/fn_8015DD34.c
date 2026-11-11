#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 pad;
} Vec;

__declspec(section ".data") extern Vec lbl_802FA0B0[3];
extern volatile f32 lbl_8038AB58;
extern volatile f32 lbl_8038AB5C;

void fn_8015DD34(f32 farg0, f32 farg1, f32 farg2) {
    f32 t;
    f32 inv;
    f32 x;
    f32 y;
    f32 z;
    f32 xx;
    f32 yy;
    f32 zz;

    x = lbl_802FA0B0[0].x;
    y = lbl_802FA0B0[0].y;
    z = lbl_802FA0B0[0].z;
    xx = x * x;
    yy = y * y;
    zz = z * z;
    t = xx + yy;
    t = zz + t;
    if (t != lbl_8038AB5C) {
        inv = lbl_8038AB58 / t;
        lbl_802FA0B0[0].x = x * inv;
        lbl_802FA0B0[0].y = y * inv;
        lbl_802FA0B0[0].z = z * inv;
    }

    x = lbl_802FA0B0[1].x;
    y = lbl_802FA0B0[1].y;
    z = lbl_802FA0B0[1].z;
    xx = x * x;
    yy = y * y;
    zz = z * z;
    t = xx + yy;
    t = zz + t;
    if (t != lbl_8038AB5C) {
        inv = lbl_8038AB58 / t;
        lbl_802FA0B0[1].x = x * inv;
        lbl_802FA0B0[1].y = y * inv;
        lbl_802FA0B0[1].z = z * inv;
    }

    x = lbl_802FA0B0[2].x;
    y = lbl_802FA0B0[2].y;
    z = lbl_802FA0B0[2].z;
    xx = x * x;
    yy = y * y;
    zz = z * z;
    t = xx + yy;
    t = zz + t;
    if (t != lbl_8038AB5C) {
        inv = lbl_8038AB58 / t;
        lbl_802FA0B0[2].x = x * inv;
        lbl_802FA0B0[2].y = y * inv;
        lbl_802FA0B0[2].z = z * inv;
    }

    x = lbl_802FA0B0[0].y;
    y = lbl_802FA0B0[1].z;
    z = lbl_802FA0B0[2].y;
    xx = lbl_802FA0B0[0].z;
    yy = lbl_802FA0B0[2].x;
    zz = lbl_802FA0B0[1].x;
    lbl_802FA0B0[0].y = zz;
    lbl_802FA0B0[1].x = x;
    lbl_802FA0B0[0].z = yy;
    lbl_802FA0B0[2].x = xx;
    lbl_802FA0B0[1].z = z;
    lbl_802FA0B0[2].y = y;
}
