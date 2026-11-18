#include "types.h"

extern "C" u32 fn_8016F1AC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    f32 temp_f16;
    f32 temp_f17;
    f32 temp_f18;
    f32 __attribute__((aligned(16))) temp_f19;
    f64 temp_f0;
    f64 temp_f1;
    f64 temp_f23;
    f64 temp_f2;
    f64 temp_f3;
    f64 temp_f4;
    f64 temp_f5;
    f64 var_f10;
    f64 var_f8;
    f64 var_f9;
    u32 var_ctr;
    u32 var_r6;
    u8 *temp_r5;
    u8 *temp_r5_2;
    u8 *temp_r5_3;
    u8 *temp_r5_4;
    u8 *temp_r5_5;
    u8 *var_r5;
    u8 *var_r7;

    var_r6 = arg3;
    var_r7 = (unsigned char *)(arg4 - 1);
    var_ctr = arg1;
    temp_f0 = M2C_FIELD(arg0, f64 *, 0);
    temp_r5 = (unsigned char *)(arg2 - 4);
    temp_f1 = M2C_FIELD(arg0, f64 *, 8);
    var_f8 = M2C_FIELD(temp_r5, f64 *, 4);
    temp_r5_2 = temp_r5 + 4;
    var_f9 = M2C_FIELD(temp_r5_2, f64 *, 4);
    temp_r5_3 = temp_r5_2 + 4;
    temp_f2 = M2C_FIELD(arg0, f64 *, 0xC);
    temp_f3 = M2C_FIELD(arg0, f64 *, 0x14);
    var_f10 = M2C_FIELD(temp_r5_3, f64 *, 4);
    var_r5 = temp_r5_3 + 4;
    temp_f5 = M2C_FIELD(arg0, f64 *, 0x20);
    temp_f4 = M2C_FIELD(arg0, f64 *, 0x18);
    do {
        temp_f23 = M2C_FIELD(var_r7, f64 *, 1);
        var_r7 += 1;
        temp_f16 = ((f32) temp_f5 * (f32) var_f9) + (((f32) temp_f3 * (f32) var_f8) + (((f32) temp_f1 * (f32) var_f8) + (f32) M2C_FIELD(arg0, f64 *, 0x2C)));
        temp_f17 = ((f32) temp_f4 * (f32) var_f10) + (((f32) temp_f2 * (f32) var_f10) + ((f32) temp_f0 * (f32) var_f9));
        temp_f18 = ((f32) temp_f5 * (f32) var_f10) + (((f32) temp_f3 * (f32) var_f10) + ((f32) temp_f1 * (f32) var_f9));
        temp_f19 = ((((f32) temp_f4 * (f32) var_f9) + (((f32) temp_f2 * (f32) var_f8) + (((f32) temp_f0 * (f32) var_f8) + (f32) M2C_FIELD(arg0, f64 *, 0x24)))) * (f32) temp_f23) + (f32) M2C_FIELD(var_r6, f64 *, 0);
        var_f8 = M2C_FIELD(var_r5, f64 *, 4);
        temp_r5_4 = var_r5 + 4;
        var_f9 = M2C_FIELD(temp_r5_4, f64 *, 4);
        temp_r5_5 = temp_r5_4 + 4;
        var_f10 = M2C_FIELD(temp_r5_5, f64 *, 4);
        var_r5 = temp_r5_5 + 4;
        M2C_FIELD(var_r6, f64 *, 0) = (f64) temp_f19;
        M2C_FIELD(var_r6, f64 *, 4) = (f64) ((temp_f16 * (f32) temp_f23) + (f32) M2C_FIELD(var_r6, f64 *, 4));
        M2C_FIELD(var_r6, f64 *, 6) = (f64) ((temp_f17 * (f32) temp_f23) + (f32) M2C_FIELD(var_r6, f64 *, 6));
        M2C_FIELD(var_r6, f64 *, 0xA) = (f64) ((temp_f18 * (f32) temp_f23) + (f32) M2C_FIELD(var_r6, f64 *, 0xA));
        M2C_DCACHE_CLEAN(var_r6);
        var_r6 += 0xC;
        var_ctr -= 1;
    } while (var_ctr != 0);
    return arg0;
}
