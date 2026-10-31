#include "types.h"

u32 fn_8003D1D4(void *, u32, u32, u32);
void fn_8003CFD0(void *, u32);
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_8020B86C;
extern u32 lbl_80385FA0;
extern u16 lbl_80385F96;
extern const f32 lbl_803887D8;
void fn_800985AC();
void fn_800985A8();
void fn_800985A4();
void fn_8009858C();

u32 fn_8009A360(u32 arg0) {
    u32 temp;

    if (lbl_80385FA0 != 0) {
        fn_8003CFD0(&lbl_802B2900, lbl_80385FA0);
    }
    temp = fn_8003D1D4(&lbl_802B2900, arg0, -1U, 0x400U);
    if (temp != 0) {
        M2C_FIELD(temp, s16 *, 0xE) = 0x4C;
        M2C_FIELD(temp, M2C_UNK **, 0x1C) = &lbl_8020B86C;
        M2C_FIELD(temp, void **, 0x20) = (void *) fn_800985AC;
        M2C_FIELD(temp, void **, 0x24) = (void *) fn_800985A8;
        M2C_FIELD(temp, u16 *, 6) = (u16) (M2C_FIELD(temp, u16 *, 6) | 1);
        M2C_FIELD(temp, void **, 0x2C) = (void *) fn_800985A4;
        M2C_FIELD(temp, void **, 0x28) = (void *) fn_8009858C;
        lbl_80385F96 = 0;
        M2C_FIELD(temp, s16 *, 0x3C) = 0;
        M2C_FIELD(temp, f32 *, 0x44) = lbl_803887D8;
        M2C_FIELD(temp, f32 *, 0x40) = lbl_803887D8;
        M2C_FIELD(temp, u32 *, 0x48) = 0xE1000;
        lbl_80385FA0 = temp;
    }
    return temp;
}
