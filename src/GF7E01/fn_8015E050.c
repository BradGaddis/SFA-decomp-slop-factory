#include "types.h"

typedef struct { f32 m[4][4]; } Mtx;
typedef struct { f64 v[8]; } Blk8;

extern Mtx lbl_802FA0B0;
void fn_8015D214(Blk8 *);
void fn_8015D25C(Blk8 *dst);
f32 fn_8015E350(f32 m[4][4], s32 *perm);

void fn_8015E050(void) {
    f32 out[4][4] __attribute__((aligned(16)));
    s32 perm[4];
    f32 m[4][4];
    f32 det;
    s32 i;
    s32 j;
    s32 k;
    f32 t;

    fn_8015D25C((Blk8 *)m);
    det = fn_8015E350(m, perm);
    if (det == 0.0f) return;
    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++)
            out[i][j] = 0.0f;
    for (j = 0; j < 4; j++) {
        for (i = 0; i < 4; i++) {
            s32 pi = perm[i];
            t = (f32) (pi == j);
            for (k = 0; k < i; k++) t -= m[pi][k] * out[k][j];
            out[i][j] = t;
        }
        for (i = 3; i >= 0; i--) {
            s32 pi = perm[i];
            t = out[i][j];
            for (k = i + 1; k < 4; k++) t -= m[pi][k] * out[k][j];
            out[i][j] = t / m[pi][i];
        }
    }
    fn_8015D214((Blk8 *)out);
}
