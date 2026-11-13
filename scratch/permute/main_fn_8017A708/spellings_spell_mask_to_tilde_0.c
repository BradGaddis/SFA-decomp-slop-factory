#include "types.h"

extern void *lbl_80386AA4;

u32 fn_8017A708(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s32 spC;
    s32 sp8;
    s32 var_r0;
    s32 var_r3_2;
    u32 temp_r0;
    u32 var_r29;
    u32 var_r30;
    u32 var_r3;
    u8 *temp_r25;
    void *temp_r3;

    u32 saved_reg_r30;
    var_r30 = saved_reg_r30;
    var_r29 = -1U;
    temp_r25 = lbl_80386AA4;
    if (arg0 >= -0x10U) {
        var_r3 = fn_8017C434(M2C_FIELD(temp_r25, s32 *, 0x10) + 0x90);
    } else {
        var_r3 = fn_8017C434(M2C_FIELD(temp_r25, s32 *, 8) + 0x90);
    }
    if (var_r3 == 0) {
        var_r3 = (u32) (temp_r25 + 0x14);
    }
    if (M2C_FIELD(M2C_FIELD(var_r3, M2C_UNK *, 0), u32 (**)(), 0x24)() == 0U) {
        return 0U;
    }
    if (arg1 >= 0x10000000U) {
        var_r30 = arg1 + 0xF0000000;
    } else {
        temp_r0 = arg1 & ~0x10000;
        switch (temp_r0) {                          /* switch 1 */
        case 1:                                     /* switch 1 */
            var_r30 = 4;
            break;
        case 2:                                     /* switch 1 */
            var_r30 = 5;
            break;
        case 3:                                     /* switch 1 */
            var_r30 = 6;
            break;
        case 4:                                     /* switch 1 */
            var_r30 = 0xE;
            break;
        case 5:                                     /* switch 1 */
            var_r30 = 8;
            break;
        case 6:                                     /* switch 1 */
            var_r30 = 9;
            break;
        case 7:                                     /* switch 1 */
            var_r30 = 0xA;
            break;
        case 10:                                    /* switch 1 */
            var_r30 = 1;
            break;
        case 11:                                    /* switch 1 */
            var_r30 = 3;
            break;
        case 12:                                    /* switch 1 */
            var_r30 = 0xE;
            var_r29 = 1;
            break;
        }
    }
    if (var_r30 == 9) {
        var_r0 = 0x200;
    } else if (var_r30 == 8) {
        var_r0 = 0x20;
    } else {
        var_r0 = 0x8000 & ((s32) ~((var_r30 - 0xA) | (0xA - var_r30)) >> 0x1F);
    }
    switch (var_r30) {                              /* switch 2 */
    case 3:                                         /* switch 2 */
    case 4:                                         /* switch 2 */
    case 5:                                         /* switch 2 */
        var_r3_2 = (((u32) (arg2 + 3) >> 2U) * ((u32) (arg3 + 3) >> 2U)) << 5;
        break;
    case 6:                                         /* switch 2 */
        var_r3_2 = (((u32) (arg2 + 3) >> 2U) * ((u32) (arg3 + 3) >> 2U)) << 6;
        break;
    case 14:                                        /* switch 2 */
        var_r3_2 = (((u32) (arg2 + 7) >> 3U) * ((u32) (arg3 + 7) >> 3U)) << 5;
        break;
    case 0:                                         /* switch 2 */
    case 8:                                         /* switch 2 */
        var_r3_2 = (((u32) (arg2 + 7) >> 3U) * ((u32) (arg3 + 7) >> 3U)) << 5;
        break;
    case 1:                                         /* switch 2 */
    case 2:                                         /* switch 2 */
    case 9:                                         /* switch 2 */
        var_r3_2 = (((u32) (arg2 + 7) >> 3U) * ((u32) (arg3 + 3) >> 2U)) << 5;
        break;
    case 10:                                        /* switch 2 */
        var_r3_2 = (((u32) (arg2 + 3) >> 2U) * ((u32) (arg3 + 3) >> 2U)) << 5;
        break;
    default:                                        /* switch 2 */
        var_r3_2 = -1;
        break;
    }
    sp8 = var_r3_2;
    spC = var_r0;
    temp_r3 = (void *) (fn_8017D7F8((u32) lbl_80386AA4, arg0, var_r30, var_r29, arg2, arg3, 0U, 0U));
    M2C_FIELD(temp_r3, u32 *, 8) = arg1;
    if ((u32) (var_r29 + 0x10000) != 0xFFFF) {
        M2C_FIELD(temp_r3, u32 *, 0x30) = var_r29;
    }
    M2C_FIELD(temp_r3, s16 *, 0x22) = (s16) ((arg1 >> 0x10U) & 1);
    return 1U;
}
