#include "types.h"


u32 fn_801BC718(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    f64 *temp_r8_10;
    f64 *temp_r8_11;
    f64 *temp_r8_12;
    f64 *temp_r8_13;
    f64 *temp_r8_14;
    f64 *temp_r8_2;
    f64 *temp_r8_3;
    f64 *temp_r8_4;
    f64 *temp_r8_5;
    f64 *temp_r8_6;
    f64 *temp_r8_7;
    f64 *temp_r8_8;
    f64 *temp_r8_9;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 var_ctr;
    s32 __attribute__((aligned(16))) var_ctr_2;
    s32 var_r4;
    s32 var_r9;
    u32 temp_r0;
    u32 temp_r8;
    u32 var_r5;
    u8 *temp_r4;
    u8 *temp_r4_2;
    u8 *var_r3;
    u8 *var_r6;
    u8 *var_r7;

    *((s32 *) &var_r5) = arg2;
    var_r6 = M2C_FIELD(arg0, void **, 4);
    var_r7 = (unsigned char *) (arg1 + 4);
    var_r3 = M2C_FIELD(arg0, void **, 8);
    var_r9 = 0;
loop_1:
    var_r4 = M2C_FIELD(var_r7, s32 *, 0);
    temp_r8 = M2C_FIELD(var_r7, u32 *, 4);
    var_r7 += 8;
    if ((s32) var_r5 < 0) {
        goto block_6;
    }
    var_r6 += 0x80;
    temp_r0 = temp_r8 >> 3U;
    if (var_r4 & 0x1F) {
        goto block_4;
    }
    M2C_DCACHE_BLOCK_SETZERO(var_r4);
    temp_r0_2 = temp_r0 * 8;
    temp_r8_2 = (double *) (var_r4 + temp_r0_2);
    M2C_FIELD(var_r4, M2C_UNK *, 0) = (f64)(u32) M2C_FIELD(var_r3, u8 ***, 0);
    M2C_DCACHE_BLOCK_SETZERO(temp_r8_2);
    *temp_r8_2 = M2C_FIELD(var_r3, f64 *, 8);
    temp_r8_3 = temp_r8_2 + temp_r0_2;
    M2C_DCACHE_BLOCK_SETZERO(temp_r8_3);
    *temp_r8_3 = M2C_FIELD(var_r3, f64 *, 0x10);
    temp_r8_4 = temp_r8_3 + temp_r0_2;
    M2C_DCACHE_BLOCK_SETZERO(temp_r8_4);
    *temp_r8_4 = M2C_FIELD(var_r3, f64 *, 0x18);
    temp_r8_5 = temp_r8_4 + temp_r0_2;
    M2C_DCACHE_BLOCK_SETZERO(temp_r8_5);
    *temp_r8_5 = M2C_FIELD(var_r3, f64 *, 0x20);
    temp_r8_6 = temp_r8_5 + temp_r0_2;
    M2C_DCACHE_BLOCK_SETZERO(temp_r8_6);
    *temp_r8_6 = M2C_FIELD(var_r3, f64 *, 0x28);
    temp_r8_7 = temp_r8_6 + temp_r0_2;
    M2C_DCACHE_BLOCK_SETZERO(temp_r8_7);
    *temp_r8_7 = M2C_FIELD(var_r3, f64 *, 0x30);
    temp_r8_8 = temp_r8_7 + temp_r0_2;
    M2C_DCACHE_BLOCK_SETZERO(temp_r8_8);
    *temp_r8_8 = M2C_FIELD(var_r3, f64 *, 0x38);
    goto block_5;
block_4:
    temp_r0_3 = temp_r0 * 8;
    temp_r8_9 = (double *) (var_r4 + temp_r0_3);
    M2C_FIELD(var_r4, M2C_UNK *, 0) = (f64)(u32) M2C_FIELD(var_r3, u8 ***, 0);
    *temp_r8_9 = M2C_FIELD(var_r3, f64 *, 8);
    temp_r8_10 = temp_r8_9 + temp_r0_3;
    *temp_r8_10 = M2C_FIELD(var_r3, f64 *, 0x10);
    temp_r8_11 = temp_r8_10 + temp_r0_3;
    *temp_r8_11 = M2C_FIELD(var_r3, f64 *, 0x18);
    temp_r8_12 = temp_r8_11 + temp_r0_3;
    *temp_r8_12 = M2C_FIELD(var_r3, f64 *, 0x20);
    temp_r8_13 = temp_r8_12 + temp_r0_3;
    *temp_r8_13 = M2C_FIELD(var_r3, f64 *, 0x28);
    temp_r8_14 = temp_r8_13 + temp_r0_3;
    *temp_r8_14 = M2C_FIELD(var_r3, f64 *, 0x30);
    *(temp_r8_14 + temp_r0_3) = M2C_FIELD(var_r3, f64 *, 0x38);
block_5:
    var_r3 += 0x40;
    goto block_12;
block_6:
    if (var_r4 & ~0xFFFFFFE0) {
        goto block_10;
    }
    var_ctr = 4;
loop_8:
    M2C_DCACHE_BLOCK_SETZERO(var_r4);
    M2C_FIELD(var_r4, f64 *, 0) = (f64) ((f32) M2C_FIELD(var_r6, f64 *, 0) + (f32) M2C_FIELD(var_r3, f64 *, 0));
    M2C_FIELD(var_r4, f64 *, 2) = (f64) ((f32) M2C_FIELD(var_r6, f64 *, 4) + (f32) M2C_FIELD(var_r3, f64 *, 2));
    M2C_FIELD(var_r4, f64 *, 4) = (f64) ((f32) M2C_FIELD(var_r6, f64 *, 8) + (f32) M2C_FIELD(var_r3, f64 *, 4));
    M2C_FIELD(var_r4, f64 *, 6) = (f64) ((f32) M2C_FIELD(var_r6, f64 *, 0xC) + (f32) M2C_FIELD(var_r3, f64 *, 6));
    temp_r4 = (unsigned char *) (var_r4 + temp_r8);
    M2C_DCACHE_BLOCK_SETZERO(temp_r4);
    M2C_FIELD(temp_r4, f64 *, 0) = (f64) ((f32) M2C_FIELD(var_r6, f64 *, 0x10) + (f32) M2C_FIELD(var_r3, f64 *, 8));
    M2C_FIELD(temp_r4, f64 *, 2) = (f64) ((f32) M2C_FIELD(var_r6, f64 *, 0x14) + (f32) M2C_FIELD(var_r3, f64 *, 0xA));
    M2C_FIELD(temp_r4, f64 *, 4) = (f64) ((f32) M2C_FIELD(var_r6, f64 *, 0x18) + (f32) M2C_FIELD(var_r3, f64 *, 0xC));
    M2C_FIELD(temp_r4, f64 *, 6) = (f64) ((f32) M2C_FIELD(var_r6, f64 *, 0x1C) + (f32) M2C_FIELD(var_r3, f64 *, 0xE));
    var_r4 = (s32) (temp_r4 + temp_r8);
    var_r3 += 0x10;
    var_r6 += 0x20;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_8;
    }
    goto block_12;
block_10:
    var_ctr_2 = 4;
loop_11:
    M2C_FIELD(var_r4, f64 *, 0) = (f64) ((f32) M2C_FIELD(var_r6, f64 *, 0) + (f32) M2C_FIELD(var_r3, f64 *, 0));
    M2C_FIELD(var_r4, f64 *, 2) = (f64) ((f32) M2C_FIELD(var_r6, f64 *, 4) + (f32) M2C_FIELD(var_r3, f64 *, 2));
    M2C_FIELD(var_r4, f64 *, 4) = (f64) ((f32) M2C_FIELD(var_r6, f64 *, 8) + (f32) M2C_FIELD(var_r3, f64 *, 4));
    M2C_FIELD(var_r4, f64 *, 6) = (f64) ((f32) M2C_FIELD(var_r6, f64 *, 0xC) + (f32) M2C_FIELD(var_r3, f64 *, 6));
    temp_r4_2 = (unsigned char *) (var_r4 + temp_r8);
    M2C_FIELD(temp_r4_2, f64 *, 0) = (f64) ((f32) M2C_FIELD(var_r6, f64 *, 0x10) + (f32) M2C_FIELD(var_r3, f64 *, 8));
    M2C_FIELD(temp_r4_2, f64 *, 2) = (f64) ((f32) M2C_FIELD(var_r6, f64 *, 0x14) + (f32) M2C_FIELD(var_r3, f64 *, 0xA));
    M2C_FIELD(temp_r4_2, f64 *, 4) = (f64) ((f32) M2C_FIELD(var_r6, f64 *, 0x18) + (f32) M2C_FIELD(var_r3, f64 *, 0xC));
    M2C_FIELD(temp_r4_2, f64 *, 6) = (f64) ((f32) M2C_FIELD(var_r6, f64 *, 0x1C) + (f32) M2C_FIELD(var_r3, f64 *, 0xE));
    var_r4 = (s32) (temp_r4_2 + temp_r8);
    var_r3 += 0x10;
    var_r6 += 0x20;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_11;
    }
block_12:
    var_r9 += 1;
    var_r5 *= 2;
    if (var_r9 < 6) {
        goto loop_1;
    }
    return (u32) var_r3;
}
