#include "types.h"

u64 fn_801DF824();                                  /* extern */

void fn_801D8404(u32 arg0, u32 arg1) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r25;
    s32 temp_r3;
    s32 temp_r4;
    s32 var_r0;
    s32 var_r28;
    s32 var_r3;
    u32 temp_r25_2;
    u32 temp_r26;
    u32 temp_r30;
    u32 var_r27;
    u64 temp_r31;
    u64 temp_ret;
    u64 temp_ret_2;

    temp_r25 = M2C_FIELD(arg0, s32 *, 0x48);
    if (((u32) (temp_r25 - 1) <= 3U) && ((s32) M2C_FIELD(arg0, s32 *, 0x44) != 0)) {
        M2C_FIELD(arg0, s32 *, 0x44) = 0;
        temp_ret = fn_801DF824();
        temp_r30 = (u32) temp_ret;
        temp_r31 = temp_ret;
        if (((u32) (temp_r25 - 2) <= 1U) || (temp_r25 == 4)) {
            fn_801DB1EC(arg0, 2U);
            fn_801D919C(arg0);
        }
        var_r3 = M2C_FIELD(arg0, s32 *, 0x48);
        if ((u32) var_r3 <= 6U) {
            switch (var_r3) {                       /* switch 1 */
            case 0:                                 /* switch 1 */
            case 5:                                 /* switch 1 */
            case 6:                                 /* switch 1 */
                break;
            case 1:                                 /* switch 1 */
                temp_r0 = M2C_FIELD(arg0, s32 *, 0x4C);
                switch (temp_r0) {                  /* switch 2; irregular */
                case 5:                             /* switch 2 */
                    break;
                case 6:                             /* switch 2 */
                    var_r3 = 2;
                    break;
                }
                break;
            case 2:                                 /* switch 1 */
                /* add `extern f32 fn_801D8054(s32);` at file scope if retail shows a bare `bl` with no conversion */
                var_r3 = fn_801D8054(arg0);
                break;
            case 3:                                 /* switch 1 */
                temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x4C);
                var_r28 = var_r3;
                switch (temp_r0_2) {                /* switch 3; irregular */
                case 2:                             /* switch 3 */
                    var_r28 = 2;
                    break;
                case 3:                             /* switch 3 */
                    var_r28 = 3;
                    break;
                case 4:                             /* switch 3 */
                case 6:                             /* switch 3 */
                    if ((s32) M2C_FIELD(arg0, s32 *, 0xA3C) == 0) {
                        var_r0 = 1;
                    } else {
                        temp_r4 = M2C_FIELD(arg0, s32 *, 0xA18);
                        if (temp_r4 == 0) {
                            var_r0 = 1;
                        } else if ((s32) M2C_FIELD(arg0, s32 *, 0xFD8) != 0) {
                            var_r0 = 1;
                        } else if ((s32) M2C_FIELD(arg0, s32 *, 0xFF4) >= (s32) M2C_FIELD(arg0, s32 *, 0xAB8)) {
                            var_r0 = 1;
                        } else {
                            if (((s32) M2C_FIELD(arg0, s32 *, 0xA1C) == 0) && (temp_r4 == 0)) {
                                var_r27 = 1;
                            } else {
                                var_r27 = 0;
                                temp_r25_2 = fn_801DB158(arg0, 6U);
                                temp_r26 = fn_801DB158(arg0, 7U);
                                temp_r3 = fn_801D946C((void *) arg0, 0x19);
                                switch (temp_r3) {  /* switch 4; irregular */
                                case 1:             /* switch 4 */
                                    var_r27 = temp_r26;
                                    break;
                                case 2:             /* switch 4 */
                                    var_r27 = temp_r25_2;
                                    break;
                                case 3:             /* switch 4 */
                                    var_r27 = temp_r25_2 | temp_r26;
                                    break;
                                case 0:             /* switch 4 */
                                    var_r27 = temp_r25_2 & temp_r26;
                                    break;
                                }
                            }
                            if ((s32) var_r27 != 0) {
                                var_r0 = 1;
                            } else {
                                var_r0 = 0;
                            }
                        }
                    }
                    if (var_r0 != 0) {
                        fn_801DB198(arg0, 7U, 6U, 0U, 0U);
                        var_r28 = 4;
                    }
                    break;
                }
                var_r3 = var_r28;
                break;
            case 4:                                 /* switch 1 */
                var_r3 = fn_801D7B0C(arg0);
                break;
            }
        }
        M2C_FIELD(arg0, s32 *, 0x48) = var_r3;
        temp_ret_2 = fn_801DF824();
        fn_801DBD24(arg0 + 0x3578, (s32) (u32) temp_ret_2, (temp_ret_2 - temp_r31) - !M2C_CARRY);
    }
}
