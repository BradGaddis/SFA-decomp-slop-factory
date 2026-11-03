#include "types.h"

extern u8 lbl_802B2900[];
extern const f32 lbl_12_rodata_250;
extern void *fn_8003D1D4(void *, s32, s32, s32);
extern void fn_8002010C(void *, s32, s32);
extern void fn_8001F4C0(void *, s32);
extern void fn_80123974(void *, void *, u32);
typedef struct { u8 hi : 1; u8 lo : 7; } B0;
extern void fn_801239BC(void);
extern void fn_12_34FC(void);
extern void fn_12_2FFC(void);

u32 fn_12_2E40(u32 arg0, f32 *arg1, s32 arg2) {
    u32 p = (u32) fn_8003D1D4(lbl_802B2900, arg0, -1, 0x170);

    if (p != 0) {
        fn_8002010C((void *) p, 4, 0x7C);
        *(u16 *) (p + 0xC8) = 0x100;
        *(u32 *) (p + 0xC4) = (u32) fn_801239BC;
        *(u16 *) (p + 6) &= ~2;
        *(u32 *) (p + 0x20) = (u32) fn_12_2FFC;
        *(u32 *) (p + 0x2C) = (u32) fn_12_34FC;
        *(u16 *) (p + 0x100) = 0x9000;
        ((B0 *) (p + 0xB0))->hi = 1;
        *(u32 *) (p + 0xA8) = 0x16B9;
        fn_8001F4C0((void *) p, 0x12C);
        *(s16 *) (p + 0xE4) = 2;
        *(f32 *) (p + 0x80) = arg1[0];
        *(f32 *) (p + 0x84) = arg1[1];
        *(f32 *) (p + 0x88) = arg1[2];
        *(u32 *) (p + 0x90) = 0;
        *(u32 *) (p + 0x94) = 0;
        *(u32 *) (p + 0x98) = 0;
        *(u8 *) (p + 0x158) = (u8) arg2;
        if (arg2 != 0) {
            if ((arg2 & 1) != 0) {
                *(u32 *) (p + 0x94) += 0x8000;
                *(f32 *) (p + 0x80) *= lbl_12_rodata_250;
            }
            if ((arg2 & 2) != 0) {
                *(u32 *) (p + 0x90) += 0x8000;
            }
            if ((arg2 & 4) != 0) {
                *(u32 *) (p + 0x98) += 0x8000;
                *(f32 *) (p + 0x80) *= lbl_12_rodata_250;
                *(f32 *) (p + 0x84) *= lbl_12_rodata_250;
            }
        }
        *(u8 *) (p + 0xAC) = 2;
        fn_80123974((void *) (p + 0x120), (void *) (p + 0x90), *(u8 *) (p + 0xAC));
        *(u32 *) (p + 0x15C) = arg0;
        *(u32 *) (p + 0x160) = *(u32 *) arg0;
    }
    return p;
}
