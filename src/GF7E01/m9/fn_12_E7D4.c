#include "types.h"

extern u8 lbl_802B2900[];
extern u8 lbl_802A2D20[];
extern u8 lbl_12_data_3FC[];
extern f32 lbl_12_data_404[];
extern u8 *fn_8003D1D4(void *, void *, s32, s32);
extern void fn_8002010C(void *, s32, s32);
extern void fn_12_E8CC(void);

u8 *fn_12_E7D4(void *a, u8 *b) {
    u8 *r = fn_8003D1D4(lbl_802B2900, a, -1, 0x140);
    s16 n;
    s8 i;
    u8 v;

    if (r != NULL) {
        fn_8002010C(r, 4, -1);
        *(u16 *) (r + 6) &= ~3;
        *(void **) (r + 0x20) = fn_12_E8CC;
        *(s16 *) (r + 0x10c) = *(s16 *) (b + 0x2c);
        *(u8 *) (r + 0x10e) = (u8) (*(s32 *) (lbl_802A2D20 + 0xc) % 3);
        n = *(s16 *) (b + 0xc);
        if (n > 0 && n <= 5) {
            i = (s8) (n - 1);
            v = lbl_12_data_3FC[i];
            *(u8 *) (r + 0x112) = v;
            *(s16 *) (r + 0x114) = (s8) v;
            *(f32 *) (r + 0x118) = lbl_12_data_404[i];
        }
    }
    return r;
}
