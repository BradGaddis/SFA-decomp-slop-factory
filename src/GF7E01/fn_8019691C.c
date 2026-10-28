#include "types.h"

extern u8 lbl_80336728[];
extern f32 lbl_802FA0B0[4][4];
extern void fn_8013AD04(f32 *, f32 *, f32 *);

void fn_8019691C(s32 idx) {
    f32 mtx[12];
    f32 *p = (f32 *)(lbl_80336728 + idx * 0x120);
    f32 a0 = lbl_802FA0B0[0][0];
    f32 a1 = lbl_802FA0B0[1][0];
    f32 a2 = lbl_802FA0B0[2][0];
    f32 a3 = lbl_802FA0B0[3][0];
    f32 b0 = lbl_802FA0B0[0][1];
    f32 b1 = lbl_802FA0B0[1][1];
    f32 b2 = lbl_802FA0B0[2][1];
    f32 b3 = lbl_802FA0B0[3][1];
    f32 c0 = lbl_802FA0B0[0][2];
    f32 c1 = lbl_802FA0B0[1][2];
    f32 c2 = lbl_802FA0B0[2][2];
    f32 c3 = lbl_802FA0B0[3][2];

    mtx[0] = a0; mtx[1] = a1; mtx[2] = a2; mtx[3] = a3;
    mtx[4] = b0; mtx[5] = b1; mtx[6] = b2; mtx[7] = b3;
    mtx[8] = c0; mtx[9] = c1; mtx[10] = c2; mtx[11] = c3;
    fn_8013AD04(p + 0x1C, mtx, p + 0x10);
    fn_8013AD04(p + 0x28, p + 0x10, p + 0x34);
}
