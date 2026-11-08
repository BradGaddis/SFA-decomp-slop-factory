#include "types.h"

u32 memcpy(s32, s32, M2C_UNK);                      /* extern */
extern void fn_801E0538(M2C_UNK, ...);
__declspec(section ".data") extern M2C_UNK lbl_8021AADC;
__declspec(section ".data") extern M2C_UNK lbl_8021AB04;

u32 fn_801DFDBC(u32 arg0, u32 arg1, u32 arg2) {
    s32 temp_r31;
    s32 temp_r30;
    s32 temp_r29;
    s32 temp_r28;
    u32 sp8;
    u32 p164;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r14;
    s32 temp_r22;
    s32 temp_r23;
    s32 temp_r24;
    s32 temp_r26;
    s32 var_r16;
    s32 var_r16_2;
    s32 var_r17;
    u32 temp_r15;
    u32 temp_r15_2;
    u32 temp_r15_3;
    u32 temp_r18;
    u32 temp_r25;
    u32 temp_r27;
    u32 temp_r3;
    s32 temp_ret;
    u32 var_r17_2;
    void *__restrict temp_r3_2;

    temp_r0 = M2C_FIELD(arg1, s32 *, 0x1C);
    temp_r15 = M2C_FIELD(arg0, u32 *, 0x40);
    temp_r14 = M2C_FIELD(arg1, s32 *, 0x20);
    switch (temp_r0) {                              /* switch 1; irregular */
    case 1:                                         /* switch 1 */
        var_r17 = 1;
        break;
    case 2:                                         /* switch 1 */
        var_r17 = 2;
        break;
    case 3:                                         /* switch 1 */
        var_r17 = 3;
        break;
    default:                                        /* switch 1 */
        var_r17 = 3;
        break;
    }
    temp_r0_2 = M2C_FIELD(arg1, s32 *, 0x10);
    temp_r31 = M2C_FIELD(arg1, s32 *, 0);
    temp_r30 = M2C_FIELD(arg1, s32 *, 4);
    temp_r29 = M2C_FIELD(arg1, s32 *, 8);
    temp_r28 = M2C_FIELD(arg1, s32 *, 0xC);
    switch (temp_r0_2) {                            /* switch 2; irregular */
    case 1:                                         /* switch 2 */
        var_r16 = 1;
        break;
    case 2:                                         /* switch 2 */
        var_r16 = 2;
        break;
    case 3:                                         /* switch 2 */
        var_r16 = 3;
        break;
    case 4:                                         /* switch 2 */
        var_r16 = 4;
        break;
    default:                                        /* switch 2 */
        fn_801E0538((s32) &lbl_8021AADC);
        var_r16 = 1;
        break;
    }
    temp_r27 = M2C_FIELD(arg1, u32 *, 0x34);
    temp_r26 = M2C_FIELD(arg1, s32 *, 0x18);
    temp_r25 = M2C_FIELD(arg1, u32 *, 0x30);
    temp_r22 = M2C_FIELD(arg1, s32 *, 0x2C);
    temp_r24 = M2C_FIELD(arg1, s32 *, 0x24);
    temp_r23 = M2C_FIELD(arg1, s32 *, 0x28);
    temp_ret = fn_801D9CFC(temp_r15, (u32) &sp8);
    if (temp_ret != 0) {
        fn_801E0538((s32) &lbl_8021AB04);
    }
    temp_r15_2 = temp_r26 * 0x3E8;
    temp_r18 = fn_801DF5FC(temp_r27, sp8, temp_r15_2);
    temp_r3 = fn_801DF5FC(temp_r25, sp8, temp_r15_2);
    p164 = arg0 + 0x164;
    M2C_FIELD(arg2, s32 *, 0) = temp_r14;
    M2C_FIELD(arg2, s32 *, 4) = var_r17;
    M2C_FIELD(arg2, s32 *, 8) = temp_r31;
    M2C_FIELD(arg2, s32 *, 0xC) = temp_r30;
    M2C_FIELD(arg2, s32 *, 0x10) = temp_r29;
    M2C_FIELD(arg2, s32 *, 0x14) = temp_r28;
    M2C_FIELD(arg2, s32 *, 0x18) = var_r16;
    M2C_FIELD(arg2, u32 *, 0x1C) = sp8;
    M2C_FIELD(arg2, u32 *, 0x20) = temp_r18;
    M2C_FIELD(arg2, u32 *, 0x24) = temp_r27;
    M2C_FIELD(arg2, s32 *, 0x28) = temp_r26;
    M2C_FIELD(arg2, s32 *, 0x2C) = temp_r22;
    M2C_FIELD(arg2, u32 *, 0x30) = temp_r3;
    M2C_FIELD(arg2, u32 *, 0x34) = temp_r25;
    M2C_FIELD(arg2, s32 *, 0x38) = temp_r24;
    M2C_FIELD(arg2, s32 *, 0x3C) = temp_r23;
    temp_r3_2 = M2C_FIELD(arg1, void **, 0x38);
    temp_r15_3 = M2C_FIELD(arg0, u32 *, 0x17C);
    var_r17_2 = M2C_FIELD(temp_r3_2, u32 *, 0);
    var_r16_2 = M2C_FIELD(temp_r3_2, s32 *, 4);
    if (fn_801E3EE8() != 1) {
        M2C_FIELD(arg2, u32 *, 0x40) = 0U;
        M2C_FIELD(arg2, s32 *, 0x44) = 0;
    } else if (temp_r15_3 == p164) {
        M2C_FIELD(arg2, u32 *, 0x40) = 0U;
        M2C_FIELD(arg2, s32 *, 0x44) = 0;
    } else {
        if ((var_r17_2 != 0U) && (var_r16_2 > 4)) {
            var_r17_2 += 4;
            var_r16_2 -= 4;
        }
        M2C_FIELD(arg2, u32 *, 0x40) = var_r17_2;
        M2C_FIELD(arg2, s32 *, 0x44) = var_r16_2;
    }
    return memcpy(arg2 + 0x50, arg1 + 0x48, 0x38);
}
