#include "types.h"

__declspec(section ".data") extern f64 lbl_8021A2F8;

u32 fn_801BC320(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    f32 temp_f8;
    s32 temp_r6;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_ctr_3;
    s32 var_ctr_4;
    s32 var_r10;
    s32 var_r4;
    u32 var_r5;
    u8 *temp_r4;
    u8 *temp_r4_2;
    u8 *temp_r4_3;
    u8 *temp_r4_4;
    u8 *var_r3;
    u8 *var_r7;
    u8 *var_r8;
    u8 *var_r9;

    var_r5 = arg2;
    var_r8 = M2C_FIELD(arg0, void **, 4);
    var_r7 = M2C_FIELD(arg0, void **, 8);
    var_r9 = (unsigned char *) (arg1 + 4);
    var_r3 = M2C_FIELD(arg0, void **, 0xC);
    var_r10 = 0;
    temp_f8 = M2C_PS_MERGE11(lbl_8021A2F8, lbl_8021A2F8);
    do {
        var_r4 = M2C_FIELD(var_r9, s32 *, 0);
        temp_r6 = M2C_FIELD(var_r9, s32 *, 4);
        var_r9 += 8;
        if ((s32) var_r5 >= 0) {
            if (!(var_r4 & 0x1F)) {
                var_ctr = 4;
                var_r8 += 0x80;
                do {
                    M2C_DCACHE_BLOCK_SETZERO(var_r4);
                    M2C_FIELD(var_r4, f64 *, 0) = (f64) ((f32) M2C_FIELD(var_r7, f64 *, 0) + (f32) M2C_FIELD(var_r3, f64 *, 0) + temp_f8);
                    M2C_FIELD(var_r4, f64 *, 2) = (f64) ((f32) M2C_FIELD(var_r7, f64 *, 2) + (f32) M2C_FIELD(var_r3, f64 *, 2) + temp_f8);
                    M2C_FIELD(var_r4, f64 *, 4) = (f64) ((f32) M2C_FIELD(var_r7, f64 *, 4) + (f32) M2C_FIELD(var_r3, f64 *, 4) + temp_f8);
                    M2C_FIELD(var_r4, f64 *, 6) = (f64) ((f32) M2C_FIELD(var_r7, f64 *, 6) + (f32) M2C_FIELD(var_r3, f64 *, 6) + temp_f8);
                    temp_r4 = (unsigned char *) (var_r4 + temp_r6);
                    M2C_DCACHE_BLOCK_SETZERO(temp_r4);
                    M2C_FIELD(temp_r4, f64 *, 0) = (f64) ((f32) M2C_FIELD(var_r7, f64 *, 8) + (f32) M2C_FIELD(var_r3, f64 *, 8) + temp_f8);
                    M2C_FIELD(temp_r4, f64 *, 2) = (f64) ((f32) M2C_FIELD(var_r7, f64 *, 0xA) + (f32) M2C_FIELD(var_r3, f64 *, 0xA) + temp_f8);
                    M2C_FIELD(temp_r4, f64 *, 4) = (f64) ((f32) M2C_FIELD(var_r7, f64 *, 0xC) + (f32) M2C_FIELD(var_r3, f64 *, 0xC) + temp_f8);
                    M2C_FIELD(temp_r4, f64 *, 6) = (f64) ((f32) M2C_FIELD(var_r7, f64 *, 0xE) + (f32) M2C_FIELD(var_r3, f64 *, 0xE) + temp_f8);
                    var_r4 = (s32) (temp_r4 + temp_r6);
                    var_r7 += 0x10;
                    var_r3 += 0x10;
                    var_ctr -= 1;
                } while (var_ctr != 0);
            } else {
                var_ctr_2 = 4;
                var_r8 += 0x80;
                do {
                    M2C_FIELD(var_r4, f64 *, 0) = (f64) ((f32) M2C_FIELD(var_r7, f64 *, 0) + (f32) M2C_FIELD(var_r3, f64 *, 0) + temp_f8);
                    M2C_FIELD(var_r4, f64 *, 2) = (f64) ((f32) M2C_FIELD(var_r7, f64 *, 2) + (f32) M2C_FIELD(var_r3, f64 *, 2) + temp_f8);
                    M2C_FIELD(var_r4, f64 *, 4) = (f64) ((f32) M2C_FIELD(var_r7, f64 *, 4) + (f32) M2C_FIELD(var_r3, f64 *, 4) + temp_f8);
                    M2C_FIELD(var_r4, f64 *, 6) = (f64) ((f32) M2C_FIELD(var_r7, f64 *, 6) + (f32) M2C_FIELD(var_r3, f64 *, 6) + temp_f8);
                    temp_r4_2 = (unsigned char *) (var_r4 + temp_r6);
                    M2C_FIELD(temp_r4_2, f64 *, 0) = (f64) ((f32) M2C_FIELD(var_r7, f64 *, 8) + (f32) M2C_FIELD(var_r3, f64 *, 8) + temp_f8);
                    M2C_FIELD(temp_r4_2, f64 *, 2) = (f64) ((f32) M2C_FIELD(var_r7, f64 *, 0xA) + (f32) M2C_FIELD(var_r3, f64 *, 0xA) + temp_f8);
                    M2C_FIELD(temp_r4_2, f64 *, 4) = (f64) ((f32) M2C_FIELD(var_r7, f64 *, 0xC) + (f32) M2C_FIELD(var_r3, f64 *, 0xC) + temp_f8);
                    M2C_FIELD(temp_r4_2, f64 *, 6) = (f64) ((f32) M2C_FIELD(var_r7, f64 *, 0xE) + (f32) M2C_FIELD(var_r3, f64 *, 0xE) + temp_f8);
                    var_r4 = (s32) (temp_r4_2 + temp_r6);
                    var_r7 += 0x10;
                    var_r3 += 0x10;
                    var_ctr_2 -= 1;
                } while (var_ctr_2 != 0);
            }
        } else if (!(var_r4 & 0x1F)) {
            var_ctr_3 = 4;
            do {
                M2C_DCACHE_BLOCK_SETZERO(var_r4);
                M2C_FIELD(var_r4, f64 *, 0) = (f64) ((f32) M2C_FIELD(var_r7, f64 *, 0) + (f32) M2C_FIELD(var_r3, f64 *, 0) + temp_f8 + (f32) M2C_FIELD(var_r8, f64 *, 0));
                M2C_FIELD(var_r4, f64 *, 2) = (f64) ((f32) M2C_FIELD(var_r7, f64 *, 2) + (f32) M2C_FIELD(var_r3, f64 *, 2) + temp_f8 + (f32) M2C_FIELD(var_r8, f64 *, 4));
                M2C_FIELD(var_r4, f64 *, 4) = (f64) ((f32) M2C_FIELD(var_r7, f64 *, 4) + (f32) M2C_FIELD(var_r3, f64 *, 4) + temp_f8 + (f32) M2C_FIELD(var_r8, f64 *, 8));
                M2C_FIELD(var_r4, f64 *, 6) = (f64) ((f32) M2C_FIELD(var_r7, f64 *, 6) + (f32) M2C_FIELD(var_r3, f64 *, 6) + temp_f8 + (f32) M2C_FIELD(var_r8, f64 *, 0xC));
                temp_r4_3 = (unsigned char *) (var_r4 + temp_r6);
                M2C_DCACHE_BLOCK_SETZERO(temp_r4_3);
                M2C_FIELD(temp_r4_3, f64 *, 0) = (f64) ((f32) M2C_FIELD(var_r7, f64 *, 8) + (f32) M2C_FIELD(var_r3, f64 *, 8) + temp_f8 + (f32) M2C_FIELD(var_r8, f64 *, 0x10));
                M2C_FIELD(temp_r4_3, f64 *, 2) = (f64) ((f32) M2C_FIELD(var_r7, f64 *, 0xA) + (f32) M2C_FIELD(var_r3, f64 *, 0xA) + temp_f8 + (f32) M2C_FIELD(var_r8, f64 *, 0x14));
                M2C_FIELD(temp_r4_3, f64 *, 4) = (f64) ((f32) M2C_FIELD(var_r7, f64 *, 0xC) + (f32) M2C_FIELD(var_r3, f64 *, 0xC) + temp_f8 + (f32) M2C_FIELD(var_r8, f64 *, 0x18));
                M2C_FIELD(temp_r4_3, f64 *, 6) = (f64) ((f32) M2C_FIELD(var_r7, f64 *, 0xE) + (f32) M2C_FIELD(var_r3, f64 *, 0xE) + temp_f8 + (f32) M2C_FIELD(var_r8, f64 *, 0x1C));
                var_r4 = (s32) (temp_r4_3 + temp_r6);
                var_r7 += 0x10;
                var_r3 += 0x10;
                var_r8 += 0x20;
                var_ctr_3 -= 1;
            } while (var_ctr_3 != 0);
        } else {
            var_ctr_4 = 4;
            do {
                M2C_FIELD(var_r4, f64 *, 0) = (f64) ((f32) M2C_FIELD(var_r7, f64 *, 0) + (f32) M2C_FIELD(var_r3, f64 *, 0) + temp_f8 + (f32) M2C_FIELD(var_r8, f64 *, 0));
                M2C_FIELD(var_r4, f64 *, 2) = (f64) ((f32) M2C_FIELD(var_r7, f64 *, 2) + (f32) M2C_FIELD(var_r3, f64 *, 2) + temp_f8 + (f32) M2C_FIELD(var_r8, f64 *, 4));
                M2C_FIELD(var_r4, f64 *, 4) = (f64) ((f32) M2C_FIELD(var_r7, f64 *, 4) + (f32) M2C_FIELD(var_r3, f64 *, 4) + temp_f8 + (f32) M2C_FIELD(var_r8, f64 *, 8));
                M2C_FIELD(var_r4, f64 *, 6) = (f64) ((f32) M2C_FIELD(var_r7, f64 *, 6) + (f32) M2C_FIELD(var_r3, f64 *, 6) + temp_f8 + (f32) M2C_FIELD(var_r8, f64 *, 0xC));
                temp_r4_4 = (unsigned char *) (var_r4 + temp_r6);
                M2C_FIELD(temp_r4_4, f64 *, 0) = (f64) ((f32) M2C_FIELD(var_r7, f64 *, 8) + (f32) M2C_FIELD(var_r3, f64 *, 8) + temp_f8 + (f32) M2C_FIELD(var_r8, f64 *, 0x10));
                M2C_FIELD(temp_r4_4, f64 *, 2) = (f64) ((f32) M2C_FIELD(var_r7, f64 *, 0xA) + (f32) M2C_FIELD(var_r3, f64 *, 0xA) + temp_f8 + (f32) M2C_FIELD(var_r8, f64 *, 0x14));
                M2C_FIELD(temp_r4_4, f64 *, 4) = (f64) ((f32) M2C_FIELD(var_r7, f64 *, 0xC) + (f32) M2C_FIELD(var_r3, f64 *, 0xC) + temp_f8 + (f32) M2C_FIELD(var_r8, f64 *, 0x18));
                M2C_FIELD(temp_r4_4, f64 *, 6) = (f64) ((f32) M2C_FIELD(var_r7, f64 *, 0xE) + (f32) M2C_FIELD(var_r3, f64 *, 0xE) + temp_f8 + (f32) M2C_FIELD(var_r8, f64 *, 0x1C));
                var_r4 = (s32) (temp_r4_4 + temp_r6);
                var_r7 += 0x10;
                var_r3 += 0x10;
                var_r8 += 0x20;
                var_ctr_4 -= 1;
            } while (var_ctr_4 != 0);
        }
        var_r10 += 1;
        var_r5 *= 2;
    } while (var_r10 < 6);
    return (u32) var_r3;
}
