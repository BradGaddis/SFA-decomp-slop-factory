#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021CB40;
__declspec(section ".data") extern M2C_UNK lbl_80298858;

u32 fn_801FA020(u32 arg0, u32 arg1, u32 arg2) {
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;                                       /* compiler-managed */
    s32 sp10;
    s32 spC;
    s32 sp8;                                        /* compiler-managed */
    s32 *var_r5_2;
    s32 *var_r6;
    s32 temp_r5_4;
    s32 temp_r5_5;
    s32 temp_r9;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_r11;
    s32 var_r7;
    s8 var_r10;
    s8 var_r5;
    u8 temp_r0;
    u8 temp_r0_10;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r0_5;
    u8 temp_r0_6;
    u8 temp_r0_7;
    u8 temp_r0_8;
    u8 temp_r0_9;
    u8 temp_r10;
    u8 temp_r10_2;
    u8 temp_r10_3;
    u8 temp_r10_4;
    u8 temp_r10_5;
    u8 temp_r12;
    u8 temp_r5;
    u8 temp_r5_2;
    u8 temp_r5_3;
    u8 *var_r3;

    var_r3 = arg0 + 1;
    var_r5 = (s8) M2C_FIELD(arg0, u8 *, 1);
    sp8 = M2C_FIELD(&lbl_8021CB40, s32 *, 0);
    spC = M2C_FIELD(&lbl_8021CB40, s32 *, 4);
    sp10 = M2C_FIELD(&lbl_8021CB40, s32 *, 8);
    sp14 = M2C_FIELD(&lbl_8021CB40, s32 *, 0xC);
    sp18 = M2C_FIELD(&lbl_8021CB40, s32 *, 0x10);
    sp1C = M2C_FIELD(&lbl_8021CB40, s32 *, 0x14);
    sp20 = M2C_FIELD(&lbl_8021CB40, s32 *, 0x18);
    sp24 = M2C_FIELD(&lbl_8021CB40, s32 *, 0x1C);
    sp28 = M2C_FIELD(&lbl_8021CB40, s32 *, 0x20);
    sp2C = M2C_FIELD(&lbl_8021CB40, s32 *, 0x24);
    if (var_r5 == 0x25) {
        unkspB = var_r5;
        M2C_FIELD(arg1, s32 *, 0) = sp8;
        M2C_FIELD(arg1, s32 *, 4) = (s32) M2C_FIELD(&lbl_8021CB40, s32 *, 4);
        M2C_FIELD(arg1, s32 *, 8) = (s32) M2C_FIELD(&lbl_8021CB40, s32 *, 8);
        M2C_FIELD(arg1, s32 *, 0xC) = (s32) M2C_FIELD(&lbl_8021CB40, s32 *, 0xC);
        M2C_FIELD(arg1, s32 *, 0x10) = (s32) M2C_FIELD(&lbl_8021CB40, s32 *, 0x10);
        M2C_FIELD(arg1, s32 *, 0x14) = (s32) M2C_FIELD(&lbl_8021CB40, s32 *, 0x14);
        M2C_FIELD(arg1, s32 *, 0x18) = (s32) M2C_FIELD(&lbl_8021CB40, s32 *, 0x18);
        M2C_FIELD(arg1, s32 *, 0x1C) = (s32) M2C_FIELD(&lbl_8021CB40, s32 *, 0x1C);
        M2C_FIELD(arg1, s32 *, 0x20) = (s32) M2C_FIELD(&lbl_8021CB40, s32 *, 0x20);
        M2C_FIELD(arg1, s32 *, 0x24) = (s32) M2C_FIELD(&lbl_8021CB40, s32 *, 0x24);
        return var_r3 + 1;
    }
    if (var_r5 == 0x2A) {
        temp_r5 = M2C_FIELD(var_r3, u8 *, 1);
        var_r3 += 1;
        sp8 = 1;
        var_r5 = (s8) temp_r5;
    }
    if (*((u8 *)&lbl_80298858 + (u8) var_r5) & 0x10) {
        spC = 0;
        do {
            temp_r5_2 = M2C_FIELD(var_r3, u8 *, 1);
            var_r3 += 1;
            temp_r9 = (var_r5 + (spC * 0xA)) - 0x30;
            var_r5 = (s8) temp_r5_2;
            spC = temp_r9;
        } while (*((u8 *)&lbl_80298858 + (u8) var_r5) & 0x10);
        if (temp_r9 == 0) {
            unkspB = 0xFF;
            M2C_FIELD(arg1, s32 *, 0) = (s32) sp8;
            M2C_FIELD(arg1, s32 *, 4) = temp_r9;
            M2C_FIELD(arg1, s32 *, 8) = sp10;
            M2C_FIELD(arg1, s32 *, 0xC) = sp14;
            M2C_FIELD(arg1, s32 *, 0x10) = sp18;
            M2C_FIELD(arg1, s32 *, 0x14) = sp1C;
            M2C_FIELD(arg1, s32 *, 0x18) = sp20;
            M2C_FIELD(arg1, s32 *, 0x1C) = sp24;
            M2C_FIELD(arg1, s32 *, 0x20) = sp28;
            M2C_FIELD(arg1, s32 *, 0x24) = sp2C;
            return (u32) (var_r3 + 1);
        }
        unksp9 = 1;
        goto block_10;
    }
block_10:
    var_r7 = 1;
    switch (var_r5) {                               /* switch 1; irregular */
    case 0x68:                                      /* switch 1 */
        temp_r0 = M2C_FIELD(var_r3, u8 *, 1);
        unkspA = 2;
        if ((s8) temp_r0 == 0x68) {
            var_r5 = (s8) temp_r0;
            unkspA = 1;
            var_r3 += 1;
        }
        break;
    case 0x6C:                                      /* switch 1 */
        temp_r0_2 = M2C_FIELD(var_r3, u8 *, 1);
        unkspA = 3;
        if ((s8) temp_r0_2 == 0x6C) {
            var_r5 = (s8) temp_r0_2;
            unkspA = 4;
            var_r3 += 1;
        }
        break;
    case 0x4C:                                      /* switch 1 */
        unkspA = 6;
        break;
    default:                                        /* switch 1 */
        var_r7 = 0;
        break;
    }
    if (var_r7 != 0) {
        temp_r5_3 = M2C_FIELD(var_r3, u8 *, 1);
        var_r3 += 1;
        var_r5 = (s8) temp_r5_3;
    }
    unkspB = var_r5;
    switch (var_r5) {                               /* switch 2 */
    case 0x58:                                      /* switch 2 */
    case 0x64:                                      /* switch 2 */
    case 0x69:                                      /* switch 2 */
    case 0x6F:                                      /* switch 2 */
    case 0x75:                                      /* switch 2 */
    case 0x78:                                      /* switch 2 */
        if (unkspA == 6) {
            unkspB = 0xFF;
        }
        break;
    case 0x45:                                      /* switch 2 */
    case 0x47:                                      /* switch 2 */
    case 0x61:                                      /* switch 2 */
    case 0x65:                                      /* switch 2 */
    case 0x66:                                      /* switch 2 */
    case 0x67:                                      /* switch 2 */
        switch (unkspA) {                           /* switch 3; irregular */
        case 1:                                     /* switch 3 */
        case 2:                                     /* switch 3 */
        case 4:                                     /* switch 3 */
            unkspB = 0xFF;
            break;
        case 3:                                     /* switch 3 */
            unkspA = 5;
            break;
        }
        break;
    case 0x70:                                      /* switch 2 */
        unkspA = 3;
        unkspB = 0x78;
        break;
    case 0x63:                                      /* switch 2 */
        if (unkspA == 3) {
            unkspA = 7;
        } else if (unkspA != 0) {
            unkspB = 0xFF;
        }
        break;
    case 0x73:                                      /* switch 2 */
        if (unkspA == 3) {
            unkspA = 7;
        } else if (unkspA != 0) {
            unkspB = 0xFF;
        }
        var_r6 = &sp10;
        var_ctr = 4;
        do {
            M2C_FIELD(var_r6, s8 *, 0) = 0xFF;
            M2C_FIELD(var_r6, s8 *, 1) = 0xFF;
            M2C_FIELD(var_r6, s8 *, 2) = 0xFF;
            M2C_FIELD(var_r6, s8 *, 3) = 0xFF;
            M2C_FIELD(var_r6, s8 *, 4) = 0xFF;
            M2C_FIELD(var_r6, s8 *, 5) = 0xFF;
            M2C_FIELD(var_r6, s8 *, 6) = 0xFF;
            M2C_FIELD(var_r6, s8 *, 7) = 0xFF;
            var_r6 += 8;
            var_ctr -= 1;
        } while (var_ctr != 0);
        unksp11 = 0xC1;
        sp14 = 0xFE;
        break;
    case 0x5B:                                      /* switch 2 */
        if (unkspA == 3) {
            unkspA = 7;
        } else if (unkspA != 0) {
            unkspB = 0xFF;
        }
        temp_r10 = M2C_FIELD(var_r3, u8 *, 1);
        var_r3 += 1;
        var_r11 = 0;
        var_r10 = (s8) temp_r10;
        if (var_r10 == 0x5E) {
            temp_r10_2 = M2C_FIELD(var_r3, u8 *, 1);
            var_r3 += 1;
            var_r11 = 1;
            var_r10 = (s8) temp_r10_2;
        }
        if (var_r10 == 0x5D) {
            temp_r10_3 = M2C_FIELD(var_r3, u8 *, 1);
            var_r3 += 1;
            unksp1B |= 0x20;
            var_r10 = (s8) temp_r10_3;
        }
loop_63:
        if ((var_r10 != 0) && (var_r10 != 0x5D)) {
            temp_r5_4 = ((u32) var_r10 >> 3U) & 0x1F;
            M2C_FIELD(&(&sp8)[temp_r5_4], s8 *, 8) = (s8) (M2C_FIELD(&(&sp8)[temp_r5_4], u8 *, 8) | (1 << (var_r10 & 7)));
            if (((s32) M2C_FIELD(var_r3, u8 *, 1) == 0x2D) && (temp_r12 = M2C_FIELD(var_r3, u8 *, 2), (((s8) temp_r12 == 0) == 0)) && ((s8) temp_r12 != 0x5D)) {
loop_60:
                var_r10 += 1;
                if (var_r10 <= (s8) temp_r12) {
                    temp_r5_5 = ((u32) var_r10 >> 3U) & 0x1F;
                    M2C_FIELD(&(&sp8)[temp_r5_5], s8 *, 8) = (s8) (M2C_FIELD(&(&sp8)[temp_r5_5], u8 *, 8) | (1 << (var_r10 & 7)));
                    goto loop_60;
                }
                temp_r10_4 = M2C_FIELD(var_r3, u8 *, 3);
                var_r3 += 3;
                var_r10 = (s8) temp_r10_4;
            } else {
                temp_r10_5 = M2C_FIELD(var_r3, u8 *, 1);
                var_r3 += 1;
                var_r10 = (s8) temp_r10_5;
            }
            goto loop_63;
        }
        if (var_r10 == 0) {
            unkspB = 0xFF;
        } else if (var_r11 != 0) {
            var_r5_2 = &sp10;
            var_ctr_2 = 4;
            do {
                temp_r0_3 = M2C_FIELD(var_r5_2, u8 *, 0);
                M2C_FIELD(var_r5_2, u8 *, 0) = (u8) ~(temp_r0_3 | temp_r0_3);
                temp_r0_4 = M2C_FIELD(var_r5_2, u8 *, 1);
                M2C_FIELD(var_r5_2, u8 *, 1) = (u8) ~(temp_r0_4 | temp_r0_4);
                temp_r0_5 = M2C_FIELD(var_r5_2, u8 *, 2);
                M2C_FIELD(var_r5_2, u8 *, 2) = (u8) ~(temp_r0_5 | temp_r0_5);
                temp_r0_6 = M2C_FIELD(var_r5_2, u8 *, 3);
                M2C_FIELD(var_r5_2, u8 *, 3) = (u8) ~(temp_r0_6 | temp_r0_6);
                temp_r0_7 = M2C_FIELD(var_r5_2, u8 *, 4);
                M2C_FIELD(var_r5_2, u8 *, 4) = (u8) ~(temp_r0_7 | temp_r0_7);
                temp_r0_8 = M2C_FIELD(var_r5_2, u8 *, 5);
                M2C_FIELD(var_r5_2, u8 *, 5) = (u8) ~(temp_r0_8 | temp_r0_8);
                temp_r0_9 = M2C_FIELD(var_r5_2, u8 *, 6);
                M2C_FIELD(var_r5_2, u8 *, 6) = (u8) ~(temp_r0_9 | temp_r0_9);
                temp_r0_10 = M2C_FIELD(var_r5_2, u8 *, 7);
                M2C_FIELD(var_r5_2, u8 *, 7) = (u8) ~(temp_r0_10 | temp_r0_10);
                var_r5_2 += 8;
                var_ctr_2 -= 1;
            } while (var_ctr_2 != 0);
        }
        break;
    default:                                        /* switch 2 */
        unkspB = 0xFF;
        break;
    }
    M2C_FIELD(arg1, s32 *, 0) = (s32) sp8;
    M2C_FIELD(arg1, s32 *, 4) = spC;
    M2C_FIELD(arg1, s32 *, 8) = sp10;
    M2C_FIELD(arg1, s32 *, 0xC) = (s32) sp14;
    M2C_FIELD(arg1, s32 *, 0x10) = sp18;
    M2C_FIELD(arg1, s32 *, 0x14) = sp1C;
    M2C_FIELD(arg1, s32 *, 0x18) = sp20;
    M2C_FIELD(arg1, s32 *, 0x1C) = sp24;
    M2C_FIELD(arg1, s32 *, 0x20) = sp28;
    M2C_FIELD(arg1, s32 *, 0x24) = sp2C;
    return (u32) (var_r3 + 1);
}