#include "types.h"

M2C_UNK fn_8001E508();                              /* extern */
f32 fn_8015EFD0(u32, u32, f32);
__declspec(section ".data") extern M2C_UNK lbl_80223560;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2D0C;

u32 fn_8001D5B4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0) {
    u8 *g = (u8 *) &lbl_802A2B60;
    u8 *tbl = (u8 *) &lbl_80223560;
    s32 temp_r30;
    u32 var_r3;
    u8 temp_r3;
    u8 temp_r4;
    u8 temp_r7;
    u8 var_r6;
    u8 *ptr;
    s32 i;

    var_r3 = arg0;
    g[0x13C] = (u8) var_r3;
    if ((u8) var_r3 >= 0x3BU) {
        var_r3 = 0;
        g[0x13C] = 0;
    }
    temp_r30 = var_r3 * 0x14;
    temp_r4 = tbl[temp_r30 + 1];
    g[0x13E] = tbl[temp_r30 + 2];
    g[0x140] = tbl[temp_r30];
    g[0x13D] = tbl[temp_r30 + 4];
    g[0x13F] = tbl[temp_r30 + 5];
    g[0x141] = temp_r4;
    g[0x14E] = tbl[temp_r30 + 3];
    M2C_FIELD(g, s16 *, 0x150) = M2C_FIELD(tbl + temp_r30, s16 *, 8);
    if (g[0x13C] == 0x16) {
        M2C_FIELD(&lbl_802A2D0C, f32 *, 8) = fn_8015EFD0(0x71CU, (u32) temp_r4, farg0);
    } else {
        M2C_FIELD(&lbl_802A2D0C, f32 *, 8) = fn_8015EFD0(0x4FAU, (u32) temp_r4, farg0);
    }
    if (g[0x13D] == 1) {
        fn_8001E508();
    } else {
        var_r6 = 0;
        temp_r7 = tbl[temp_r30 + 6];
        g[0x152] = 1;
        g[0x143] = 0;
        g[0x144] = 0;
        g[0x145] = 0;
        g[0x146] = 0;
        for (i = 0; i < 3; i++) {
            if (temp_r7 & (1 << i)) {
                var_r6 = (u8) i;
                break;
            }
        }
        g[0x14D] = var_r6;
        switch (g[0x13C]) {
        case 10:
            break;
        case 20:
            g[0x154] = 0;
            break;
        default:
            g[0x154] = (u8) (g[0x14D] == 0);
            break;
        }
    }
    g[0x153] = 0;
    ptr = g + 0x155;
    for (i = 0; i < 4; i++) {
        if (g[0x152] & (1 << i)) {
            ptr[i] = g[0x153];
            g[0x153] = (u8) (g[0x153] + 1);
        } else {
            ptr[i] = 0;
        }
    }
    return g[0x152];
}
