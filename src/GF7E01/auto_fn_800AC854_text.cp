#include "types.h"

extern "C" u32 fn_8003D1D4(M2C_UNK *, u32, M2C_UNK, M2C_UNK);
extern "C" void fn_800AC9B8();
extern "C" void fn_800AC964();
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern "C" u32 lbl_80386070;
extern "C" const f32 lbl_80388F70;
extern "C" const f32 lbl_80388F74;
extern "C" const f32 lbl_80388F78;
extern "C" const f32 lbl_80388F7C;

extern "C" u32 fn_800AC854(u32 arg0) {
    u8 *p = (u8 *)fn_8003D1D4(&lbl_802B2900, arg0, -1, 0x400);
    if (p != 0) {
        *(u32 *)(p + 0x20) = (u32)&fn_800AC9B8;
        *(u32 *)(p + 0x28) = (u32)&fn_800AC964;
        *(u8 *)(p + 0x3C) = 1;
        *(u8 *)(p + 0x3D) = 1;
        *(u8 *)(p + 0x3E) = 1;
        *(u8 *)(p + 0x3F) = 1;
        *(s32 *)(p + 0x1CC) = 0;
        *(s32 *)(p + 0x1C8) = 0;
        *(s32 *)(p + 0x1C4) = 0;
        *(s32 *)(p + 0x15C) = 1;
        *(u8 *)(p + 0xE5) = 1;
        *(f32 *)(p + 0xEC) = lbl_80388F70;
        *(u8 *)(p + 0xE9) = 0;
        *(u8 *)(p + 0xE5) = 1;
        *(f32 *)(p + 0x154) = lbl_80388F74;
        *(s32 *)(p + 0x15C) = 1;
        *(f32 *)(p + 0x170) = lbl_80388F78;
        *(f32 *)(p + 0x174) = lbl_80388F78;
        *(f32 *)(p + 0x178) = lbl_80388F7C;
        *(f32 *)(p + 0x180) = lbl_80388F78;
        *(f32 *)(p + 0x184) = lbl_80388F70;
        *(f32 *)(p + 0x188) = lbl_80388F78;
        *(f32 *)(p + 0x190) = lbl_80388F78;
        *(f32 *)(p + 0x194) = lbl_80388F7C;
        *(f32 *)(p + 0x198) = lbl_80388F7C;
        *(s32 *)(p + 0x19C) = 0xC0000;
        *(f32 *)(p + 0x1BC) = lbl_80388F70;
        *(u32 *)(p + 0xA0) = fn_8003D1D4(&lbl_802B2900, 0, -1, 0x400);
        lbl_80386070 = (u32)p;
    }
    return (u32)p;
}
