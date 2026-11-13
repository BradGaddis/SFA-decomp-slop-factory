#pragma ppc_unroll_factor_limit 1
#include "types.h"

M2C_UNK fn_801EF828(s32, s32);                      /* extern */
__declspec(section ".data") extern u8 lbl_8_bss_300;
__declspec(section ".data") extern M2C_UNK lbl_8_data_232C;
__declspec(section ".data") extern M2C_UNK lbl_8_data_A40;

void fn_8_34D2C(s32 arg0, void * __restrict arg3) {
    void *self = arg3;
    s32 sp24;
    s32 spC;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp20;
    s32 sp10;
    s32 sp8;

    *((s32 *) &sp8) = arg0;
    if ((s8) lbl_8_bss_300 == 0) {
        sp24 = M2C_FIELD(&lbl_8_data_A40, s32 *, 0x18CC);
        M2C_FIELD(&lbl_8_data_232C, s32 *, 0x50) = (s32) M2C_FIELD(&lbl_8_data_A40, s32 *, 0x18C4);
        spC = M2C_FIELD(&lbl_8_data_A40, s32 *, 0x18D0);
        M2C_FIELD(&lbl_8_data_232C, s32 *, 0x58) = sp24;
        sp10 = M2C_FIELD(&lbl_8_data_A40, s32 *, 0x18D4);
        M2C_FIELD(&lbl_8_data_232C, s32 *, 0x5C) = spC;
        sp14 = M2C_FIELD(&lbl_8_data_A40, s32 *, 0x18D8);
        M2C_FIELD(&lbl_8_data_232C, s32 *, 0x60) = sp10;
        sp18 = M2C_FIELD(&lbl_8_data_A40, s32 *, 0x18DC);
        M2C_FIELD(&lbl_8_data_232C, s32 *, 0x64) = sp14;
        sp1C = M2C_FIELD(&lbl_8_data_A40, s32 *, 0x18E0);
        M2C_FIELD(&lbl_8_data_232C, s32 *, 0x68) = sp18;
        sp20 = M2C_FIELD(&lbl_8_data_A40, s32 *, 0x18E4);
        M2C_FIELD(&lbl_8_data_232C, s32 *, 0x6C) = sp1C;
        M2C_FIELD(&lbl_8_data_232C, s32 *, 0x70) = sp20;
        M2C_FIELD(&lbl_8_data_232C, s32 *, 0) = (s32) M2C_FIELD(&lbl_8_data_A40, s32 *, 0x1874);
        M2C_FIELD(&lbl_8_data_232C, s32 *, 4) = (s32) M2C_FIELD(&lbl_8_data_A40, s32 *, 0x1878);
        M2C_FIELD(&lbl_8_data_232C, s32 *, 8) = (s32) M2C_FIELD(&lbl_8_data_A40, s32 *, 0x187C);
        M2C_FIELD(&lbl_8_data_232C, s32 *, 0xC) = (s32) M2C_FIELD(&lbl_8_data_A40, s32 *, 0x1880);
        M2C_FIELD(&lbl_8_data_232C, s32 *, 0x10) = (s32) M2C_FIELD(&lbl_8_data_A40, s32 *, 0x1884);
        M2C_FIELD(&lbl_8_data_232C, s32 *, 0x14) = (s32) M2C_FIELD(&lbl_8_data_A40, s32 *, 0x1888);
        M2C_FIELD(&lbl_8_data_232C, s32 *, 0x18) = (s32) M2C_FIELD(&lbl_8_data_A40, s32 *, 0x188C);
        M2C_FIELD(&lbl_8_data_232C, s32 *, 0x1C) = (s32) M2C_FIELD(&lbl_8_data_A40, s32 *, 0x1890);
        M2C_FIELD(&lbl_8_data_232C, s32 *, 0x20) = (s32) M2C_FIELD(&lbl_8_data_A40, s32 *, 0x1894);
        M2C_FIELD(&lbl_8_data_232C, s32 *, 0x24) = (s32) M2C_FIELD(&lbl_8_data_A40, s32 *, 0x1898);
        M2C_FIELD(&lbl_8_data_232C, s32 *, 0x28) = (s32) M2C_FIELD(&lbl_8_data_A40, s32 *, 0x189C);
        M2C_FIELD(&lbl_8_data_232C, s32 *, 0x2C) = (s32) M2C_FIELD(&lbl_8_data_A40, s32 *, 0x18A0);
        M2C_FIELD(&lbl_8_data_232C, s32 *, 0x30) = (s32) M2C_FIELD(&lbl_8_data_A40, s32 *, 0x18A4);
        M2C_FIELD(&lbl_8_data_232C, s32 *, 0x34) = (s32) M2C_FIELD(&lbl_8_data_A40, s32 *, 0x18A8);
        M2C_FIELD(&lbl_8_data_232C, s32 *, 0x38) = (s32) M2C_FIELD(&lbl_8_data_A40, s32 *, 0x18AC);
        M2C_FIELD(&lbl_8_data_232C, s32 *, 0x3C) = (s32) M2C_FIELD(&lbl_8_data_A40, s32 *, 0x18B0);
        M2C_FIELD(&lbl_8_data_232C, s32 *, 0x40) = (s32) M2C_FIELD(&lbl_8_data_A40, s32 *, 0x18B4);
        M2C_FIELD(&lbl_8_data_232C, s32 *, 0x44) = (s32) M2C_FIELD(&lbl_8_data_A40, s32 *, 0x18B8);
        M2C_FIELD(&lbl_8_data_232C, s32 *, 0x48) = (s32) M2C_FIELD(&lbl_8_data_A40, s32 *, 0x18BC);
        M2C_FIELD(&lbl_8_data_232C, s32 *, 0x4C) = (s32) M2C_FIELD(&lbl_8_data_A40, s32 *, 0x18C0);
        M2C_FIELD(&lbl_8_data_232C, s32 *, 0x54) = (s32) M2C_FIELD(&lbl_8_data_A40, s32 *, 0x18C8);
        M2C_FIELD(&lbl_8_data_232C, s32 *, 0x74) = (s32) M2C_FIELD(&lbl_8_data_A40, s32 *, 0x18E8);
        lbl_8_bss_300 = 1;
    }
    fn_801EF828(sp8, M2C_FIELD(self, s32 *, 0xC) * 0xC);
}
