#include "types.h"

extern u8 *fn_8003D1D4();
extern void fn_8002010C();
extern void fn_11_3C9B4();
extern void fn_11_8CDC();
extern u32 fn_800976D0();
extern f32 lbl_11_rodata_858;
extern u8 lbl_802A2B50[];
extern u8 lbl_802B2900[];

void fn_11_8B44(u32 arg0, u8 *arg1) {
    s16 sv[3];
    f32 vec[3] __attribute__((aligned(16)));
    u8 *obj;
    u8 *p;
    s32 c1;
    s32 c2;
    s32 c3;

    obj = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x130);
    if (obj == NULL) {
        goto done;
    }
    fn_11_3C9B4(arg1, vec);
    *(u8 **) (obj + 0x100) = arg1;
    fn_8002010C(obj, 4, -1);
    *(u32 *) (obj + 0x20) = (u32) fn_11_8CDC;
    *(u16 *) (obj + 6) &= 0xFFFE;
    *(s32 *) (obj + 0xA8) = 0;
    *(s16 *) (obj + 0xF4) = 0x6F;
    *(f32 *) (obj + 0x80) = vec[0];
    *(f32 *) (obj + 0x84) = vec[1];
    *(f32 *) (obj + 0x88) = vec[2];
    *(u32 *) (obj + 0x90) = *(u32 *) (lbl_802A2B50 + 0);
    *(u32 *) (obj + 0x94) = *(u32 *) (lbl_802A2B50 + 4);
    *(u32 *) (obj + 0x98) = *(u32 *) (lbl_802A2B50 + 8);
    p = *(u8 **) (obj + 0x100);
    if (p == NULL) {
        c1 = 0;
    } else {
        c1 = (s8) p[0x12];
    }
    *(u32 *) (obj + 0x94) = (u32) (c1 << 13);
    sv[0] = *(u32 *) (obj + 0x90);
    sv[1] = *(u32 *) (obj + 0x94);
    sv[2] = *(u32 *) (obj + 0x98);
    p = *(u8 **) (obj + 0x100);
    if (p == NULL) {
        c2 = 0;
    } else {
        c2 = (s8) p[4];
    }
    if (p == NULL) {
        c3 = 0;
    } else {
        c3 = (s8) p[5];
    }
    *(f32 *) (obj + 0x120) = lbl_11_rodata_858 * (f32) c3;
    *(u32 *) (obj + 0x124) = fn_800976D0(obj, obj + 0x80, sv, c2 & 1);
done:
    return;
}
