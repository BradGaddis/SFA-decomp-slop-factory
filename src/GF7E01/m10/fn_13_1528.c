#include "types.h"

extern u8 lbl_802B2900[];
extern u8 lbl_13_data_7E[];
extern const f32 lbl_13_rodata_150[];
extern const f32 lbl_13_rodata_15C[];
extern const f32 lbl_13_rodata_160[];
extern void *fn_8003D1D4(void *, void *, s32, s32);
extern void fn_8002010C(void *, s32, s32);
extern void fn_13_1080(void);
extern void fn_13_1038(void);
extern void fn_8001F4C0(void *, u16);

u8 *fn_13_1528(u8 *arg0, u8 *arg1) {
    u8 *r = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);

    if (r != NULL) {
        fn_8002010C(r, 4, 0x1B);
        *(void **)(r + 0x20) = fn_13_1080;
        *(void **)(r + 0x24) = fn_13_1038;
        fn_8001F4C0(r, (u16) * (s16 *)(lbl_13_data_7E));
        *(u16 *)(r + 0xE4) = 1;
        *(u8 *)(r + 0xAC) = 2;
        *(u32 *)(r + 0xA8) = 0x617;
        *(u16 *)(r + 0xC8) |= 0xC000;
        *(f32 *)(r + 0x80) = *(f32 *)(arg1 + 8);
        *(f32 *)(r + 0x84) = lbl_13_rodata_150[0] + *(f32 *)(arg1 + 0xC);
        *(f32 *)(r + 0x88) = *(f32 *)(arg1 + 0x10);
        *(s16 *)(r + 0x104) = *(s16 *)(arg1 + 2);
        *(s16 *)(r + 0x106) = *(s16 *)(arg1 + 0x14);
        *(f32 *)(r + 0x134) = (f32) * (s16 *)(arg1 + 0x16) / lbl_13_rodata_15C[0];
        *(f32 *)(r + 0x138) = (f32) * (s16 *)(arg1 + 0x18) / lbl_13_rodata_15C[0];
        *(f32 *)(r + 0x138) = lbl_13_rodata_160[0];
        *(f32 *)(r + 0x134) = *(f32 *)(r + 0x134) - lbl_13_rodata_160[0];
    }
    return r;
}
