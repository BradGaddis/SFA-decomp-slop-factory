#include "types.h"

extern s32 fn_8001EEC0(void *);
extern void fn_800EB088(void *, u32, s32, s32);
extern void fn_8009145C(s32, void *, s32, s32, f32, f32);
extern void fn_80020FD4(void *, s32, void *, void *);
extern const f32 lbl_18_rodata_74;
extern const f32 lbl_18_rodata_7C;

s32 fn_18_52D8(u8 *self, u8 *a2, u8 *a3) {
    s32 n;
    u8 *q;

    if (*(u8 *)(self + 0x118) != 0 && *(s16 *)(self + 0xDE) > 0) {
        n = fn_8001EEC0(a2);
        fn_800EB088(a3 + 8, *(u8 *)(a2 + 0x2A), 5, 0);
        fn_8009145C(0x36, a3 + 8, 0, 0, lbl_18_rodata_7C, lbl_18_rodata_74);
        *(u16 *)(self + 0xE2) = *(u16 *)(self + 0xE2) + n;
        *(s16 *)(self + 0xDE) = *(s16 *)(self + 0xDE) - n;
        if (*(s16 *)(self + 0xDE) <= 0) {
            *(u16 *)(self + 0xDE) = 0;
            fn_80020FD4(self, 6, a2, a3);
            if (*(u8 *)(a2 + 0x2A) == 7) {
                q = *(u8 **)a2;
                if (q != 0 && *(u8 *)(q + 4) == 6 && *(u8 *)(q + 0x100) == 2) {
                    *(u8 *)(*(u8 **)(self + 0x100) + 0x133) = *(u8 *)(q + 0x2B0);
                }
            }
        } else {
            if (*(u8 *)(a2 + 0x2A) <= 3) {
                *(f32 *)(self + 0xE8) = lbl_18_rodata_7C;
            }
        }
    }
    return 0;
}
