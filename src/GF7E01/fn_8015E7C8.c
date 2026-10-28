#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;

void fn_8015E7C8(f32 *arg0, f32 *arg1) {
    f32 *m = (f32 *) &lbl_802FA0B0;

    f32 x, y, z, w;

    x = m[0] * arg1[0] + m[4] * arg1[1] + m[8] * arg1[2] + m[12] * arg1[3];
    y = m[1] * arg1[0] + m[5] * arg1[1] + m[9] * arg1[2] + m[13] * arg1[3];
    z = m[2] * arg1[0] + m[6] * arg1[1] + m[10] * arg1[2] + m[14] * arg1[3];
    w = m[3] * arg1[0] + m[7] * arg1[1] + m[11] * arg1[2] + m[15] * arg1[3];
    arg0[0] = x;
    arg0[1] = y;
    arg0[2] = z;
    arg0[3] = w;
}
