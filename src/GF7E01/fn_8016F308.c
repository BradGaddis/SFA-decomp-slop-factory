#include "types.h"

extern const f32 lbl_8038AD18;

u32 fn_8016F308(u32 arg0, u32 arg1) {
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 var_r0;
    u32 var_r0_2;
    u32 var_r0_3;
    u32 var_r0_4;

    temp_r3_2 = fn_801EFB1C(lbl_8038AD18 * M2C_FIELD(arg1, f32 *, 0));
    var_r0 = 0xFF;
    if (temp_r3_2 <= 0xFFU) {
        var_r0 = temp_r3_2;
    }
    M2C_FIELD(arg0, s8 *, 0) = (s8) var_r0;
    temp_r3_3 = fn_801EFB1C(lbl_8038AD18 * M2C_FIELD(arg1, f32 *, 4));
    var_r0_2 = 0xFF;
    if (temp_r3_3 <= 0xFFU) {
        var_r0_2 = temp_r3_3;
    }
    M2C_FIELD(arg0, s8 *, 1) = (s8) var_r0_2;
    temp_r3_4 = fn_801EFB1C(lbl_8038AD18 * M2C_FIELD(arg1, f32 *, 8));
    var_r0_3 = 0xFF;
    if (temp_r3_4 <= 0xFFU) {
        var_r0_3 = temp_r3_4;
    }
    M2C_FIELD(arg0, s8 *, 2) = (s8) var_r0_3;
    temp_r3 = fn_801EFB1C(lbl_8038AD18 * M2C_FIELD(arg1, f32 *, 0xC));
    var_r0_4 = 0xFF;
    if (temp_r3 <= 0xFFU) {
        var_r0_4 = temp_r3;
    }
    M2C_FIELD(arg0, s8 *, 3) = (s8) var_r0_4;
    return temp_r3;
}
