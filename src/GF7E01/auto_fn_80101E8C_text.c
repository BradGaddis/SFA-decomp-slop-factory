#include "types.h"
extern void fn_800FAF2C(void *, void *, void *, void *);
extern void fn_800FAF9C();
extern void fn_801775E4();
extern void fn_80177604();
extern void fn_800FADE0(void *, s32, u32, f32, f32, f32, f32, f32);
extern void fn_8016F89C(void *);
extern s32 lbl_80385B14;
extern const f32 lbl_80389E28;
extern const f32 lbl_80389E2C;
extern const f32 lbl_80389E30;
extern const f32 lbl_80389E34;
extern const f32 lbl_80389E38;
void fn_80101E8C(u8 *arg0) {
    s32 n = lbl_80385B14;
    s8 *q = (s8 *) arg0;
    if (n < 4) {
        fn_80177604();
        fn_801775E4();
        fn_800FAF9C();
        if (q[n + 0x90] == 0) {
            fn_800FADE0(arg0 + 0x40, 0, 0x10003A05, lbl_80389E28, lbl_80389E2C, lbl_80389E30, lbl_80389E34, lbl_80389E28);
            fn_800FAF2C(arg0 + 0x40, arg0 + 0x44, arg0 + 0x60, arg0 + 0x64);
            *(f32 *) (arg0 + 0x60) = lbl_80389E38;
            *(f32 *) (arg0 + 0x64) = lbl_80389E38;
            fn_8016F89C(arg0 + 0x40);
        }
    }
}
