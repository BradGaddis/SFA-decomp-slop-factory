#include "types.h"

extern f32 lbl_12_rodata_BB0[];
extern f32 lbl_12_rodata_BB8[];
extern f32 lbl_12_rodata_BBC[];
extern u32 lbl_80385AE8;
extern f32 fn_80070A88(s16, void *, f32);
extern void fn_80016D70(s16, void *);

void fn_12_1D314(u8 *arg0) {
    f32 v[12];
    f32 s;
    f32 d;
    f32 *m;
    u8 *b;
    u8 *c;
    s32 i;
    s32 j;

    c = arg0;
    for (i = 0; i < 6; i++) {
        for (j = 0, b = c; j < 7; j++) {
            if (*(s8 *) (b + 0x144) != 0 && *(s8 *) (b + 0x145) != 0) {
                d = fn_80070A88(0x19C2, *(void **) (b + 0x148), lbl_12_rodata_BB0[0]);
                m = *(f32 **) (b + 0x148);
                s = *(f32 *) (b + 0x140);
                v[0] = s * m[0];
                v[1] = s * m[1];
                v[2] = s * m[2];
                v[3] = s * m[3];
                v[4] = s * m[4];
                v[5] = s * m[5];
                v[6] = s * m[6];
                v[7] = s * m[7];
                v[8] = s * m[8];
                v[9] = m[9];
                v[10] = m[10];
                v[11] = m[11];
                d = d * *(f32 *) (b + 0x13C);
                if (lbl_80385AE8 & 1) {
                    d = d * lbl_12_rodata_BB8[0];
                }
                if (d > lbl_12_rodata_BBC[0]) {
                    fn_80016D70(0x19C2, v);
                }
            }
            b += 0x10;
        }
        c += 0x70;
    }
}
