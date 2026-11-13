#include "types.h"

M2C_UNK fn_80196F34();                              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_803358E8;

void fn_801945A0(void) {
    M2C_UNK *var_r5;
    s32 var_ctr;
    u32 b0;

    if (0 < 0x10) {
        var_r5 = &lbl_803358E8;
        var_ctr = 2;
        do {
            M2C_FIELD(var_r5, s32 *, 0x3C) = -1;
            M2C_FIELD(var_r5, s32 *, 0x40) = 3;
            M2C_FIELD(var_r5, s32 *, 0x48) = 0;
            M2C_FIELD(var_r5, s32 *, 0x98) = -1;
            M2C_FIELD(var_r5, s32 *, 0x9C) = 3;
            M2C_FIELD(var_r5, s32 *, 0xA4) = 0;
            M2C_FIELD(var_r5, s32 *, 0xF4) = -1;
            M2C_FIELD(var_r5, s32 *, 0xF8) = 3;
            M2C_FIELD(var_r5, s32 *, 0x100) = 0;
            M2C_FIELD(var_r5, s32 *, 0x150) = -1;
            M2C_FIELD(var_r5, s32 *, 0x154) = 3;
            M2C_FIELD(var_r5, s32 *, 0x15C) = 0;
            M2C_FIELD(var_r5, s32 *, 0x1AC) = -1;
            M2C_FIELD(var_r5, s32 *, 0x1B0) = 3;
            M2C_FIELD(var_r5, s32 *, 0x1B8) = 0;
            M2C_FIELD(var_r5, s32 *, 0x208) = -1;
            M2C_FIELD(var_r5, s32 *, 0x20C) = 3;
            M2C_FIELD(var_r5, s32 *, 0x214) = 0;
            M2C_FIELD(var_r5, s32 *, 0x264) = -1;
            M2C_FIELD(var_r5, s32 *, 0x268) = 3;
            M2C_FIELD(var_r5, s32 *, 0x270) = 0;
            M2C_FIELD(var_r5, s32 *, 0x2C0) = -1;
            M2C_FIELD(var_r5, s32 *, 0x2C4) = 3;
            M2C_FIELD(var_r5, s32 *, 0x2CC) = 0;
            var_r5 += 0x2E0;
            var_ctr -= 1;
        } while (var_ctr != 0);
    }
    fn_80196F34();
}
