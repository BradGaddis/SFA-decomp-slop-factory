#include "types.h"

extern f32 lbl_802FA0B0[16];

void fn_8015D840(f32 x, f32 y, f32 z) {
    lbl_802FA0B0[12] = lbl_802FA0B0[0] * x + lbl_802FA0B0[4] * y + lbl_802FA0B0[8] * z + lbl_802FA0B0[12];
    lbl_802FA0B0[13] = lbl_802FA0B0[1] * x + lbl_802FA0B0[5] * y + lbl_802FA0B0[9] * z + lbl_802FA0B0[13];
    lbl_802FA0B0[14] = lbl_802FA0B0[2] * x + lbl_802FA0B0[6] * y + lbl_802FA0B0[10] * z + lbl_802FA0B0[14];
    lbl_802FA0B0[15] = lbl_802FA0B0[3] * x + lbl_802FA0B0[7] * y + lbl_802FA0B0[11] * z + lbl_802FA0B0[15];
}
