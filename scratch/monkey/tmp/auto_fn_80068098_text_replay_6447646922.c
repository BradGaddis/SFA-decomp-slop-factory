#include "types.h"
extern u32 unksp17;
extern u32 saved_reg_lr;
extern u32 sp40;

__declspec(section ".data") extern M2C_UNK lbl_8022A04C;
__declspec(section ".data") extern M2C_UNK lbl_802B2CD0;
extern s32 lbl_80385DA8;
extern s32 lbl_80385DAC;
extern s32 lbl_80385DB4;
extern s32 lbl_80385DB8;
extern s32 lbl_80385DBC;

u32 fn_80068098(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    M2C_UNK sp8;
    s16 *var_r7;
    s16 temp_r4;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r10;
    s32 temp_r11;
    s32 temp_r3;
    s32 temp_r4_2;
    s32 temp_r5_3;
    s32 temp_r5_4;
    s32 temp_r6;
    s32 var_ctr_2;
    s32 var_ctr_4;
    s32 var_r3;
    s32 var_r4;
    s32 var_r7_2;
    u32 temp_r0_4;
    u32 var_ctr;
    u32 var_ctr_3;
    u32 var_r30;
    void **var_r10;
    u8 *temp_r0_3;
    u8 *temp_r5;
    u8 *temp_r5_2;
    void *temp_r8;
    void *temp_r8_2;
    void *temp_r8_3;
    void *temp_r8_4;
    void *temp_r8_5;
    u8 *var_r6;
    u8 *var_r9;
    u8 *var_r9_2;

    if ((s32) lbl_80385DBC <= 0) {
        return -1U;
    }
    var_r30 = 0;
    fn_8001A598(arg0, (u32) &sp8, arg2, arg3);
    if (sp40 == 3) {
        var_r7 = (short *)(*((u8 *)&lbl_8022A04C + (M2C_FIELD(&lbl_802B2CD0, s32 *, 0x5CB0) * 4)));
        var_r9 = (unsigned char *)(lbl_80385DAC + lbl_80385DB4);
loop_16:
        temp_r4 = *var_r7;
        if (temp_r4 >= 0) {
            temp_r0 = M2C_FIELD(var_r9, s32 *, 4);
            if (temp_r0 != 0) {
                if (temp_r0 < 0) {
                    var_r9 += 0x20;
                } else if ((u32) temp_r0 > 0x20U) {
                    temp_r0_2 = temp_r4 * 4;
                    temp_r5 = (u8 *)&lbl_802B2CD0 + 0x260;
                    var_r4 = 0;
                    *(temp_r5 + temp_r0_2) = (unsigned char)(var_r9 + 0x20);
                    temp_r5_2 = *(temp_r5 + temp_r0_2);
                    M2C_FIELD(temp_r5_2, void **, 0x4C) = (void *) (M2C_FIELD(temp_r5_2, void **, 0x4C) + temp_r5_2);
                    M2C_FIELD(temp_r5_2, void **, 0x50) = (void *) (M2C_FIELD(temp_r5_2, void **, 0x50) + temp_r5_2);
                    M2C_FIELD(temp_r5_2, void **, 0x58) = (void *) (M2C_FIELD(temp_r5_2, void **, 0x58) + temp_r5_2);
                    M2C_FIELD(temp_r5_2, void **, 0x54) = (void *) (M2C_FIELD(temp_r5_2, void **, 0x54) + temp_r5_2);
                    temp_r0_3 = M2C_FIELD(temp_r5_2, void **, 0x54);
                    temp_r3 = (M2C_FIELD(temp_r5_2, s16 *, 0x1C) * (M2C_FIELD(temp_r5_2, s16 *, 0x18) * M2C_FIELD(temp_r5_2, s16 *, 0x1A))) + 1;
                    if (temp_r3 > 0) {
                        temp_r11 = temp_r3 - 8;
                        if (temp_r3 > 8) {
                            var_r6 = temp_r0_3;
                            var_ctr = (u32) (temp_r11 + 7) >> 3U;
                            if (temp_r11 > 0) {
                                do {
                                    var_r4 += 8;
                                    M2C_FIELD(var_r6, void **, 0) = (void *) (temp_r5_2 + M2C_FIELD(var_r6, void **, 0));
                                    M2C_FIELD(var_r6, void **, 4) = (void *) (temp_r5_2 + M2C_FIELD(var_r6, void **, 4));
                                    M2C_FIELD(var_r6, void **, 8) = (void *) (temp_r5_2 + M2C_FIELD(var_r6, void **, 8));
                                    M2C_FIELD(var_r6, void **, 0xC) = (void *) (temp_r5_2 + M2C_FIELD(var_r6, void **, 0xC));
                                    M2C_FIELD(var_r6, void **, 0x10) = (void *) (temp_r5_2 + M2C_FIELD(var_r6, void **, 0x10));
                                    M2C_FIELD(var_r6, void **, 0x14) = (void *) (temp_r5_2 + M2C_FIELD(var_r6, void **, 0x14));
                                    M2C_FIELD(var_r6, void **, 0x18) = (void *) (temp_r5_2 + M2C_FIELD(var_r6, void **, 0x18));
                                    M2C_FIELD(var_r6, void **, 0x1C) = (void *) (temp_r5_2 + M2C_FIELD(var_r6, void **, 0x1C));
                                    var_r6 += 0x20;
                                    var_ctr -= 1;
                                } while (var_ctr != 0);
                            }
                        }
                        var_r10 = temp_r0_3 + (var_r4 * 4);
                        var_ctr_2 = temp_r3 - var_r4;
                        if (var_r4 < temp_r3) {
                            do {
                                *var_r10 += temp_r5_2;
                                var_r10 += 4;
                                var_ctr_2 -= 1;
                            } while (var_ctr_2 != 0);
                        }
                    }
                    var_r9 += M2C_FIELD(var_r9, s32 *, 4);
                } else {
                    var_r9 += temp_r0;
                }
                var_r7 += 2;
                goto loop_16;
            }
        }
        temp_r10 = lbl_80385DA8 * 4;
        *((u8 *)&lbl_802B2CD0 + 0x5A38 + temp_r10) = M2C_FIELD(&lbl_802B2CD0, s32 *, 0x5CB0);
        *((u8 *)&lbl_802B2CD0 + 0x5B74 + temp_r10) = lbl_80385DB4;
        lbl_80385DB4 += sp1C;
        lbl_80385DA8 += 1;
    } else {
        var_r30 = -1U;
        lbl_80385DB8 = 0x10;
    }
    if ((s32) lbl_80385DBC > 0) {
        temp_r4_2 = lbl_80385DBC - 1;
        var_r9_2 = (u8 *)&lbl_802B2CD0 + 0x5CB0;
        var_r7_2 = 0;
        var_r3 = temp_r4_2;
        if (temp_r4_2 > 0) {
            temp_r0_4 = (u32) temp_r4_2 >> 2U;
            var_ctr_3 = temp_r0_4;
            if (temp_r0_4 != 0) {
                do {
                    temp_r8 = (u8 *)&lbl_802B2CD0 + 0x5CB0 + ((var_r7_2 + 1) * 0x10);
                    M2C_FIELD(var_r9_2, s32 *, 0) = (s32) M2C_FIELD(temp_r8, s32 *, 0);
                    M2C_FIELD(var_r9_2, s32 *, 4) = (s32) M2C_FIELD(temp_r8, s32 *, 4);
                    M2C_FIELD(var_r9_2, s32 *, 8) = (s32) M2C_FIELD(temp_r8, s32 *, 8);
                    temp_r8_2 = (u8 *)&lbl_802B2CD0 + 0x5CB0 + ((var_r7_2 + 2) * 0x10);
                    temp_r5_3 = (var_r7_2 + 3) * 0x10;
                    M2C_FIELD(var_r9_2, s32 *, 0xC) = (s32) M2C_FIELD(temp_r8, s32 *, 0xC);
                    temp_r6 = var_r7_2 + 4;
                    var_r7_2 += 4;
                    M2C_FIELD(var_r9_2, s32 *, 0x10) = (s32) M2C_FIELD(temp_r8_2, s32 *, 0);
                    M2C_FIELD(var_r9_2, s32 *, 0x14) = (s32) M2C_FIELD(temp_r8_2, s32 *, 4);
                    M2C_FIELD(var_r9_2, s32 *, 0x18) = (s32) M2C_FIELD(temp_r8_2, s32 *, 8);
                    temp_r8_3 = (u8 *)&lbl_802B2CD0 + 0x5CB0 + temp_r5_3;
                    M2C_FIELD(var_r9_2, s32 *, 0x1C) = (s32) M2C_FIELD(temp_r8_2, s32 *, 0xC);
                    M2C_FIELD(var_r9_2, s32 *, 0x20) = (s32) M2C_FIELD(temp_r8_3, s32 *, 0);
                    M2C_FIELD(var_r9_2, s32 *, 0x24) = (s32) M2C_FIELD(temp_r8_3, s32 *, 4);
                    M2C_FIELD(var_r9_2, s32 *, 0x28) = (s32) M2C_FIELD(temp_r8_3, s32 *, 8);
                    temp_r8_4 = (u8 *)&lbl_802B2CD0 + 0x5CB0 + (temp_r6 * 0x10);
                    M2C_FIELD(var_r9_2, s32 *, 0x2C) = (s32) M2C_FIELD(temp_r8_3, s32 *, 0xC);
                    M2C_FIELD(var_r9_2, s32 *, 0x30) = (s32) M2C_FIELD(temp_r8_4, s32 *, 0);
                    M2C_FIELD(var_r9_2, s32 *, 0x34) = (s32) M2C_FIELD(temp_r8_4, s32 *, 4);
                    M2C_FIELD(var_r9_2, s32 *, 0x38) = (s32) M2C_FIELD(temp_r8_4, s32 *, 8);
                    M2C_FIELD(var_r9_2, s32 *, 0x3C) = (s32) M2C_FIELD(temp_r8_4, s32 *, 0xC);
                    var_r9_2 += 0x40;
                    var_ctr_3 -= 1;
                } while (var_ctr_3 != 0);
                var_r3 &= 3;
                if (var_r3 != 0) {
                    goto block_25;
                }
            } else {
block_25:
                var_ctr_4 = var_r3;
                do {
                    temp_r5_4 = (var_r7_2 + 1) * 0x10;
                    var_r7_2 += 1;
                    temp_r8_5 = (u8 *)&lbl_802B2CD0 + 0x5CB0 + temp_r5_4;
                    M2C_FIELD(var_r9_2, s32 *, 0) = (s32) M2C_FIELD(temp_r8_5, s32 *, 0);
                    M2C_FIELD(var_r9_2, s32 *, 4) = (s32) M2C_FIELD(temp_r8_5, s32 *, 4);
                    M2C_FIELD(var_r9_2, s32 *, 8) = (s32) M2C_FIELD(temp_r8_5, s32 *, 8);
                    M2C_FIELD(var_r9_2, s32 *, 0xC) = (s32) M2C_FIELD(temp_r8_5, s32 *, 0xC);
                    var_r9_2 += 0x10;
                    var_ctr_4 -= 1;
                } while (var_ctr_4 != 0);
            }
        }
        lbl_80385DBC = temp_r4_2;
    }
    return var_r30;
}
