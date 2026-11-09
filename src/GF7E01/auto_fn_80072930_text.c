#include "types.h"

extern void fn_80177900(u32, s32);
extern s32 fn_8001CDA4(void *, void *, f32);
extern void fn_8008D478(void *, void *, void *);
extern void fn_80019C50(void *);
extern void fn_80019808(s32, void *, void *);
extern void fn_80019898(s32, s32);
__declspec(section ".data") extern u8 lbl_802BD060[];
__declspec(section ".data") extern u8 lbl_802BD080[];
__declspec(section ".data") extern u8 lbl_802BD0A0[];
extern s32 lbl_80385B14;
extern f32 lbl_80385DD4;
extern f32 lbl_80385DD8;
extern s16 lbl_80385E2C;
extern s16 lbl_80385E2E;

void fn_80072930(f32 farg0) {
    u8 v44[36];
    u8 a32[12];
    u8 __attribute__((aligned(16))) a16[16];

    f32 t;
    s16 r0;

    fn_80177900(0x80000001, 0);
    t = ((f32 *) lbl_802BD060)[lbl_80385B14];
    lbl_80385DD4 = t;
    lbl_80385DD8 = ((f32 *) lbl_802BD080)[lbl_80385B14];
    if (fn_8001CDA4(&lbl_802BD080[0], &lbl_802BD060[0], t) != 0) {
        r0 = lbl_80385E2E;
    } else {
        r0 = ((s16 *) lbl_802BD0A0)[lbl_80385B14];
    }
    lbl_80385E2C = r0;
    fn_8008D478(&v44, a32, a16);
    fn_80019C50(a16);
    fn_80019808(0, a32, &v44);
    fn_80019898(0, 1);
    fn_80019898(1, 0);
    fn_80019898(1, 0);
}
