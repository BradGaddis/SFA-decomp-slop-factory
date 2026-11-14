#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern f32 lbl_8026A928[];
extern f32 lbl_802FA0B0[8];
extern const f32 lbl_8038AB50;

void fn_8015D660(u32 arg0) {
    s32 q;
    u16 i;
    f32 s;
    f32 c;
    f32 ns;
    f32 *m;
    f32 m0;
    f32 m1;
    f32 m2;
    f32 m3;
    f32 m4;
    f32 m5;
    f32 m7;
    f32 m6;

    q = (arg0 >> 14) & 3;
    i = arg0 & 0x3FFF;

    switch (q) {
    case 0:
        s = lbl_8026A928[i];
        break;
    case 1:
        s = lbl_8026A928[0x4000 - i];
        break;
    case 2:
        s = -lbl_8026A928[i];
        break;
    case 3:
        s = -lbl_8026A928[0x4000 - i];
        break;
    default:
        s = lbl_8038AB50;
        break;
    }

    switch (q) {
    case 0:
        c = lbl_8026A928[0x4000 - i];
        break;
    case 1:
        c = -lbl_8026A928[i];
        break;
    case 2:
        c = -lbl_8026A928[0x4000 - i];
        break;
    case 3:
        c = lbl_8026A928[i];
        break;
    default:
        c = lbl_8038AB50;
        break;
    }

    m = lbl_802FA0B0;
    m0 = m[0];
  m2 = m[2];
     m1 = m[1];
    m3 = m[3];
    m4 = m[4];
    m5 = m[5];
    m6 = m[6];
  ns = -s;
     m7 = m[7];
    m[0] = m0 * c + m4 * s;
    m[1] = m1 * c + m5 * s;
    m[2] = m2 * c + m6 * s;
    m[3] = m3 * c + m7 * s;
    m[4] = m0 * ns + m4 * c;
    m[5] = m1 * ns + m5 * c;
    m[6] = m2 * ns + m6 * c;
    m[7] = m3 * m7 + ns * c;
}
