#include "types.h"
typedef struct { f32 x; f32 y; f32 z; f32 w; } Vec4;
extern u32 fn_800A519C();

__declspec(section ".data") extern Vec4 lbl_80223460;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_80388C38;
typedef union { u8 b; struct { u8 b7:1; u8 b6:1; u8 b5:1; u8 b4:1; u8 b3:1; u8 b2:1; u8 b1:1; u8 b0:1; } s; } U8B;


u32 fn_800A4274(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 arg_sp8, f32 arg_spC, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, f32 arg_sp1C, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp2C, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp3C) {
    f32 v0, v1, v2;

    arg0 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x180U);
    if (arg0 != 0) {
        v0 = lbl_80223460.x; v1 = lbl_80223460.y; v2 = lbl_80223460.z;
        M2C_FIELD(arg0, s8 *, 4) = 0;
        M2C_FIELD(arg0, s8 *, 0xAC) = 2;
        ((U8B *) ((s8 *) arg0 + 0xB0))->s.b7 = 0;
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) lbl_80388C38;
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) lbl_80388C38;
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) lbl_80388C38;
        M2C_FIELD(arg0, s32 *, 0x90) = 0;
        M2C_FIELD(arg0, s32 *, 0x94) = 0;
        M2C_FIELD(arg0, s32 *, 0x98) = 0;
        M2C_FIELD(arg0, f32 *, 0xE0) = farg0;
        M2C_FIELD(arg0, f32 *, 0xE4) = farg1;
        M2C_FIELD(arg0, f32 *, 0xE8) = farg2;
        M2C_FIELD(arg0, f32 *, 0xEC) = farg3;
        M2C_FIELD(arg0, f32 *, 0xF0) = farg4;
        M2C_FIELD(arg0, f32 *, 0xF4) = farg5;
        M2C_FIELD(arg0, f32 *, 0xF8) = farg6;
        M2C_FIELD(arg0, f32 *, 0xFC) = farg7;
        M2C_FIELD(arg0, f32 *, 0x100) = arg_sp8;
        M2C_FIELD(arg0, f32 *, 0x104) = arg_spC;
        M2C_FIELD(arg0, f32 *, 0x108) = arg_sp10;
        M2C_FIELD(arg0, f32 *, 0x10C) = arg_sp14;
        M2C_FIELD(arg0, f32 *, 0xD0) = arg_sp18;
        M2C_FIELD(arg0, f32 *, 0xD4) = arg_sp1C;
        M2C_FIELD(arg0, f32 *, 0xD8) = arg_sp20;
        M2C_FIELD(arg0, f32 *, 0x110) = arg_sp24;
        M2C_FIELD(arg0, f32 *, 0x114) = arg_sp28;
        M2C_FIELD(arg0, f32 *, 0x118) = arg_sp2C;
        M2C_FIELD(arg0, f32 *, 0x9C) = v0;
        M2C_FIELD(arg0, f32 *, 0xA0) = v1;
        M2C_FIELD(arg0, f32 *, 0xA4) = v2;
        M2C_FIELD(arg0, f32 *, 0x120) = arg_sp30;
        M2C_FIELD(arg0, f32 *, 0x124) = arg_sp34;
        M2C_FIELD(arg0, f32 *, 0x128) = arg_sp38;
        M2C_FIELD(arg0, f32 *, 0x12C) = arg_sp3C;
        M2C_FIELD(arg0, f32 *, 0x130) = (f32) M2C_FIELD(arg0, f32 *, 0x120);
        M2C_FIELD(arg0, f32 *, 0x134) = (f32) M2C_FIELD(arg0, f32 *, 0x124);
        M2C_FIELD(arg0, f32 *, 0x138) = (f32) M2C_FIELD(arg0, f32 *, 0x128);
        M2C_FIELD(arg0, f32 *, 0x13C) = (f32) M2C_FIELD(arg0, f32 *, 0x12C);
        M2C_FIELD(arg0, f32 *, 0x13C) = (f32) lbl_80388C38;
        M2C_FIELD(arg0, s32 *, 0x20) = 0;
        M2C_FIELD(arg0, s32 *, 0x24) = 0;
        M2C_FIELD(arg0, void (**)(s32), 0x2C) = (void (*)(int))(fn_800A519C);
        M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) | 1);
    }
    return arg0;
}
