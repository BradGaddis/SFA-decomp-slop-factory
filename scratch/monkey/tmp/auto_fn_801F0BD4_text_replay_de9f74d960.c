#include "types.h"


u32 fn_801F0BD4(u32 arg0, u32 arg1, u32 arg2) {
    M2C_UNK (*temp_r12)(M2C_UNK);
    M2C_UNK (*temp_r24_2)(void *, M2C_UNK);
    M2C_UNK (*temp_r25_2)(void *, M2C_UNK);
    u16 temp_r25;
    u16 temp_r26;
    u32 temp_r0;
    u8 temp_r30;
    u8 temp_r4;
    u8 temp_r4_2;
    void *temp_r24;
    void *temp_r26_2;
    u8 *temp_r31;
    void *temp_r3;
    s32 phi_r0;
    s8 phi_r0_2;
    s32 phi_r3;
    s32 phi_r25;
    u8 *phi_r24;
    s32 phi_r3_2;
    s32 phi_r3_3;
    s16 phi_r0_3;
    s32 phi_r5;
    M2C_UNK (*phi_r25_2)(void *, M2C_UNK);
    u8 *phi_r26;
    s32 phi_r3_4;
    s8 phi_r0_4;
    void *phi_r3_5;
    s32 phi_r26_2;

loop_1:
    temp_r31 = M2C_FIELD(arg1, void **, 8);
    if (temp_r31 == NULL) {
        fn_801F14E8(fn_801F10E0(arg0));
        if ((u16 *) M2C_FIELD(arg1, u16 **, 0) == NULL) {
            fn_801EF760();
        }
        if (((u16) *M2C_FIELD(arg1, u16 **, 0) >> 4U) & 1) {
            phi_r0 = M2C_FIELD(arg0, s32 *, 0x27C);
        } else {
            phi_r0 = M2C_FIELD(arg0, s32 *, 0x284);
        }
        M2C_FIELD(arg0, s32 *, 0x288) = phi_r0;
        goto loop_1;
    }
    temp_r30 = M2C_FIELD(temp_r31, u8 *, 0);
    temp_r0 = temp_r30 & 0x7F;
    switch (temp_r0) {
    case 1:
        M2C_FIELD(arg1, void **, 8) = (void *) (M2C_FIELD(arg1, u16 **, 0) + M2C_FIELD(temp_r31, u16 *, 2));
block_75:
        if (temp_r30 & 0x80) {
            M2C_FIELD(arg1, void **, 8) = NULL;
        }
        goto loop_1;
    case 2:
        M2C_FIELD(temp_r31, M2C_UNK (**)(s32, M2C_UNK), 4)(M2C_FIELD(arg0, s32 *, 0x288) + (s16) M2C_FIELD(temp_r31, u16 *, 2), -1);
        M2C_FIELD(arg1, void **, 8) = (void *) (M2C_FIELD(arg1, void **, 8) + 8);
        goto block_75;
    case 3:
        if (((s32) M2C_FIELD(temp_r31, u8 *, 1) >> 7) != 0) {
            phi_r0_2 = (s8) *(arg0 + (((s16) M2C_FIELD(temp_r31, u16 *, 2) * 4) + 0x200));
        } else {
            phi_r0_2 = (s8) *(M2C_FIELD(arg0, s32 *, 0x288) + (s16) M2C_FIELD(temp_r31, u16 *, 2));
        }
        if (phi_r0_2 != 0) {
            M2C_FIELD(temp_r31, M2C_UNK (**)(void *, M2C_UNK), 8)(M2C_FIELD(arg0, s32 *, 0x288) + (s16) M2C_FIELD(temp_r31, M2C_UNK (**)(s32, M2C_UNK), 4), -1);
        }
        M2C_FIELD(arg1, void **, 8) = (void *) (M2C_FIELD(arg1, void **, 8) + 0xC);
        goto block_75;
    case 4:
        if (((s32) M2C_FIELD(temp_r31, u8 *, 1) >> 7) != 0) {
            phi_r3 = *(arg0 + (((s16) M2C_FIELD(temp_r31, u16 *, 2) * 4) + 0x200));
        } else {
            phi_r3 = *(M2C_FIELD(arg0, s32 *, 0x288) + (s16) M2C_FIELD(temp_r31, u16 *, 2));
        }
        M2C_FIELD(temp_r31, M2C_UNK (**)(s32, M2C_UNK), 4)(phi_r3, -1);
        M2C_FIELD(arg1, void **, 8) = (void *) (M2C_FIELD(arg1, void **, 8) + 8);
        goto block_75;
    case 5:
        temp_r25 = (u16) M2C_FIELD(temp_r31, M2C_UNK (**)(s32, M2C_UNK), 4);
        temp_r26 = M2C_FIELD(temp_r31, u16 *, 6);
        phi_r25 = (s32) temp_r25;
        phi_r24 = M2C_FIELD(arg0, s32 *, 0x288) + (s16) M2C_FIELD(temp_r31, u16 *, 2) + (temp_r26 * temp_r25);
loop_24:
        if (phi_r25 > 0) {
            temp_r24 = phi_r24 - temp_r26;
            M2C_FIELD(temp_r31, M2C_UNK (**)(void *, M2C_UNK), 8)(temp_r24, -1);
            phi_r25 -= 1;
            phi_r24 = temp_r24;
            goto loop_24;
        }
        M2C_FIELD(arg1, void **, 8) = (void *) (M2C_FIELD(arg1, void **, 8) + 0xC);
        goto block_75;
    case 6:
        if (((s32) M2C_FIELD(temp_r31, u8 *, 1) >> 7) != 0) {
            phi_r3_2 = *(arg0 + (((s16) M2C_FIELD(temp_r31, u16 *, 2) * 4) + 0x200));
        } else {
            phi_r3_2 = *(M2C_FIELD(arg0, s32 *, 0x288) + (s16) M2C_FIELD(temp_r31, u16 *, 2));
        }
        M2C_FIELD(temp_r31, M2C_UNK (**)(void *, M2C_UNK), 8)(phi_r3_2 + M2C_FIELD(temp_r31, M2C_UNK (**)(s32, M2C_UNK), 4), 0);
        M2C_FIELD(arg1, void **, 8) = (void *) (M2C_FIELD(arg1, void **, 8) + 0xC);
        goto block_75;
    case 7:
        if (((s32) M2C_FIELD(temp_r31, u8 *, 1) >> 7) != 0) {
            phi_r3_3 = *(arg0 + (((s16) M2C_FIELD(temp_r31, u16 *, 2) * 4) + 0x200));
        } else {
            phi_r3_3 = *(M2C_FIELD(arg0, s32 *, 0x288) + (s16) M2C_FIELD(temp_r31, u16 *, 2));
        }
        M2C_FIELD(temp_r31, M2C_UNK (**)(void *, M2C_UNK), 8)(phi_r3_3 + M2C_FIELD(temp_r31, M2C_UNK (**)(s32, M2C_UNK), 4), -1);
        M2C_FIELD(arg1, void **, 8) = (void *) (M2C_FIELD(arg1, void **, 8) + 0xC);
        goto block_75;
    case 8:
        temp_r4 = M2C_FIELD(temp_r31, u8 *, 1);
        if ((temp_r4 >> 6U) & 1) {
            phi_r5 = *(arg0 + (((s16) M2C_FIELD(temp_r31, M2C_UNK (**)(s32, M2C_UNK), 4) * 4) + 0x200));
        } else {
            phi_r5 = *(M2C_FIELD(arg0, s32 *, 0x288) + (s16) M2C_FIELD(temp_r31, M2C_UNK (**)(s32, M2C_UNK), 4));
        }
        if (((s32) temp_r4 >> 7) != 0) {
            phi_r0_3 = (s16) *(arg0 + (((s16) M2C_FIELD(temp_r31, u16 *, 2) * 4) + 0x200));
        } else {
            phi_r0_3 = *(M2C_FIELD(arg0, s32 *, 0x288) + (s16) M2C_FIELD(temp_r31, u16 *, 2));
        }
        if (phi_r0_3 != 0) {
            M2C_FIELD(temp_r31, M2C_UNK (**)(void *, M2C_UNK), 0xC)(phi_r5 + M2C_FIELD(temp_r31, M2C_UNK (**)(void *, M2C_UNK), 8), 0);
        }
        M2C_FIELD(arg1, void **, 8) = (void *) (M2C_FIELD(arg1, void **, 8) + 0x10);
        goto block_75;
    case 9:
        if (((s32) M2C_FIELD(temp_r31, u8 *, 1) >> 7) != 0) {
            phi_r26_2 = *(arg0 + (((s16) M2C_FIELD(temp_r31, u16 *, 2) * 4) + 0x200));
        } else {
            phi_r26_2 = *(M2C_FIELD(arg0, s32 *, 0x288) + (s16) M2C_FIELD(temp_r31, u16 *, 2));
        }
        temp_r25_2 = M2C_FIELD(temp_r31, M2C_UNK (**)(void *, M2C_UNK), 8);
        temp_r24_2 = M2C_FIELD(temp_r31, M2C_UNK (**)(void *, M2C_UNK), 0xC);
        phi_r25_2 = temp_r25_2;
        phi_r26 = phi_r26_2 + M2C_FIELD(temp_r31, M2C_UNK (**)(s32, M2C_UNK), 4) + ((s32) temp_r24_2 * (s32) temp_r25_2);
loop_48:
        if (phi_r25_2 > 0) {
            temp_r26_2 = phi_r26 - temp_r24_2;
            M2C_FIELD(temp_r31, M2C_UNK (**)(void *, M2C_UNK), 0x10)(temp_r26_2, -1);
            phi_r25_2 -= 1;
            phi_r26 = temp_r26_2;
            goto loop_48;
        }
        M2C_FIELD(arg1, void **, 8) = (void *) (M2C_FIELD(arg1, void **, 8) + 0x14);
        goto block_75;
    case 10:
        if (((s32) M2C_FIELD(temp_r31, u8 *, 1) >> 7) != 0) {
            phi_r3_4 = *(arg0 + (((s16) M2C_FIELD(temp_r31, u16 *, 2) * 4) + 0x200));
        } else {
            phi_r3_4 = *(M2C_FIELD(arg0, s32 *, 0x288) + (s16) M2C_FIELD(temp_r31, u16 *, 2));
        }
        M2C_FIELD(temp_r31, M2C_UNK (**)(s32, M2C_UNK), 4)(phi_r3_4);
        M2C_FIELD(arg1, void **, 8) = (void *) (M2C_FIELD(arg1, void **, 8) + 8);
        goto block_75;
    case 11:
        temp_r4_2 = M2C_FIELD(temp_r31, u8 *, 1);
        if ((temp_r4_2 >> 6U) & 1) {
            phi_r3_5 = *(arg0 + (((s16) M2C_FIELD(temp_r31, M2C_UNK (**)(s32, M2C_UNK), 4) * 4) + 0x200));
        } else {
            phi_r3_5 = *(M2C_FIELD(arg0, s32 *, 0x288) + (s16) M2C_FIELD(temp_r31, M2C_UNK (**)(s32, M2C_UNK), 4));
        }
        if (((s32) temp_r4_2 >> 7) != 0) {
            phi_r0_4 = (s8) *(arg0 + (((s16) M2C_FIELD(temp_r31, u16 *, 2) * 4) + 0x200));
        } else {
            phi_r0_4 = (s8) *(M2C_FIELD(arg0, s32 *, 0x288) + (s16) M2C_FIELD(temp_r31, u16 *, 2));
        }
        if (phi_r0_4 != 0) {
            M2C_FIELD(temp_r31, M2C_UNK (**)(void *, M2C_UNK), 8)(phi_r3_5);
        }
        M2C_FIELD(arg1, void **, 8) = (void *) (M2C_FIELD(arg1, void **, 8) + 0xC);
        goto block_75;
    case 12:
        if (arg2 != temp_r31) {
            M2C_FIELD(arg1, void **, 8) = (void *) (temp_r31 + 0xC);
            goto block_75;
        }
        break;
    case 16:
        if (arg2 != temp_r31) {
            M2C_FIELD(arg1, void **, 8) = (void *) (temp_r31 + 0x10);
            goto block_75;
        }
        break;
    case 13:
        temp_r3 = M2C_FIELD(arg0, s32 *, 0x288) + (s16) M2C_FIELD(temp_r31, u16 *, 2);
        temp_r12 = M2C_FIELD(temp_r3, M2C_UNK (**)(M2C_UNK), 8);
        if (temp_r12 != NULL) {
            if ((u32) M2C_FIELD(arg0, u32 *, 0x298) == (u32) M2C_FIELD(temp_r3, u32 *, 0)) {
                M2C_FIELD(arg0, M2C_UNK (**)(M2C_UNK), 0x29C) = temp_r12;
            } else {
                temp_r12(-1);
            }
        }
        M2C_FIELD(arg1, void **, 8) = (void *) (M2C_FIELD(arg1, void **, 8) + 4);
        goto block_75;
    case 15:
        if (arg2 != temp_r31) {
            M2C_FIELD(arg1, void **, 8) = (void *) ((M2C_FIELD(temp_r31, u16 *, 2) * 4) + temp_r31 + 0xC);
            goto block_75;
        }
        break;
    default:
        fn_801EF760();
        goto block_75;
    }
    return (u32) &jumptable_8029850C;
}