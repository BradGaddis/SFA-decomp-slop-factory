#include "types.h"

typedef struct {
    f32 f00;
    f32 f04;
    f32 f08;
    f32 f0C;
    f32 f10;
    f32 f14;
    f32 grid[8][8];
    f32 vec[8][8][3];
} Surf;

extern Surf lbl_802BD430;

extern const f32 lbl_8038810C;
extern const f32 lbl_80388110;
extern const f32 lbl_80388120;
extern const f32 lbl_80388124;
extern const f32 lbl_80388128;

extern f64 __frsqrte(f64);

f32 fn_80074BDC(f32 *arg0, f32 arg1, f32 arg2) {
    Surf *s = &lbl_802BD430;
    f32 u = (lbl_8038810C * s->f00 + arg1) * (lbl_80388120 * s->f08);
    f32 v = (lbl_8038810C * s->f04 + arg2) * (lbl_80388120 * s->f0C);
    s32 i = (s32) (u + lbl_80388124) - 999999;
    s32 j = (s32) (v + lbl_80388124) - 999999;
    f32 fu = u - (f32) i;
    f32 fv = v - (f32) j;
    f32 wu = lbl_80388110 - fu;
    f32 wv = lbl_80388110 - fv;
    f32 h = (s->grid[(j + 1) & 7][(i + 1) & 7] * fu + s->grid[(j + 1) & 7][i & 7] * wu) * fv
          + (s->grid[j & 7][(i + 1) & 7] * fu + s->grid[j & 7][i & 7] * wu) * wv;

    if (arg0 != 0) {
        f32 m;

        arg0[0] = (s->vec[(j + 1) & 7][(i + 1) & 7][0] * fu + s->vec[(j + 1) & 7][i & 7][0] * wu) * fv
                + (s->vec[j & 7][(i + 1) & 7][0] * fu + s->vec[j & 7][i & 7][0] * wu) * wv;
        arg0[1] = (s->vec[(j + 1) & 7][(i + 1) & 7][1] * fu + s->vec[(j + 1) & 7][i & 7][1] * wu) * fv
                + (s->vec[j & 7][(i + 1) & 7][1] * fu + s->vec[j & 7][i & 7][1] * wu) * wv;
        arg0[2] = (s->vec[(j + 1) & 7][(i + 1) & 7][2] * fu + s->vec[(j + 1) & 7][i & 7][2] * wu) * fv
                + (s->vec[j & 7][(i + 1) & 7][2] * fu + s->vec[j & 7][i & 7][2] * wu) * wv;

        m = (arg0[2] * arg0[2]) + ((arg0[0] * arg0[0]) + (arg0[1] * arg0[1]));
        if (m > lbl_80388128) {
            f32 inv = (f32) __frsqrte(m);

            arg0[0] = arg0[0] * inv;
            arg0[1] = arg0[1] * inv;
            arg0[2] = arg0[2] * inv;
        } else {
            arg0[0] = s->vec[j & 7][i & 7][0];
            arg0[1] = s->vec[j & 7][i & 7][1];
            arg0[2] = s->vec[j & 7][i & 7][2];
        }
    }
    return h + s->f14;
}
