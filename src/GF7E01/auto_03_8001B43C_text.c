#include "types.h"

extern u8 lbl_8029E460[];
extern M2C_UNK lbl_80386DC0;
extern M2C_UNK lbl_80386DC8;
extern M2C_UNK lbl_80386DD0;
extern M2C_UNK lbl_80386DD8;
extern M2C_UNK lbl_80386DE0;
extern M2C_UNK lbl_80386DE8;
extern M2C_UNK lbl_80386DF0;
extern M2C_UNK lbl_80386DF8;
extern M2C_UNK lbl_80386E00;
extern M2C_UNK lbl_80386E08;
extern M2C_UNK lbl_80386E10;
extern M2C_UNK lbl_80386E18;
extern M2C_UNK lbl_80386E20;
extern M2C_UNK lbl_80386E28;
extern M2C_UNK lbl_80386E30;
extern M2C_UNK lbl_80386E38;
extern M2C_UNK lbl_80386E40;

s32 fn_8001B43C(void) {
    s32 var_r3;

    var_r3 = 0;
    if ((s8) M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), u8 *, 0x94) != 0) {
        var_r3 = 1;
    }
    if ((s8) M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), u8 *, 0x91) != 0) {
        var_r3 += 1;
    }
    if ((s8) M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), u8 *, 0x93) != 0) {
        var_r3 += 1;
    }
    if ((s8) M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), u8 *, 0x95) != 0) {
        var_r3 += 1;
    }
    if ((s8) M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), u8 *, 0x97) != 0) {
        var_r3 += 1;
    }
    if ((s8) M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), u8 *, 0x92) != 0) {
        var_r3 += 1;
    }
    if ((s8) M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), u8 *, 0x9F) != 0) {
        return var_r3 + 1;
    }
    return var_r3;
}

M2C_UNK *fn_8001B4EC(void) {
    if (((s32) M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), s32 *, 0xD8) >= 5) && ((s8) M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), u8 *, 0x91) == 0)) {
        M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), u8 *, 0x91) = 1U;
        return &lbl_80386DC0;
    }
    if (((s32) M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), s32 *, 0xD8) >= 0xA) && ((s8) M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), u8 *, 0xBD) == 0)) {
        M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), u8 *, 0xBD) = 1U;
        return &lbl_80386DC8;
    }
    if (((s32) M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), s32 *, 0xD8) >= 0xF) && ((s8) M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), u8 *, 0xC2) == 0)) {
        M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), u8 *, 0xC2) = 1U;
        return &lbl_80386DD0;
    }
    if (((s32) M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), s32 *, 0xD8) >= 0x14) && ((s8) M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), u8 *, 0x93) == 0)) {
        M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), u8 *, 0x93) = 1U;
        return &lbl_80386DD8;
    }
    if (((s32) M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), s32 *, 0xD8) >= 0x1E) && ((s8) M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), u8 *, 0xC1) == 0)) {
        M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), u8 *, 0xC1) = 1U;
        return &lbl_80386DE0;
    }
    if (((s32) M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), s32 *, 0xD8) >= 0x28) && ((s8) M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), u8 *, 0xB3) == 0)) {
        M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), u8 *, 0xB3) = 1U;
        return &lbl_80386DE8;
    }
    if (((s32) M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), s32 *, 0xD8) >= 0x32) && ((s8) M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), u8 *, 0xC0) == 0)) {
        M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), u8 *, 0xC0) = 1U;
        return &lbl_80386DF0;
    }
    if (((s32) M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), s32 *, 0xD8) >= 0x3C) && ((s8) M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), u8 *, 0xB8) == 0)) {
        M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), u8 *, 0xB8) = 1U;
        return &lbl_80386DF8;
    }
    if (((s32) M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), s32 *, 0xD8) >= 0x4B) && ((s8) M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), u8 *, 0x95) == 0)) {
        M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), u8 *, 0x95) = 1U;
        return &lbl_80386E00;
    }
    if (((s32) M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), s32 *, 0xD8) >= 0x5A) && ((s8) M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), u8 *, 0x97) == 0)) {
        M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), u8 *, 0x97) = 1U;
        return &lbl_80386E08;
    }
    if (((s32) M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), s32 *, 0xD8) >= 0x6E) && ((s8) M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), u8 *, 0xBE) == 0)) {
        M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), u8 *, 0xBE) = 1U;
        return &lbl_80386E10;
    }
    if (((s32) M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), s32 *, 0xD8) >= 0x82) && ((s8) M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), u8 *, 0xB2) == 0)) {
        M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), u8 *, 0xB2) = 1U;
        return &lbl_80386E18;
    }
    if (((s32) M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), s32 *, 0xD8) >= 0x96) && ((s8) M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), u8 *, 0xC4) == 0)) {
        M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), u8 *, 0xC4) = 1U;
        return &lbl_80386E20;
    }
    if (((s32) M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), s32 *, 0xD8) >= 0xAA) && ((s8) M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), u8 *, 0x92) == 0)) {
        M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), u8 *, 0x92) = 1U;
        return &lbl_80386E28;
    }
    if (((s32) M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), s32 *, 0xD8) >= 0xC8) && ((s8) M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), u8 *, 0x9F) == 0)) {
        M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), u8 *, 0x9F) = 1U;
        return &lbl_80386E30;
    }
    if (((s32) M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), s32 *, 0xD8) >= 0xE6) && ((s8) M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), u8 *, 0xBF) == 0)) {
        M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), u8 *, 0xBF) = 1U;
        return &lbl_80386E38;
    }
    if (((s32) M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), s32 *, 0xD8) >= 0x104) && ((s8) M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), u8 *, 0xB9) == 0)) {
        M2C_FIELD(&(*(M2C_UNK *)lbl_8029E460), u8 *, 0xB9) = 1U;
        return &lbl_80386E40;
    }
    return NULL;
}
