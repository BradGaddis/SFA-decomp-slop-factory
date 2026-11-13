#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8036C3E8;

u32 fn_801D7034(u32 arg0) {
    u16 s0;
    u8 temp_r0;
    u8 var_r3;

    if (fn_801CEA44((s32) arg0) != 0) {
        return fn_801CEB3C(0, -0xFFFECD);
    }
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x48);
    if (temp_r0 == 1) {
        var_r3 = 0;
    } else {
        if ((temp_r0 == 4) && (var_r3 = fn_801DB198((void *) arg0, 7, 7, 0, 0), ((var_r3 == 0) == 0))) {

        } else {
            var_r3 = 0;
            M2C_FIELD(arg0, s32 *, 0x48) = 1;
            M2C_FIELD(arg0, s32 *, 0x4C) = 1;
        }
        if (var_r3 != 0) {

        } else {
            M2C_FIELD(arg0, s32 *, 0x4C) = 0;
            M2C_FIELD(arg0, s32 *, 0x48) = 0;
            M2C_FIELD(&lbl_8036C3E8, s32 *, 0x1FC) = 1;
            var_r3 = fn_801D6C4C(arg0, 0U);
            M2C_FIELD(&lbl_8036C3E8, s32 *, 0x1FC) = 0;
            if (var_r3 != 0) {

            } else {
                var_r3 = 0;
            }
        }
    }
    M2C_FIELD(arg0, s32 *, 0x44) = 1;
    return (u32) var_r3;
}
