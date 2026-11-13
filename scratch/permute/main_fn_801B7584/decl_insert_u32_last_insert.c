#include "types.h"

__declspec(section ".data") extern u32 lbl_8036AAA0;
__declspec(section ".data") extern M2C_UNK lbl_8036AAAC;

u32 fn_801B7584(u32 arg0) {
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r3_5;
    s32 var_ctr;
    s32 var_r3;
    s32 var_r0;
    u32 b0;

    lbl_8036AAA0 = arg0;
    if (arg0 == 0) {
        var_r0 = -1;
    } else if ((s32) M2C_FIELD(arg0, s32 *, 0x188) != 2) {
        var_r0 = -1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 != 0) {
        return fn_801B4FC4(0, -0xFCFDFF);
    }
    fn_801BE2E8();
    if (M2C_FIELD(&lbl_8036AAAC, s32 *, 0x48) & 0x10000000) {
        var_r3 = 0;
        var_ctr = 0x1A;
        do {
            M2C_DCACHE_INVALIDATE(arg0 + var_r3);
            temp_r3 = var_r3 + 0x20;
            M2C_DCACHE_INVALIDATE(arg0 + temp_r3);
            temp_r3_2 = temp_r3 + 0x20;
            M2C_DCACHE_INVALIDATE(arg0 + temp_r3_2);
            temp_r3_3 = temp_r3_2 + 0x20;
            M2C_DCACHE_INVALIDATE(arg0 + temp_r3_3);
            temp_r3_4 = temp_r3_3 + 0x20;
            M2C_DCACHE_INVALIDATE(arg0 + temp_r3_4);
            temp_r3_5 = temp_r3_4 + 0x20;
            M2C_DCACHE_INVALIDATE(arg0 + temp_r3_5);
            var_r3 = temp_r3_5 + 0x20;
            var_ctr -= 1;
        } while (var_ctr != 0);
    }
    M2C_FIELD(arg0, s32 *, 0x188) = 1;
    return 0U;
}
