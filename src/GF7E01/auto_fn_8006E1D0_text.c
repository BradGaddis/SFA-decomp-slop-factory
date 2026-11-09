#include "types.h"

extern u8 lbl_802BD140[];
extern f32 lbl_80385DDC;
extern s16 lbl_80385E68;

extern void fn_800134B4(void *dst, void *src, f32 a, f32 b);
extern void fn_80011CCC(void *a, void *b);
extern void fn_8015D214(void *a);
extern void fn_800A22B4(s32 a, f32 b);
extern void fn_80016D70(s32 a, void *b, f32 c);

void fn_8006E1D0(u8 *arg0, s32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1) {
    u8 buf2[0x30] __attribute__((aligned(16)));
    u8 buf1[0x40] __attribute__((aligned(16)));

    fn_800134B4(buf2, lbl_802BD140 + (arg1 & 1) * 0x30, farg0, farg1);
    if ((*(s16 *) (arg0 + 8) & 1) == 0 && farg0 < lbl_80385DDC && lbl_80385E68 != 0) {
        s16 v = *(s16 *) arg0;

        fn_80011CCC(buf1, buf2);
        fn_8015D214(buf1);
        fn_800A22B4(v, farg1);
        return;
    }
    fn_80016D70(*(s16 *) arg0, buf2, farg1);
}
