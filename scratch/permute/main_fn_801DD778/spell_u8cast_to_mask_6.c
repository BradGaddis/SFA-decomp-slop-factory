#include "types.h"

u32 fn_801DD778(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6) {
    s32 temp_r0;
    s32 temp_r3;
    s32 var_ctr;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_4;
    s32 var_r6;
    u32 var_r0_3;
    u8 temp_r0_2;
    void *var_r3;
    u8 *var_r8;

    var_r6 = 0;
    M2C_FIELD(arg2, M2C_UNK *, 0) = 0;
    temp_r0 = M2C_FIELD(arg0, s32 *, 0);
    var_r8 = M2C_FIELD(arg0, void **, 4);
    if (temp_r0 < 2) {
        if (temp_r0 < -1) {
            goto block_4;
        }
    } else {
block_4:
        var_r6 = 1;
    }
    if (var_r6 == 0) {
        var_r0 = 0;
    } else {
        temp_r3 = M2C_FIELD(arg0, s32 *, 0xC);
        var_r0_2 = 0;
        if ((temp_r3 == 0x6B) || (temp_r3 >= 0x6E)) {
            var_r0_2 = 1;
        }
        if (var_r0_2 == 0) {
            var_r0 = 0;
        } else {
            var_r0 = 1;
        }
    }
    if (var_r0 == 0) {
        var_r3 = NULL;
    } else {
        var_r3 = NULL;
        var_ctr = 0xD;
loop_16:
        if ((u8) M2C_FIELD(var_r8, u8 *, 0x198) == (u8) arg1) {
            var_r3 = var_r8 + 0x180;
        } else if ((u8) M2C_FIELD(var_r8, u8 *, 0x1D8) == (u8) arg1) {
            var_r3 = var_r8 + 0x1C0;
        } else {
            var_r8 += 0x80;
            var_ctr -= 1;
            if (var_ctr != 0) {
                goto loop_16;
            }
        }
    }
    if (var_r3 == NULL) {
        return 0U;
    }
    if (((u8) arg1 >= 0xC0U) && ((u8) arg1 <= 0xDFU)) {
        var_r0_3 = 0xC0U;
    } else if (((arg1 & 0xFF) >= 0xE0U) && ((u8) arg1 <= 0xEFU)) {
        var_r0_3 = 0xE0U;
    } else if (((u8) arg1 == 0xBD) || ((u8) arg1 == 0xBF)) {
        var_r0_3 = 0xBDU;
    } else {
        var_r0_3 = 0U;
    }
    if (var_r0_3 != 0xE0U) {
        return 0U;
    }
    temp_r0_2 = M2C_FIELD(var_r3, u8 *, 0x1F);
    switch (temp_r0_2) {
    case 1:
        var_r0_4 = 0x5DA8;
        break;
    case 2:
        var_r0_4 = 0x5DC0;
        break;
    case 3:
        var_r0_4 = 0x61A8;
        break;
    case 4:
        var_r0_4 = 0x7512;
        break;
    case 5:
        var_r0_4 = 0x7530;
        break;
    case 6:
        var_r0_4 = 0xC350;
        break;
    case 7:
        var_r0_4 = 0xEA24;
        break;
    case 8:
        var_r0_4 = 0xEA60;
        break;
    default:
        var_r0_4 = 0;
        break;
    }
    M2C_FIELD(arg2, M2C_UNK *, 0) = var_r0_4;
    return 1U;
}
