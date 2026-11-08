#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;

void fn_800F5FB0(u32 arg0) {
    s32 temp_r30;
    s32 var_r26;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r3;
    u8 temp_r3_2;
    u8 temp_r3_3;
    u8 *var_r28;

    var_r26 = 0;
    if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 1) || ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) != 0x2D)) {
        temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x400U);
        if (temp_r3 != 0) {
            M2C_FIELD(temp_r3, s32 *, 0x20) = 0;
            M2C_FIELD(temp_r3, s32 *, 0x2C) = 0;
            M2C_FIELD(temp_r3, s32 *, 0x24) = 0;
            M2C_FIELD(temp_r3, s32 *, 0x28) = 0;
            temp_r30 = fn_80104F78();
            var_r28 = (unsigned char *)(fn_80104F68());
            while (var_r26 < temp_r30) {
                switch ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D)) { /* switch 1; irregular */
                case 0:                             /* switch 1 */
                    temp_r3_2 = M2C_FIELD(var_r28, u8 *, 0x17);
                    if (((s8) temp_r3_2 == 0) || ((s8) (temp_r3_2 + 0) == 2)) {
                        temp_r0 = M2C_FIELD(var_r28, u32 *, 0);
                        switch (temp_r0) {          /* switch 2 */
                        case 0:                     /* switch 2 */
                        case 4:                     /* switch 2 */
                            fn_800F6628((s32) temp_r3, var_r26);
                            break;
                        case 1:                     /* switch 2 */
                        case 6:                     /* switch 2 */
                            fn_800F7828((s32) temp_r3, var_r26);
                            break;
                        case 2:                     /* switch 2 */
                        case 8:                     /* switch 2 */
                            fn_801050D8((s32) temp_r3, var_r26);
                            break;
                        case 3:                     /* switch 2 */
                            fn_8010E80C(temp_r3, (u32) var_r26);
                            break;
                        }
                    }
                    break;
                case 1:                             /* switch 1 */
                    temp_r3_3 = M2C_FIELD(var_r28, u8 *, 0x17);
                    if (((s8) temp_r3_3 == 0) || ((s8) (temp_r3_3 + 0) == 1)) {
                        temp_r0_2 = M2C_FIELD(var_r28, u32 *, 0);
                        switch (temp_r0_2) {        /* switch 3 */
                        case 0:                     /* switch 3 */
                        case 5:                     /* switch 3 */
                            fn_800F6628((s32) temp_r3, var_r26);
                            break;
                        case 1:                     /* switch 3 */
                        case 7:                     /* switch 3 */
                            fn_800F7828((s32) temp_r3, var_r26);
                            break;
                        case 2:                     /* switch 3 */
                        case 9:                     /* switch 3 */
                            if ((s32) M2C_FIELD(var_r28, s32 *, 0x58) == 0xD) {
                                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) < 3U) {
                                    fn_801050D8((s32) temp_r3, var_r26);
                                }
                            } else {
                                fn_801050D8((s32) temp_r3, var_r26);
                            }
                            break;
                        }
                    }
                    break;
                }
                var_r28 += 0x80;
                var_r26 += 1;
            }
        }
    }
}
