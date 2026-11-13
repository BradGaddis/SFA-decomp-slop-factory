#include "types.h"

u32 fn_801D6858(u32 arg0, u32 arg1) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 var_r0;
    s32 var_r4;
    u32 b0;

    if (fn_801CEA44((s32) arg0) != 0) {
        return fn_801CEB3C(0, -0xFFFEBE);
    }
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x50);
    if ((s32) arg1 == 0) {
        if (temp_r0 == 0) {
            return 0U;
        }
        var_r0 = 0;
        goto block_9;
    }
    if (temp_r0 == 0) {
        var_r0 = 1;
    } else {
        var_r0 = 2;
    }
block_9:
    M2C_FIELD(arg0, s32 *, 0x50) = (s32) arg1;
    var_r4 = 0;
    switch (var_r0) {                               /* irregular */
    case 2:
        if ((s32) M2C_FIELD(arg0, s32 *, 0x48) == 4) {
            temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x4C);
            if ((temp_r0_2 != 3) && (temp_r0_2 != 4)) {

            } else {
                fn_801D9DC4(arg0, 2U);
                temp_r3 = fn_801DB198(arg0, 7U, 8U, 2U, 0U);
                var_r4 = 0;
                if (temp_r3 != 0) {
                    var_r4 = temp_r3;
                }
            }
        }
        break;
    case 1:
        temp_r3_2 = M2C_FIELD(arg0, s32 *, 0x54);
        M2C_FIELD(arg0, s32 *, 0x54) = (s32) (temp_r3_2 + 1);
        if (temp_r3_2 == 0) {
            temp_r0_3 = M2C_FIELD(arg0, s32 *, 0x4C);
            if ((temp_r0_3 != 3) && (temp_r0_3 != 4)) {

            } else {
                fn_801D9DC4(arg0, 1U);
                temp_r3_3 = fn_801DB198(arg0, 7U, 8U, 1U, 0U);
                var_r4 = 0;
                if (temp_r3_3 != 0) {
                    var_r4 = temp_r3_3;
                }
            }
        }
        break;
    case 0:
        temp_r0_4 = M2C_FIELD(arg0, s32 *, 0x54) - 1;
        M2C_FIELD(arg0, s32 *, 0x54) = temp_r0_4;
        if (temp_r0_4 == 0) {
            temp_r0_5 = M2C_FIELD(arg0, s32 *, 0x4C);
            if ((temp_r0_5 != 3) && (temp_r0_5 != 4)) {

            } else {
                fn_801D9DC4(arg0, 0U);
                temp_r3_4 = fn_801DB198(arg0, 7U, 8U, 0U, 0U);
                var_r4 = 0;
                if (temp_r3_4 != 0) {
                    var_r4 = temp_r3_4;
                }
            }
        }
        break;
    }
    M2C_FIELD(arg0, s32 *, 0x44) = 1;
    return (u32) var_r4;
}
