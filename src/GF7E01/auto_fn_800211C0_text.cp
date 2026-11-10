#define fn_800211C0__FPUcUsUs fn_800211C0
#include "types.h"

extern "C" void fn_8001DC88(u32);
extern "C" u32 fn_8010E1E4(void *, u32, u32);

typedef struct {
    u8 pad0[0x10];
    f32 f10;
    s16 n14;
    s16 n16;
    u8 pad18[0xC0 - 0x18];
    s32 c0;
    s32 c4;
    s32 c8;
} M;

extern M lbl_802A2D20;
extern u8 lbl_802A2B60[];
/* SDA-resident in retail (`li r6, lbl@sda21`): declare a scalar and index by address. */
extern s8 lbl_80385CC0;
extern const f64 lbl_80386F88;
extern s16 lbl_803851A0;
extern f32 lbl_803851A4;
extern f32 lbl_803851A8;
extern f32 lbl_803851AC;
extern f32 lbl_803851B0;
extern const f32 lbl_80386F80;

void fn_800211C0(u8 *self, u16 arg1, u16 arg2) {
    u32 ret;
    s32 add;
    s8 v;
    s16 n;
    s32 n32;
    f32 t;
    f32 s;

    lbl_802A2D20.c4 = arg2;
    lbl_802A2D20.c0 = lbl_802A2D20.c0 + 1;
    lbl_802A2D20.c8 = (s32) * (s16 *) (self + 0xF4);
    if (*(u16 *) (self + 0xE4) == 0) {
        return;
    }
    if (arg1 < 8) {
        v = (&lbl_80385CC0)[arg1];
        if (v < 0x64) {
            (&lbl_80385CC0)[arg1] = v + 1;
        }
    }
    if (arg1 != 0) {
        return;
    }
    fn_8010E1E4(self + 0x70, (u32) * (u16 *) (self + 0xE4), 2);
    if (lbl_802A2B60[0x13F] == 1) {
        fn_8001DC88((u32) * (u16 *) (self + 0xE4));
        return;
    }
    ret = (u32) * (u16 *) (self + 0xE4);
    if (lbl_802A2D20.f10 > lbl_80386F80) {
        n32 = lbl_802A2D20.n14 + 1;
        lbl_802A2D20.n14 = n32;
        if ((s16) n32 > 0x3E7) {
            lbl_802A2D20.n14 = 0x3E7;
        }
        t = (f32) (lbl_802A2D20.n14 / lbl_803851A0) * lbl_803851A8 +
            lbl_803851A4;
        if (t < lbl_803851A4) {
            t = lbl_803851A4;
        }
        if (t > lbl_803851AC) {
            t = lbl_803851AC;
        }
        s = lbl_802A2D20.f10 + t;
        lbl_802A2D20.f10 = s;
        if (s > lbl_803851B0) {
            lbl_802A2D20.f10 = lbl_803851B0;
        }
        if ((lbl_802A2D20.n14 % 10) == 0) {
            add = (lbl_802A2D20.n14 / 10) * 5;
            if (add > 0x1E) {
                add = 0x1E;
            }
            ret += add;
        }
    } else {
        lbl_802A2D20.n14 = 1;
        lbl_802A2D20.f10 = lbl_803851A4;
    }
    if (lbl_802A2D20.n16 < lbl_802A2D20.n14) {
        lbl_802A2D20.n16 = lbl_802A2D20.n14;
    }
    fn_8001DC88(ret);
    fn_8010E1E4(self + 0x80, 0, 3);
}
