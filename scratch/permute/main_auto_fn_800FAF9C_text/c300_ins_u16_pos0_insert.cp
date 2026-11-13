#include "types.h"

typedef struct {
    u8 gap0[0x260];
    f32 a6[4];
    f32 a7[4];
    f32 a8[4];
    f32 a9[4];
    f32 aA[4];
    f32 aB[4];
    f32 aC[4];
} Tables;

extern "C" {
extern u8 lbl_802D7B98[];
extern s32 lbl_80385B14;
extern f32 lbl_80389C30;
extern f32 lbl_80389C34;
extern void fn_80176FD8(f32 *, f32 *, f32 *, f32 *, f32 *, f32 *);
}

void fn_800FAF9C(void) {
    u16 s0;
    Tables *t;
    f32 buf[6];
    s32 i;

    t = (Tables *)lbl_802D7B98;
    i = lbl_80385B14;
    fn_80176FD8(&buf[5], &buf[4], &buf[3], &buf[2], &buf[1], &buf[0]);
    t->a7[i] = buf[3] / lbl_80389C30;
    t->a9[i] = buf[5];
    buf[i] = buf[2] / lbl_80389C34;
    t->aA[i] = buf[4];
    t->aB[i] = buf[3];
    t->aC[i] = buf[2];
    t->a6[i] = t->a7[i] / buf[i];
}
