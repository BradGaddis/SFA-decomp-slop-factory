#include "types.h"

M2C_UNK memset(); /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
__declspec(section ".data") extern M2C_UNK lbl_802A2DFC;

void fn_8001DF1C(void) {
    M2C_UNK *var_r28;
    M2C_UNK *var_r29;
    s16 temp_r0;
    s16 temp_r3;
    s32 var_r30;

    M2C_FIELD(&lbl_802A2D20, s8 *, 0xA8) = 0;
    M2C_FIELD(&lbl_802A2D20, s16 *, 0xAA) = 0;
    M2C_FIELD(&lbl_802A2D20, s16 *, 0xAC) = 0;
    memset((u8 *)&lbl_802A2D20 + 0x24, 0, 0x80, &lbl_802A2D20);
    memset((u8 *)&lbl_802A2D20 + 0xAE, 0, 4);
    var_r28 = &lbl_802A2DFC;
    var_r30 = 0;
    var_r29 = &lbl_802A2D20;
    M2C_FIELD(var_r29, s32 *, 0xC) = (s32) M2C_FIELD(var_r28, s32 *, 0);
    M2C_FIELD(var_r29, s16 *, 0x18) = (s16) M2C_FIELD(var_r28, s16 *, 4);
    M2C_FIELD(var_r29, f32 *, 0x1C) = (f32) M2C_FIELD(var_r28, f32 *, 8);
    M2C_FIELD(var_r29, s32 *, 0xBC) = 0;
    M2C_FIELD(var_r29, s32 *, 0xC0) = 0;
    M2C_FIELD(var_r29, s32 *, 0xC4) = 0;
    M2C_FIELD(var_r29, s32 *, 0xC8) = 0;
    M2C_FIELD(var_r29, s8 *, 0x20) = 0;
    M2C_FIELD(var_r29, s8 *, 0x21) = 0;
    do {
        memset(var_r29 + 0x24, 0, 0x10);
        var_r30 += 1;
        M2C_FIELD(var_r29, u8 *, 0x25) = (u8) M2C_FIELD(var_r28, u8 *, 0xC);
        temp_r3 = M2C_FIELD(var_r28, s16 *, 0xE);
        M2C_FIELD(var_r29, u8 *, 0x27) = (u8) M2C_FIELD(var_r28, u8 *, 0xD);
        temp_r0 = M2C_FIELD(var_r28, s16 *, 0x10);
        var_r28 = (M2C_UNK *)((u8 *)var_r28 + 6);
        M2C_FIELD(var_r29, s16 *, 0x28) = temp_r3;
        M2C_FIELD(var_r29, s16 *, 0x2A) = temp_r0;
        var_r29 = (M2C_UNK *)((u8 *)var_r29 + 0x10);
    } while (var_r30 < 8);
    M2C_FIELD(&lbl_802A2D20, u8 *, 0xAE) = (u8) M2C_FIELD(&lbl_802A2DFC, u8 *, 0x3C);
    M2C_FIELD(&lbl_802A2D20, u8 *, 0xAF) = (u8) M2C_FIELD(&lbl_802A2DFC, u8 *, 0x3D);
    M2C_FIELD(&lbl_802A2D20, u8 *, 0xB0) = (u8) M2C_FIELD(&lbl_802A2DFC, u8 *, 0x3E);
}
