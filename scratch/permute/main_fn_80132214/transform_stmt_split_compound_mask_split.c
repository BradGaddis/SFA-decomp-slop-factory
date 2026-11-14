#include "types.h"

extern M2C_UNK fn_80131A64(...);
u32 fn_80132214(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s32 var_r0;
    u8 temp_r0_3;
    s32 var_r6_2;
    s32 var_r7;
    s32 var_r7_2;
    u32 var_r30;
    u8 temp_r0;
    u8 temp_r7;
    u8 temp_r0_2;
    s32 var_r6;
    u8 var_r4;

    var_r30 = arg1;
    var_r4 = 0;
    switch ((s32) (u16) arg0) {                     /* irregular */
    case 0:
        temp_r0 = M2C_FIELD(var_r30, M2C_UNK *, 0);
        var_r4 = temp_r0;
        if (temp_r0 != 0) {
            var_r30 += 1;
        }
        break;
    case 1:
        temp_r0_2 = M2C_FIELD(var_r30, M2C_UNK *, 0);
        var_r4 = temp_r0_2;
        if (temp_r0_2 != 0) {
            var_r6 = 1;
            var_r7 = 0;
            var_r30 += 1;
            if ((var_r4 >= 0x81U) && (var_r4 <= 0x9FU)) {
                var_r7 = 1;
            }
            if (var_r7 == 0) {
                var_r7_2 = 0;
                if ((var_r4 >= 0xE0U) && (var_r4 <= 0xFCU)) {
                    var_r7_2 = 1;
                }
                if (var_r7_2 == 0) {
                    var_r6 = 0;
                }
            }
            if (var_r6 != 0) {
                temp_r7 = M2C_FIELD(var_r30, M2C_UNK *, 0);
                var_r0 = 0;
                var_r6_2 = 0;
                if ((temp_r7 >= 0x40U) && (temp_r7 <= 0xFCU)) {
                    var_r6_2 = 1;
                }
                if ((var_r6_2 != 0) && (temp_r7 != 0x7F)) {
                    var_r0 = 1;
                }
                if (var_r0 != 0) {
                    temp_r0_3 = M2C_FIELD(var_r30, M2C_UNK *, 0);
                    var_r30 += 1;
                    var_r4 = ((var_r4 << 8);
                    var_r4 = var_r4 & 0xFFFF00) | temp_r0_3;
                }
            }
        }
        break;
    }
    M2C_FIELD(arg2, M2C_UNK *, 0) = (s32) M2C_ERROR(/* Read from unset register _r8 */);
    M2C_FIELD(arg3, M2C_UNK *, 0) = fn_80131A64(arg0, (u32) var_r4, arg2);
    return var_r30;
}
