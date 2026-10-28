#include "types.h"

extern "C" {
extern const f32 lbl_803870B8;
extern u8 lbl_802A2B60[];
extern u8 lbl_802A2B50[];
extern void fn_8015E904(u8 *, s32);
extern f32 fn_80028884(s32, s32, s32, u8 *, void *, s32);
}

extern "C" f32 fn_800284DC(s32 a, s32 b, s32 c, s32 n) {
    u8 __attribute__((aligned(16))) buf[0x10];

    if (n < 0 || n >= 0xA8) {
        return lbl_803870B8;
    }
    fn_8015E904(buf, c);
    return fn_80028884(*(s32 *)(lbl_802A2B60 + 0x190), a, b, buf, lbl_802A2B50, n);
}
