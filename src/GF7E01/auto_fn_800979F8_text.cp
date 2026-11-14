#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80234518;
__declspec(section ".data") extern M2C_UNK lbl_80234524;
__declspec(section ".data") extern u8 lbl_802CF7C0[];
extern f32 lbl_80385B00;
extern const f32 lbl_80388750;
extern const f32 lbl_80388754;

extern "C" s32 fn_80015AFC(s32);
extern "C" s32 fn_80015AB8(s32);

extern "C" void fn_800979F8(void) {
    s32 m = (s32) lbl_80385B00;
    s32 v;
    s32 j;
    s32 i;
    u8 *p;
    s16 *t;
    u8 *base = lbl_802CF7C0;
    s32 s;
    u8 *q;
    u8 *r;

    for (i = 0; i < 32; i++) {
        p = base;
        s = i & 1;
        t = (s16 *) ((u8 *) &lbl_80234518 + s * 6);
        for (j = 0; j < 16; j++) {
            v = *p & 0x7F;
            if (v > 0) {
                if (v > 0x40) {
                    if (fn_80015AFC(0) < 0x80) {
                        q = (u8 *) &lbl_80234524 + s * 0x18
                            + ((s16) t[(s32) (lbl_80388750 * (f32) fn_80015AB8(0))] * 4);
                        r = lbl_802CF7C0 + (((i + M2C_FIELD(q, s16 *, 2)) & 0x1F) * 0x10)
                            + ((j + M2C_FIELD(q, s16 *, 0)) & 0xF);
                        if (r != 0) {
                            if (*(s8 *) r == 0) {
                                *r = (u8) (s32) (lbl_80388754 * (f32) v);
                            }
                        }
                    }
                }
                if (v - m <= 0) {
                    *p = 0;
                } else {
                    *(s8 *) p &= 0xFFFFFF80;
                    *p |= v - m;
                }
            }
            p++;
        }
        base += 0x10;
    }
}
