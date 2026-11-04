#include "types.h"

extern const f32 lbl_17_rodata_C0;
extern const f32 lbl_17_rodata_C8;
extern s32 fn_8001EEC0(u8 *);
extern void fn_800EB088(u8 *, u8, s32, s32);
extern void fn_80020FD4(u8 *, s32, u8 *, u8 *);
extern void fn_8009145C(s32, u8 *, s32, s32, f32, f32);

s32 fn_17_3F2C(u8 *a0, u8 *b0, u8 *c0) {
    u8 *a = a0;
    u8 *c = c0;
    u8 *b = b0;
    s32 n;

    if (*(u32 *) (a + 0x10C) == 0) {
        n = fn_8001EEC0(b);
        fn_800EB088(c + 8, *(u8 *) (b + 0x2A), 5, 0);
        *(u16 *) (a + 0xE2) = *(u16 *) (a + 0xE2) + n;
        *(s16 *) (a + 0xDE) = *(s16 *) (a + 0xDE) - n;
        if (*(s16 *) (a + 0xDE) > 0) {
            *(f32 *) (a + 0xE8) = lbl_17_rodata_C8;
        } else {
            fn_80020FD4(a, 6, b, c);
            fn_8009145C(0x45, a + 0x70, 0, 0, lbl_17_rodata_C8, lbl_17_rodata_C0);
            if (*(s16 *) (a + 0xDE) < 0) {
                *(s16 *) (a + 0xDE) = 0;
                return 1;
            }
        }
    }
    return 0;
}
