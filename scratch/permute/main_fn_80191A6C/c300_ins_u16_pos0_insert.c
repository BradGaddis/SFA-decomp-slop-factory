#include "types.h"

extern s32 fn_80135648(void);
extern void fn_801918BC(s32);
extern s32 lbl_80386B40;
extern u8 lbl_80333EE8[];

void fn_80191A6C(s32 arg0) {
    u16 s0;
    s32 var_r29;
    u8 *var_r30;

    var_r30 = lbl_80333EE8;
    var_r29 = 0;
    do {
        M2C_FIELD(var_r30, s32 *, 4) = 0x50000000;
        M2C_FIELD(var_r30, s32 *, 8) = 0;
        M2C_FIELD(var_r30, s32 *, 0xC) = -0x3C0;
        M2C_FIELD(var_r30, s32 *, 0x10) = -0x3C0;
        M2C_FIELD(var_r30, s32 *, 0x1C) = 0;
        M2C_FIELD(var_r30, s32 *, 0x20) = 0;
        M2C_FIELD(var_r30, s32 *, 0x14) = 0x40;
        M2C_FIELD(var_r30, s32 *, 0x18) = 0x7F;
        M2C_FIELD(var_r30, s32 *, 0x24) = 0;
        M2C_FIELD(var_r30, s16 *, 0x64) = 0;
        M2C_FIELD(var_r30, s16 *, 0x60) = 0;
        M2C_FIELD(var_r30, s16 *, 0x5C) = 0;
        M2C_FIELD(var_r30, s16 *, 0x58) = 0;
        M2C_FIELD(var_r30, s16 *, 0x54) = 0;
        M2C_FIELD(var_r30, s16 *, 0x50) = 0;
        M2C_FIELD(var_r30, s16 *, 0x4C) = 0;
        M2C_FIELD(var_r30, s16 *, 0x48) = 0;
        M2C_FIELD(var_r30, s16 *, 0x44) = 0;
        M2C_FIELD(var_r30, s16 *, 0x40) = 0;
        fn_801918BC((s32) var_r30);
        var_r29 += 1;
        var_r30 += 0x68;
    } while (var_r29 < 0x40);
    lbl_80386B40 = fn_80135648();
}
