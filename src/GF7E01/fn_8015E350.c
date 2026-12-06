#include "types.h"

f32 fn_8015E350(f32 m[4][4], s32 *perm) {
    f32 scale[4];
    f32 det;
    f32 big;
    f32 t;
    f32 p;
    s32 i;
    s32 j;
    s32 k;
    s32 imax;
    s32 tmp;

    perm[0] = 0;
    perm[1] = 1;
    perm[2] = 2;
    perm[3] = 3;
    for (i = 0; i < 4; i++) {
        big = 0.0f;
        for (j = 0; j < 4; j++) {
            t = m[i][j];
            if (t < 0.0f) t = -t;
            if (t > big) big = t;
        }
        if (big == 0.0f) return 0.0f;
        scale[i] = 1.0f / big;
    }
    det = 1.0f;
    for (i = 0; i < 4; i++) {
        big = -1.0f;
        for (j = i; j < 4; j++) {
            t = m[perm[j]][i];
            if (t < 0.0f) t = -t;
            t = scale[perm[j]] * t;
            if (t > big) { big = t; imax = j; }
        }
        if (imax != i) {
            tmp = perm[imax];
            det = -det;
            perm[imax] = perm[i];
            perm[i] = tmp;
        }
        p = m[perm[i]][i];
        det = det * p;
        if (p == 0.0f) return det;
        {
        f32 *piv = m[perm[i]];
        for (j = i + 1; j < 4; j++) {
            f32 *row = m[perm[j]];
            row[i] = row[i] / p;
            for (k = i + 1; k < 4; k++) {
                row[k] = row[k] - row[i] * piv[k];
            }
        }
        }
    }
    return det;
}
