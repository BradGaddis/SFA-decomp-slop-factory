#include "types.h"
extern void *lbl_80385DD0;
extern f32 *lbl_80385190;
extern const f32 lbl_80387E58;
extern void fn_8008D454(s16 *, s32);
extern void fn_800139B8(f32 *, s16 *, s32, s32);
extern void fn_8016106C(s32, s32);
extern void fn_80016E6C(s32, f32 *);
void fn_80068F34(s32 a, s32 b) {
    s16 v[4];
    f32 out[12];
    s16 *tbl;
    s16 *p;
    f32 *m;
    switch (a) {
    case 1:
        switch (b) {
        case 2:
            if (lbl_80385DD0 != 0) {
                tbl = *(s16 **)lbl_80385DD0;
                p = (s16 *)((u8 *)tbl + b * 8);
                fn_8008D454(v, b);
                v[0] += 0x8000;

                fn_800139B8(out, v, 0, 0);
                m = lbl_80385190;
                out[9] = m[0] - lbl_80387E58 * out[6];
                out[10] = m[1] - lbl_80387E58 * out[7];
                out[11] = m[2] - lbl_80387E58 * out[8];
                fn_8016106C(*p, 3);
                fn_80016E6C(*p, out);
            }
            break;
        }
        break;
    case 2:
        break;
    case 3:
        break;
    }
}
