#include "types.h"

extern s32 fn_80015AFC(s32);

typedef struct { s8 dx; s8 dy; } Nb;
typedef struct { Nb p[2]; } NbPair;

__declspec(section ".data") extern NbPair lbl_80234500[2][3];
extern u8 lbl_802CF780[];

void fn_80096F04(u8 *arg0) {
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 cnt;
    s32 idx;
    s32 a;
    s32 b;
    u8 *w;
    u8 *dst;
    s8 *tbl;

    i = 0;
    w = lbl_802CF780;
    cnt = 0;
    while (i < 6) {
        dst = w;
        j = 0;
        while (j < 5) {
            if (M2C_FIELD(arg0 + i * 0x3C + j * 0xC, s8 *, 8) == 2) {
                dst[0] = (u8) j;
                dst[1] = (u8) i;
                w += 2;
                dst += 2;
                cnt += 1;
                if (cnt >= 0x10) {
                    j = 5;
                    i = 6;
                }
            }
            j += 1;
        }
        i += 1;
    }
    if (cnt <= 0) {
        return;
    }
    idx = (cnt * fn_80015AFC(2)) >> 8;
    a = (s8) lbl_802CF780[idx * 2];
    b = (s8) lbl_802CF780[idx * 2 + 1];
    arg0[b * 0x3C + a * 0xC + 9] = 1;
    arg0[b * 0x3C + a * 0xC + 8] = 3;
    tbl = (s8 *) &lbl_80234500 + (a & 1) * 0xC;
    for (k = 0; k < 6; k++) {
        s32 x = a + tbl[k * 2];
        s32 y = b + tbl[k * 2 + 1];
        if ((x >= 0) && (x < 5) && (y >= 0) && (y < 6)) {
            s32 off = y * 0x3C + x * 0xC;
            if (*(s8 *) (arg0 + off + 8) == 1) {
                arg0[off + 8] = 2;
            }
        }
    }
}
