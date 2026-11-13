#include "types.h"

M2C_UNK memcpy(void **, void **, s32);              /* extern */
extern void *lbl_802D2510;
extern u8 *lbl_80386118;
extern s32 lbl_80386124;

s32 fn_800C2AC8(u32 arg0, void *arg5, void **arg6) {
    void **sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 var_r10;
    s32 var_r10_2;
    s32 var_r11;
    s32 var_r31;
    s32 var_r6;
    u16 temp_r6;
    u32 temp_r6_4;
    u32 temp_r6_5;
    u32 var_ctr;
    u32 var_ctr_2;
    u8 temp_r6_2;
    u8 temp_r6_3;
    void **temp_r0;
    void **var_r30;
    void **var_r8_3;
    void **var_r9;
    u8 *var_r12;
    u8 *var_r29;
    void *var_r7;
    u8 *var_r7_2;
    void *var_r8;
    u8 *var_r8_2;

    var_r8 = arg5;
    var_r9 = arg6;
    if ((s32) lbl_80386124 == 0) {
        return 0;
    }
    var_r31 = 0;
    var_r30 = &lbl_802D2510;
    temp_r0 = (void **) (lbl_80386118 + 0x40);
loop_52:
    if (var_r31 >= (s32) lbl_80386124) {
        return 0;
    }
    temp_r6 = M2C_FIELD(lbl_80386118, u16 *, 0x38);
    var_r7 = *var_r30;
    if ((s32) temp_r6 < 8) {
        if ((s32) temp_r6 < 6) {
            if ((s32) temp_r6 < 1) {
                goto block_48;
            }
            goto block_8;
        }
        goto block_48;
    }
    if ((s32) temp_r6 < 0xD) {
block_8:
        temp_r6_2 = M2C_FIELD(var_r7, u8 *, 0xA);
        switch ((s32) temp_r6_2) {                  /* irregular */
        case 12:
            var_r6 = 1;
            break;
        case 11:
            temp_r6_3 = M2C_FIELD(M2C_FIELD(lbl_80386118, void **, 0x4C), u8 *, 0xA);
            if ((temp_r6_3 == 0xC) || (temp_r6_3 == 0xB)) {
                var_r6 = 0;
            } else {
                var_r6 = 1;
            }
            break;
        case 10:
            var_r6 = 0;
            break;
        case 9:
            var_r6 = 0;
            break;
        case 8:
            var_r8 = M2C_FIELD(lbl_80386118, void **, 0x4C);
            if ((u8) M2C_FIELD(var_r8, u8 *, 0xA) == 8) {
                var_r9 = temp_r0;
                var_r29 = lbl_80386118;
                var_r11 = 0;
loop_32:
                if (var_r11 < (s32) M2C_FIELD(lbl_80386118, u8 *, 0x68)) {
                    temp_r6_4 = M2C_FIELD(var_r29, u32 *, 0x58);
                    var_r10 = 0;
                    var_r8_2 = *var_r9;
                    var_ctr = temp_r6_4;
                    if (temp_r6_4 > 0U) {
loop_26:
                        if ((s32) M2C_FIELD(var_r8_2, u16 *, 4) == (s32) M2C_FIELD(var_r8, u16 *, 4)) {
                            if (&sp8 != NULL) {
                                sp8 = var_r11;
                            }
                            spC = var_r10;
                        } else {
                            var_r10 += 1;
                            var_r8_2 += 0x20;
                            var_ctr -= 1;
                            if (var_ctr == 0U) {
                                goto block_31;
                            }
                            goto loop_26;
                        }
                    } else {
block_31:
                        var_r29 += 4;
                        var_r11 += 1;
                        var_r9 += 4;
                        goto loop_32;
                    }
                }
                var_r8_3 = temp_r0;
                var_r12 = lbl_80386118;
                var_r10_2 = 0;
loop_41:
                if (var_r10_2 < (s32) M2C_FIELD(lbl_80386118, u8 *, 0x68)) {
                    temp_r6_5 = M2C_FIELD(var_r12, u32 *, 0x58);
                    var_r9 = NULL;
                    var_r7_2 = *var_r8_3;
                    var_ctr_2 = temp_r6_5;
                    if (temp_r6_5 > 0U) {
loop_35:
                        if ((s32) M2C_FIELD(var_r7_2, u16 *, 4) == (s32) M2C_FIELD(var_r7, u16 *, 4)) {
                            if (&sp10 != NULL) {
                                sp10 = var_r10_2;
                            }
                            sp14 = var_r9;
                        } else {
                            var_r9 += 1;
                            var_r7_2 += 0x20;
                            var_ctr_2 -= 1;
                            if (var_ctr_2 == 0U) {
                                goto block_40;
                            }
                            goto loop_35;
                        }
                    } else {
block_40:
                        var_r12 += 4;
                        var_r10_2 += 1;
                        var_r8_3 += 4;
                        goto loop_41;
                    }
                }
                var_r8 = NULL;
                if ((sp10 < sp8) || ((sp10 == (int) sp8) && ((u32) sp14 < spC))) {
                    var_r8 = (void *)1;
                }
                var_r7 = (void *) (u8) var_r8;
                var_r6 = var_r7 != NULL;
            } else {
                var_r6 = 0;
            }
            break;
        }
    } else {
block_48:
        var_r6 = 1;
    }
    if (var_r6 != 0) {
        fn_800B4690(arg0, (u32) M2C_FIELD(*var_r30, u16 *, 4), (u32) lbl_80386124, (u32) var_r6, (u32) var_r7, (u32) var_r8, (u32) var_r9);
        memcpy(var_r30, var_r30 + 4, ((lbl_80386124 - var_r31) - 1) * 4);
        lbl_80386124 -= 1;
        return -1;
    }
    var_r31 += 1;
    var_r30 += 4;
    goto loop_52;
}
