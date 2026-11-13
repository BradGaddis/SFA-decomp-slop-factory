#include "types.h"

extern u8 lbl_12_bss_44[];
extern u8 lbl_12_data_BE8[];
extern s32 fn_80015AFC(s32);

void fn_12_1D0D8(u8 *arg0) {
    u8 *dst = lbl_12_bss_44;
    s32 count = 0;
    s32 i;
    s32 j;

    for (i = 0; i < 6; i++) {
        u8 *p = dst;
        for (j = 0; j < 7; j++) {
            if ((s8) (u32) $arg0[i * 0x70 + j * 0x10 + 8] == 2) {
                p[0] = (u8) j;
                count += 1;
                dst += 2;
                p[1] = (u8) i;
                p += 2;
                if (count >= 0x10) {
                    j = 7;
                    i = 6;
                }
            }
        }
    }
    if (count > 0) {
        s32 n;
        s32 k;
        s32 idx = ((count * fn_80015AFC(2)) >> 8) * 2;
        s8 x = (s8) lbl_12_bss_44[idx];
        s8 y = (s8) lbl_12_bss_44[idx + 1];
        u8 *c = arg0 + y * 0x70 + x * 0x10;
        u8 *t = lbl_12_data_BE8 + (x & 1) * 0xC;

        c[9] = 1;
        c[8] = 3;
        for (n = 0; n < 3; n++) {
            for (k = 0; k < 2; k++) {
                s32 nx = x + (s8) t[0];
                s32 ny = y + (s8) t[1];

                if (nx >= 0 && nx < 7 && ny >= 0 && ny < 6) {
                    if ((s8) arg0[ny * 0x70 + nx * 0x10 + 8] == 1) {
                        arg0[ny * 0x70 + nx * 0x10 + 8] = 2;
                    }
                }
                t += 2;
            }
        }
    }
}
