#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80216390;
__declspec(section ".data") extern M2C_UNK lbl_80328460;

extern "C" u32 fn_8018F87C(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    f32 sp20;
    s16 sp1C;
    s16 sp1A;
    s16 sp18;
    s16 sp16;
    s16 sp14;
    u16 sp12;
    s16 sp10;
    s32 spC;
    s32 sp8;
    s16 var_r22;
    s32 temp_r0;
    s32 temp_r20;
    s32 var_r21;
    s32 var_r28;
    u16 temp_r4_2;
    u16 var_r23;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r4;
    u32 temp_r4_3;
    u32 temp_r5;
    u32 temp_r5_2;
    u32 temp_r6;
    u32 temp_r8;
    u32 var_r24;
    u8 temp_r3;
    u8 temp_r5_3;
    u8 *temp_r19;
    void *temp_r26;
    u8 *var_r29;

    temp_r26 = (u8 *)&lbl_80328460 + (arg0 * 0x114);
    M2C_FIELD(temp_r26, u32 *, 0x94) = fn_80194654(arg1, 1U, 0U, 1U, 0U);
    if ((s32) M2C_FIELD(temp_r26, u32 *, 0x94) >= 0) {
        goto block_2;
    }
    fn_8018CEDC((u8 *)&lbl_80216390 + 0x154, (s32) arg1);
    return 0x80000000U;
block_2:
loop_3:
    if (fn_80194BD4(M2C_FIELD(temp_r26, u32 *, 0x94), arg2, 1U) < 0) {
        goto loop_3;
    }
loop_4:
    if (fn_801949DC(M2C_FIELD(temp_r26, u32 *, 0x94), M2C_FIELD(temp_r26, u32 *, 0xA0), 0x20U) < 0) {
        goto loop_4;
    }
    temp_r4 = M2C_FIELD(temp_r26, u32 *, 0xA0);
    M2C_FIELD(temp_r26, s32 *, 0x2C) = (s32) M2C_FIELD(temp_r4, s32 *, 0);
    M2C_FIELD(temp_r26, s32 *, 0x30) = (s32) M2C_FIELD(temp_r4, s32 *, 4);
    M2C_FIELD(temp_r26, s32 *, 0x34) = (s32) M2C_FIELD(temp_r4, s32 *, 8);
    M2C_FIELD(temp_r26, s32 *, 0x38) = (s32) M2C_FIELD(temp_r4, s32 *, 0xC);
    M2C_FIELD(temp_r26, u32 *, 0x3C) = (u32) M2C_FIELD(temp_r4, u32 *, 0x10);
    M2C_FIELD(temp_r26, s32 *, 0x40) = (s32) M2C_FIELD(temp_r4, s32 *, 0x14);
    M2C_FIELD(temp_r26, s32 *, 0x44) = (s32) M2C_FIELD(temp_r4, s32 *, 0x18);
    M2C_FIELD(temp_r26, s32 *, 0x48) = (s32) M2C_FIELD(temp_r4, s32 *, 0x1C);
    temp_r4_2 = (u16) M2C_FIELD(temp_r26, s32 *, 0x30);
    if (temp_r4_2 == 0x66) {
        goto block_7;
    }
    fn_8018CEDC((u8 *)&lbl_80216390 + 0x178, (s32) temp_r4_2);
    return 0x80000000U;
block_7:
    if ((s8) (u8) M2C_FIELD(temp_r26, s32 *, 0x48) != 0) {
        goto block_9;
    }
loop_8:
    if (fn_801949DC(M2C_FIELD(temp_r26, u32 *, 0x94), M2C_FIELD(temp_r26, u32 *, 0xA0), (s8) M2C_FIELD(temp_r26, u8 *, 0x47) * 0x60) < 0) {
        goto loop_8;
    }
block_9:
    var_r29 = temp_r26;
    var_r21 = 0;
    var_r28 = 0;
    goto loop_42;
block_10:
    if ((s8) (u8) M2C_FIELD(temp_r26, s32 *, 0x48) != 0) {
        goto block_16;
    }
    if ((s8) temp_r3 != 1) {
        goto block_13;
    }
    temp_r3_2 = M2C_FIELD(temp_r26, u32 *, 0x9C);
    temp_r6 = M2C_FIELD(temp_r26, u32 *, 0xA4);
    var_r24 = (temp_r6 * 2) + 2;
    var_r23 = (M2C_FIELD(temp_r26, u32 *, 0xAC) * 2) - 1;
    M2C_FIELD(temp_r26, u32 *, 0xC0) = (u32) ((temp_r6 + ((s32) ((temp_r3_2 >> 0x1FU) + temp_r3_2) >> 1)) * 2);
    goto block_21;
block_13:
    if (var_r21 != 0) {
        goto block_15;
    }
    temp_r5 = M2C_FIELD(temp_r26, u32 *, 0xA4);
    var_r24 = (temp_r5 * 2) + 2;
    M2C_FIELD(temp_r26, u32 *, 0xC0) = (u32) ((temp_r5 + ((s32) M2C_FIELD(temp_r26, u32 *, 0x9C) / 4)) * 2);
    var_r23 = (M2C_FIELD(temp_r26, u32 *, 0xA8) * 2) - 1;
    goto block_21;
block_15:
    var_r24 = (M2C_FIELD(temp_r26, u32 *, 0xA8) * 2) + 2;
    var_r23 = (M2C_FIELD(temp_r26, u32 *, 0xAC) * 2) - 1;
    goto block_21;
block_16:
    if ((s8) temp_r3 != 1) {
        goto block_18;
    }
    temp_r3_3 = M2C_FIELD(temp_r26, u32 *, 0x9C);
    temp_r5_2 = M2C_FIELD(temp_r26, u32 *, 0xA4);
    var_r24 = temp_r5_2 >> 1U;
    var_r23 = ((u32) M2C_FIELD(temp_r26, u32 *, 0xAC) >> 1U) - 1;
    M2C_FIELD(temp_r26, u32 *, 0xC0) = (u32) ((u32) (temp_r5_2 + ((s32) ((temp_r3_3 >> 0x1FU) + temp_r3_3) >> 1)) >> 1U);
    goto block_21;
block_18:
    if (var_r21 != 0) {
        goto block_20;
    }
    temp_r4_3 = M2C_FIELD(temp_r26, u32 *, 0xA4);
    var_r24 = temp_r4_3 >> 1U;
    M2C_FIELD(temp_r26, u32 *, 0xC0) = (u32) ((u32) (temp_r4_3 + ((s32) M2C_FIELD(temp_r26, u32 *, 0x9C) / 4)) >> 1U);
    var_r23 = ((u32) M2C_FIELD(temp_r26, u32 *, 0xA8) >> 1U) - 1;
    goto block_21;
block_20:
    var_r24 = (u32) M2C_FIELD(temp_r26, u32 *, 0xA8) >> 1U;
    var_r23 = ((u32) M2C_FIELD(temp_r26, u32 *, 0xAC) >> 1U) - 1;
block_21:
    temp_r20 = OSDisableInterrupts();
    M2C_FIELD(var_r29, u32 *, 0x4C) = fn_80146244(0x1FU, 0U, 0U);
    if ((u32) M2C_FIELD(var_r29, u32 *, 0x4C) == 0) {
        goto block_41;
    }
    M2C_FIELD(temp_r26, s16 *, 0x12) = (s16) (s8) (u8) M2C_FIELD(temp_r26, s32 *, 0x34);
    if (fn_8018A130((s32) M2C_FIELD(temp_r26, s16 *, 0x12), (s32) &sp20) == 0) {
        goto block_24;
    }
    return 0x80000000U;
block_24:
    if ((s32) M2C_FIELD(temp_r26, u8 *, 0x47) != 2) {
        goto block_28;
    }
    if (var_r21 != 0) {
        goto block_27;
    }
    var_r22 = ((s8) M2C_FIELD(temp_r26, u8 *, 0x46) + M2C_FIELD(temp_r26, s32 *, 0xD8)) - 0x40;
    goto block_29;
block_27:
    var_r22 = (s8) M2C_FIELD(temp_r26, u8 *, 0x46) + M2C_FIELD(temp_r26, s32 *, 0xD8) + 0x3F;
    goto block_29;
block_28:
    var_r22 = (s8) M2C_FIELD(temp_r26, u8 *, 0x46) + M2C_FIELD(temp_r26, s32 *, 0xD8);
block_29:
    temp_r5_3 = M2C_FIELD(temp_r26, u8 *, 0x36);
    if ((s8) temp_r5_3 != 1) {
        goto block_31;
    }
    goto block_34;
block_31:
    if ((s8) temp_r5_3 != 2) {
        goto block_33;
    }
    goto block_34;
block_33:
block_34:
    sp8 = 0;
    spC = 1;
    fn_80191B34(M2C_FIELD(var_r29, u32 *, 0x4C), 0U);
    temp_r3_4 = M2C_FIELD(temp_r26, u32 *, 0x3C);
    temp_r19 = (unsigned char *)(M2C_FIELD(temp_r26, u32 *, 0xA0) + var_r28);
    if ((u32) (temp_r3_4 + 0x10000) == 0xFFFF) {
        goto block_39;
    }
    M2C_FIELD(temp_r26, u32 *, 0xC) = temp_r3_4;
    M2C_FIELD(temp_r26, u32 *, 0xEC) = arg2;
    M2C_FIELD(temp_r26, u32 *, 0xC4) = (u32) ((M2C_FIELD(temp_r19, u16 *, 0x14) << 0x10) + M2C_FIELD(temp_r19, u16 *, 0x16));
    if ((s32) M2C_FIELD(temp_r26, u8 *, 0x47) != 2) {
        goto block_37;
    }
    M2C_FIELD(temp_r26, u32 *, 0) = (u32) M2C_FIELD(temp_r26, u32 *, 0xC4);
block_37:
    if ((s32) M2C_FIELD(temp_r26, u8 *, 0x47) != 1) {
        goto block_40;
    }
    M2C_FIELD(temp_r26, u32 *, 0) = (u32) ((u32) M2C_FIELD(temp_r26, u32 *, 0xC4) >> 1U);
    goto block_40;
block_39:
    M2C_FIELD(temp_r26, u32 *, 0xEC) = arg2;
    M2C_FIELD(temp_r26, u32 *, 0xC) = (u32) M2C_FIELD(temp_r26, u32 *, 0x3C);
    M2C_FIELD(temp_r26, u32 *, 0) = (u32) (((u32) M2C_FIELD(temp_r19, u32 *, 4) >> 1U) * (s8) M2C_FIELD(temp_r26, u8 *, 0x47));
block_40:
    M2C_FIELD(temp_r26, s32 *, 0xF8) = 0;
    M2C_FIELD(temp_r26, s32 *, 0x100) = 0;
    M2C_FIELD(temp_r26, s32 *, 0xFC) = 0;
    fn_8018CE8C();
    fn_8018CE8C();
    M2C_FIELD(temp_r26, s32 *, 4) = (s32) M2C_FIELD(temp_r19, s32 *, 8);
    temp_r8 = var_r24 >> 0x10U;
    M2C_FIELD(temp_r26, s16 *, 0x14) = (s16) (s8) M2C_FIELD(temp_r26, u8 *, 0x35);
    M2C_FIELD(temp_r26, s16 *, 0x16) = var_r22;
    M2C_FIELD(temp_r19, s16 *, 0xC) = 1;
    M2C_FIELD(temp_r19, s16 *, 0xE) = 0;
    M2C_FIELD(temp_r19, s16 *, 0x10) = (s16) temp_r8;
    M2C_FIELD(temp_r19, s16 *, 0x12) = (s16) var_r24;
    M2C_FIELD(temp_r19, u16 *, 0x14) = (u16) (var_r23 >> 0x10U);
    M2C_FIELD(temp_r19, u16 *, 0x16) = var_r23;
    M2C_FIELD(temp_r19, s16 *, 0x18) = (s16) temp_r8;
    M2C_FIELD(temp_r19, s16 *, 0x1A) = (s16) var_r24;
    temp_r0 = M2C_FIELD(temp_r19, s32 *, 8);
    sp14 = 0;
    sp16 = 0;
    sp18 = 0;
    sp1A = 0;
    sp10 = (temp_r0 << 0x10) / 2097152000;
    sp12 = (temp_r0 << 0x10) / 32000;
    sp1C = 0;
    fn_80148934((void *) M2C_FIELD(var_r29, u32 *, 0x4C), 1);
    fn_80148980(M2C_FIELD(var_r29, u32 *, 0x4C), (u32) (temp_r19 + 0xC));
    fn_80148814((void *) M2C_FIELD(var_r29, u32 *, 0x4C), 1);
    fn_80148B34(M2C_FIELD(var_r29, u32 *, 0x4C), (u32) &sp10);
    fn_80148A90(M2C_FIELD(var_r29, u32 *, 0x4C), (u32) (temp_r19 + 0x1C));
block_41:
    OSRestoreInterrupts(temp_r20);
    var_r29 += 4;
    var_r28 += 0x60;
    var_r21 += 1;
loop_42:
    temp_r3 = M2C_FIELD(temp_r26, u8 *, 0x47);
    if (var_r21 < (s8) temp_r3) {
        goto block_10;
    }
    if ((s8) (u8) M2C_FIELD(temp_r26, s32 *, 0x48) != 0) {
        goto block_45;
    }
    M2C_FIELD(temp_r26, u32 *, 0xBC) = (u32) ((M2C_FIELD(temp_r26, u32 *, 0xA4) * 2) + 2);
    goto block_46;
block_45:
    M2C_FIELD(temp_r26, u32 *, 0xBC) = (u32) ((u32) M2C_FIELD(temp_r26, u32 *, 0xA4) >> 1U);
block_46:
    return 0U;
}
