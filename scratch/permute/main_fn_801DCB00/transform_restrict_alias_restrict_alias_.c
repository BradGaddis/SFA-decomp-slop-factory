#include "types.h"

s32 fn_801DCB00(void * __restrict arg0, u8 arg1, s32 * __restrict arg2) {
    void *self = arg0;
    s32 temp_r0;
    s32 temp_r6;
    s32 var_ctr;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r0_5;
    u32 var_r0_4;
    u8 temp_r0_2;
    void *var_r6;
    u8 *var_r9;

    *arg2 = -1;
    temp_r0 = M2C_FIELD(self, s32 *, 0);
    var_r9 = M2C_FIELD(self, void **, 4);
    var_r0 = 0;
    if (temp_r0 < -1) {
        var_r0 = 1;
    } else if (temp_r0 >= 2) {
        var_r0 = 1;
    }
    if (var_r0 == 0) {
        var_r0_2 = 0;
    } else {
        temp_r6 = M2C_FIELD(self, s32 *, 0xC);
        var_r0_3 = 0;
        if ((temp_r6 == 0x6B) || (temp_r6 >= 0x6E)) {
            var_r0_3 = 1;
        }
        if (var_r0_3 == 0) {
            var_r0_2 = 0;
        } else {
            var_r0_2 = 1;
        }
    }
    if (var_r0_2 == 0) {
        var_r6 = NULL;
    } else {
        var_r6 = NULL;
        for (var_ctr = 0; var_ctr < 0xD; var_ctr++) {
            u8 *q = var_r9 + 0x180;
            if (var_r9[0x198] == arg1) {
                var_r6 = q;
                break;
            }
            q = var_r9 + 0x1C0;
            if (var_r9[0x1D8] == arg1) {
                var_r6 = q;
                break;
            }
            var_r9 += 0x80;
        }
    }
    if (var_r6 == NULL) {
        return 0;
    }
    if ((arg1 >= 0xC0U) && (arg1 <= 0xDFU)) {
        var_r0_4 = 0xC0U;
    } else if ((arg1 >= 0xE0U) && (arg1 <= 0xEFU)) {
        var_r0_4 = 0xE0U;
    } else if ((arg1 == 0xBD) || (arg1 == 0xBF)) {
        var_r0_4 = 0xBDU;
    } else {
        var_r0_4 = 0U;
    }
    if (var_r0_4 != 0xE0U) {
        var_r0_5 = 0;
    } else {
        temp_r0_2 = M2C_FIELD(var_r6, u8 *, 0x20);
        if (temp_r0_2 > 1U) {
            var_r0_5 = 0;
        } else if (temp_r0_2 == 0) {
            var_r0_5 = 0;
        } else {
            var_r0_5 = 1;
        }
    }
    if (var_r0_5 == 0) {
        return 0;
    }
    if ((s32) M2C_FIELD(self, s32 *, 0xC) < 0xD2) {
        return 0;
    }
    *arg2 = (s32) M2C_FIELD(var_r6, u8 *, 0x27);
    return 1;
}
