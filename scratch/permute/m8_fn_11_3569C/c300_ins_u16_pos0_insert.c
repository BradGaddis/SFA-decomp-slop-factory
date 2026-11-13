#include "types.h"

extern void *lbl_80386450;

void fn_11_3569C(u32 arg0) {
    u16 s0;
    s32 temp_cr0_eq;
    s32 var_ctr;
    s32 var_r5;
    u32 temp_r0;
    u8 *var_r8;
    u8 *var_r7;

    temp_cr0_eq = (void *) lbl_80386450 == NULL;
    if ((temp_cr0_eq == 0) && (var_r7 = lbl_80386450, (temp_cr0_eq == 0))) {
        var_r5 = 0;
loop_3:
        temp_r0 = M2C_FIELD(var_r7, u32 *, 0);
        if (temp_r0 >= 0x10U) {
            if (temp_r0 != arg0) {
                var_r8 = M2C_FIELD(var_r7, void **, 8);
                if (var_r8 != NULL) {
                    var_ctr = 0x40;
                    do {
                        if ((M2C_FIELD(var_r8, s16 *, 0) + (s8) M2C_FIELD(var_r8, u8 *, 0xA)) != 0) {
                            M2C_FIELD(var_r8, u8 *, 6) = (u8) (M2C_FIELD(var_r8, u8 *, 6) | 1);
                        }
                        if ((M2C_FIELD(var_r8, s16 *, 0xC) + (s8) M2C_FIELD(var_r8, u8 *, 0x16)) != 0) {
                            M2C_FIELD(var_r8, u8 *, 0x12) = (u8) (M2C_FIELD(var_r8, u8 *, 0x12) | 1);
                        }
                        if ((M2C_FIELD(var_r8, s16 *, 0x18) + (s8) M2C_FIELD(var_r8, u8 *, 0x22)) != 0) {
                            M2C_FIELD(var_r8, u8 *, 0x1E) = (u8) (M2C_FIELD(var_r8, u8 *, 0x1E) | 1);
                        }
                        if ((M2C_FIELD(var_r8, s16 *, 0x24) + (s8) M2C_FIELD(var_r8, u8 *, 0x2E)) != 0) {
                            M2C_FIELD(var_r8, u8 *, 0x2A) = (u8) (M2C_FIELD(var_r8, u8 *, 0x2A) | 1);
                        }
                        var_r8 += 0x30;
                        var_ctr -= 1;
                    } while (var_ctr != 0);
                }
                goto block_16;
            }
        } else {
block_16:
            var_r5 += 1;
            var_r7 += 0x18;
            if (var_r5 >= 8) {
                return;
            }
            goto loop_3;
        }
    }
}
