#include "types.h"

u32 fn_801DD934(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7) {
    s32 temp_r0;
    s32 temp_r3;
    s32 var_ctr;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r7;
    u32 var_r0_3;
    void *var_r7_2;
    u32 b0;
    u8 *var_r9;

    var_r7 = 0;
    M2C_FIELD(arg2, M2C_UNK *, 0) = 0;
    M2C_FIELD(arg3, M2C_UNK *, 0) = 0;
    temp_r0 = M2C_FIELD(arg0, s32 *, 0);
    var_r9 = (unsigned char *) (M2C_FIELD(arg0, void **, 4));
    if ((temp_r0 < 2) != 0) {
        if ((temp_r0 < -1) != 0) {
            goto block_4;
        }
    } else {
block_4:
        var_r7 = 1;
    }
    if (var_r7 == 0) {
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
        var_r7_2 = NULL;
    } else {
        var_r7_2 = NULL;
        for (var_ctr = 0; var_ctr < 0xD; var_ctr++) {
            if ((u8) M2C_FIELD(var_r9, u8 *, 0x198) == (u8) arg1) {
                var_r7_2 = var_r9 + 0x180;
                break;
            }
            if ((u8) M2C_FIELD(var_r9, u8 *, 0x1D8) == (u8) arg1) {
                var_r7_2 = var_r9 + 0x1C0;
                break;
            }
            var_r9 += 0x80;
        }
    }
    if (var_r7_2 == NULL) {
        return 0U;
    }
    if (((u8) arg1 >= 0xC0U) && ((u8) arg1 <= 0xDFU)) {
        var_r0_3 = 0xC0U;
    } else if (((u8) arg1 >= 0xE0U) && ((u8) arg1 <= 0xEFU)) {
        var_r0_3 = 0xE0U;
    } else if (((u8) arg1 == 0xBD) || ((u8) arg1 == 0xBF)) {
        var_r0_3 = 0xBDU;
    } else {
        var_r0_3 = 0U;
    }
    if (var_r0_3 != 0xE0U) {
        return 0U;
    }
    M2C_FIELD(arg2, M2C_UNK *, 0) = (s32) M2C_FIELD(var_r7_2, u8 *, 0x1C);
    M2C_FIELD(arg2, M2C_UNK *, 0) = (s32) ((M2C_FIELD(arg2, M2C_UNK *, 0) << 4) | (((u8) M2C_FIELD(var_r7_2, u8 *, 0x1D) >> 4U) & 0xF & ~0xFFFFFFF0));
    if (M2C_FIELD(arg2, M2C_UNK *, 0)) M2C_FIELD(arg2, M2C_UNK *, 0) = (s32) (M2C_FIELD(arg2, M2C_UNK *, 0) & 0xFFF);
    M2C_FIELD(arg3, M2C_UNK *, 0) = (s32) M2C_FIELD(var_r7_2, u8 *, 0x1D);
    M2C_FIELD(arg3, M2C_UNK *, 0) = (s32) ((M2C_FIELD(var_r7_2, u8 *, 0x1E) & ~0xFFFFFF00) | (M2C_FIELD(arg3, M2C_UNK *, 0) << 8));
    M2C_FIELD(arg3, M2C_UNK *, 0) = (s32) (M2C_FIELD(arg3, M2C_UNK *, 0) & 0xFFF);
    return 1U;
}

int _selftest_fixture_probe(void) { return 7; }
