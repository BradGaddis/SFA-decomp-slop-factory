#include "types.h"

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

__declspec(section ".data") extern u8 lbl_802B2900[];
extern const f32 lbl_8038A8B0;
extern const f32 lbl_8038A8B8;
extern f32 lbl_8038A8C8;

extern "C" void *fn_8003D1D4(void *arg0, u32 arg1, s32 arg2, u32 arg3);
extern "C" void fn_8003CFD0(void *arg0, void *arg1);
extern "C" void fn_8002010C(void *arg0, u32 arg1, u32 arg2);
extern "C" void fn_801239BC();
extern "C" void fn_80125DB8();
extern "C" void fn_8012610C();
extern "C" void fn_80123F20(void *arg0, Vec3 *arg1);
extern "C" void fn_80123974(void *arg0, void *arg1, u32 arg2);
extern "C" void fn_80014E84(void *arg0, void *arg1, u32 arg2, Vec3 *arg3);
extern "C" void fn_8001F4C0(void *arg0, u32 arg1);
extern "C" void fn_800911D4(s32 arg0, void *arg1, u32 arg2, void *arg3, f32 arg4, f32 arg5);
extern "C" void fn_800D12C0(void *arg0, u32 arg1, void *arg2, u32 arg3, u32 arg4);

extern "C" u32 fn_80125C0C(u32 arg0, Vec3 *arg1, Vec3 *arg2, u32 arg3) {
    s16 sp[3];
    f32 tz;
    f32 ty;
    f32 tx;
    u8 *temp_r3;

    temp_r3 = (u8 *)fn_8003D1D4(lbl_802B2900, arg0, -1, 0x170);
    if (temp_r3 != 0) {
        fn_8002010C(temp_r3, 4U, 0x74U);
        *(s16 *)(temp_r3 + 0xC8) = 0x100;
        *(u32 *)(temp_r3 + 0xC4) = (u32)fn_801239BC;
        *(u32 *)(temp_r3 + 0x20) = (u32)fn_80125DB8;
        *(u32 *)(temp_r3 + 0x2C) = (u32)fn_8012610C;
        *(u16 *)(temp_r3 + 0x100) = 0x9000;
        tx = arg1->x;
        ty = arg1->y;
        tz = arg1->z;
        *(f32 *)(temp_r3 + 0x80) = tx;
        *(f32 *)(temp_r3 + 0x84) = ty;
        *(f32 *)(temp_r3 + 0x88) = tz;
        fn_80123F20(temp_r3 + 0x90, arg2);
        *(u8 *)(temp_r3 + 0xAC) = 2U;
        fn_80123974(temp_r3 + 0x120, temp_r3 + 0x90, *(u8 *)(temp_r3 + 0xAC));
        sp[0] = (s16) * (s32 *)(temp_r3 + 0x90);
        sp[1] = (s16) * (s32 *)(temp_r3 + 0x94);
        sp[2] = (s16) * (s32 *)(temp_r3 + 0x98);
        fn_80014E84(temp_r3 + 0x40, sp, 2U, arg1);
        *(s32 *)(temp_r3 + 0xA8) = 0x16B8;
        fn_8001F4C0(temp_r3, 1U);
        tz = arg2->z;
        ty = arg2->y;
        tx = arg2->x;
        *(s16 *)(temp_r3 + 0xE4) = 0;
        *(f32 *)(temp_r3 + 0x110) = tx;
        *(f32 *)(temp_r3 + 0x114) = ty;
        *(f32 *)(temp_r3 + 0x118) = tz;
        *(f32 *)(temp_r3 + 0x150) = tx;
        *(f32 *)(temp_r3 + 0x154) = ty;
        *(f32 *)(temp_r3 + 0x158) = tz;
        *(f32 *)(temp_r3 + 0x15C) = lbl_8038A8C8;
        fn_800911D4(0x3F, temp_r3 + 0x80, 0U, temp_r3, lbl_8038A8B8, lbl_8038A8B0);
        fn_800D12C0(temp_r3, arg3, temp_r3 + 0x40, 0, 1);
    } else {
        fn_8003CFD0(lbl_802B2900, temp_r3);
    }
    return (u32)temp_r3;
}
