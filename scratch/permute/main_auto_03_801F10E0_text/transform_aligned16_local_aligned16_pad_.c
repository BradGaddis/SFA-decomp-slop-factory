#include "types.h"

typedef struct S_auto_03_801F10E0_text_0 {
    u8 __attribute__((aligned(16))) pad_000[0x284];
    u8 * f_284;
} S_auto_03_801F10E0_text_0;
typedef struct S_auto_03_801F10E0_text_1 {
    u8 * f_000;
} S_auto_03_801F10E0_text_1;

s32 fn_801F10E0(S_auto_03_801F10E0_text_0 *arg0, S_auto_03_801F10E0_text_1 *arg1, f64 *arg4) {
    f64 *var_r6;
    f64 *var_r6_2;
    f64 *var_r7;
    f64 *var_r7_3;
    f64 *var_r9;
    f64 temp_f0;
    f64 temp_f0_2;
    f64 temp_f0_3;
    f64 temp_f0_4;
    s32 *var_r5_3;
    s32 temp_r0_4;
    s32 temp_r0_6;
    s32 temp_r0_7;
    s32 temp_r4;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r5_3;
    s32 temp_r6;
    u16 temp_r0;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r0_5;
    u32 var_ctr;
    u32 var_ctr_2;
    u32 var_ctr_3;
    u32 var_ctr_4;
    u32 var_ctr_5;
    u32 var_ctr_6;
    u32 var_r4;
    u32 var_r5;
    u32 var_r5_2;
    u8 *temp_r8;
    u8 *var_r6_3;
    u8 *var_r7_2;

    var_r7 = arg4;
    temp_r0 = *arg1->f_000;
    temp_r8 = (unsigned char *)(*arg0->f_284);
    temp_r5 = (temp_r0 >> 1U) & 1;
    temp_r6 = (temp_r0 >> 6U) & 0x1F;
    if (temp_r5 != 0) {
        var_r7 = (double *)(temp_r8 - (temp_r6 * 0x10));
        var_r9 = var_r7;
    } else {
        var_r9 = (double *)(temp_r8 - (temp_r6 * 8));
    }
    if (temp_r5 != 0) {
        temp_r5_2 = 0x20 - temp_r6;
        var_r6 = var_r7;
        var_r5 = 0x20 - temp_r5_2;
        var_r7_2 = (unsigned char *)(arg0 + (temp_r5_2 * 0x10));
        if (temp_r5_2 < 0x20) {
            temp_r0_2 = var_r5 >> 2U;
            var_ctr = temp_r0_2;
            if (temp_r0_2 != 0) {
                do {
                    M2C_FIELD(var_r7_2, f32 *, 8) = (f32) M2C_FIELD(var_r6, f32 *, 8);
                    M2C_FIELD(var_r7_2, f32 *, 0xC) = (f32) M2C_FIELD(var_r6, f32 *, 0xC);
                    M2C_FIELD(var_r7_2, f64 *, 0) = (f64) M2C_FIELD(var_r6, f64 *, 0);
                    M2C_FIELD(var_r7_2, f32 *, 0x18) = (f32) M2C_FIELD(var_r6, f32 *, 0x18);
                    M2C_FIELD(var_r7_2, f32 *, 0x1C) = (f32) M2C_FIELD(var_r6, f32 *, 0x1C);
                    M2C_FIELD(var_r7_2, f64 *, 0x10) = (f64) M2C_FIELD(var_r6, f64 *, 0x10);
                    M2C_FIELD(var_r7_2, f32 *, 0x28) = (f32) M2C_FIELD(var_r6, f32 *, 0x28);
                    M2C_FIELD(var_r7_2, f32 *, 0x2C) = (f32) M2C_FIELD(var_r6, f32 *, 0x2C);
                    M2C_FIELD(var_r7_2, f64 *, 0x20) = (f64) M2C_FIELD(var_r6, f64 *, 0x20);
                    M2C_FIELD(var_r7_2, f32 *, 0x38) = (f32) M2C_FIELD(var_r6, f32 *, 0x38);
                    M2C_FIELD(var_r7_2, f32 *, 0x3C) = (f32) M2C_FIELD(var_r6, f32 *, 0x3C);
                    temp_f0 = M2C_FIELD(var_r6, f64 *, 0x30);
                    var_r6 += 0x40;
                    M2C_FIELD(var_r7_2, f64 *, 0x30) = temp_f0;
                    var_r7_2 += 0x40;
                    var_ctr -= 1;
                } while (var_ctr != 0);
                var_r5 &= 3;
                if (var_r5 != 0) {
                    goto block_8;
                }
            } else {
block_8:
                var_ctr_2 = var_r5;
                do {
                    M2C_FIELD(var_r7_2, f32 *, 8) = (f32) M2C_FIELD(var_r6, f32 *, 8);
                    M2C_FIELD(var_r7_2, f32 *, 0xC) = (f32) M2C_FIELD(var_r6, f32 *, 0xC);
                    temp_f0_2 = M2C_FIELD(var_r6, f64 *, 0);
                    var_r6 += 0x10;
                    M2C_FIELD(var_r7_2, f64 *, 0) = temp_f0_2;
                    var_r7_2 += 0x10;
                    var_ctr_2 -= 1;
                } while (var_ctr_2 != 0);
            }
        }
    } else {
        temp_r5_3 = 0x20 - temp_r6;
        var_r6_2 = var_r9;
        var_r5_2 = 0x20 - temp_r5_3;
        var_r7_3 = (double *)(arg0 + (temp_r5_3 * 0x10));
        if ((temp_r5_3 < 0x20) != 0) {
            temp_r0_3 = var_r5_2 >> 3U;
            var_ctr_3 = temp_r0_3;
            if (temp_r0_3 != 0) {
                do {
                    M2C_FIELD(var_r7_3, f64 *, 0) = M2C_FIELD(var_r6_2, f64 *, 0);
                    M2C_FIELD(var_r7_3, f64 *, 0x10) = (f64) M2C_FIELD(var_r6_2, f64 *, 8);
                    M2C_FIELD(var_r7_3, f64 *, 0x20) = (f64) M2C_FIELD(var_r6_2, f64 *, 0x10);
                    M2C_FIELD(var_r7_3, f64 *, 0x30) = (f64) M2C_FIELD(var_r6_2, f64 *, 0x18);
                    M2C_FIELD(var_r7_3, f64 *, 0x40) = (f64) M2C_FIELD(var_r6_2, f64 *, 0x20);
                    M2C_FIELD(var_r7_3, f64 *, 0x50) = (f64) M2C_FIELD(var_r6_2, f64 *, 0x28);
                    M2C_FIELD(var_r7_3, f64 *, 0x60) = (f64) M2C_FIELD(var_r6_2, f64 *, 0x30);
                    temp_f0_3 = M2C_FIELD(var_r6_2, f64 *, 0x38);
                    var_r6_2 += 0x40;
                    M2C_FIELD(var_r7_3, f64 *, 0x70) = temp_f0_3;
                    var_r7_3 += 0x80;
                    var_ctr_3 -= 1;
                } while (var_ctr_3 != 0);
                var_r5_2 &= 7;
                if (var_r5_2 != 0) {
                    goto block_15;
                }
            } else {
block_15:
                var_ctr_4 = var_r5_2;
                do {
                    temp_f0_4 = *var_r6_2;
                    var_r6_2 += 8;
                    *var_r7_3 = temp_f0_4;
                    var_r7_3 += 0x10;
                    var_ctr_4 -= 1;
                } while (var_ctr_4 != 0);
            }
        }
    }
    temp_r0_4 = (s32) *arg1->f_000 >> 0xB;
    temp_r4 = 0x20 - temp_r0_4;
    var_r5_3 = (int *)(var_r9 - (temp_r0_4 * 4));
    var_r4 = 0x20 - temp_r4;
    var_r6_3 = (unsigned char *)(arg0 + (temp_r4 * 4));
    if (temp_r4 < 0x20) {
        temp_r0_5 = var_r4 >> 3U;
        var_ctr_5 = temp_r0_5;
        if (temp_r0_5 != 0) {
            do {
                M2C_FIELD(var_r6_3, s32 *, 0x200) = (s32) M2C_FIELD(var_r5_3, s32 *, 0);
                M2C_FIELD(var_r6_3, s32 *, 0x204) = (s32) M2C_FIELD(var_r5_3, s32 *, 4);
                M2C_FIELD(var_r6_3, s32 *, 0x208) = (s32) M2C_FIELD(var_r5_3, s32 *, 8);
                M2C_FIELD(var_r6_3, s32 *, 0x20C) = (s32) M2C_FIELD(var_r5_3, s32 *, 0xC);
                M2C_FIELD(var_r6_3, s32 *, 0x210) = (s32) M2C_FIELD(var_r5_3, s32 *, 0x10);
                M2C_FIELD(var_r6_3, s32 *, 0x214) = (s32) M2C_FIELD(var_r5_3, s32 *, 0x14);
                M2C_FIELD(var_r6_3, s32 *, 0x218) = (s32) M2C_FIELD(var_r5_3, s32 *, 0x18);
                temp_r0_6 = M2C_FIELD(var_r5_3, s32 *, 0x1C);
                var_r5_3 += 0x20;
                M2C_FIELD(var_r6_3, s32 *, 0x21C) = temp_r0_6;
                var_r6_3 += 0x20;
                var_ctr_5 -= 1;
            } while (var_ctr_5 != 0);
            var_r4 &= 7;
            if (var_r4 != 0) {
                goto block_21;
            }
        } else {
block_21:
            var_ctr_6 = var_r4;
            do {
                temp_r0_7 = *var_r5_3;
                var_r5_3 += 4;
                M2C_FIELD(var_r6_3, s32 *, 0x200) = temp_r0_7;
                var_r6_3 += 4;
                var_ctr_6 -= 1;
            } while (var_ctr_6 != 0);
        }
    }
    arg0->f_284 = temp_r8;
    return M2C_FIELD(temp_r8, s32 *, 4);
}
