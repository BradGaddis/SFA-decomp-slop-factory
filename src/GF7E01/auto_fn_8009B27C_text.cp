#include "types.h"

extern "C" void fn_80040C8C(void *arg0, void *arg1, u32 arg2, f32 arg3);
extern "C" void fn_8009ADB8(void);

__declspec(section ".data") extern u8 lbl_802346F0[];
extern "C" u32 lbl_80385FAC;
extern "C" const f32 lbl_803888B8;

extern "C" void fn_8009B27C(u32 arg0) {
    u8 *g = lbl_802346F0;
    f32 *v = (f32 *)(g + 0x190);
    s16 *t = (s16 *)(g + 0x1CC);

    fn_80040C8C((void *)(arg0 + 0x110), (void *)(g + 0x5D8), 1, (f32)lbl_803888B8);
    *(u32 *)(arg0 + 0x20) = (u32)fn_8009ADB8;
    *(s32 *)(arg0 + 0x24) = 0;
    *(f32 *)(arg0 + 0x40) = (f32)lbl_803888B8;
    *(f32 *)(arg0 + 0x44) = (f32)lbl_803888B8;
    *(f32 *)(arg0 + 0x48) = (f32)lbl_803888B8;
    *(s32 *)(arg0 + 0x50) = 0;
    *(s32 *)(arg0 + 0x54) = 0;
    *(s32 *)(arg0 + 0x58) = 0;
    *(f32 *)(arg0 + 0x198) = v[0];
    *(f32 *)(arg0 + 0x19C) = v[1];
    *(f32 *)(arg0 + 0x1A0) = v[2];
    *(f32 *)(arg0 + 0x18C) = v[0];
    *(f32 *)(arg0 + 0x190) = v[1];
    *(f32 *)(arg0 + 0x194) = v[2];
    *(f32 *)(arg0 + 0x180) = v[0];
    *(f32 *)(arg0 + 0x184) = v[1];
    *(f32 *)(arg0 + 0x188) = v[2];
    *(s16 *)(arg0 + 0x1BC) = t[0];
    *(s16 *)(arg0 + 0x1BE) = t[1];
    *(s16 *)(arg0 + 0x1C0) = t[2];
    *(s16 *)(arg0 + 0x1B6) = t[0];
    *(s16 *)(arg0 + 0x1B8) = t[1];
    *(s16 *)(arg0 + 0x1BA) = t[2];
    *(s16 *)(arg0 + 0x1B0) = t[0];
    *(s16 *)(arg0 + 0x1B2) = t[1];
    *(s16 *)(arg0 + 0x1B4) = t[2];
    *(f32 *)(arg0 + 0x1A4) = (f32)lbl_803888B8;
    *(f32 *)(arg0 + 0x1A8) = (f32)lbl_803888B8;
    *(f32 *)(arg0 + 0x1AC) = (f32)lbl_803888B8;
    *(s16 *)(arg0 + 0x1C2) = 0;
    *(s16 *)(arg0 + 0x1C4) = 0;
    *(s16 *)(arg0 + 0x1C6) = 0;
    *(f32 *)(arg0 + 0x17C) = (f32)lbl_803888B8;
    *(f32 *)(arg0 + 0x5C) = *(f32 *)(arg0 + 0x128);
    *(f32 *)(arg0 + 0x60) = *(f32 *)(arg0 + 0x12C);
    lbl_80385FAC = arg0;
}
