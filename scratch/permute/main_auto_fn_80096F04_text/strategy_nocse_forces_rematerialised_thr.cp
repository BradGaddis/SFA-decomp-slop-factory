#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80015AFC(M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_80234500;
__declspec(section ".data") extern M2C_UNK lbl_802CF780;

extern "C" void fn_80096F04(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7) {
    M2C_UNK *var_r4;
    M2C_UNK *var_r5;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r7;
    s32 var_ctr;
    s32 var_r30;
    u8 *var_r7_2;
    s8 var_r7;
    u8 temp_r10;
    u8 temp_r9;
    void *temp_r3;
    s8 var_r6;

    var_r6 = 0;
    var_r5 = &lbl_802CF780;
    var_r30 = 0;
loop_8:
    if (var_r6 < 6) {
        var_r4 = var_r5;
        var_r7 = 0;
loop_6:
        if (var_r7 < 5) {
            if ((s8) M2C_FIELD(arg0 + ((var_r6 * 0x3C) + (var_r7 * 0xC) + 8), M2C_UNK *, 0) == 2) {
                M2C_FIELD(var_r4, s8 *, 0) = var_r7;
                var_r30 += 1;
                var_r5 += 2;
                M2C_FIELD(var_r4, s8 *, 1) = var_r6;
                var_r4 += 2;
                keep the source, add -opt nocse so 0x10 is reloaded per chain {
                    var_r7 = 5;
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
        temp_r10 = *((u8 *)&lbl_802CF780 + temp_r7);
        temp_r9 = M2C_FIELD(((u8 *)&lbl_802CF780 + temp_r7), u8 *, 1);
        var_r7_2 = (u8 *)&lbl_80234500 + (((s8) temp_r10 & 1) * 0xC);
        temp_r3 = (void *) (arg0 + ((s8) temp_r9 * 0x3C) + ((s8) temp_r10 * 0xC));
        M2C_FIELD(temp_r3, s8 *, 9) = 1;
        M2C_FIELD(temp_r3, s8 *, 8) = 3;
        var_ctr = 3;
        do {
            temp_r4 = (s8) temp_r10 + (s8) M2C_FIELD(var_r7_2, u8 *, 0);
            temp_r0 = (s8) temp_r9 + (s8) M2C_FIELD(var_r7_2, u8 *, 1);
            if ((temp_r4 >= 0) && (temp_r4 < 5) && (temp_r0 >= 0) && (temp_r0 < 6)) {
                temp_r3_2 = (temp_r0 * 0x3C) + (temp_r4 * 0xC) + 8;
                if ((s8) M2C_FIELD(arg0 + temp_r3_2, M2C_UNK *, 0) == 1) {
                    M2C_FIELD(arg0 + temp_r3_2, M2C_UNK *, 0) = 2;
                }
            }
            temp_r4_2 = (s8) temp_r10 + (s8) M2C_FIELD(var_r7_2, u8 *, 2);
            temp_r0_2 = (s8) temp_r9 + (s8) M2C_FIELD(var_r7_2, u8 *, 3);
            if ((temp_r4_2 >= 0) && (temp_r4_2 < 5) && (temp_r0_2 >= 0) && (temp_r0_2 < 6)) {
                temp_r3_3 = (temp_r0_2 * 0x3C) + (temp_r4_2 * 0xC) + 8;
                if ((s8) M2C_FIELD(arg0 + temp_r3_3, M2C_UNK *, 0) == 1) {
                    M2C_FIELD(arg0 + temp_r3_3, M2C_UNK *, 0) = 2;
                }
            }
            var_r7_2 = var_r7_2 + 2 + 2;
            var_ctr -= 1;
        } while (var_ctr != 0);
    }
}
