#include "types.h"

u32 fn_801DD158(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6) {
    s32 temp_r0;
    s32 temp_r3;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_4;
    s32 var_r6;
    s32 i;
    u32 var_r0_3;
    u8 temp_r0_2;
    u8 *var_r3;
    u8 *var_r8;
    u8 *temp_slot;
    u8 key;
    u8 ch;

    var_r6 = 0;
    M2C_FIELD(arg2, M2C_UNK *, 0) = var_r6;
    temp_r0 = M2C_FIELD(arg0, s32 *, 0);
    var_r8 = (u8 *) (M2C_FIELD(arg0, void **, 4));
    if (temp_r0 < 2) {
        if (temp_r0 < -1) {
            var_r6 = 1;
        }
    } else {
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
        key = (u8) arg1;
        i = (s32) var_r3;
        while (i < 0xD) {
            if ((u8) M2C_FIELD(var_r8, u8 *, 0x198) == key) {
                temp_slot = var_r8 + 0x180;
                var_r3 = temp_slot;
                break;
            }
            if ((u8) M2C_FIELD(var_r8, u8 *, 0x1D8) == key) {
                temp_slot = var_r8 + 0x1C0;
                var_r3 = temp_slot;
                break;
            }
            var_r8 += 0x80;
            i++;
        }
    }
    if (var_r3 == NULL) {
        return 0U;
    }
    ch = (u8) arg1;
    if ((ch >= 0xC0U) && (ch <= 0xDFU)) {
        var_r0_3 = 0xC0U;
    } else if ((ch >= 0xE0U) && (ch <= 0xEFU)) {
        var_r0_3 = 0xE0U;
    } else if ((ch == 0xBD) || (ch == 0xBF)) {
        var_r0_3 = 0xBDU;
    } else {
        var_r0_3 = 0U;
    }
    if (var_r0_3 != 0xE0U) {
        var_r0_4 = 0;
    } else {
        temp_r0_2 = M2C_FIELD(var_r3, u8 *, 0x20);
        if (temp_r0_2 > 1U) {
            var_r0_4 = 0;
        } else if (temp_r0_2 == 0) {
            var_r0_4 = 0;
        } else {
            var_r0_4 = 1;
        }
    }
    if (var_r0_4 == 0) {
        return 0U;
    }
    M2C_FIELD(arg2, M2C_UNK *, 0) = (s32) ((M2C_FIELD(var_r3, u8 *, 0x23) >> 4) & 1);
    return 1U;
}
