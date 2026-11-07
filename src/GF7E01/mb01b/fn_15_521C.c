#include "types.h"

extern void fn_8001D1FC(void);
extern u8 lbl_15_rodata_EC[];
extern const f32 lbl_15_rodata_C0;
extern volatile u8 lbl_802A2B60[];
extern s32 fn_8001EEC0(u8 *);
extern void fn_800EB088(s32, u8, s32, s32);
extern void fn_80091E9C(s32, s32, s32, s32, f32, f32);
extern void fn_80020FD4(u8 *, s32, u8 *, u8 *);
extern void fn_800B44B4(void);

s32 fn_15_521C(u8 *selfp, u8 *arg1, u8 *arg2) {
    u8 *a;
    u8 *b;
    u8 *self;
    s32 n;

    self = (u8 *)(u32)selfp;
    a = *(u8 **)(self + 0x10);
    b = *(u8 **)(a + 0x10);

    if (*(u8 *)(lbl_802A2B60 + 0x142) == 5 &&
        !(*(u8 *)(lbl_802A2B60 + 0x177) & 1) &&
        *(u8 *)(b + 0x12B) == 0 && *(u8 *)(b + 0x12C) != 0) {
        n = fn_8001EEC0(arg1);
        fn_800EB088((s32)(arg2 + 8), *(u8 *)(arg1 + 0x2A), 5, 0);
        fn_80091E9C(0x36, 0, 0, 0, *(f32 *)lbl_15_rodata_EC, lbl_15_rodata_C0);
        *(u16 *)(self + 0xE2) += n;
        *(s16 *)(self + 0xDE) -= n;
        *(u32 *)(self + 0x100) += n;
        if (*(s16 *)(self + 0xDE) <= 0) {
            *(s16 *)(self + 0xDE) = 0;
            fn_80020FD4(self, 6, arg1, arg2);
            *(u16 *)(self + 6) &= ~2;
            *(u8 *)(b + 0x12B) = 1;
            fn_800B44B4();
            fn_8001D1FC();
        } else {
            *(u8 *)(a + 0x16C) = 1;
            if (*(u8 *)(b + 0x14E) == 0)
                *(u8 *)(b + 0x14E) = 1;
        }
    }
    return 0;
}
