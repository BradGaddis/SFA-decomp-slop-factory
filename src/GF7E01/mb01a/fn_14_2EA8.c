#include "types.h"

extern const f32 lbl_14_rodata_A8;
extern const f32 lbl_14_rodata_B8;
extern u8 lbl_80385C90;

extern u32 fn_8001EEC0(void *);
extern void fn_800EB088(void *, u32, u32, u32);
extern void fn_80020FD4(void *, s32, void *, void *);
extern void fn_80091020(u32, f32);
extern void fn_80091E9C(u32, u32, u32, u32, f32, f32);
extern void fn_8005E564(void *, void *, s32);

s32 fn_14_2EA8(u8 *self, u8 *arg1, u8 *arg2) {
    u8 *p;
    u8 *q;
    u32 n;

    q = *(u8 **)(self + 0x10);
    p = *(u8 **)(*(u8 **)(*(u8 **)(self + 0x10) + 0x10) + 0x10);
    if (*(f32 *)(*(u8 **)(self + 0x10) + 0x104) > lbl_14_rodata_A8) {
        if (*(s16 *)(q + 0xDE) > 0) {
            n = fn_8001EEC0(arg1);
            fn_800EB088(arg2 + 8, *(u8 *)(arg1 + 0x2A), 5, 0);
            *(u16 *)(q + 0xE2) = *(u16 *)(q + 0xE2) + n;
            *(s16 *)(q + 0xDE) = *(s16 *)(q + 0xDE) - n;
            if (*(s16 *)(q + 0xDE) <= 0) {
                if (*(u8 *)(p + 0x10E) == 0) {
                    *(u8 *)(p + 0x10E) = *(u8 *)(q + 0x100) + 1;
                } else {
                    *(s16 *)(q + 0xDE) = 1;
                }
            }
            if (*(s16 *)(q + 0xDE) <= 0) {
                *(s16 *)(q + 0xDE) = 0;
                fn_80020FD4(q, 6, arg1, arg2);
                fn_80091020(*(u32 *)(p + 0x138), lbl_14_rodata_A8);
                fn_80091E9C(0x46, 0, 0, 0, lbl_14_rodata_B8, lbl_14_rodata_A8);
                if (*(u8 *)(p + 0x10F) == 0) {
                    fn_80091E9C(0x4F, 0, 0, 0, lbl_14_rodata_B8, lbl_14_rodata_A8);
                    if (lbl_80385C90 == 0) {
                        fn_8005E564(p, self + 0x70, 0x14);
                    }
                }
            } else {
                *(u8 *)(q + 0x102) = 1;
                fn_80091E9C(0x45, 0, 0, 0, lbl_14_rodata_B8, lbl_14_rodata_A8);
            }
        }
    } else {
        *(u8 *)(p + 0x112) = 1;
    }
    return 0;
}
