#include "types.h"

extern u8 lbl_802B8A00[];
extern f32 lbl_80385B00;
extern s16 lbl_80385DC8;
extern s32 lbl_80385DD0;
extern f32 lbl_80385DD4;
extern f32 lbl_80385DD8;
extern f32 lbl_80385DDC;
extern f32 lbl_80385DE0;
extern s16 lbl_80385E2C;
extern s16 lbl_80385E2E;
extern s32 lbl_80385E40;
extern s32 lbl_80385E44;
extern u32 lbl_80385E48;
extern s32 lbl_80385E4C;
extern s32 lbl_80385E50;
extern s32 lbl_80385E54;
extern s32 lbl_80385E58;
extern const f32 lbl_80387DE8;
extern const f32 lbl_80387DEC;
extern f32 lbl_80387E80;
extern f32 lbl_80387FC8;

extern u32 fn_8015FFD4(u32);
extern void fn_80071F6C(void);

void fn_80071E58(f32 farg0, f32 farg1, f32 farg2) {
    u8 *base = lbl_802B8A00;
    f32 *pa = (f32 *)(base + 0x4660);
    f32 *pb = (f32 *)(base + 0x4680);
    s16 *pc = (s16 *)(base + 0x46A0);
    f32 v = lbl_80387FC8 * lbl_80385B00;
    f32 w = lbl_80387DEC;
    s32 i;

    for (i = 0; i < 8; i++) {
        pa[i] = v;
        pb[i] = w;
        pc[i] = 0;
    }
    lbl_80385DD4 = v;
    lbl_80385DD8 = w;
    lbl_80385E2C = 0;
    lbl_80385E2E = 0;
    lbl_80385DE0 = lbl_80387DE8;
    lbl_80385E44 = 2;
    lbl_80385DC8 = 0;
    lbl_80385DDC = lbl_80387E80;
    lbl_80385E40 = 0;
    if (lbl_80385E48 == 0) {
        lbl_80385E48 = fn_8015FFD4(0x18000);
        lbl_80385E54 = 0;
        lbl_80385E58 = 0x18000;
        lbl_80385E4C = 0;
        lbl_80385E50 = 0;
        lbl_80385DD0 = 0;
    }
    fn_80071F6C();
}
