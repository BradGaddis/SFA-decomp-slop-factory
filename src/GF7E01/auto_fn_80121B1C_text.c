#include "types.h"

s32 fn_8001CDA4();                                  /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_8038A7E4;

u32 fn_80121B1C(u32 arg0) {
    s32 var_r29;
    u32 *temp_r5;
    u32 temp_r30;
    u32 var_r31;
    u32 var_r3;

    var_r3 = arg0;
    temp_r30 = var_r3;
    temp_r5 = M2C_FIELD(var_r3, u32 **, 0x10);
    if (((u32) M2C_FIELD(var_r3, u32 *, 0x38) != (u32) temp_r5) || ((u32) M2C_FIELD(temp_r30, u32 *, 0x3C) != (u32) *temp_r5)) {
        return fn_8003CFD0((u32) &lbl_802B2900, var_r3);
    }
    var_r31 = temp_r30;
    M2C_FIELD(temp_r30, s8 *, 0xC0) = 0;
    var_r29 = 0;
    do {
        if ((u32 *) M2C_FIELD(var_r31, u32 **, 0x40) != NULL) {
            M2C_FIELD(temp_r30, u8 *, 0xC0) = (u8) (M2C_FIELD(temp_r30, u8 *, 0xC0) + 1);
            if ((u32) *M2C_FIELD(var_r31, u32 **, 0x40) != (u32) M2C_FIELD(var_r31, u32 *, 0x44)) {
                M2C_FIELD(var_r31, u32 **, 0x40) = NULL;
                M2C_FIELD(var_r31, u32 *, 0x44) = -1U;
                var_r3 = (u32) M2C_FIELD(temp_r30, u8 *, 0xC0);
                M2C_FIELD(temp_r30, u8 *, 0xC0) = (u8) (var_r3 - 1);
            } else {
                var_r3 = fn_8001CDA4();
                if ((s32) var_r3 != 0) {
                    var_r3 = (u32) M2C_FIELD(var_r31, u32 **, 0x40);
                    M2C_FIELD(var_r3, f32 *, 0x15C) = (f32) lbl_8038A7E4;
                }
            }
        }
        var_r29 += 1;
        var_r31 += 8;
    } while (var_r29 < 0x10);
    return var_r3;
}
