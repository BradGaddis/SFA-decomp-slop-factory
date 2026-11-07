#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8029BF60;
__declspec(section ".data") extern M2C_UNK lbl_802FBAE0;
extern s32 lbl_80385C38;

u32 fn_800198B8(u32 arg0, u32 arg1, u32 arg2) {
    s32 temp_r0;
    void *__restrict temp_r3;
    void *__restrict temp_r4;

    if ((s32) lbl_80385C38 > 0) {
        temp_r0 = lbl_80385C38 - 1;
        lbl_80385C38 = temp_r0;
        temp_r4 = (u8 *)&lbl_8029BF60 + (temp_r0 * 0xD0);
        temp_r3 = (u8 *)&lbl_802FBAE0 + (M2C_FIELD(temp_r4, s16 *, 0xC0) * 0xC0);
        M2C_FIELD(temp_r3, f64 *, 0x10) = (f64) M2C_FIELD(temp_r4, f64 *, 0);
        M2C_FIELD(temp_r3, f64 *, 0x18) = (f64) M2C_FIELD(temp_r4, f64 *, 8);
        M2C_FIELD(temp_r3, f64 *, 0x20) = (f64) M2C_FIELD(temp_r4, f64 *, 0x10);
        M2C_FIELD(temp_r3, f64 *, 0x28) = (f64) M2C_FIELD(temp_r4, f64 *, 0x18);
        M2C_FIELD(temp_r3, f64 *, 0x30) = (f64) M2C_FIELD(temp_r4, f64 *, 0x20);
        M2C_FIELD(temp_r3, f64 *, 0x38) = (f64) M2C_FIELD(temp_r4, f64 *, 0x28);
        M2C_FIELD(temp_r3, f64 *, 0x40) = (f64) M2C_FIELD(temp_r4, f64 *, 0x30);
        M2C_FIELD(temp_r3, f64 *, 0x48) = (f64) M2C_FIELD(temp_r4, f64 *, 0x38);
        M2C_FIELD(temp_r3, s32 *, 0x50) = (s32) M2C_FIELD(temp_r4, s32 *, 0x40);
        M2C_FIELD(temp_r3, s32 *, 0x54) = (s32) M2C_FIELD(temp_r4, s32 *, 0x44);
        M2C_FIELD(temp_r3, s32 *, 0x58) = (s32) M2C_FIELD(temp_r4, s32 *, 0x48);
        M2C_FIELD(temp_r3, s32 *, 0x5C) = (s32) M2C_FIELD(temp_r4, s32 *, 0x4C);
        M2C_FIELD(temp_r3, s32 *, 0x60) = (s32) M2C_FIELD(temp_r4, s32 *, 0x50);
        M2C_FIELD(temp_r3, s32 *, 0x64) = (s32) M2C_FIELD(temp_r4, s32 *, 0x54);
        M2C_FIELD(temp_r3, s32 *, 0x68) = (s32) M2C_FIELD(temp_r4, s32 *, 0x58);
        M2C_FIELD(temp_r3, s32 *, 0x6C) = (s32) M2C_FIELD(temp_r4, s32 *, 0x5C);
        M2C_FIELD(temp_r3, s32 *, 0x70) = (s32) M2C_FIELD(temp_r4, s32 *, 0x60);
        M2C_FIELD(temp_r3, f32 *, 0x74) = (f32) M2C_FIELD(temp_r4, f32 *, 0x64);
        M2C_FIELD(temp_r3, f32 *, 0x78) = (f32) M2C_FIELD(temp_r4, f32 *, 0x68);
        M2C_FIELD(temp_r3, s32 *, 0x7C) = (s32) M2C_FIELD(temp_r4, s32 *, 0x6C);
        M2C_FIELD(temp_r3, s32 *, 0x80) = (s32) M2C_FIELD(temp_r4, s32 *, 0x70);
        M2C_FIELD(temp_r3, s32 *, 0x84) = (s32) M2C_FIELD(temp_r4, s32 *, 0x74);
        M2C_FIELD(temp_r3, s32 *, 0x88) = (s32) M2C_FIELD(temp_r4, s32 *, 0x78);
        M2C_FIELD(temp_r3, s32 *, 0x8C) = (s32) M2C_FIELD(temp_r4, s32 *, 0x7C);
        M2C_FIELD(temp_r3, s32 *, 0x90) = (s32) M2C_FIELD(temp_r4, s32 *, 0x80);
        M2C_FIELD(temp_r3, s32 *, 0x94) = (s32) M2C_FIELD(temp_r4, s32 *, 0x84);
        M2C_FIELD(temp_r3, s32 *, 0x98) = (s32) M2C_FIELD(temp_r4, s32 *, 0x88);
        M2C_FIELD(temp_r3, s32 *, 0x9C) = (s32) M2C_FIELD(temp_r4, s32 *, 0x8C);
        M2C_FIELD(temp_r3, s32 *, 0xA0) = (s32) M2C_FIELD(temp_r4, s32 *, 0x90);
        M2C_FIELD(temp_r3, s32 *, 0xA4) = (s32) M2C_FIELD(temp_r4, s32 *, 0x94);
        M2C_FIELD(temp_r3, s32 *, 0xA8) = (s32) M2C_FIELD(temp_r4, s32 *, 0x98);
        M2C_FIELD(temp_r3, s32 *, 0xAC) = (s32) M2C_FIELD(temp_r4, s32 *, 0x9C);
        M2C_FIELD(temp_r3, s32 *, 0xB0) = (s32) M2C_FIELD(temp_r4, s32 *, 0xA0);
        M2C_FIELD(temp_r3, s32 *, 0xB4) = (s32) M2C_FIELD(temp_r4, s32 *, 0xA4);
        M2C_FIELD(temp_r3, s32 *, 0xB8) = (s32) M2C_FIELD(temp_r4, s32 *, 0xA8);
        M2C_FIELD(temp_r3, s32 *, 0xBC) = (s32) M2C_FIELD(temp_r4, s32 *, 0xAC);
        M2C_FIELD(temp_r3, s32 *, 0xC0) = (s32) M2C_FIELD(temp_r4, s32 *, 0xB0);
        return (u32) temp_r3;
    }
    return (u32) lbl_80385C38;
}

u32 fn_80019A1C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s32 temp_r6;
    void *__restrict temp_r4;
    void *__restrict temp_r5;

    if (((s32) arg0 >= 0) && ((s32) arg0 < 8) && ((s32) lbl_80385C38 < 8)) {
        temp_r4 = (u8 *)&lbl_802FBAE0 + (arg0 * 0xC0);
        temp_r6 = lbl_80385C38 * 0xD0;
        lbl_80385C38 += 1;
        temp_r5 = (u8 *)&lbl_8029BF60 + temp_r6;
        M2C_FIELD(temp_r5, f64 *, 0) = (f64) M2C_FIELD(temp_r4, f64 *, 0x10);
        M2C_FIELD(temp_r5, f64 *, 8) = (f64) M2C_FIELD(temp_r4, f64 *, 0x18);
        M2C_FIELD(temp_r5, f64 *, 0x10) = (f64) M2C_FIELD(temp_r4, f64 *, 0x20);
        M2C_FIELD(temp_r5, f64 *, 0x18) = (f64) M2C_FIELD(temp_r4, f64 *, 0x28);
        M2C_FIELD(temp_r5, f64 *, 0x20) = (f64) M2C_FIELD(temp_r4, f64 *, 0x30);
        M2C_FIELD(temp_r5, f64 *, 0x28) = (f64) M2C_FIELD(temp_r4, f64 *, 0x38);
        M2C_FIELD(temp_r5, f64 *, 0x30) = (f64) M2C_FIELD(temp_r4, f64 *, 0x40);
        M2C_FIELD(temp_r5, f64 *, 0x38) = (f64) M2C_FIELD(temp_r4, f64 *, 0x48);
        M2C_FIELD(temp_r5, s32 *, 0x40) = (s32) M2C_FIELD(temp_r4, s32 *, 0x50);
        M2C_FIELD(temp_r5, s32 *, 0x44) = (s32) M2C_FIELD(temp_r4, s32 *, 0x54);
        M2C_FIELD(temp_r5, s32 *, 0x48) = (s32) M2C_FIELD(temp_r4, s32 *, 0x58);
        M2C_FIELD(temp_r5, s32 *, 0x4C) = (s32) M2C_FIELD(temp_r4, s32 *, 0x5C);
        M2C_FIELD(temp_r5, s32 *, 0x50) = (s32) M2C_FIELD(temp_r4, s32 *, 0x60);
        M2C_FIELD(temp_r5, s32 *, 0x54) = (s32) M2C_FIELD(temp_r4, s32 *, 0x64);
        M2C_FIELD(temp_r5, s32 *, 0x58) = (s32) M2C_FIELD(temp_r4, s32 *, 0x68);
        M2C_FIELD(temp_r5, s32 *, 0x5C) = (s32) M2C_FIELD(temp_r4, s32 *, 0x6C);
        M2C_FIELD(temp_r5, s32 *, 0x60) = (s32) M2C_FIELD(temp_r4, s32 *, 0x70);
        M2C_FIELD(temp_r5, f32 *, 0x64) = (f32) M2C_FIELD(temp_r4, f32 *, 0x74);
        M2C_FIELD(temp_r5, f32 *, 0x68) = (f32) M2C_FIELD(temp_r4, f32 *, 0x78);
        M2C_FIELD(temp_r5, s32 *, 0x6C) = (s32) M2C_FIELD(temp_r4, s32 *, 0x7C);
        M2C_FIELD(temp_r5, s32 *, 0x70) = (s32) M2C_FIELD(temp_r4, s32 *, 0x80);
        M2C_FIELD(temp_r5, s32 *, 0x74) = (s32) M2C_FIELD(temp_r4, s32 *, 0x84);
        M2C_FIELD(temp_r5, s32 *, 0x78) = (s32) M2C_FIELD(temp_r4, s32 *, 0x88);
        M2C_FIELD(temp_r5, s32 *, 0x7C) = (s32) M2C_FIELD(temp_r4, s32 *, 0x8C);
        M2C_FIELD(temp_r5, s32 *, 0x80) = (s32) M2C_FIELD(temp_r4, s32 *, 0x90);
        M2C_FIELD(temp_r5, s32 *, 0x84) = (s32) M2C_FIELD(temp_r4, s32 *, 0x94);
        M2C_FIELD(temp_r5, s32 *, 0x88) = (s32) M2C_FIELD(temp_r4, s32 *, 0x98);
        M2C_FIELD(temp_r5, s32 *, 0x8C) = (s32) M2C_FIELD(temp_r4, s32 *, 0x9C);
        M2C_FIELD(temp_r5, s32 *, 0x90) = (s32) M2C_FIELD(temp_r4, s32 *, 0xA0);
        M2C_FIELD(temp_r5, s32 *, 0x94) = (s32) M2C_FIELD(temp_r4, s32 *, 0xA4);
        M2C_FIELD(temp_r5, s32 *, 0x98) = (s32) M2C_FIELD(temp_r4, s32 *, 0xA8);
        M2C_FIELD(temp_r5, s32 *, 0x9C) = (s32) M2C_FIELD(temp_r4, s32 *, 0xAC);
        M2C_FIELD(temp_r5, s32 *, 0xA0) = (s32) M2C_FIELD(temp_r4, s32 *, 0xB0);
        M2C_FIELD(temp_r5, s32 *, 0xA4) = (s32) M2C_FIELD(temp_r4, s32 *, 0xB4);
        M2C_FIELD(temp_r5, s32 *, 0xA8) = (s32) M2C_FIELD(temp_r4, s32 *, 0xB8);
        M2C_FIELD(temp_r5, s32 *, 0xAC) = (s32) M2C_FIELD(temp_r4, s32 *, 0xBC);
        M2C_FIELD(temp_r5, s32 *, 0xB0) = (s32) M2C_FIELD(temp_r4, s32 *, 0xC0);
        M2C_FIELD(temp_r5, s16 *, 0xC0) = (s16) arg0;
        return arg0;
    }
    return arg0;
}
