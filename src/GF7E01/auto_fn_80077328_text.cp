#define fn_80077328__FPUc fn_80077328
#include "types.h"

extern "C" void fn_800FE368(s32);
extern "C" void fn_800FE404(s32);
extern "C" void fn_800FE768(s32);
extern "C" void fn_800FE798(s32, s32, f32, f32, f32);
extern "C" void fn_80102D08(s32, s32);
extern "C" void fn_80108974(s32, void *, s32);
extern "C" void fn_8010B150(void *, s32);

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

extern "C" u8 lbl_802A2B60[];
extern "C" u8 lbl_802A2D20[];
/* SDA-resident in retail (`li r4, lbl@sda21`): scalar, indexed by address. */
extern "C" s8 lbl_803853C8;
extern "C" const f32 lbl_80388180;
extern "C" const f32 lbl_80388184;
extern "C" const f64 lbl_80388188;

void fn_80077328(u8 *arg0) {
    Vec v;
    u8 *p;
    s16 *q;
    s32 ofs;
    u8 b11b;

    if ((s8) arg0[0x1FE] != 0) {
        *(u8 *) (lbl_802A2B60 + (s32) (s8) arg0[0x1FA] * 0x48 + 0xA) =
            arg0[0x200];
        q = (s16 *) arg0;
        *(s16 *) (lbl_802A2B60 + (s32) (s8) arg0[0x1FA] * 0x48 + 8) =
            q[(s32) (s8) arg0[0x200] + 0x10D];
        *(u8 *) (lbl_802A2B60 + (s32) (s8) arg0[0x1FA] * 0x48 + 0xE) =
            arg0[0xE9];
        if ((s32) arg0[0x1FE] == 0x18) {
            *(s16 *) (lbl_802A2D20 + ((arg0[0x1FB] * 0x10) & 0x30) + 0x28) =
                *(s16 *) (arg0 + 0xDE);
        }
    }
    if (lbl_802A2B60[0x13D] == 1) {
        fn_80108974((s32) (s8) arg0[0x1FA], arg0 + 0x13C,
                    *(s16 *) (arg0 + 0x156) + *(s16 *) (arg0 + 0x1E8));
    }
    b11b = arg0[0x11B];
    if ((s8) b11b > 0) {
        fn_800FE404((s32) (s8) arg0[0x1FA]);
    } else if ((s8) b11b < 0) {
        fn_800FE368((s32) (s8) arg0[0x1FA]);
    }
    if (*(u32 *) (arg0 + 0x130) != 0 && lbl_802A2B60[0x13D] == 0) {
        v.x = *(f32 *) (arg0 + 0x13C);
        v.y = *(f32 *) (arg0 + 0x140);
        v.z = *(f32 *) (arg0 + 0x144);
        v.y = v.y + lbl_80388180;
        fn_8010B150(&v, (s32) (s8) (&lbl_803853C8)[(s8) arg0[0x1FB]]);
    }
    if (*(s16 *) (arg0 + 0xDE) > 0) {
        fn_800FE798(*(u32 *) (arg0 + 0x130) != 0 ? (s32) (s8) arg0[0x1FB]
                                                : (s32) (s8) arg0[0x1FA],
                    *(s16 *) (arg0 + 0x156) + *(s16 *) (arg0 + 0x1E8),
                    *(f32 *) (arg0 + 0x13C), *(f32 *) (arg0 + 0x140),
                    *(f32 *) (arg0 + 0x144));
    } else {
        fn_800FE768((s32) (s8) arg0[0x1FA]);
    }
    if (*(u8 **) (arg0 + 0x100) != 0 &&
        ((s8) arg0[0x1FE] == 0 || lbl_802A2B60[0x13F] == 2)) {
        *(s16 *) (arg0 + 0xDE) = *(s16 *) (*(u8 **) (arg0 + 0x100) + 0xDE);
        *(u16 *) (arg0 + 0xEA) = *(u16 *) (*(u8 **) (arg0 + 0x100) + 0xEA);
        *(u16 *) (arg0 + 0xEC) = *(u16 *) (*(u8 **) (arg0 + 0x100) + 0xEC);
    } else {
        *(u16 *) (arg0 + 0xEA) = 0;
    }
    *(s16 *) (lbl_802A2B60 + (s32) (s8) arg0[0x1FA] * 0x48 + 0x18) =
        *(s16 *) (arg0 + 0xDE);
    *(s16 *) (lbl_802A2B60 + (s32) (s8) arg0[0x1FA] * 0x48 + 0x1A) =
        *(s16 *) (arg0 + 0xE0);
    *(u16 *) (lbl_802A2B60 + (s32) (s8) arg0[0x1FA] * 0x48 + 0x1C) =
        *(u16 *) (arg0 + 0xEA);
    *(u16 *) (lbl_802A2B60 + (s32) (s8) arg0[0x1FA] * 0x48 + 0x1E) =
        *(u16 *) (arg0 + 0xEC);
    *(f32 *) (lbl_802A2B60 + (s32) (s8) arg0[0x1FA] * 0x48 + 0x20) =
        (f32) (*(s16 *) (arg0 + 0xEE)) * lbl_80388184;
    if ((s8) arg0[0x3A0] == 0) {
        fn_80102D08((s32) (s8) arg0[0x1FA], (s32) * (s16 *) (arg0 + 0x1E8));
    }
}
