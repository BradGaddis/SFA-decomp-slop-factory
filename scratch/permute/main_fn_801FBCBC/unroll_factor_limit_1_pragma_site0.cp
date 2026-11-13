#pragma ppc_unroll_factor_limit 1
#include "types.h"



extern "C" M2C_UNK __div2u(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

__declspec(section ".data") extern M2C_UNK lbl_80298858;
__declspec(section ".data") extern M2C_UNK lbl_80298A58;

extern "C" u32 fn_801FBCBC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6) {
    s32 temp_r0;
    s32 var_r19;
    s32 var_r20;
    s32 var_r20_2;
    s32 var_r23;
    s32 var_r26;
    s32 var_r29;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 var_r0;
    u32 var_r24;
    u32 var_r25;
    u32 var_r30;
    u32 var_r31;
    u8 temp_r3;
    u8 var_r3;
    u8 var_r3_2;

    u32 saved_reg_r21;
    u32 saved_reg_r20;
    var_r20 = saved_reg_r20;
    var_r31 = arg0;
    var_r30 = 1;
    var_r29 = 0;
    var_r19 = 0;
    var_r26 = 0;
    var_r23 = 0;
    var_r24 = 0;
    var_r25 = 0;
    M2C_FIELD(arg6, M2C_UNK *, 0) = 0;
    M2C_FIELD(arg5, M2C_UNK *, 0) = 0;
    if ((var_r31 < 0) || ((s32) var_r31 == 1) || ((s32) var_r31 > 0x24) || ((s32) arg1 < 1)) {
        var_r30 = 0x40;
    } else {
        var_r29 = 1;
        var_r20 = ((s32 (*)(u32, M2C_UNK, M2C_UNK)) arg2)(arg3, 0, 0);
    }
    if ((s32) var_r31 != 0) {
        temp_ret = __div2u(-1U, -1U, (u32) ((s32) var_r31 >> 0x1F), var_r31, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        var_r24 = (u32) (u64) temp_ret;
        var_r25 = temp_ret;
    }
loop_54:
    if ((var_r29 <= (s32) arg1) && (var_r20 != -1) && !(var_r30 & 0x60)) {
        switch (var_r30) {
        case 1:
            if (*((u8 *)&lbl_80298858 + (u8) var_r20) & 6) {
                var_r20 = ((s32 (*)(u32, M2C_UNK, M2C_UNK)) arg2)(arg3, 0, 0);
                var_r19 += 1;
            } else {
                if (var_r20 == 0x2B) {
                    var_r29 += 1;
                    var_r20 = ((s32 (*)(u32, M2C_UNK, M2C_UNK)) arg2)(arg3, 0, 0);
                } else if (var_r20 == 0x2D) {
                    var_r29 += 1;
                    var_r20 = ((s32 (*)(u32, M2C_UNK, M2C_UNK)) arg2)(arg3, 0, 0);
                    M2C_FIELD(arg5, M2C_UNK *, 0) = 1;
                }
                var_r30 = 2;
            }
            break;
        case 2:
            if ((((s32) var_r31 == 0) || ((s32) var_r31 == 0x10)) && (var_r20 == 0x30)) {
                var_r30 = 4;
                var_r29 += 1;
                var_r20 = ((s32 (*)(u32, M2C_UNK, M2C_UNK)) arg2)(arg3, 0, 0);
            } else {
                var_r30 = 8;
            }
            break;
        case 4:
            if ((var_r20 == 0x58) || (var_r20 == 0x78)) {
                var_r31 = 0x10;
                var_r30 = 8;
                var_r29 += 1;
                var_r20 = ((s32 (*)(u32, M2C_UNK, M2C_UNK)) arg2)(arg3, 0, 0);
            } else {
                if ((s32) var_r31 == 0) {
                    var_r31 = 8;
                }
                var_r30 = 0x10;
            }
            break;
        case 8:
        case 16:
            if ((s32) var_r31 == 0) {
                var_r31 = 0xA;
            }
            if (((var_r24 ^ 0) | (var_r25 ^ (0 >> 0x1F))) == 0) {
  var_r24 = (u32) (u64) temp_ret_2;
   temp_ret_2 = __div2u(-1U, -1U, (u32) ((s32) var_r31 >> 0x1F), var_r31, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                var_r25 = temp_ret_2;
            }
            temp_r3 = *((u8 *)&lbl_80298858 + (u8) var_r20);
            if (temp_r3 & 0x10) {
                var_r20_2 = var_r20 - 0x30;
                if (var_r20_2 >= (s32) var_r31) {
                    var_r0 = 0x40;
                    if ((s32) var_r30 == 0x10) {
                        var_r0 = 0x20;
                    }
                    var_r30 = var_r0;
                    var_r20 = var_r20_2 + 0x30;
                } else {
                    goto block_49;
                }
            } else if (temp_r3 & 0xC0) {
                if (var_r20 == -1) {
                    var_r3 = -1U;
                } else {
                    var_r3 = *((u8 *)&lbl_80298A58 + (u8) var_r20);
                }
                if ((s32) (var_r3 - 0x37) >= (s32) var_r31) {
                    goto block_42;
                }
                if (var_r20 == -1) {
                    var_r3_2 = -1U;
                } else {
                    var_r3_2 = *((u8 *)&lbl_80298A58 + (u8) var_r20);
                }
                var_r20_2 = var_r3_2 - 0x37;
block_49:
                if (-((saved_reg_r21 - saved_reg_r21) - !M2C_CARRY) != 0) {
                    M2C_FIELD(arg6, M2C_UNK *, 0) = 1;
                }
                if (-((saved_reg_r21 - saved_reg_r21) - !M2C_CARRY) != 0) {
                    M2C_FIELD(arg6, M2C_UNK *, 0) = 1;
                }
                temp_r0 = MULTU_HI(var_r26, var_r31) + (var_r23 * var_r31) + (var_r26 * ((s32) var_r31 >> 0x1F)) + (var_r20_2 >> 0x1F) + M2C_CARRY;
                var_r26 = (var_r26 * var_r31) + var_r20_2;
                var_r30 = 0x10;
                var_r23 = temp_r0;
                var_r29 += 1;
                var_r20 = ((s32 (*)(u32, M2C_UNK, M2C_UNK)) arg2)(arg3, 0, 0);
            } else {
block_42:
                if ((s32) var_r30 == 0x10) {
                    var_r30 = 0x20;
                } else {
                    var_r30 = 0x40;
                }
            }
            break;
        }
        goto loop_54;
    }
    if (!(var_r30 & 0x34)) {
        M2C_FIELD(arg4, M2C_UNK *, 0) = 0;
        var_r23 = 0 >> 0x1F;
    } else {
        M2C_FIELD(arg4, M2C_UNK *, 0) = (s32) ((var_r29 + var_r19) - 1);
    }
    ((M2C_UNK (*)(u32, s32, M2C_UNK)) arg2)(arg3, var_r20, 1);
    return (u32) var_r23;
}
