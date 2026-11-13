#include "types.h"

extern M2C_UNK memcpy();
__declspec(section ".data") extern M2C_UNK lbl_802FA2F0;

extern M2C_UNK unkspD;
extern M2C_UNK unkspF;
extern M2C_UNK unksp13;
extern M2C_UNK unksp15;
extern M2C_UNK unksp17;
extern M2C_UNK unksp19;
u32 fn_8015CB84(u32 arg0, u32 arg1, u32 arg2) {
    u8 sp1B;
    u8 sp1A;
    s16 sp18;
    s16 sp16;
    s16 sp14;
    s16 sp12;
    u8 sp10;
    s16 spE;
    s16 spC;
    s8 spA;
    s8 sp8;
    s8 sp9;

    M2C_FIELD(arg0, s8 *, 0) = 0;
    spC = 0;
    M2C_FIELD(arg0, s8 *, 1) = 0;
    M2C_FIELD(arg0, s8 *, 2) = 2;
    sp16 = (s16) arg1;
    sp18 = (s16) arg2;
    sp8 = 0;
    sp9 = 0;
    spA = 2;
    spE = 0x100;
    sp10 = 0x20;
    sp12 = 0;
    sp14 = 0;
    sp1A = 0x20;
    sp1B = (unsigned char) (0);
    M2C_FIELD(&lbl_802FA2F0, u8 *, 0) = unkspD;
    M2C_FIELD(&lbl_802FA2F0, u8 *, 1) = (u8) spC;
    memcpy(arg0 + 3, &lbl_802FA2F0, 2, unkspD, (unsigned char) 0x20, 0x100, 2, 0);
    M2C_FIELD(&lbl_802FA2F0, u8 *, 0) = (unsigned char) ((int *)(unkspF));
    M2C_FIELD(&lbl_802FA2F0, u8 *, 1) = (unsigned char) ((int *)((u8) spE));
    memcpy(arg0 + 5, &lbl_802FA2F0, 2);
    M2C_FIELD(arg0, u8 *, 7) = sp10;
    M2C_FIELD(&lbl_802FA2F0, u8 *, 0) = unksp13;
    M2C_FIELD(&lbl_802FA2F0, u8 *, 1) = (sp12 & 0xFF);
    memcpy(arg0 + 8, &lbl_802FA2F0, 2);
    M2C_FIELD(&lbl_802FA2F0, u8 *, 0) = unksp15;
    M2C_FIELD(&lbl_802FA2F0, u8 *, 1) = (u8) sp14;
    memcpy(arg0 + 0xA, &lbl_802FA2F0, 2);
    M2C_FIELD(&lbl_802FA2F0, u8 *, 0) = unksp17;
    M2C_FIELD(&lbl_802FA2F0, u8 *, 1) = (u8) sp16;
    memcpy(arg0 + 0xC, &lbl_802FA2F0, 2);
    M2C_FIELD(&lbl_802FA2F0, u8 *, 0) = unksp19;
    M2C_FIELD(&lbl_802FA2F0, u8 *, 1) = (u8) sp18;
    memcpy(arg0 + 0xE, &lbl_802FA2F0, 2);
    M2C_FIELD(arg0, u8 *, 0x10) = sp1A;
    M2C_FIELD(arg0, u8 *, 0x11) = sp1B;
    return 0x12U;
}
