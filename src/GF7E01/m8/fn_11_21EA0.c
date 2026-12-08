#include "types.h"

extern s32 fn_8001EEC0(const u8 *);
extern void fn_11_3C2E4(s16);
extern void fn_800EB088(u8 *, u8, s32, s32);
extern void fn_80020FD4(u8 *, s32, void *, void *);
extern void fn_8009145C(s32, void *, s32, s32, f32, f32);

extern const f32 lbl_11_rodata_1080;
extern const f32 lbl_11_rodata_109C;

s32 fn_11_21EA0(u8 * __restrict arg0, u8 * __restrict arg1, u8 *arg2) {
    u8 *self = arg0;
    u32 n;
    s32 d;

    n = fn_8001EEC0(arg1);
    if (!(*(u16 *)(self + 0x122) & 0x40)) {
        *(s8 *)(arg2 + 0x20) = 0x1D;
        fn_11_3C2E4(*(s16 *)(self + 0xF4));
        return 0;
    }
    d = *(s16 *)(self + 0xDE);
    if (d > 0 && (s32) n > 0) {
        *(s16 *)(self + 0xDE) = *(s16 *)(self + 0xDE) - (s32) n;
        *(f32 *)(self + 0xE8) = lbl_11_rodata_1080;
        fn_800EB088(arg2 + 8, *(u8 *)(arg1 + 0x2A), 5, 0);
        if (*(s16 *)(self + 0xDE) <= 0) {
            *(s16 *)(self + 0xDE) = 0;
            *(u16 *)(arg0 + 6) &= ~2;
            fn_80020FD4(self, 6, arg1, arg2);
            return 1;
        }
        fn_8009145C(0x36, self + 0x80, 0, 0, lbl_11_rodata_1080, lbl_11_rodata_109C);
    }
    return 0;
}
