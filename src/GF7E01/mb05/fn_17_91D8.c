#include "types.h"

extern u8 lbl_802B2900[];
extern u8 lbl_80230734_D4;
extern f32 lbl_80385B08;
extern const f32 lbl_17_rodata_C0[];
extern const f32 lbl_17_rodata_C8[];
extern const f32 lbl_17_rodata_150[];
extern const f32 lbl_17_rodata_1F0[];
extern void fn_8001FDE0(void *);
extern void fn_800D32DC(void *, s32, f32, f32);
extern void fn_80094D18(void *, s32);
extern void fn_80094B80(void *, s32, f32);
extern void fn_800940CC(void *, void *, void *);
extern void fn_80094654(void *, f32);

typedef struct {
    f32 x;
    f32 y;
} V2;

void fn_17_91D8(u8 *a) {
    u8 *p;
    V2 v;

    if (*(u8 *)(a + 0x382) != 0) {
        *(f32 *)(a + 0xE8) = lbl_17_rodata_C8[0];
        *(u8 *)(a + 0x382) = 0;
    }
    fn_8001FDE0(a);
    if (*(f32 *)(a + 0x384) > lbl_17_rodata_C0[0]) {
        *(f32 *)(a + 0x384) = *(f32 *)(a + 0x384) - lbl_80385B08;
        if (*(f32 *)(a + 0x384) <= lbl_17_rodata_C0[0]) {
            v = *(V2 *)(a + 0x3E8);
            fn_800D32DC(&v, 0, lbl_17_rodata_C0[0], lbl_17_rodata_C8[0]);
        }
    }
    p = *(u8 **)(a + 0x37C);
    if (*(u32 *)(p + 0x2C0) != 0) {
        *(u32 *)(p + 0x2C0) = 0;
        p = *(u8 **)(a + 0x37C);
        *(u32 *)(a + 0x378) = *(u32 *)(p + 0x2B8);
        fn_80094D18(a + 0x114, *(s32 *)(a + 0x378));
        if (*(s32 *)(a + 0x378) == 5) {
            *(f32 *)(a + 0x384) = lbl_17_rodata_1F0[0];
            *(u8 *)(a + 0x380) = 1;
            *(u8 *)(a + 0x381) = 1;
        }
    } else {
        u32 ov = *(u32 *)(a + 0x378);
        if ((s32)ov != (s32)*(u32 *)(p + 0x2B8)) {
            *(u32 *)(a + 0x378) = *(u32 *)(p + 0x2B8);
            fn_80094B80(a + 0x114, *(s32 *)(a + 0x378), lbl_17_rodata_150[0]);
        }
    }
    if (*(u8 *)(*(u8 **)(a + 0x37C) + 0x2D2) == 0) {
        fn_800940CC(a + 0x138, a + 0x114, &lbl_80230734_D4);
        fn_80094654(a + 0x114, *(f32 *)(*(u8 **)(a + 0x37C) + 0x2BC));
    }
    *(f32 *)(a + 0x80) = *(f32 *)(*(u8 **)(a + 0x37C) + 0x27C);
    *(f32 *)(a + 0x84) = *(f32 *)(*(u8 **)(a + 0x37C) + 0x280);
    *(f32 *)(a + 0x88) = *(f32 *)(*(u8 **)(a + 0x37C) + 0x284);
}
