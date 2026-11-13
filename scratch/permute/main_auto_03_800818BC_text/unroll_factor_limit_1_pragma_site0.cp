#pragma ppc_unroll_factor_limit 1
#include "types.h"

u32 fn_800818BC(u32 arg0, u32 arg1) {
    s32 var_ctr;
    s32 var_r7;
    u8 temp_r6;
    s8 var_r8;

    if ((s32) arg1 == 0) {
        return 0U;
    }
    temp_r6 = M2C_FIELD(arg0, u8 *, 0x213);
    var_r7 = 0;
    var_r8 = (s8) temp_r6;
    var_ctr = 4;
loop_3:
    var_r8 += arg1;
    if (var_r8 < 0) {
        var_r8 = 0x10;
    } else if ((var_r8 >= 0x11) != 0) {
        var_r8 = 0;
    }
    if ((s16) M2C_FIELD(arg0 + (((s8) M2C_FIELD(arg0 + (var_r8 + 0x202), M2C_UNK *, 0) * 2) + 0x21A), M2C_UNK *, 0) == 0) {
        var_r8 += arg1;
        var_r7 += 1;
        if (var_r8 < 0) {
            var_r8 = 0x10;
        } else if (var_r8 >= 0x11) {
            var_r8 = 0;
        }
        if ((s16) M2C_FIELD(arg0 + (((s8) M2C_FIELD(arg0 + (var_r8 + 0x202), M2C_UNK *, 0) * 2) + 0x21A), M2C_UNK *, 0) == 0) {
            var_r8 += arg1;
            var_r7 += 1;
            if (var_r8 < 0) {
                var_r8 = 0x10;
            } else if (var_r8 >= 0x11) {
                var_r8 = 0;
            }
            if ((s16) M2C_FIELD(arg0 + (((s8) M2C_FIELD(arg0 + (var_r8 + 0x202), M2C_UNK *, 0) * 2) + 0x21A), M2C_UNK *, 0) == 0) {
                var_r8 += arg1;
                var_r7 += 1;
                if (var_r8 < 0) {
                    var_r8 = 0x10;
                } else if (var_r8 >= 0x11) {
                    var_r8 = 0;
                }
                if ((s16) M2C_FIELD(arg0 + (((s8) M2C_FIELD(arg0 + (var_r8 + 0x202), M2C_UNK *, 0) * 2) + 0x21A), M2C_UNK *, 0) == 0) {
                    var_r7 += 1;
                    var_ctr -= 1;
                    if (var_ctr != 0) {
                        goto loop_3;
                    }
                }
            }
        }
    }
    if (var_r7 < 0x10) {
        M2C_FIELD(arg0, u8 *, 0x213) = (u8) var_r8;
        M2C_FIELD(arg0, u8 *, 0x201) = (u8) M2C_FIELD((u8 *) arg0, u8 *, var_r8 + 0x202);
        return 0U;
    }
    M2C_FIELD(arg0, u8 *, 0x201) = (u8) M2C_FIELD((arg0 + (s8) temp_r6), u8 *, 0x202);
    return -1U;
}
