#include "types.h"
extern u32 fn_8008EDB8();
extern u32 fn_8008EDEC();

__declspec(section ".data") extern M2C_UNK lbl_8020B4A4;
__declspec(section ".data") extern M2C_UNK lbl_802A2D0C;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385F10;
extern s16 lbl_80385F14;
extern u32 lbl_80385F18;

u32 fn_8008FDDC(u32 arg0, u32 arg1) {
    s16 temp_r0;
    u32 temp_r3;

    if ((u8) M2C_FIELD(&lbl_802A2D0C, u8 *, 4) == 0) {
        return 0U;
    }
    if ((u32) lbl_80385F18 != 0) {
        fn_8003CE84((u32) &lbl_802B2900, lbl_80385F18);
        fn_8003CFD0((u32) &lbl_802B2900, lbl_80385F18);
    }
    lbl_80385F10 = 0;
    lbl_80385F14 = 0;
    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x400U);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, s16 *, 0xE) = 0x58;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x1C) = &lbl_8020B4A4;
        M2C_FIELD(temp_r3, u32 *, 0x24) = (u32) fn_8008EDEC;
        M2C_FIELD(temp_r3, u32 *, 0x28) = (u32) fn_8008EDB8;
        M2C_FIELD(temp_r3, s16 *, 0x44) = (s16) arg1;
        M2C_FIELD(temp_r3, s16 *, 0x46) = 1;
        M2C_FIELD(temp_r3, s16 *, 0x48) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x38) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x40) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x3C) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x42) = 0;
        lbl_80385F18 = temp_r3;
        temp_r0 = 1 - lbl_80385F14;
        lbl_80385F14 = temp_r0;
        fn_80090154(temp_r3, 0x18U, (u32) temp_r0);
        return temp_r3;
    }
    return 0U;
}
