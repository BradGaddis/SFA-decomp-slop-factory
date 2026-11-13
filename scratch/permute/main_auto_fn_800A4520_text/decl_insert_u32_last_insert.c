#include "types.h"
extern u32 fn_800A5140();
extern u32 fn_800A50C4();
extern u32 fn_800A4DCC();

__declspec(section ".data") extern M2C_UNK lbl_80223460;
__declspec(section ".data") extern M2C_UNK lbl_80248BB0;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_80388C20;
extern const f32 lbl_80388C38;
extern const f32 lbl_80388DB0;

u32 fn_800A4520(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1, f32 farg2) {
    u32 temp_r3;
    u32 b0;

    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x1E0U);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, s8 *, 4) = 0;
        M2C_FIELD(temp_r3, s32 *, 0xA8) = 0x542;
        M2C_FIELD(temp_r3, s8 *, 0xAC) = 2;
        M2C_FIELD(temp_r3, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3, u8 *, 0xB0) & ~0x80);
        M2C_FIELD(temp_r3, f32 *, 0x80) = farg0;
        M2C_FIELD(temp_r3, f32 *, 0x84) = farg1;
        M2C_FIELD(temp_r3, f32 *, 0x88) = farg2;
        M2C_FIELD(temp_r3, s32 *, 0x90) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x94) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x98) = 0;
        M2C_FIELD(temp_r3, f32 *, 0x9C) = (f32) M2C_FIELD(&lbl_80223460, f32 *, 0);
        M2C_FIELD(temp_r3, f32 *, 0xA0) = (f32) M2C_FIELD(&lbl_80223460, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0xA4) = (f32) M2C_FIELD(&lbl_80223460, f32 *, 8);
        M2C_FIELD(temp_r3, s32 *, 0xDC) = (s32) (0x10000 / (s32) ((fn_8015F430() % 200) + 0x12C));
        M2C_FIELD(temp_r3, s32 *, 0xE0) = (s32) (0x10000 / (s32) ((fn_8015F430() % 200) + 0x12C));
        M2C_FIELD(temp_r3, f32 *, 0x190) = (f32) M2C_FIELD(&lbl_80248BB0, f32 *, 0);
        M2C_FIELD(temp_r3, f32 *, 0x194) = (f32) M2C_FIELD(&lbl_80248BB0, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0x198) = (f32) M2C_FIELD(&lbl_80248BB0, f32 *, 8);
        M2C_FIELD(temp_r3, f32 *, 0x19C) = (f32) M2C_FIELD(&lbl_80248BB0, f32 *, 0xC);
        M2C_FIELD(temp_r3, f32 *, 0xD0) = (f32) lbl_80388DB0;
        M2C_FIELD(temp_r3, f32 *, 0x170) = (f32) lbl_80388C38;
        M2C_FIELD(temp_r3, f32 *, 0x174) = (f32) lbl_80388DB0;
        M2C_FIELD(temp_r3, f32 *, 0x178) = (f32) lbl_80388C20;
        M2C_FIELD(temp_r3, s32 *, 0xD4) = (s32) ((fn_8015F430() % 10922) - 0x1555);
        M2C_FIELD(temp_r3, s32 *, 0xD8) = (s32) ((fn_8015F430() % 10922) - 0x1555);
        M2C_FIELD(temp_r3, u32 (**)(u32), 0x20) = fn_800A4DCC;
        M2C_FIELD(temp_r3, void (**)(s32), 0x24) = (void (*)(int))(fn_800A50C4);
        M2C_FIELD(temp_r3, void (**)(void *), 0x2C) = (void (*)(void *))(fn_800A5140);
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
    }
    return temp_r3;
}
