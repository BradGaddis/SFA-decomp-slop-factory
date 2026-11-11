#include "types.h"
extern u32 fn_800A63A0();
extern u32 fn_8003D75C();

__declspec(section ".data") extern M2C_UNK lbl_80223460;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_80388DB4;
extern const f32 lbl_80388DB8;

typedef struct {
    u8 pad0[0xB0];
    u8 flag : 1;
    u8 rest : 7;
} Hdr;

u32 fn_800A4738(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 arg_sp8, f32 arg_spC) {
    u32 temp_r3;
    Hdr *h;
    f32 t0, t1, t2;

    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0xC0U);
    if (temp_r3) {
        h = (Hdr *) temp_r3;
        M2C_FIELD(temp_r3, s8 *, 4) = 0;
        M2C_FIELD(temp_r3, s32 *, 0xA8) = 0x545;
        M2C_FIELD(temp_r3, s8 *, 0xAC) = 2;
        h->flag = 0;
        M2C_FIELD(temp_r3, f32 *, 0x80) = farg0;
        M2C_FIELD(temp_r3, f32 *, 0x84) = farg1;
        M2C_FIELD(temp_r3, f32 *, 0x88) = farg2;
        M2C_FIELD(temp_r3, s32 *, 0x90) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x94) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x98) = 0;
        t0 = M2C_FIELD(&lbl_80223460, f32 *, 0);
        t1 = M2C_FIELD(&lbl_80223460, f32 *, 4);
        t2 = M2C_FIELD(&lbl_80223460, f32 *, 8);
        M2C_FIELD(temp_r3, f32 *, 0x9C) = t0;
        M2C_FIELD(temp_r3, f32 *, 0xA0) = t1;
        M2C_FIELD(temp_r3, f32 *, 0xA4) = t2;
        M2C_FIELD(temp_r3, void (**)(void *), 0x24) = (void (*)(void *))(fn_8003D75C);
        M2C_FIELD(temp_r3, void (**)(void *), 0x2C) = (void (*)(void *))(fn_800A63A0);
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        fn_800A4944(temp_r3, (u32) (s32) ((lbl_80388DB4 * farg4) / lbl_80388DB8), (u32) (s32) ((lbl_80388DB4 * farg5) / lbl_80388DB8), (u32) (s32) ((lbl_80388DB4 * farg6) / lbl_80388DB8), (u32) (s32) ((lbl_80388DB4 * farg7) / lbl_80388DB8), arg1, arg_sp8, arg_spC);
        fn_80067D2C(0x80U, temp_r3, 0U, temp_r3 + 0x40, 0x107FU);
    }
    return temp_r3;
}
