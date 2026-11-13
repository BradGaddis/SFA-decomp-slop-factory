#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8024923C;
__declspec(section ".data") extern M2C_UNK lbl_802D1D60;
extern volatile $s32 $lbl_80386050;
extern s32 lbl_80386054;
extern s32 lbl_80386058;
extern s32 lbl_8038605C;
extern s32 lbl_80386060;
extern s32 lbl_80386064;

void fn_800A97AC(void) {
    M2C_FIELD(&lbl_8024923C, s8 *, 9) = 0;
    M2C_FIELD(&lbl_8024923C, s8 *, 0x15) = 0;
    M2C_FIELD(&lbl_8024923C, s8 *, 0x21) = 0;
    M2C_FIELD(&lbl_8024923C, s8 *, 0x2D) = 0;
    M2C_FIELD(&lbl_8024923C, s8 *, 0x39) = 0;
    M2C_FIELD(&lbl_8024923C, s8 *, 0x45) = 0;
    M2C_FIELD(&lbl_8024923C, s8 *, 0x51) = 0;
    M2C_FIELD(&lbl_8024923C, s8 *, 0x5D) = 0;
    M2C_FIELD(&lbl_8024923C, s8 *, 0x69) = 0;
    M2C_FIELD(&lbl_8024923C, s8 *, 0x75) = 0;
    M2C_FIELD(&lbl_8024923C, s8 *, 0x81) = 0;
    M2C_FIELD(&lbl_8024923C, s8 *, 0x8D) = 0;
    M2C_FIELD(&lbl_8024923C, s8 *, 0x99) = 0;
    M2C_FIELD(&lbl_8024923C, s8 *, 0xA5) = 0;
    M2C_FIELD(&lbl_8024923C, s8 *, 0xB1) = 0;
    M2C_FIELD(&lbl_8024923C, s8 *, 0xBD) = 0;
    M2C_FIELD(&lbl_8024923C, s8 *, 0xC9) = 0;
    M2C_FIELD(&lbl_8024923C, s8 *, 0xD5) = 0;
    M2C_FIELD(&lbl_8024923C, s8 *, 0xE1) = 0;
    M2C_FIELD(&lbl_8024923C, s8 *, 0xED) = 0;
    M2C_FIELD(&lbl_8024923C, s8 *, 0xF9) = 0;
    M2C_FIELD(&lbl_8024923C, s8 *, 0x105) = 0;
    M2C_FIELD(&lbl_8024923C, s8 *, 0x111) = 0;
    M2C_FIELD(&lbl_8024923C, s8 *, 0x11D) = 0;
    M2C_FIELD(&lbl_8024923C, s8 *, 0x129) = 0;
    M2C_FIELD(&lbl_8024923C, s8 *, 0x135) = 0;
    M2C_FIELD(&lbl_8024923C, s8 *, 0x141) = 0;
    M2C_FIELD(&lbl_8024923C, s8 *, 0x14D) = 0;
    M2C_FIELD(&lbl_8024923C, s8 *, 0x159) = 0;
    M2C_FIELD(&lbl_8024923C, s8 *, 0x165) = 0;
    M2C_FIELD(&lbl_8024923C, s8 *, 0x171) = 0;
    M2C_FIELD(&lbl_8024923C, s8 *, 0x17D) = 0;
    M2C_FIELD(&lbl_8024923C, s8 *, 0x189) = 0;
    M2C_FIELD(&lbl_8024923C, s8 *, 0x195) = 0;
    M2C_FIELD(&lbl_8024923C, s8 *, 0x1A1) = 0;
    M2C_FIELD(&lbl_8024923C, s8 *, 0x1AD) = 0;
}

void fn_800A984C(void) {
    M2C_UNK *var_r3;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_r7;
    u8 *var_r4;

    var_r3 = &lbl_802D1D60;
    lbl_80386064 = 0;
    var_r7 = 0;
    lbl_80386050 = 0x4FF000;
    lbl_80386058 = 0xB00000;
    lbl_80386054 = 0xB00000;
    lbl_8038605C = 0;
    lbl_80386060 = 0;
    var_ctr = 5;
    do {
        M2C_FIELD(var_r3, s32 *, 4) = 0;
        var_r7 += 7;
        M2C_FIELD(var_r3, s32 *, 0) = 0;
        M2C_FIELD(var_r3, s32 *, 0xC) = 0;
        M2C_FIELD(var_r3, s32 *, 8) = 0;
        M2C_FIELD(var_r3, s32 *, 0x14) = 0;
        M2C_FIELD(var_r3, s32 *, 0x10) = 0;
        M2C_FIELD(var_r3, s32 *, 0x1C) = 0;
        M2C_FIELD(var_r3, s32 *, 0x18) = 0;
        M2C_FIELD(var_r3, s32 *, 0x24) = 0;
        M2C_FIELD(var_r3, s32 *, 0x20) = 0;
        M2C_FIELD(var_r3, s32 *, 0x2C) = 0;
        M2C_FIELD(var_r3, s32 *, 0x28) = 0;
        M2C_FIELD(var_r3, s32 *, 0x34) = 0;
        M2C_FIELD(var_r3, s32 *, 0x30) = 0;
        var_r3 += 0x38;
        var_ctr -= 1;
    } while (var_ctr != 0);
    var_r4 = (u8 *)&lbl_802D1D60 + (var_r7 * 8);
    var_ctr_2 = 0x25 - var_r7;
    if (var_r7 < 0x25) {
        do {
            M2C_FIELD(var_r4, s32 *, 4) = 0;
            M2C_FIELD(var_r4, s32 *, 0) = 0;
            var_r4 += 8;
            var_ctr_2 -= 1;
        } while (var_ctr_2 != 0);
    }
}
