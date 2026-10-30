#include "types.h"

extern u8 lbl_802A2B60[];
extern s32 fn_8001EEC0(void *);
extern void fn_800EB088(void *, u8, s32, s32);
extern void fn_80091E9C(s32, s32, f32, f32, s32, s32);
extern void fn_80020FD4(void *, s32, void *, void *);
extern void fn_800C29C4(void);
extern void fn_8001D1FC(void);

s32 fn_17_494C(u8 *p, u8 *a, u8 *b) {
    s32 t;
    u8 *q;
    if (lbl_802A2B60[0x142] == 5) {
        if ((lbl_802A2B60[0x177] & 1) == 0) {
            q = *(u8 **)(p + 0x100);
            if (q[0x20C] == 0) {
                if (q[0x230] != 0) {
                    t = fn_8001EEC0(a);
                    fn_800EB088(b + 8, *(u8 *)(a + 0x2A), 5, 0);
                    *(u16 *)(p + 0xE2) = *(u16 *)(p + 0xE2) + t;
                    *(s16 *)(p + 0xDE) = *(s16 *)(p + 0xDE) - t;
                    if (*(s16 *)(p + 0xDE) > 0) {
                        *(f32 *)(p + 0xE8) = 1.0f;
                        fn_80091E9C(0x36, 0, 1.0f, 0.0f, 0, 0);
                    } else {
                        fn_80020FD4(p, 6, a, b);
                        *(u8 *)(*(u8 **)(p + 0x100) + 0x20C) = 1;
                        fn_800C29C4();
                        fn_8001D1FC();
                        *(u32 *)(p + 0x34) = 0;
                        if (*(s16 *)(p + 0xDE) < 0) {
                            *(s16 *)(p + 0xDE) = 0;
                        }
                    }
                    *(u32 *)(*(u8 **)(p + 0x100) + 0x200) = *(s16 *)(p + 0xDE);
                }
            }
        }
    }
    return 0;
}
