#include "types.h"
extern u32 fn_8003E030();
extern u32 fn_8003DDEC();

extern s32 fn_8003D1D4();
extern const f32 lbl_80387520;
extern const f32 lbl_80387524;
extern const f32 lbl_80387528;
extern const f32 lbl_8038752C;
extern const f32 lbl_80387530;
extern const f32 lbl_80387534;
extern const f64 lbl_80387538;
extern u8 lbl_802B2900[];

s32 fn_8003DBF4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12, f32 arg_sp0, f32 arg_sp4, f32 arg_sp8, f32 arg_spC, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, f32 arg_sp1C, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp2C, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp3C, f32 arg_sp40, f32 arg_sp44) {
    s32 temp_r3;

    temp_r3 = fn_8003D1D4((s32) lbl_802B2900, arg0, -1, 0xD0, arg0, (s32) lbl_802B2900);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, void (**)(void *), 0x20) = (void (*)(void *))(fn_8003DDEC);
        M2C_FIELD(temp_r3, void (**)(s32), 0x2C) = (void (*)(int))(fn_8003E030);
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        M2C_FIELD(temp_r3, s32 *, 0x84) = 0x10000002;
        M2C_FIELD(temp_r3, f32 *, 0x40) = (f32) lbl_80387520;
        M2C_FIELD(temp_r3, f32 *, 0x44) = (f32) lbl_80387520;
        M2C_FIELD(temp_r3, f32 *, 0x48) = (f32) lbl_80387524;
        M2C_FIELD(temp_r3, f32 *, 0x50) = (f32) lbl_80387520;
        M2C_FIELD(temp_r3, f32 *, 0x54) = (f32) lbl_80387520;
        M2C_FIELD(temp_r3, f32 *, 0x58) = (f32) lbl_80387528;
        M2C_FIELD(temp_r3, f32 *, 0x5C) = (f32) lbl_80387528;
        M2C_FIELD(temp_r3, f32 *, 0x60) = (f32) lbl_8038752C;
        M2C_FIELD(temp_r3, f32 *, 0x64) = (f32) lbl_80387530;
        M2C_FIELD(temp_r3, s32 *, 0x68) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x6C) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x80) = 0x01020004;
        M2C_FIELD(temp_r3, s32 *, 0x90) = arg3;
        M2C_FIELD(temp_r3, f32 *, 0x94) = farg0;
        M2C_FIELD(temp_r3, f32 *, 0x98) = (f32) lbl_80387520;
        M2C_FIELD(temp_r3, f32 *, 0xA0) = (f32) ((f32) ((u32) arg1 >> 0x18U) / lbl_80387534);
        M2C_FIELD(temp_r3, f32 *, 0xA4) = (f32) ((f32) (u8) ((u32) arg1 >> 0x10U) / lbl_80387534);
        M2C_FIELD(temp_r3, f32 *, 0xA8) = (f32) ((f32) (u8) ((u32) arg1 >> 8U) / lbl_80387534);
        M2C_FIELD(temp_r3, f32 *, 0xAC) = (f32) ((f32) (u8) arg1 / lbl_80387534);
        M2C_FIELD(temp_r3, f32 *, 0xB0) = (f32) ((f32) ((u32) arg2 >> 0x18U) / lbl_80387534);
        M2C_FIELD(temp_r3, f32 *, 0xB4) = (f32) ((f32) (u8) ((u32) arg2 >> 0x10U) / lbl_80387534);
        M2C_FIELD(temp_r3, f32 *, 0xB8) = (f32) ((f32) (u8) ((u32) arg2 >> 8U) / lbl_80387534);
        M2C_FIELD(temp_r3, f32 *, 0xBC) = (f32) ((f32) (u8) arg2 / lbl_80387534);
        M2C_FIELD(temp_r3, s32 *, 0xC0) = 0;
    }
    return temp_r3;
}
