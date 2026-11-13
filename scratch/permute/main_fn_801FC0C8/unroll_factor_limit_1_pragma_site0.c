#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80298858;
__declspec(section ".data") extern M2C_UNK lbl_80298A58;

u32 fn_801FC0C8(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6) {
    s32 temp_r27;
    s32 var_r23;
    s32 var_r31;
    s32 var_r4_2;
    u32 temp_r22;
    u32 var_r0;
    u32 var_r25;
    u32 var_r26;
    u32 var_r27;
    u32 var_r29;
    u32 var_r4;
    u8 temp_r3;
    u8 var_r3;
    u8 var_r3_2;

    var_r4 = arg1;
    *((s32 *) &var_r29) = arg0;
    temp_r22 = var_r4;
    var_r25 = 1;
    var_r31 = 0;
    var_r23 = 0;
    var_r27 = 0;
    var_r26 = 0;
    M2C_FIELD(arg6, M2C_UNK *, 0) = 0;
    M2C_FIELD(arg5, M2C_UNK *, 0) = 0;
    if ((var_r29 < 0) || ((s32) var_r29 == 1) || ((s32) var_r29 > 0x24) || ((s32) temp_r22 < 1)) {
        var_r25 = 0x40;
    } else {
        var_r31 = 1;
        var_r4 = ((u32 (*)(u32, M2C_UNK, M2C_UNK)) arg2)(arg3, 0, 0);
    }
    if ((s32) var_r29 != 0) {
        var_r26 = -1U / var_r29;
    }
loop_54:
    if ((var_r31 <= (s32) temp_r22) && ((s32) var_r4 != -1) && !(var_r25 & 0x60)) {
        switch (var_r25) {
        case 1:
            if (*((u8 *)&lbl_80298858 + (u8) var_r4) & 6) {
                var_r4 = ((u32 (*)(u32, M2C_UNK, M2C_UNK)) arg2)(arg3, 0, 0);
                var_r23 += 1;
            } else {
                if ((s32) var_r4 == 0x2B) {
                    var_r31 += 1;
                    var_r4 = ((u32 (*)(u32, M2C_UNK, M2C_UNK)) arg2)(arg3, 0, 0);
                } else if ((s32) var_r4 == 0x2D) {
                    var_r31 += 1;
                    var_r4 = ((u32 (*)(u32, M2C_UNK, M2C_UNK)) arg2)(arg3, 0, 0);
                    M2C_FIELD(arg5, M2C_UNK *, 0) = 1;
                }
                var_r25 = 2;
            }
            break;
        case 2:
            if ((((s32) var_r29 == 0) || ((s32) var_r29 == 0x10)) && ((s32) var_r4 == 0x30)) {
                var_r25 = 4;
                var_r31 += 1;
                var_r4 = ((u32 (*)(u32, M2C_UNK, M2C_UNK)) arg2)(arg3, 0, 0);
            } else {
                var_r25 = 8;
            }
            break;
        case 4:
            if (((s32) var_r4 == 0x58) || ((s32) var_r4 == 0x78)) {
                var_r29 = 0x10;
                var_r25 = 8;
                var_r31 += 1;
                var_r4 = ((u32 (*)(u32, M2C_UNK, M2C_UNK)) arg2)(arg3, 0, 0);
            } else {
                if ((s32) var_r29 == 0) {
                    var_r29 = 8;
                }
                var_r25 = 0x10;
            }
            break;
        case 8:
        case 16:
            if ((s32) !var_r29) {
                var_r29 = 0xA;
            }
            if (var_r26 == 0) {
                var_r26 = -1U / var_r29;
            }
            temp_r3 = *((u8 *)&lbl_80298858 + (u8) var_r4);
            if (temp_r3 & 0x10) {
                var_r4_2 = var_r4 - 0x30;
                if (var_r4_2 >= (s32) var_r29) {
                    var_r0 = 0x40;
                    if ((s32) var_r25 == 0x10) {
                        var_r0 = 0x20;
                    }
                    var_r25 = var_r0;
                    var_r4 = var_r4_2 + 0x30;
                } else {
                    goto block_49;
                }
            } else if (temp_r3 & 0xC0) {
                if ((s32) var_r4 == -1) {
                    var_r3 = -1U;
                } else {
                    var_r3 = *((u8 *)&lbl_80298A58 + (u8) var_r4);
                }
                if ((s32) (var_r3 - 0x37) >= (s32) var_r29) {
                    goto block_42;
                }
                if ((s32) var_r4 == -1) {
                    var_r3_2 = -1U;
                } else {
                    var_r3_2 = *((u8 *)&lbl_80298A58 + (u8) var_r4);
                }
                var_r4_2 = var_r3_2 - 0x37;
block_49:
                if (var_r27 > var_r26) {
                    M2C_FIELD(arg6, M2C_UNK *, 0) = 1;
                }
                temp_r27 = var_r27 * var_r29;
                if ((u32) var_r4_2 > (u32) (-1 - temp_r27)) {
                    M2C_FIELD(arg6, M2C_UNK *, 0) = 1;
                }
                var_r27 = temp_r27 + var_r4_2;
                var_r25 = 0x10;
                var_r31 += 1;
                var_r4 = ((u32 (*)(u32, M2C_UNK, M2C_UNK)) arg2)(arg3, 0, 0);
            } else {
block_42:
                if ((s32) var_r25 == 0x10) {
                    var_r25 = 0x20;
                } else {
                    var_r25 = 0x40;
                }
            }
            break;
        }
        goto loop_54;
    }
    if (!(var_r25 & 0x34)) {
        var_r27 = 0;
        M2C_FIELD(arg4, M2C_UNK *, 0) = 0;
    } else {
        M2C_FIELD(arg4, M2C_UNK *, 0) = (s32) ((var_r31 + var_r23) - 1);
    }
    ((M2C_UNK (*)(u32, M2C_UNK)) arg2)(arg3, 1);
    return var_r27;
}
