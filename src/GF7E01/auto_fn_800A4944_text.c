#include "types.h"
typedef struct { u8 flag : 1; u8 unk0 : 7;
    u8 _pad8[0x8];
} BitsFlag;
extern u32 fn_800A51E0();
extern u32 fn_800A4CB4();
extern u32 fn_800A4C28();
extern u32 fn_800A63A0();
extern u32 fn_8003D75C();
extern u32 fn_800A4B9C();

__declspec(section ".data") extern M2C_UNK lbl_80223460;
__declspec(section ".data") extern M2C_UNK lbl_80248BB0;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_80388C38;
extern const f32 lbl_80388DBC;

u32 fn_800A4944(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, f32 farg0, f32 farg1) {
    u32 temp_r3;
    u32 __attribute__((aligned(16))) temp_r3_2;
    f32 fltA;
    f32 fltB;
    f32 fltC;

    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x1E0U);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, s8 *, 4) = 0;
        M2C_FIELD(temp_r3, s32 *, 0xA8) = 0x543;
        M2C_FIELD(temp_r3, s8 *, 0xAC) = 2;
        ((BitsFlag *)&M2C_FIELD(temp_r3, u8 *, 0xB0))->flag = 1;
        fltA = lbl_80388C38;
        M2C_FIELD(temp_r3, f32 *, 0x80) = fltA;
        M2C_FIELD(temp_r3, f32 *, 0x84) = fltA;
        M2C_FIELD(temp_r3, f32 *, 0x88) = fltA;
        M2C_FIELD(temp_r3, s32 *, 0x90) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x94) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x98) = 0;
        M2C_FIELD(temp_r3, f32 *, 0x9C) = (f32) M2C_FIELD(&lbl_80223460, f32 *, 0);
        M2C_FIELD(temp_r3, f32 *, 0xA0) = (f32) M2C_FIELD(&lbl_80223460, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0xA4) = (f32) M2C_FIELD(&lbl_80223460, f32 *, 8);
        if ((s32) arg1 < (s32) arg2) {
            M2C_FIELD(temp_r3, u32 *, 0x17C) = arg1;
            M2C_FIELD(temp_r3, u32 *, 0x180) = arg2;
        } else {
            M2C_FIELD(temp_r3, u32 *, 0x17C) = arg2;
            M2C_FIELD(temp_r3, u32 *, 0x180) = arg1;
        }
        M2C_FIELD(temp_r3, s32 *, 0xDC) = 0x12;
        M2C_FIELD(temp_r3, u32 *, 0xD4) = arg1;
        M2C_FIELD(temp_r3, u32 (**)(f32, f32), 0x20) = (unsigned int (*)(float, float))(fn_800A4B9C);
        M2C_FIELD(temp_r3, void (**)(void *), 0x24) = (void (*)(void *))(fn_8003D75C);
        M2C_FIELD(temp_r3, void (**)(void *), 0x2C) = (void (*)(void *))(fn_800A63A0);
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        temp_r3_2 = fn_8003D1D4((temp_r3 ? (u32)&lbl_802B2900 : (u32)&lbl_802B2900), temp_r3, -1U, 0x1E0U);
        if (temp_r3_2 != 0) {
            M2C_FIELD(temp_r3_2, s8 *, 4) = 0;
            M2C_FIELD(temp_r3_2, s32 *, 0xA8) = 0x544;
            M2C_FIELD(temp_r3_2, s8 *, 0xAC) = 2;
            ((BitsFlag *)&M2C_FIELD(temp_r3_2, u8 *, 0xB0))->flag = 1;
            fltB = lbl_80388C38;
            fltC = lbl_80388DBC;
            M2C_FIELD(temp_r3_2, f32 *, 0x80) = fltB;
            M2C_FIELD(temp_r3_2, f32 *, 0x84) = fltC;
            M2C_FIELD(temp_r3_2, f32 *, 0x88) = fltB;
            M2C_FIELD(temp_r3_2, s32 *, 0x90) = 0;
            M2C_FIELD(temp_r3_2, s32 *, 0x94) = 0;
            M2C_FIELD(temp_r3_2, s32 *, 0x98) = 0;
            M2C_FIELD(temp_r3_2, f32 *, 0x9C) = (f32) M2C_FIELD(&lbl_80223460, f32 *, 0);
            M2C_FIELD(temp_r3_2, f32 *, 0xA0) = (f32) M2C_FIELD(&lbl_80223460, f32 *, 4);
            M2C_FIELD(temp_r3_2, f32 *, 0xA4) = (f32) M2C_FIELD(&lbl_80223460, f32 *, 8);
            M2C_FIELD(temp_r3_2, f32 *, 0xCC) = fltB;
            M2C_FIELD(temp_r3_2, f32 *, 0x190) = (f32) M2C_FIELD(&lbl_80248BB0, f32 *, 0);
            M2C_FIELD(temp_r3_2, f32 *, 0x194) = (f32) M2C_FIELD(&lbl_80248BB0, f32 *, 4);
            M2C_FIELD(temp_r3_2, f32 *, 0x198) = (f32) M2C_FIELD(&lbl_80248BB0, f32 *, 8);
            M2C_FIELD(temp_r3_2, f32 *, 0x19C) = (f32) M2C_FIELD(&lbl_80248BB0, f32 *, 0xC);
            if ((s32) arg3 < (s32) arg4) {
                M2C_FIELD(temp_r3_2, u32 *, 0x17C) = arg3;
                M2C_FIELD(temp_r3_2, u32 *, 0x180) = arg4;
            } else {
                M2C_FIELD(temp_r3_2, u32 *, 0x17C) = arg4;
                M2C_FIELD(temp_r3_2, u32 *, 0x180) = arg3;
            }
            M2C_FIELD(temp_r3_2, u32 *, 0xD8) = arg3;
            M2C_FIELD(temp_r3_2, s32 *, 0xE0) = 0x12;
            M2C_FIELD(temp_r3_2, f32 *, 0xD0) = farg0;
            M2C_FIELD(temp_r3_2, f32 *, 0x178) = farg1;
            M2C_FIELD(temp_r3_2, u32 *, 0xC0) = arg5;
            M2C_FIELD(temp_r3_2, u32 (**)(f32, f32), 0x20) = (unsigned int (*)(float, float))(fn_800A4C28);
            M2C_FIELD(temp_r3_2, u32 (**)(u32, f32, f32, f32), 0x24) = (unsigned int (*)(unsigned int, float, float, float))(fn_800A4CB4);
            M2C_FIELD(temp_r3_2, u32 (**)(u32), 0x2C) = fn_800A51E0;
            M2C_FIELD(temp_r3_2, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_2, u16 *, 6) | 1);
        }
    }
    return temp_r3;
}
