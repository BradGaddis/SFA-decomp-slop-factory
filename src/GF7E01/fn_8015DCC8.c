#include "types.h"

typedef struct {
    f32 m[4][4];
} Mtx;

extern Mtx lbl_802FA0B0;

void fn_8015DCC8(void) {
    f32 t;

    t = lbl_802FA0B0.m[0][1];
    lbl_802FA0B0.m[0][1] = lbl_802FA0B0.m[1][0];
    lbl_802FA0B0.m[1][0] = t;
    t = lbl_802FA0B0.m[0][2];
    lbl_802FA0B0.m[0][2] = lbl_802FA0B0.m[2][0];
    lbl_802FA0B0.m[2][0] = t;
    t = lbl_802FA0B0.m[1][2];
    lbl_802FA0B0.m[1][2] = lbl_802FA0B0.m[2][1];
    lbl_802FA0B0.m[2][1] = t;
    t = lbl_802FA0B0.m[0][3];
    lbl_802FA0B0.m[0][3] = lbl_802FA0B0.m[3][0];
    lbl_802FA0B0.m[3][0] = t;
    t = lbl_802FA0B0.m[1][3];
    lbl_802FA0B0.m[1][3] = lbl_802FA0B0.m[3][1];
    lbl_802FA0B0.m[3][1] = t;
    t = lbl_802FA0B0.m[2][3];
    lbl_802FA0B0.m[2][3] = lbl_802FA0B0.m[3][2];
    lbl_802FA0B0.m[3][2] = t;
}
