#include "types.h"

extern const f32 lbl_803876A8;

u32 fn_800464D8(u32 arg0) {
    u16 temp_r0;
    u16 temp_r0_2;
    u32 temp_r3;

    M2C_FIELD(arg0, s8 *, 0x260) = 0;
    M2C_FIELD(arg0, s8 *, 0x261) = 0;
    fn_800324AC(arg0, 0x2BCU);
    temp_r0 = M2C_FIELD(arg0, u16 *, 0xEA);
    M2C_FIELD(arg0, u16 *, 0x266) = temp_r0;
    M2C_FIELD(arg0, u16 *, 0x264) = temp_r0;
    temp_r0_2 = M2C_FIELD(arg0, u16 *, 0xEC);
    M2C_FIELD(arg0, u16 *, 0x26C) = temp_r0_2;
    M2C_FIELD(arg0, u16 *, 0x26A) = temp_r0_2;
    temp_r3 = fn_800324AC(arg0, 0x4B0U);
    M2C_FIELD(arg0, u16 *, 0x268) = (u16) M2C_FIELD(arg0, u16 *, 0xEA);
    M2C_FIELD(arg0, u16 *, 0x26E) = (u16) M2C_FIELD(arg0, u16 *, 0xEC);
    M2C_FIELD(arg0, f32 *, 0x288) = (f32) lbl_803876A8;
    M2C_FIELD(arg0, f32 *, 0x284) = (f32) lbl_803876A8;
    M2C_FIELD(arg0, f32 *, 0x280) = (f32) lbl_803876A8;
    M2C_FIELD(arg0, f32 *, 0x27C) = (f32) lbl_803876A8;
    M2C_FIELD(arg0, f32 *, 0x278) = (f32) lbl_803876A8;
    M2C_FIELD(arg0, f32 *, 0x274) = (f32) lbl_803876A8;
    M2C_FIELD(arg0, f32 *, 0x270) = (f32) lbl_803876A8;
    return temp_r3;
}
