#include "types.h"

void fn_801690A0(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u16 s0;
    u8 temp_r0;
    u8 var_ctr;
    u8 var_r30;
    u32 var_r27;
    u32 *var_r31;
    u32 var_r4;
    u8 temp_r3;
    u8 *var_r5;

    var_r27 = arg0;
    fn_8015CD34();
    fn_8015D1C4();
    var_r31 = (unsigned int *)(arg3);
    var_r30 = 0;
while (var_r30 < (s32) arg2) {
        temp_r3 = *var_r31;
        if ((s8) temp_r3 < 0) {
            fn_8015D25C((void *) var_r27);
        } else {
            var_r4 = var_r27;
            var_r5 = (unsigned char *)(arg1 + ((s8) temp_r3 << 6));
            var_ctr = 2;
            do {
                M2C_FIELD(var_r4, s32 *, 0) = (s32) M2C_FIELD(var_r5, s32 *, 0);
                M2C_FIELD(var_r4, s32 *, 4) = (s32) M2C_FIELD(var_r5, s32 *, 4);
                M2C_FIELD(var_r4, s32 *, 8) = (s32) M2C_FIELD(var_r5, s32 *, 8);
                M2C_FIELD(var_r4, s32 *, 0xC) = (s32) M2C_FIELD(var_r5, s32 *, 0xC);
                M2C_FIELD(var_r4, s32 *, 0x10) = (s32) M2C_FIELD(var_r5, s32 *, 0x10);
                M2C_FIELD(var_r4, s32 *, 0x14) = (s32) M2C_FIELD(var_r5, s32 *, 0x14);
                M2C_FIELD(var_r4, s32 *, 0x18) = (s32) M2C_FIELD(var_r5, s32 *, 0x18);
                temp_r0 = M2C_FIELD(var_r5, s32 *, 0x1C);
                var_r5 += 0x20;
                M2C_FIELD(var_r4, s32 *, 0x1C) = temp_r0;
                var_r4 += 0x20;
                var_ctr -= 1;
            } while (var_ctr != 0);
        }
        var_r30 += 1;
        var_r31 += 1;
        var_r27 += 0x40;
    
}

    fn_8015CD98();
}
