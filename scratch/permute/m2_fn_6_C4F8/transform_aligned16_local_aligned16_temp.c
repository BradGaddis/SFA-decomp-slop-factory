#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_6_data_5DC;
extern M2C_UNK lbl_8021D06C;
extern M2C_UNK lbl_802995E0;
extern M2C_UNK lbl_8029E460;

void fn_6_C4F8(void) {
    M2C_UNK *var_r4;
    M2C_UNK *var_r4_2;
    M2C_UNK *var_r5;
    M2C_UNK *var_r5_2;
    M2C_UNK *var_r7;
    M2C_UNK *var_r8;
    s32 __attribute__((aligned(16))) var_ctr;
    s32 __attribute__((aligned(16))) var_ctr_2;
    s32 __attribute__((aligned(16))) var_ctr_3;
    s32 __attribute__((aligned(16))) var_r28;
    u32 __attribute__((aligned(16))) temp_r0;
    u32 temp_r0_2;
    u32 __attribute__((aligned(16))) temp_r3_10;
    u32 __attribute__((aligned(16))) temp_r3_6;
    u32 temp_r3_7;
    u32 temp_r3_8;
    u32 temp_r3_9;
    u32 temp_ret;
    u8 temp_r3;
    u8 temp_r3_2;
    u8 temp_r3_3;
    u8 temp_r3_4;
    u8 temp_r3_5;
    u8 temp_r8_4;
    u8 temp_r9;
    u8 var_r29;
    u8 var_r5_3;
    u8 var_r9;
    u8 var_r9_2;
    u8 *temp_r5;
    u8 *temp_r5_2;
    u8 *temp_r5_3;
    u8 *temp_r8;
    u8 *temp_r8_2;
    u8 *temp_r8_3;
    void *var_r4_3;

    var_r8 = &lbl_6_data_5DC;
    M2C_FIELD(&lbl_802995E0, s8 *, 0x20) = (s8) (fn_8001B43C() != 0);
    var_r5 = &lbl_8029E460;
    var_ctr = 2;
    do {
        if ((u8) M2C_FIELD(var_r8, u8 *, 2) != 0) {
            M2C_FIELD(var_r5, s8 *, 0xBA) = 1;
        }
        if ((s8) M2C_FIELD(&lbl_8029E460, u8 *, 0xC4) != 0) {
            temp_r3 = M2C_FIELD(var_r8, u8 *, 1);
            if (temp_r3 & 4) {
                M2C_FIELD(var_r8, u8 *, 1) = (u8) (temp_r3 | 8);
            }
        }
        temp_r5 = (unsigned char *) (var_r5 + 1);
        temp_r8 = (unsigned char *) (var_r8 + 0xC);
        if ((u8) M2C_FIELD(var_r8, u8 *, 0xE) != 0) {
            M2C_FIELD(temp_r5, s8 *, 0xBA) = 1;
        }
        if ((s8) M2C_FIELD(&lbl_8029E460, u8 *, 0xC4) != 0) {
            temp_r3_2 = M2C_FIELD(temp_r8, u8 *, 1);
            if (temp_r3_2 & 4) {
                M2C_FIELD(temp_r8, u8 *, 1) = (u8) (8) | temp_r3_2;
            }
        }
        temp_r5_2 = temp_r5 + 1;
        temp_r8_2 = temp_r8 + 0xC;
        if ((u8) M2C_FIELD(temp_r8, u8 *, 0xE) != 0) {
            M2C_FIELD(temp_r5_2, s8 *, 0xBA) = 1;
        }
        if ((s8) M2C_FIELD(&lbl_8029E460, u8 *, 0xC4) != 0) {
            temp_r3_3 = M2C_FIELD(temp_r8_2, u8 *, 1);
            if (temp_r3_3 & 4) {
                M2C_FIELD(temp_r8_2, u8 *, 1) = (u8) (8) | temp_r3_3;
            }
        }
        temp_r5_3 = temp_r5_2 + 1;
        temp_r8_3 = temp_r8_2 + 0xC;
        if ((u8) M2C_FIELD(temp_r8_2, u8 *, 0xE) != 0) {
            M2C_FIELD(temp_r5_3, s8 *, 0xBA) = 1;
        }
        if ((s8) M2C_FIELD(&lbl_8029E460, u8 *, 0xC4) != 0) {
            temp_r3_4 = M2C_FIELD(temp_r8_3, u8 *, 1);
            if (temp_r3_4 & 4) {
                M2C_FIELD(temp_r8_3, u8 *, 1) = (u8) (8) | temp_r3_4;
            }
        }
        var_r5 = (int *) (temp_r5_3 + 1);
        var_r8 = (int *) (temp_r8_3 + 0xC);
        var_ctr -= 1;
    } while (var_ctr != 0);
    var_r4 = &lbl_8029E460;
    var_r5_2 = &lbl_8021D06C;
    var_ctr_2 = 0x10;
    do {
        if ((u8) M2C_FIELD(var_r5_2, u8 *, 5) != 0) {
            M2C_FIELD(var_r4, s8 *, 0xAA) = 1;
        }
        if ((s8) M2C_FIELD(&lbl_8029E460, u8 *, 0xC4) != 0) {
            temp_r3_5 = M2C_FIELD(var_r5_2, u8 *, 0);
            if (temp_r3_5 & 4) {
                if (!(temp_r3_5 & 8)) {
                    M2C_FIELD(var_r5_2, u8 *, 0) = (u8) (temp_r3_5 | 8);
                    M2C_FIELD(var_r5_2, u8 *, 2) = (u8) (M2C_FIELD(var_r5_2, u8 *, 2) | 8);
                    M2C_FIELD(var_r5_2, u8 *, 1) = (u8) (M2C_FIELD(var_r5_2, u8 *, 1) | 8);
                    if (M2C_FIELD(var_r5_2, u8 *, 2) & 8) {
                        M2C_FIELD(var_r5_2, u8 *, 4) = (u8) (M2C_FIELD(var_r5_2, u8 *, 4) & 0xFFFFFFFB);
                    }
                }
            }
        }
        var_r4 += 1;
        var_r5_2 += 7;
        var_ctr_2 -= 1;
    } while (var_ctr_2);
    var_r5_3 = M2C_FIELD(((u8 *)&lbl_6_data_5DC + ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 6) * 0xC)), u8 *, 1);
    if ((s8) M2C_FIELD(&lbl_8029E460, u8 *, 0xC4) != 0) {
        if (var_r5_3 & 4) {
            var_r5_3 |= 8;
        }
    }
    var_r7 = &lbl_8021D06C;
    var_r4_2 = &lbl_8029E460;
    for (var_ctr_3 = 0; var_ctr_3 < 0x10; var_ctr_3++) {
        temp_r8_4 = *((u8 *)&lbl_6_data_5DC + ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 6) * 0xC));
        switch ((s32) temp_r8_4) {                  /* irregular */
        case 1:
            if (M2C_FIELD(var_r7, u8 *, 0) & 1) {
                M2C_FIELD(var_r7, u8 *, 4) = (u8) (M2C_FIELD(var_r7, u8 *, 3) | 1);
            }
            var_r9 = 0;
            if ((s8) M2C_FIELD(var_r4_2, u8 *, 0xAA) != 0) {
                if (M2C_FIELD(var_r7, u8 *, 2) & 1) {
                    var_r9 = 1;
                }
            }
            M2C_FIELD(var_r7, u8 *, 6) = var_r9;
            break;
        case 2:
            if ((s8) M2C_FIELD(&lbl_8029E460, u8 *, 0xC4) != 0) {
                M2C_FIELD(var_r7, u8 *, 4) = (u8) (M2C_FIELD(var_r7, u8 *, 3) & 0xFFFFFFFB);
            } else if (M2C_FIELD(var_r7, u8 *, 0) & 4) {
                M2C_FIELD(var_r7, u8 *, 4) = (u8) (M2C_FIELD(var_r7, u8 *, 3) | 4);
            }
            var_r9_2 = 0;
            if ((s8) M2C_FIELD(var_r4_2, u8 *, 0xAA) != 0) {
                if (M2C_FIELD(var_r7, u8 *, 2) & 4) {
                    var_r9_2 = 1;
                }
            }
            M2C_FIELD(var_r7, u8 *, 6) = var_r9_2;
            break;
        default:
            M2C_FIELD(var_r7, u8 *, 4) = (u8) M2C_FIELD(var_r7, u8 *, 3);
            M2C_FIELD(var_r7, u8 *, 6) = (u8) M2C_FIELD(var_r4_2, u8 *, 0xAA);
            break;
        }
        M2C_FIELD(var_r7, u8 *, 2) = (u8) (M2C_FIELD(var_r7, u8 *, 0) & var_r5_3);
        if (M2C_FIELD(var_r7, u8 *, 2) & 8) {
            M2C_FIELD(var_r7, u8 *, 4) = (u8) (M2C_FIELD(var_r7, u8 *, 4) & 0xFFFFFFFB);
        }
        temp_r9 = M2C_FIELD(var_r7, u8 *, 4);
        if (temp_r9) {
            if ((u8) M2C_FIELD(var_r7, u8 *, 1) == 0) {
                M2C_FIELD(var_r7, u8 *, 1) = temp_r9;
            }
        }
        var_r4_2 += 1;
        var_r7 += 7;
    }
    var_r4_3 = &lbl_8021D06C + ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 4) * 7);
    if ((u8) M2C_FIELD(var_r4_3, u8 *, 6) == 0) {
        temp_r3_6 = (s8) M2C_FIELD(&lbl_802995E0, u8 *, 4) + 0x11;
        var_r28 = 0;
        temp_r3_7 = temp_r3_6 >> 0x1FU;
        temp_r0 = (temp_r3_6 << 0x1C) - temp_r3_7;
        var_r29 = ((temp_r0 << 4) | (temp_r0 >> 0x1CU)) + temp_r3_7;
loop_63:
        if ((u8) M2C_FIELD((&lbl_8021D06C + (var_r29 * 7)), u8 *, 6) == 0) {
block_62:
            temp_r3_8 = var_r29 + 0x11;
            temp_r3_9 = temp_r3_8 >> 0x1FU;
            temp_r0_2 = (temp_r3_8 << 0x1C) - temp_r3_9;
            var_r29 = ((temp_r0_2 << 4) | (temp_r0_2 >> 0x1CU)) + temp_r3_9;
            goto loop_63;
        }
        temp_ret = fn_801F6038(1, (s32) var_r4_3);
        temp_r3_10 = temp_ret;
        var_r4_3 = (void *) (u32) (u64) temp_ret;
        var_r28 += 1;
        if (var_r28 < (s32) temp_r3_10) {
            goto block_62;
        }
        M2C_FIELD(&lbl_802995E0, u8 *, 4) = var_r29;
        M2C_FIELD(&lbl_802995E0, u8 *, 5) = var_r29;
    }
}
