#include "types.h"

u32 fn_801DD778(u8 * __restrict arg0, u8 arg1, s32 * __restrict arg2) {
    u8 *self = arg0;
    s32 temp_r0;
    s32 temp_r3;
    s32 var_ctr;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_4;
    s32 var_r6;
    u32 var_r0_3;
    u8 temp_r0_2;
    u8 id;
    u8 *var_r3;
    u8 *var_r8;
    u8 *var_r7;

    *arg2 = var_r6 = 0;
    temp_r0 = *(s32 *)(self + 0);
    var_r8 = *(u8 **)(self + 4);
    if ((temp_r0 < 2) != 0) {
        if ((temp_r0 < -1) != 0) {
            var_r6 = 1;
        }
    } else {
        var_r6 = 1;
    }
    if (var_r6 == 0) {
        var_r0 = 0;
    } else {
        temp_r3 = *(s32 *)(self + 0xC);
        var_r0_2 = 0;
        if ((temp_r3 == 0x6B) || (temp_r3 >= 0x6E)) {
            var_r0_2 = 1;
        }
        if (!var_r0_2) {
            var_r0 = 0;
        } else {
            var_r0 = 1;
        }
    }
    if (var_r0 == 0) {
        var_r3 = NULL;
    } else {
        var_r3 = NULL;
        for (var_ctr = 0; var_ctr < 0xD; var_ctr++) {
            var_r7 = var_r8 + 0x180;
            if (*(u8 *)(var_r7 + 0x18) == arg1) {
                var_r3 = var_r7;
                break;
            }
            var_r7 = var_r8 + 0x1C0;
            if (*(u8 *)(var_r7 + 0x18) == arg1) {
                var_r3 = var_r7;
                break;
            }
            var_r8 += 0x80;
        }
    }
    if (var_r3 == NULL) {
        return 0U;
    }
    id = arg1;
    if ((id >= 0xC0U) && (id <= 0xDFU)) {
        var_r0_3 = 0xC0U;
    } else if ((id >= 0xE0U) && (id <= 0xEFU)) {
        var_r0_3 = 0xE0U;
    } else if ((id == 0xBDU) || (id == 0xBFU)) {
        var_r0_3 = 0xBDU;
    } else {
        var_r0_3 = 0U;
    }
    if (var_r0_3 != 0xE0U) {
        return 0U;
    }
    temp_r0_2 = *(u8 *)(var_r3 + 0x1F);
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
    *arg2 = var_r0_4;
    return 1U;
}
