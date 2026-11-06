#include "types.h"

extern const f32 lbl_18_rodata_74;
extern u8 lbl_18_rodata_7C[];
extern s32 fn_8001EEC0(u8 *);
extern void fn_800EB088(s32, u8, s32, s32);
extern void fn_8009145C(s32, void *, s32, s32, f32, f32);
extern void fn_80020FD4(u8 *, s32, u8 *, u8 *);

s32 fn_18_36A0(u8 *self, const u8 *arg1, u8 *arg2) {
    u8 *p;
    u8 *q;
    s32 n;

    u8 t = *(u8 *)(arg1 + 0x2A);

    if (t <= 3) {
        p = *(u8 **)(self + 0x100);
        if (((*(u32 *)(p + 0x114) | *(u32 *)(p + 0x110)) & 0x4000) != 0) {
            if (*(u8 *)(p + 0xD5) != 0) {
                if (*(s16 *)(*(u8 **)(p + 0xC0) + 0x268) > 0) {
                    q = *(u8 **)(self + 0x10);
                    if (*(s16 *)(q + 0xDE) > 0) {
                        n = fn_8001EEC0((u8 *)arg1);
                        fn_800EB088((s32)(arg2 + 8), *(u8 *)(arg1 + 0x2A), 5, 0);
                        fn_8009145C(0x36, arg2 + 8, 0, 0,
                                    *(f32 *)lbl_18_rodata_7C,
                                    lbl_18_rodata_74);
                        *(u16 *)(q + 0xE2) += n;
                        *(s16 *)(q + 0xDE) -= n;
                        if (*(s16 *)(q + 0xDE) <= 0) {
                            *(s16 *)(q + 0xDE) = 0;
                            fn_80020FD4(q, 6, (u8 *)arg1, arg2);
                            *(u16 *)(self + 6) &= ~2;
                            *(u8 *)(p + 0x108) = 1;
                            *(u8 *)(*(u8 **)(p + 0xC0) + 0x261) = 1;
                            *(f32 *)(p + 0xFC) = lbl_18_rodata_74;
                            *(f32 *)(p + 0xF8) = lbl_18_rodata_74;
                            *(f32 *)(p + 0xF4) = lbl_18_rodata_74;
                        } else {
                            *(f32 *)(q + 0xE8) = *(f32 *)lbl_18_rodata_7C;
                        }
                    }
                }
            }
        }
    }
    return 0;
}
