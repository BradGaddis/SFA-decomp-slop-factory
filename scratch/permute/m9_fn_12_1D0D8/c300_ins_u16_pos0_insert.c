#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_12_bss_44;
__declspec(section ".data") extern M2C_UNK lbl_12_data_BE8;

void fn_12_1D0D8(s32 arg0) {
    u16 s0;
    M2C_UNK *var_r4;
    M2C_UNK *var_r5;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r7;
    s32 var_ctr;
    s32 var_r30;
    s8 var_r6;
    s8 var_r7;
    u8 temp_r8;
    u8 temp_r9;
    void *temp_r5;
    u8 *var_r5_2;

    var_r6 = 0;
    var_r5 = &lbl_12_bss_44;
    var_r30 = 0;
loop_8:
    if (var_r6 < 6) {
        var_r4 = var_r5;
        var_r7 = 0;
loop_6:
        if (var_r7 < 7) {
            if ((s8) M2C_FIELD(arg0 + ((var_r6 * 0x70) + (var_r7 * 0x10) + 8), M2C_UNK *, 0) == 2) {
                M2C_FIELD(var_r4, s8 *, 0) = var_r7;
                var_r30 += 1;
                var_r5 += 2;
                M2C_FIELD(var_r4, s8 *, 1) = var_r6;
                var_r4 += 2;
                if (var_r30 >= 0x10) {
                    var_r7 = 7;
                    var_r6 = 6;
                }
            }
            var_r7 += 1;
            goto loop_6;
        }
        var_r6 += 1;
        goto loop_8;
    }
    if (var_r30 > 0) {
        temp_r7 = ((s32) (var_r30 * fn_80015AFC(2)) >> 8) * 2;
        temp_r9 = *((u8 *)&lbl_12_bss_44 + temp_r7);
        temp_r8 = M2C_FIELD(((u8 *)&lbl_12_bss_44 + temp_r7), u8 *, 1);
        temp_r5 = (void *) (arg0 + ((s8) temp_r8 * 0x70) + ((s8) temp_r9 * 0x10));
        M2C_FIELD(temp_r5, s8 *, 9) = 1;
        M2C_FIELD(temp_r5, s8 *, 8) = 3;
        var_r5_2 = (u8 *)&lbl_12_data_BE8 + (((s8) temp_r9 & 1) * 0xC);
        var_ctr = 3;
        do {
            temp_r4 = (s8) temp_r9 + (s8) M2C_FIELD(var_r5_2, u8 *, 0);
            temp_r0 = (s8) temp_r8 + (s8) M2C_FIELD(var_r5_2, u8 *, 1);
            if ((temp_r4 >= 0) && (temp_r4 < 7) && (temp_r0 >= 0) && (temp_r0 < 6)) {
                temp_r3 = (temp_r0 * 0x70) + (temp_r4 * 0x10) + 8;
                if ((s8) M2C_FIELD(temp_r3 + arg0, M2C_UNK *, 0) == 1) {
                    M2C_FIELD(arg0 + temp_r3, M2C_UNK *, 0) = 2;
                }
            }
            temp_r4_2 = (s8) temp_r9 + (s8) M2C_FIELD(var_r5_2, u8 *, 2);
            temp_r0_2 = (s8) temp_r8 + (s8) M2C_FIELD(var_r5_2, u8 *, 3);
            if ((temp_r4_2 >= 0) && (temp_r4_2 < 7) && (temp_r0_2 >= 0) && (temp_r0_2 < 6)) {
                temp_r3_2 = (temp_r0_2 * 0x70) + (temp_r4_2 * 0x10) + 8;
                if ((s8) M2C_FIELD(arg0 + temp_r3_2, M2C_UNK *, 0) == 1) {
                    M2C_FIELD(arg0 + temp_r3_2, M2C_UNK *, 0) = 2;
                }
            }
            var_r5_2 = var_r5_2 + 2 + 2;
            var_ctr -= 1;
        } while (var_ctr != 0);
    }
}
