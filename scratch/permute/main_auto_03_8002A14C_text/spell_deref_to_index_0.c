#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;

void fn_8002A14C(void *arg0) {
    s32 var_r5;
    u16 *var_r4;
    u16 temp_r3;
    u32 temp_r0;
    u32 var_ctr_2;
    u32 var_ctr_3;
    u32 var_r3;
    u8 temp_r6;
    u8 var_ctr;
    void *temp_r8;

    temp_r3 = M2C_FIELD(arg0, u16 *, 0xFE);
    if ((u32) M2C_FIELD(&lbl_802A2B60, u32 *, 0x18C) != 0U) {
        temp_r8 = (void *) (M2C_FIELD(&lbl_802A2B60, u32 *, 0x18C) + temp_r3);
        temp_r6 = M2C_FIELD(temp_r8, u8 *, 0x38);
        if ((s32) temp_r6 != 0) {
            var_r5 = 0;
            var_r4 = (unsigned short *) (M2C_FIELD(&lbl_802A2B60, u32 *, 0x18C) + ((temp_r3 * 0x14) + 0x3E));
            var_ctr = temp_r6;
            if ((s32) temp_r6 > 0) {
loop_3:
                if ((u16) var_r4[0] != (u16) M2C_FIELD(arg0, u16 *, 0x102)) {
                    var_r4 += 2;
                    var_r5 += 1;
                    var_ctr -= 1;
                    if (var_ctr != 0) {
                        goto loop_3;
                    }
                }
            }
            var_r3 = temp_r6 - var_r5;
            if (var_r5 < (s32) temp_r6) {
                temp_r0 = var_r3 >> 3U;
                var_ctr_2 = temp_r0;
                if (temp_r0 != 0) {
                    do {
                        M2C_FIELD(var_r4, u16 *, 0) = M2C_FIELD(var_r4, u16 *, 2);
                        M2C_FIELD(var_r4, u16 *, 2) = (u16) M2C_FIELD(var_r4, u16 *, 4);
                        M2C_FIELD(var_r4, u16 *, 4) = (u16) M2C_FIELD(var_r4, u16 *, 6);
                        M2C_FIELD(var_r4, u16 *, 6) = (u16) M2C_FIELD(var_r4, u16 *, 8);
                        M2C_FIELD(var_r4, u16 *, 8) = (u16) M2C_FIELD(var_r4, u16 *, 0xA);
                        M2C_FIELD(var_r4, u16 *, 0xA) = (u16) M2C_FIELD(var_r4, u16 *, 0xC);
                        M2C_FIELD(var_r4, u16 *, 0xC) = (u16) M2C_FIELD(var_r4, u16 *, 0xE);
                        M2C_FIELD(var_r4, u16 *, 0xE) = (u16) M2C_FIELD(var_r4, u16 *, 0x10);
                        var_r4 += 0x10;
                        var_ctr_2 -= 1;
                    } while (var_ctr_2 != 0);
                    var_r3 &= 7;
                    if (var_r3 != 0) {
                        goto block_9;
                    }
                } else {
block_9:
                    var_ctr_3 = var_r3;
                    do {
                        M2C_FIELD(var_r4, u16 *, 0) = M2C_FIELD(var_r4, u16 *, 2);
                        var_r4 += 2;
                        var_ctr_3 -= 1;
                    } while (var_ctr_3 != 0);
                }
            }
            M2C_FIELD(temp_r8, u8 *, 0x38) = (u8) (M2C_FIELD(temp_r8, u8 *, 0x38) - 1);
        }
    }
}
