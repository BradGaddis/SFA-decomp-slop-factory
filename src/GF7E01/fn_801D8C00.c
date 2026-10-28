#include "types.h"

u32 fn_801D8C00(u32 arg0, u32 arg1) {
    s32 temp_r0_2;
    s32 var_r3;
    s32 var_r5;
    u32 temp_r0;
    u32 var_r4;
    void *temp_r31;
    void *temp_r3;

    if (fn_801CEA44(arg0) != 0) {
        return fn_801CEB3C(0U, 0xFF00015BU);
    }
    temp_r3 = M2C_FIELD(arg0, void **, 0x34C8);
    if (temp_r3 == NULL) {
        return 0U;
    }
    M2C_FIELD(temp_r3, u32 *, 0xDD0) = arg1;
    temp_r31 = M2C_FIELD(arg0, void **, 0x34C8);
    temp_r0 = M2C_FIELD(temp_r31, u32 *, 0xDD0);
    if ((s32) temp_r0 > 0) {
        M2C_FIELD(temp_r31, u32 *, 0xDA8) = temp_r0;
    } else {
        var_r3 = M2C_FIELD(temp_r31, s32 *, 0xDC4);
        var_r5 = M2C_FIELD(temp_r31, s32 *, 0xDC8);
        var_r4 = M2C_FIELD(temp_r31, u32 *, 0xDCC);
        if ((var_r3 > 0) && (var_r5 > 0)) {
            M2C_FIELD(temp_r31, u32 *, 0xDA8) = fn_801DF5FC((u32) var_r3, var_r4, (u32) var_r5);
        } else {
            temp_r0_2 = M2C_FIELD(temp_r31, s32 *, 4);
            if (temp_r0_2 > 0) {
                M2C_FIELD(temp_r31, u32 *, 0xDA8) = (u32) temp_r0_2;
            } else {
                if (var_r3 <= 0) {
                    var_r3 = M2C_FIELD(temp_r31, s32 *, 0xDAC);
                }
                if (var_r5 <= 0) {
                    var_r5 = M2C_FIELD(temp_r31, s32 *, 0xDB0);
                    var_r4 = M2C_FIELD(temp_r31, u32 *, 0xDB4);
                }
                if ((var_r3 > 0) && (var_r5 > 0)) {
                    M2C_FIELD(temp_r31, u32 *, 0xDA8) = fn_801DF5FC((u32) var_r3, var_r4, (u32) var_r5);
                } else {
                    M2C_FIELD(temp_r31, u32 *, 0xDA8) = M2C_FIELD(temp_r31, u32 *, 4);
                }
            }
        }
    }
    return 0U;
}
