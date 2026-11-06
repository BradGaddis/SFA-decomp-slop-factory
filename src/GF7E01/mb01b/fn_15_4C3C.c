#include "types.h"

extern const f32 lbl_15_rodata_EC;
extern const f32 lbl_15_rodata_C0;
extern u8 lbl_15_rodata_EC_arr[];
extern s32 fn_8001EEC0(u8 *);
extern void fn_800EB088(s32, u8, s32, s32);
extern void fn_80091E9C(s32, s32, s32, s32, f32, f32);
extern void fn_80020FD4(u8 *, s32, u8 *, u8 *);

s32 fn_15_4C3C(u8 *self, u8 *arg1, u8 *arg2) {
    u8 *a = *(u8 **)(self + 0x10);
    u8 *b = *(u8 **)(a + 0x10);
    u8 *c = *(u8 **)(b + 0x10);
    s32 n;

    if (*(u8 *)(*(u8 **)(*(u8 **)(*(u8 **)(self + 0x10) + 0x10) + 0x10) +
                 0x12D) != 0) {
        if (*(s16 *)(*(u8 **)(self + 0x10) + 0xDE) > 0) {
            n = fn_8001EEC0(arg1);
            fn_800EB088((s32)(arg2 + 8), *(u8 *)(arg1 + 0x2A), 5, 0);
            fn_80091E9C(0x36, 0, 0, 0, *(f32 *)lbl_15_rodata_EC_arr,
                        lbl_15_rodata_C0);
            *(u16 *)(a + 0xE2) += n;
            *(s16 *)(a + 0xDE) -= n;
            if (*(s16 *)(a + 0xDE) <= 0) {
                *(s16 *)(a + 0xDE) = 0;
                fn_80020FD4(a, 6, arg1, arg2);
                *(u16 *)(self + 6) &= ~2;
            } else {
                *(f32 *)(a + 0xE8) = lbl_15_rodata_EC;
            }
        }
    }
    return 0;
}
