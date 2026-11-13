#include "types.h"

extern void *lbl_80386AF0;
extern u32 lbl_80386AF8;

u32 fn_80188D88(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7, u8 arg_sp8, u8 arg_spC, u8 arg_sp10, u8 arg_sp14) {
    s32 temp_r27;
    s8 *temp_r27_2;
    s8 *temp_r27_3;
    s8 *temp_r27_4;
    s8 *temp_r27_5;
    s8 *temp_r29;
    s8 *temp_r30;
    s8 *temp_r30_2;
    s8 *temp_r3;
    s8 *temp_r3_2;
    s8 *temp_r4;
    s8 *temp_r4_2;
    s8 *temp_r4_3;
    s8 *temp_r4_4;
    s8 *temp_r4_5;
    s8 *temp_r4_6;
    s8 *temp_r4_7;
    s8 *temp_r5;
    s8 *temp_r5_2;
    s8 *temp_r5_3;
    s8 *temp_r5_4;
    s8 *temp_r6;
    s8 *temp_r6_2;
    s8 *temp_r9;
    s8 *temp_r9_2;
    s8 *temp_r9_3;
    u8 phi_r0;
    s32 phi_r31;
    u16 phi_r28;
    s32 phi_r29;
    s32 phi_r27;
    s32 phi_r11;
    u32 phi_r6;
    u8 phi_r9;
    u32 phi_r3;

    phi_r6 = arg7 & 0xF;
    if ((s32) arg7 == 0x13) {
        phi_r6 = 0xBU;
    }
    if ((s32) arg7 != 0x26) {
        if (((s32) arg7 < 0x26) && ((s32) arg7 < 4)) {
            if ((s32) arg7 < 0) {
                goto block_8;
            }
            goto block_7;
        }
block_8:
        phi_r11 = 0x10000;
    } else {
block_7:
        phi_r11 = 0x18000;
    }
    phi_r0 = 0U;
    if ((arg_spC != 0) || (arg_sp10 != 0) || (arg_sp14 != 0)) {
        phi_r0 = 1U;
    }
    if (!(phi_r0 != 0)) {
        return phi_r3;
    }
        temp_r30 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r30 + 1);
        *temp_r30 = 0x61;
        temp_r9 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r9 + 4);
        *temp_r9 = (s32) (((arg_sp14 * 0x10) & 0xFF0) | 0x40000000 | 0xF);
        temp_r9_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r9_2 + 1);
        *temp_r9_2 = 0x61;
        temp_r9_3 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r9_3 + 4);
        *temp_r9_3 = (s32) (((arg_spC * 8) & 0x7F8) | ((arg_sp10 * 0x10) & 0xFF0) | 0x41000000);
        }
        temp_r27 = arg7 & 0x10;
        phi_r9 = 0U;
        if ((temp_r27 == 0x10) && ((u32) lbl_80386AF8 != 3)) {
        phi_r31 = 0x43000003;
        phi_r9 = 1U;
        } else {
        phi_r31 = lbl_80386AF8 | 0x43000000;
        }
        if ((phi_r0 != 0) || (temp_r27 == 0x10)) {
        temp_r27_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r27_2 + 1);
        *temp_r27_2 = 0x61;
        temp_r27_3 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r27_3 + 4);
        *temp_r27_3 = 0xFE000047;
        temp_r27_4 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r27_4 + 1);
        *temp_r27_4 = 0x61;
        temp_r27_5 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r27_5 + 4);
        *temp_r27_5 = phi_r31;
        }
        phi_r28 = (u16) arg5;
        switch (arg7) {
        case 0x0:
        case 0x8:
        case 0xE:
        case 0x20:
        case 0x30:
        phi_r29 = 3;
        break;
        case 0x1:
        case 0x2:
        case 0x9:
        case 0x11:
        case 0x22:
        case 0x27:
        case 0x28:
        case 0x29:
        case 0x2A:
        case 0x39:
        case 0x3A:
        phi_r29 = 3;
        break;
        case 0x3:
        case 0x4:
        case 0x5:
        case 0x6:
        case 0xA:
        case 0x13:
        case 0x16:
        case 0x23:
        case 0x2B:
        case 0x2C:
        case 0x3C:
        phi_r29 = 2;
        break;
        default:
        phi_r29 = 0;
        break;
        }
        if ((u16) arg5 == 0) {
        phi_r28 = 1U;
        }
        phi_r27 = 0;
        if (((s32) arg7 == 6) || ((s32) arg7 == 0x16)) {
        phi_r27 = 1;
        }
        temp_r29 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r29 + 1);
        *temp_r29 = 0x61;
        temp_r30_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r30_2 + 4);
        *temp_r30_2 = (s32) ((arg2 << 0xA) | 0x49000000 | arg1);
        temp_r6 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r6 + 1);
        *temp_r6 = 0x61;
        temp_r6_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r6_2 + 4);
        *temp_r6_2 = (s32) (((arg4 - 1) << 0xA) | 0x4A000000 | (arg3 - 1));
        temp_r5 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5 + 1);
        *temp_r5 = 0x61;
        temp_r5_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5_2 + 4);
        *temp_r5_2 = (s32) ((((s32) (phi_r28 + ((1 << phi_r29) - 1)) >> phi_r29) * ((phi_r27 != 0) + 1)) | 0x4D000000);
        temp_r5_3 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5_3 + 1);
        *temp_r5_3 = 0x61;
        temp_r5_4 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r5_4 + 4);
        *temp_r5_4 = (s32) (((arg0 >> 5U) & 0x01FFFFFF) | 0x4B000000);
        temp_r4 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4 + 1);
        *temp_r4 = 0x61;
        temp_r4_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_2 + 4);
        *temp_r4_2 = 0xFE01CA78;
        temp_r4_3 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_3 + 1);
        *temp_r4_3 = 0x61;
        temp_r4_4 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        temp_r3 = temp_r4_4 + 4;
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = temp_r3;
        *temp_r4_4 = (s32) (phi_r11 | ((((phi_r6 >> 3U) & 1) * 8) | (((phi_r6 * 0x10) & 0x70) | (((phi_r0 << 0xB) & 0x7F800) | 0x52000000 | ((arg_sp8 << 9) & 0x1FE00)))));
        phi_r3 = (u32) temp_r3;
        if (phi_r9 != 0) {
        temp_r4_5 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_5 + 1);
        *temp_r4_5 = 0x61;
        temp_r4_6 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_6 + 4);
        *temp_r4_6 = 0xFE000047;
        temp_r4_7 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_7 + 1);
        *temp_r4_7 = 0x61;
        temp_r3_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
        M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_2 + 4);
        *temp_r3_2 = (s32) (lbl_80386AF8 | 0x43000000);
        phi_r3 = (u32) temp_r3_2;
}