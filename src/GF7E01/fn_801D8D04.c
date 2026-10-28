#include "types.h"

u32 fn_801D8D04(u32 arg0, u32 arg1, u32 arg2) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 var_r3;
    u32 var_r4;
    u32 var_r5;
    void *temp_r31;
    void *temp_r3;

    if (fn_801CEA44(arg0) != 0) {
        return fn_801CEB3C(0U, 0xFF00015AU);
    }
    temp_r3 = M2C_FIELD(arg0, void **, 0x34C8);
    if (temp_r3 == NULL) {
        return 0U;
    }
    M2C_FIELD(temp_r3, u32 *, 0xDC8) = arg1;
    M2C_FIELD(temp_r3, u32 *, 0xDCC) = arg2;
    temp_r31 = M2C_FIELD(arg0, void **, 0x34C8);
    temp_r0 = M2C_FIELD(temp_r31, s32 *, 0xDD0);
    if (temp_r0 > 0) {
        M2C_FIELD(temp_r31, s32 *, 0xDA8) = temp_r0;
    } else {
        var_r3 = M2C_FIELD(temp_r31, s32 *, 0xDC4);
        var_r5 = M2C_FIELD(temp_r31, u32 *, 0xDC8);
        var_r4 = M2C_FIELD(temp_r31, u32 *, 0xDCC);
        if ((var_r3 > 0) && ((s32) var_r5 > 0)) {
            M2C_FIELD(temp_r31, s32 *, 0xDA8) = fn_801DF5FC((u32) var_r3, var_r4, var_r5);
        } else {
            temp_r0_2 = M2C_FIELD(temp_r31, s32 *, 4);
            if (temp_r0_2 > 0) {
                M2C_FIELD(temp_r31, s32 *, 0xDA8) = temp_r0_2;
            } else {
                if (var_r3 <= 0) {
                    var_r3 = M2C_FIELD(temp_r31, s32 *, 0xDAC);
                }
                if ((s32) var_r5 <= 0) {
                    var_r5 = M2C_FIELD(temp_r31, u32 *, 0xDB0);
                    var_r4 = M2C_FIELD(temp_r31, u32 *, 0xDB4);
                }
                if ((var_r3 > 0) && ((s32) var_r5 > 0)) {
                    M2C_FIELD(temp_r31, s32 *, 0xDA8) = fn_801DF5FC((u32) var_r3, var_r4, var_r5);
                } else {
                    M2C_FIELD(temp_r31, s32 *, 0xDA8) = (s32) M2C_FIELD(temp_r31, u32 *, 4);
                }
            }
        }
    }
    return 0U;
}
