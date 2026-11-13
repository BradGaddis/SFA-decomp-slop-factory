#pragma ppc_unroll_factor_limit 1
#include "types.h"
extern u32 fn_801098C8();
extern u32 fn_801091B8();

extern void fn_801091AC();
extern void fn_801096AC();
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern u32 lbl_803863A8;

u32 fn_80109044(u32 arg0) {
    u16 s0;
    s32 var_r29;
    u32 temp_r28;
    u32 var_r30;
    u32 var_r3;
    u32 b0;

    var_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x400U);
    temp_r28 = var_r3;
    if (temp_r28) {
        var_r30 = temp_r28;
        M2C_FIELD(temp_r28, u32 (**)(u32, u32, u32, u32, u32, u32), 0x20) = fn_801091B8;
        var_r29 = 0;
        M2C_FIELD(temp_r28, M2C_UNK **, 0x28) = (int *)(&fn_801091AC);
        lbl_803863A8 = temp_r28;
        do {
            var_r3 = (u32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x152);
            if (var_r3 & (1 << var_r29)) {
                var_r3 = fn_8003D1D4((u32) &lbl_802B2900, temp_r28, -1U, 0x400U);
                if (var_r3) {
                    M2C_FIELD(var_r3, u32 (**)(u32), 0x20) = fn_801098C8;
                    M2C_FIELD(var_r3, M2C_UNK **, 0x2C) = (int *)(&fn_801096AC);
                    M2C_FIELD(var_r3, s32 *, 0x38) = var_r29;
                    M2C_FIELD(var_r3, s32 *, 0x1E0) = -1;
                    M2C_FIELD(var_r3, s32 *, 0x1E4) = -1;
                    M2C_FIELD(var_r3, s32 *, 0x230) = -1;
                    M2C_FIELD(var_r3, s32 *, 0x234) = -1;
                    M2C_FIELD(var_r3, s32 *, 0x280) = -1;
                    M2C_FIELD(var_r3, s32 *, 0x284) = -1;
                    M2C_FIELD(var_r3, u16 *, 6) = (u16) (M2C_FIELD(var_r3, u16 *, 6) | 1);
                }
                M2C_FIELD(var_r30, u32 *, 0x2BC) = var_r3;
            } else {
                M2C_FIELD(var_r30, u32 *, 0x2BC) = 0U;
            }
            var_r29 += 1;
            var_r30 += 4;
        } while (var_r29 < 4);
        M2C_FIELD(temp_r28, s32 *, 0x38) = -1;
        M2C_FIELD(temp_r28, s32 *, 0x3C) = -1;
        M2C_FIELD(temp_r28, s32 *, 0x88) = -1;
        M2C_FIELD(temp_r28, s32 *, 0x8C) = -1;
        M2C_FIELD(temp_r28, s32 *, 0xD8) = -1;
        M2C_FIELD(temp_r28, s32 *, 0xDC) = -1;
        M2C_FIELD(temp_r28, s32 *, 0x128) = -1;
        M2C_FIELD(temp_r28, s32 *, 0x12C) = -1;
        M2C_FIELD(temp_r28, s32 *, 0x178) = -1;
        M2C_FIELD(temp_r28, s32 *, 0x17C) = -1;
        M2C_FIELD(temp_r28, s32 *, 0x1C8) = -1;
        M2C_FIELD(temp_r28, s32 *, 0x1CC) = -1;
        M2C_FIELD(temp_r28, s32 *, 0x218) = -1;
        M2C_FIELD(temp_r28, s32 *, 0x21C) = -1;
        M2C_FIELD(temp_r28, s32 *, 0x268) = -1;
        M2C_FIELD(temp_r28, s32 *, 0x26C) = -1;
    }
    return var_r3;
}
