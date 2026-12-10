#include "types.h"

extern void memset(void *, int, unsigned int);
extern s32 fn_8003AE70(void *);
extern void *fn_8003C9F8(void *);
extern f32 lbl_80385B08;
extern f32 lbl_4_rodata_118;
extern f32 lbl_4_rodata_120;

void fn_4_2A68(u8 * __restrict arg0) {
    u8 *self = arg0;
    s32 sp8[12];
    s32 *var_r29;
    s32 *var_r30;
    u8 *var_r26;
    u16 temp_r25;
    s32 var_r28;
    s32 var_r31;
    s32 var_r29_2;
    u8 *var_r31_2;
    u8 *var_r25_2;
    s32 i;
    s32 var_r7;
    s32 var_r6;
    s32 var_r8;
    u8 *var_r3_3;
    u8 *temp_r5;
    s32 count;
    u8 *r3;

    var_r28 = 0;
    memset(sp8, 0, 0x30);
    var_r30 = sp8;
    var_r26 = *(u8 **)(self + 0x18);
    temp_r25 = *(u16 *)(self + 8);
    var_r29 = var_r30;
    var_r31 = 0;

    while (var_r31 < (s32)temp_r25) {
        if ((*(u8 *)(var_r26 + 5) & 0x10) && fn_8003AE70(var_r26) != 0) {
            var_r28 += 1;
            *var_r29 = (s32)var_r26;
            var_r29 += 1;
            if (var_r28 >= 0xC) {
                break;
            }
        }
        var_r26 = fn_8003C9F8(var_r26);
        var_r31 += 1;
    }

    var_r29_2 = 0;
    var_r31_2 = self;
    while (var_r29_2 < 8) {
        r3 = *(u8 **)(var_r31_2 + 0x38);
        if (r3 == 0 || *(u32 *)r3 != *(u32 *)(var_r31_2 + 0x3C)) {
            r3 = 0;
        }
        var_r25_2 = r3;
        if (var_r25_2 != 0) {
            if (fn_8003AE70(var_r25_2) != 0) {
                s32 *var_r3_2 = var_r30;
                s32 var_r4 = 0;
                s32 var_ctr = var_r28;
                if (var_r28 > 0) {
                    do {
                        if ((u8 *)*var_r3_2 == var_r25_2) {
                            sp8[var_r4] = 0;
                            goto found;
                        }
                        var_r3_2 += 1;
                        var_r4 += 1;
                    } while (--var_ctr != 0);
                found:;
                }
                {
                    f32 f2 = *(f32 *)(var_r31_2 + 0x40);
                    f32 f1 = lbl_80385B08;
                    f32 f0 = lbl_4_rodata_118;
                    f1 = f2 - f1;
                    *(f32 *)(var_r31_2 + 0x40) = f1;
                    if (*(f32 *)(var_r31_2 + 0x40) <= f0) {
                        u8 *tmp = var_r25_2;
                        var_r25_2 = 0;
                        tmp[0xF9] = 1;
                    }
                }
            } else {
                var_r25_2 = 0;
            }
        }
        if (var_r25_2 == 0) {
            *(u32 *)(var_r31_2 + 0x38) = 0;
        }
        var_r29_2 += 1;
        var_r31_2 += 0xC;
    }

    var_r7 = 0;
    var_r6 = 0;
    while ((var_r6 - var_r28) < 0) {
        u8 *temp_r4 = (u8 *)var_r30[0];
        if (temp_r4 != 0) {
            var_r8 = var_r7;
            var_r3_3 = self + (var_r7 * 0xC);
            if (var_r7 < 8) {
                s32 var_ctr_2 = 8 - var_r7;
                do {
                    if (*(u32 *)(var_r3_3 + 0x38) == 0) {
                        temp_r5 = self + (var_r8 * 0xC);
                        *(u8 **)(temp_r5 + 0x38) = temp_r4;
                        if (temp_r4 != 0) {
                            *(u32 *)(temp_r5 + 0x3C) = *(u32 *)temp_r4;
                        }
                        var_r7 = var_r8 + 1;
                        *(f32 *)(temp_r5 + 0x40) = lbl_4_rodata_120;
                        goto next3;
                    }
                    var_r3_3 += 0xC;
                    var_r8 += 1;
                } while (--var_ctr_2 != 0);
            }
        }
    next3:
        var_r30 += 1;
        var_r6 += 1;
    }
}
