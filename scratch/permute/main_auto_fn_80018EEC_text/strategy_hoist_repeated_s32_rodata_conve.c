#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8029B8D0;
extern s32 lbl_80385BDC;
extern s32 lbl_80385BE4;
extern s32 lbl_80385C08;
extern s32 lbl_80385C10;
extern s32 lbl_80385C14;
extern s32 lbl_80385C18;
extern s32 lbl_80385C28;

void fn_80018EEC(u32 arg0) {
    u16 s0;
    M2C_UNK spC;
    u16 sp8;
    s32 temp_r4;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r6;
    s32 var_ctr_2;
    s32 var_r3;
    s32 var_r7;
    u32 temp_r0;
    u32 temp_r30;
    u32 var_ctr;
    void *temp_r8;
    void *temp_r8_2;
    void *temp_r8_3;
    u8 *var_r9;

    u8 *sp20;
    u8 *sp44;
    __typeof__(fn_8001A598((s32) arg0, &spC)) __m2c_bw1;
    __typeof__(fn_8018CF2C(temp_r30, lbl_80385BDC + lbl_80385BE4, (u32) &sp8)) __m2c_bw2;
    if ((s32) lbl_80385C18 <= 0) {
        return;
    }
    __m2c_bw1 = (fn_8001A598((s32) arg0, &spC));
    fn_8001747C((*( f32 *)(void *)&__m2c_bw1), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    if ((u32) sp44 == 3) {
        temp_r30 = lbl_80385C08 + lbl_80385C10;
        __m2c_bw2 = (fn_8018CF2C(temp_r30, lbl_80385BDC + lbl_80385BE4, (u32) &sp8));
        fn_8001747C((*( f32 *)(void *)&__m2c_bw2), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        *((u8 *)&lbl_8029B8D0 + 0x260 + (lbl_80385C14 * 2)) = M2C_FIELD(&lbl_8029B8D0, s32 *, 0x4CC);
        *((u8 *)&lbl_8029B8D0 + 0x2FC + (sp8 * 2)) = M2C_FIELD(&lbl_8029B8D0, s32 *, 0x4CC);
        *((u8 *)&lbl_8029B8D0 + 0x398 + (M2C_FIELD(&lbl_8029B8D0, s32 *, 0x4CC) * 4)) = temp_r30;
        lbl_80385C10 += (int) sp20;
        lbl_80385C14 += 1;
        do {

        } while (fn_8018D214((s32) (u16) M2C_FIELD(&lbl_8029B8D0, s32 *, 0x4CC), &sp8) != 0);
    } else {
        lbl_80385C28 = 0x80;
    }
    if (a = (s32) lbl_80385C18;   /* once, before the first call that uses it */ > 0) {
        temp_r4 = lbl_80385C18 - 1;
        var_r9 = (u8 *)&lbl_8029B8D0 + 0x4CC;
        var_r7 = 0;
        var_r3 = temp_r4;
        if ((temp_r4 > 0) != 0) {
            temp_r0 = (u32) temp_r4 >> 1U;
            var_ctr = temp_r0;
            if (temp_r0 != 0) {
                do {
                    temp_r5 = (var_r7 + 1) * 0x1C;
                    temp_r6 = var_r7 + 2;
                    var_r7 += 2;
                    temp_r8 = (u8 *)&lbl_8029B8D0 + 0x4CC + temp_r5;
                    M2C_FIELD(var_r9, s32 *, 0) = (s32) M2C_FIELD(temp_r8, s32 *, 0);
                    M2C_FIELD(var_r9, s32 *, 4) = (s32) M2C_FIELD(temp_r8, s32 *, 4);
                    M2C_FIELD(var_r9, s32 *, 8) = (s32) M2C_FIELD(temp_r8, s32 *, 8);
                    M2C_FIELD(var_r9, s32 *, 0xC) = (s32) M2C_FIELD(temp_r8, s32 *, 0xC);
                    M2C_FIELD(var_r9, s32 *, 0x10) = (s32) M2C_FIELD(temp_r8, s32 *, 0x10);
                    M2C_FIELD(var_r9, s32 *, 0x14) = (s32) M2C_FIELD(temp_r8, s32 *, 0x14);
                    temp_r8_2 = (u8 *)&lbl_8029B8D0 + 0x4CC + (temp_r6 * 0x1C);
                    M2C_FIELD(var_r9, s32 *, 0x18) = (s32) M2C_FIELD(temp_r8, s32 *, 0x18);
                    M2C_FIELD(var_r9, s32 *, 0x1C) = (s32) M2C_FIELD(temp_r8_2, s32 *, 0);
                    M2C_FIELD(var_r9, s32 *, 0x20) = (s32) M2C_FIELD(temp_r8_2, s32 *, 4);
                    M2C_FIELD(var_r9, s32 *, 0x24) = (s32) M2C_FIELD(temp_r8_2, s32 *, 8);
                    M2C_FIELD(var_r9, s32 *, 0x28) = (s32) M2C_FIELD(temp_r8_2, s32 *, 0xC);
                    M2C_FIELD(var_r9, s32 *, 0x2C) = (s32) M2C_FIELD(temp_r8_2, s32 *, 0x10);
                    M2C_FIELD(var_r9, s32 *, 0x30) = (s32) M2C_FIELD(temp_r8_2, s32 *, 0x14);
                    M2C_FIELD(var_r9, s32 *, 0x34) = (s32) M2C_FIELD(temp_r8_2, s32 *, 0x18);
                    var_r9 += 0x38;
                    var_ctr -= 1;
                } while (var_ctr != 0);
                var_r3 &= 1;
                if (var_r3 != 0) {
                    goto block_12;
                }
            } else {
block_12:
                var_ctr_2 = var_r3;
                do {
                    temp_r5_2 = (var_r7 + 1) * 0x1C;
                    var_r7 += 1;
                    temp_r8_3 = (u8 *)&lbl_8029B8D0 + 0x4CC + temp_r5_2;
                    M2C_FIELD(var_r9, s32 *, 0) = (s32) M2C_FIELD(temp_r8_3, s32 *, 0);
                    M2C_FIELD(var_r9, s32 *, 4) = (s32) M2C_FIELD(temp_r8_3, s32 *, 4);
                    M2C_FIELD(var_r9, s32 *, 8) = (s32) M2C_FIELD(temp_r8_3, s32 *, 8);
                    M2C_FIELD(var_r9, s32 *, 0xC) = (s32) M2C_FIELD(temp_r8_3, s32 *, 0xC);
                    M2C_FIELD(var_r9, s32 *, 0x10) = (s32) M2C_FIELD(temp_r8_3, s32 *, 0x10);
                    M2C_FIELD(var_r9, s32 *, 0x14) = (s32) M2C_FIELD(temp_r8_3, s32 *, 0x14);
                    M2C_FIELD(var_r9, s32 *, 0x18) = (s32) M2C_FIELD(temp_r8_3, s32 *, 0x18);
                    var_r9 += 0x1C;
                    var_ctr_2 -= 1;
                } while (var_ctr_2 != 0);
            }
        }
        lbl_80385C18 = temp_r4;
    }
}
