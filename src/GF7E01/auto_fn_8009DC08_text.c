#include "types.h"

u32 fn_8003D1D4(void *, u32, u32, u32);
void fn_8003CFD0(void *, u32);
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_8020B8C4;
extern u32 lbl_80385FB0;
extern f32 lbl_80385FB4;
extern const f32 lbl_803889C8;
void fn_8009D8EC();
void fn_8009D8E8();
void fn_8009D8E4();
void fn_8009D8D8();

u32 fn_8009DC08(u32 arg0) {
    u32 temp;

    if (lbl_80385FB0 != 0) {
        fn_8003CFD0(&lbl_802B2900, lbl_80385FB0);
        lbl_80385FB0 = 0;
    }
    temp = fn_8003D1D4(&lbl_802B2900, arg0, -1U, 0x400U);
    if (temp != 0) {
        M2C_FIELD(temp, s16 *, 0xE) = 0x3C;
        M2C_FIELD(temp, M2C_UNK **, 0x1C) = &lbl_8020B8C4;
        M2C_FIELD(temp, void **, 0x20) = (void *) fn_8009D8EC;
        M2C_FIELD(temp, void **, 0x24) = (void *) fn_8009D8E8;
        M2C_FIELD(temp, u16 *, 6) = (u16) (M2C_FIELD(temp, u16 *, 6) | 1);
        M2C_FIELD(temp, void **, 0x2C) = (void *) fn_8009D8E4;
        M2C_FIELD(temp, void **, 0x28) = (void *) fn_8009D8D8;
        M2C_FIELD(temp, s16 *, 0x38) = 0;
        M2C_FIELD(temp, s16 *, 0x3A) = 0;
        lbl_80385FB4 = lbl_803889C8;
        lbl_80385FB0 = temp;
    }
    return temp;
}
