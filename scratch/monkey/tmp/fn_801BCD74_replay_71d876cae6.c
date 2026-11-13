#include "types.h"


u32 fn_801BCD74(f32 farg0, f32 farg1, f32 farg2) {
    s32 temp_r6;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_r5;
    s32 var_r7;
    u32 var_r3;
    u8 *temp_r7;
    u8 *temp_r7_2;
    u8 *temp_r7_3;
    u8 *temp_r7_4;
    u8 *temp_r7_5;
    u8 *temp_r7_6;
    u8 *var_r4;

    var_r4 = (unsigned char *) (((s32)0) + 4);
    var_r5 = 6;
    do {
        var_r7 = M2C_FIELD(var_r4, s32 *, 0);
        temp_r6 = M2C_FIELD(var_r4, s32 *, 4);
        var_r4 += 8;
        if (!(var_r7 & 0x1F)) {
            var_ctr = 2;
            do {
                M2C_DCACHE_BLOCK_SETZERO(var_r7);
                M2C_FIELD(var_r7, f64 *, 0) = (f64) *((u8 *)0);
                M2C_FIELD(var_r7, f64 *, 2) = (f64) M2C_FIELD(((u8 *)0), f64 *, 4);
                M2C_FIELD(var_r7, f64 *, 4) = (f64) M2C_FIELD(((u8 *)0), f64 *, 8);
                M2C_FIELD(var_r7, f64 *, 6) = (f64) M2C_FIELD(((u8 *)0), f64 *, 0xC);
                temp_r7 = (unsigned char *) (var_r7 + temp_r6);
                M2C_DCACHE_BLOCK_SETZERO(temp_r7);
                M2C_FIELD(temp_r7, f64 *, 0) = (f64) M2C_FIELD(((u8 *)0), f64 *, 0x10);
                M2C_FIELD(temp_r7, f64 *, 2) = (f64) M2C_FIELD(((u8 *)0), f64 *, 0x14);
                M2C_FIELD(temp_r7, f64 *, 4) = (f64) M2C_FIELD(((u8 *)0), f64 *, 0x18);
                M2C_FIELD(temp_r7, f64 *, 6) = (f64) M2C_FIELD(((u8 *)0), f64 *, 0x1C);
                temp_r7_2 = temp_r7 + temp_r6;
                M2C_DCACHE_BLOCK_SETZERO(temp_r7_2);
                M2C_FIELD(temp_r7_2, f64 *, 0) = (f64) M2C_FIELD(((u8 *)0), f64 *, 0x20);
                M2C_FIELD(temp_r7_2, f64 *, 2) = (f64) M2C_FIELD(((u8 *)0), f64 *, 0x24);
                M2C_FIELD(temp_r7_2, f64 *, 4) = (f64) M2C_FIELD(((u8 *)0), f64 *, 0x28);
                M2C_FIELD(temp_r7_2, f64 *, 6) = (f64) M2C_FIELD(((u8 *)0), f64 *, 0x2C);
                temp_r7_3 = temp_r7_2 + temp_r6;
                M2C_DCACHE_BLOCK_SETZERO(temp_r7_3);
                M2C_FIELD(temp_r7_3, f64 *, 0) = (f64) M2C_FIELD(((u8 *)0), f64 *, 0x30);
                M2C_FIELD(temp_r7_3, f64 *, 2) = (f64) M2C_FIELD(((u8 *)0), f64 *, 0x34);
                M2C_FIELD(temp_r7_3, f64 *, 4) = (f64) M2C_FIELD(((u8 *)0), f64 *, 0x38);
                M2C_FIELD(temp_r7_3, f64 *, 6) = (f64) M2C_FIELD(((u8 *)0), f64 *, 0x3C);
                var_r7 = (s32) (temp_r7_3 + temp_r6);
                var_r3 = ((s32)0) + 0x40;
                var_ctr -= 1;
            } while (var_ctr != 0);
        } else {
            var_ctr_2 = 2;
            do {
                M2C_FIELD(var_r7, f64 *, 0) = (f64) *((u8 *)0);
                M2C_FIELD(var_r7, f64 *, 2) = (f64) M2C_FIELD(((u8 *)0), f64 *, 4);
                M2C_FIELD(var_r7, f64 *, 4) = (f64) M2C_FIELD(((u8 *)0), f64 *, 8);
                M2C_FIELD(var_r7, f64 *, 6) = (f64) M2C_FIELD(((u8 *)0), f64 *, 0xC);
                temp_r7_4 = (unsigned char *) (var_r7 + temp_r6);
                M2C_FIELD(temp_r7_4, f64 *, 0) = (f64) M2C_FIELD(((u8 *)0), f64 *, 0x10);
                M2C_FIELD(temp_r7_4, f64 *, 2) = (f64) M2C_FIELD(((u8 *)0), f64 *, 0x14);
                M2C_FIELD(temp_r7_4, f64 *, 4) = (f64) M2C_FIELD(((u8 *)0), f64 *, 0x18);
                M2C_FIELD(temp_r7_4, f64 *, 6) = (f64) M2C_FIELD(((u8 *)0), f64 *, 0x1C);
                temp_r7_5 = temp_r7_4 + temp_r6;
                M2C_FIELD(temp_r7_5, f64 *, 0) = (f64) M2C_FIELD(((u8 *)0), f64 *, 0x20);
                M2C_FIELD(temp_r7_5, f64 *, 2) = (f64) M2C_FIELD(((u8 *)0), f64 *, 0x24);
                M2C_FIELD(temp_r7_5, f64 *, 4) = (f64) M2C_FIELD(((u8 *)0), f64 *, 0x28);
                M2C_FIELD(temp_r7_5, f64 *, 6) = (f64) M2C_FIELD(((u8 *)0), f64 *, 0x2C);
                temp_r7_6 = temp_r7_5 + temp_r6;
                M2C_FIELD(temp_r7_6, f64 *, 0) = (f64) M2C_FIELD(((u8 *)0), f64 *, 0x30);
                M2C_FIELD(temp_r7_6, f64 *, 2) = (f64) M2C_FIELD(((u8 *)0), f64 *, 0x34);
                M2C_FIELD(temp_r7_6, f64 *, 4) = (f64) M2C_FIELD(((u8 *)0), f64 *, 0x38);
                M2C_FIELD(temp_r7_6, f64 *, 6) = (f64) M2C_FIELD(((u8 *)0), f64 *, 0x3C);
                var_r7 = (s32) (temp_r7_6 + temp_r6);
                var_r3 = ((s32)0) + 0x40;
                var_ctr_2 -= 1;
            } while (var_ctr_2 != 0);
        }
        var_r5 -= 1;
    } while (var_r5 > 0);
    return var_r3;
}
