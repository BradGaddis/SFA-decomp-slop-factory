#include "types.h"

extern u8 lbl_802A2B60[];
extern const f32 lbl_8038A418;
extern const f32 lbl_8038A424;
extern const f32 lbl_8038A428;
extern const f32 lbl_8038A42C;
extern const f32 lbl_8038A430;

#define FLAGS (lbl_802A2B60[0x152])
#define OUT(i) (*(f32 *) ((u8 *) arg0 + 0x38 + 4 * (i)))

void fn_80112284(void *arg0) {
    f32 mtx[16];
    f32 *p;

    switch (lbl_802A2B60[0x153]) {
    case 2:
        mtx[0] = lbl_8038A418;
        mtx[1] = lbl_8038A418;
        mtx[2] = lbl_8038A424;
        mtx[3] = lbl_8038A428;
        mtx[4] = lbl_8038A424;
        mtx[5] = lbl_8038A418;
        mtx[6] = lbl_8038A424;
        mtx[7] = lbl_8038A428;
        p = mtx;
        if (FLAGS & (1 << 0)) {
            p += 4;
            OUT(0) = lbl_8038A418;
            OUT(1) = lbl_8038A418;
            OUT(2) = lbl_8038A424;
            OUT(3) = lbl_8038A428;
        }
        if (FLAGS & (1 << 1)) {
            OUT(4) = p[0];
            OUT(5) = p[1];
            OUT(6) = p[2];
            OUT(7) = p[3];
            p += 4;
        }
        if (FLAGS & (1 << 2)) {
            OUT(8) = p[0];
            OUT(9) = p[1];
            OUT(10) = p[2];
            OUT(11) = p[3];
            p += 4;
        }
        if (FLAGS & (1 << 3)) {
            OUT(12) = p[0];
            OUT(13) = p[1];
            OUT(14) = p[2];
            OUT(15) = p[3];
        }
        break;
    case 3:
        mtx[0] = lbl_8038A418;
        mtx[1] = lbl_8038A418;
        mtx[2] = lbl_8038A424;
        mtx[3] = lbl_8038A42C;
        mtx[4] = lbl_8038A424;
        mtx[5] = lbl_8038A418;
        mtx[6] = lbl_8038A424;
        mtx[7] = lbl_8038A42C;
        mtx[8] = lbl_8038A430;
        mtx[9] = lbl_8038A42C;
        mtx[10] = lbl_8038A424;
        mtx[11] = lbl_8038A42C;
        p = mtx;
        if (FLAGS & (1 << 0)) {
            p += 4;
            OUT(0) = lbl_8038A418;
            OUT(1) = lbl_8038A418;
            OUT(2) = lbl_8038A424;
            OUT(3) = lbl_8038A42C;
        }
        if (FLAGS & (1 << 1)) {
            OUT(4) = p[0];
            OUT(5) = p[1];
            OUT(6) = p[2];
            OUT(7) = p[3];
            p += 4;
        }
        if (FLAGS & (1 << 2)) {
            OUT(8) = p[0];
            OUT(9) = p[1];
            OUT(10) = p[2];
            OUT(11) = p[3];
            p += 4;
        }
        if (FLAGS & (1 << 3)) {
            OUT(12) = p[0];
            OUT(13) = p[1];
            OUT(14) = p[2];
            OUT(15) = p[3];
        }
        break;
    case 4:
        mtx[0] = lbl_8038A418;
        mtx[1] = lbl_8038A418;
        mtx[2] = lbl_8038A424;
        mtx[3] = lbl_8038A42C;
        mtx[4] = lbl_8038A424;
        mtx[5] = lbl_8038A418;
        mtx[6] = lbl_8038A424;
        mtx[7] = lbl_8038A42C;
        mtx[8] = lbl_8038A418;
        mtx[9] = lbl_8038A42C;
        mtx[10] = lbl_8038A424;
        mtx[11] = lbl_8038A42C;
        mtx[12] = lbl_8038A424;
        mtx[13] = lbl_8038A42C;
        mtx[14] = lbl_8038A424;
        mtx[15] = lbl_8038A42C;
        p = mtx;
        if (FLAGS & (1 << 0)) {
            p += 4;
            OUT(0) = lbl_8038A418;
            OUT(1) = lbl_8038A418;
            OUT(2) = lbl_8038A424;
            OUT(3) = lbl_8038A42C;
        }
        if (FLAGS & (1 << 1)) {
            OUT(4) = p[0];
            OUT(5) = p[1];
            OUT(6) = p[2];
            OUT(7) = p[3];
            p += 4;
        }
        if (FLAGS & (1 << 2)) {
            OUT(8) = p[0];
            OUT(9) = p[1];
            OUT(10) = p[2];
            OUT(11) = p[3];
            p += 4;
        }
        if (FLAGS & (1 << 3)) {
            OUT(12) = p[0];
            OUT(13) = p[1];
            OUT(14) = p[2];
            OUT(15) = p[3];
        }
        break;
    }
    *(s32 *) ((u8 *) arg0 + 0x1e8) = -1;
}
