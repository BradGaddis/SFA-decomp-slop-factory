#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

u32 fn_801AF4EC(u32 arg0, u32 arg1, u32 arg2) {
    volatile s32 sp68[5];
    volatile s32 sp64;
    volatile s32 sp60;
    volatile s32 sp5C;
    volatile s32 sp58;
    s32 sp54;
    volatile s32 sp48;
    volatile s32 sp44;
    volatile s32 sp40;
    u32 sp3C;
    volatile s32 sp30;
    volatile s32 sp2C;                                       /* compiler-managed */
    volatile s32 sp28;
    u32 sp24;
    volatile s32 sp1C;
    volatile s32 sp18;
    volatile s32 sp14;
    volatile s32 sp10;
    volatile s32 spC;
    s32 sp8;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_5;
    s32 temp_r4_2;
    s32 temp_r5;
    s32 var_r5;
    u32 temp_r3;
    u32 temp_r3_4;
    u32 temp_r4;

    sp8 = M2C_FIELD(arg1, s32 *, 4);
    spC = M2C_FIELD(arg1, s32 *, 0x14);
    sp10 = M2C_FIELD(arg1, s32 *, 0x24);
    sp14 = M2C_FIELD(arg1, s32 *, 8);
    sp18 = M2C_FIELD(arg1, s32 *, 0x18);
    sp1C = M2C_FIELD(arg1, s32 *, 0x28);
    sp24 = arg2;
    sp28 = M2C_FIELD(arg1, s32 *, 0x44);
    if (fn_801ADB34((void *) arg0) == 1) {
        temp_r3 = M2C_FIELD(arg1, u32 *, 0x48);
        sp2C = (s32) ((temp_r3 >> 0x1FU) + temp_r3) >> 1;
    } else {
        sp2C = M2C_FIELD(arg1, u32 *, 0x48);
    }
    temp_r3_2 = M2C_FIELD(arg0, s32 *, 0xC);
    if (temp_r3_2 == 0) {
        sp30 = M2C_FIELD(arg1, s32 *, 8) * 4;
    } else if ((s32) M2C_FIELD(arg0, s32 *, 0x14) == 0) {
        sp30 = temp_r3_2 / 4;
    } else {
        *((s32 *) &sp30) = temp_r3_2;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x74) == 1) {
        fn_801ADC00(&sp24);
    }
    if ((s32) M2C_FIELD(arg1, s32 *, 0x74) == 1) {
        fn_801E7828((s32) &sp8, (s32) &sp24, 0);
    } else {
        fn_801E7828((s32) &sp8, (s32) &sp24, 0);
    }
    temp_r5 = M2C_FIELD(arg1, s32 *, 8);
    temp_r4 = temp_r5 * M2C_FIELD(arg1, s32 *, 0xC);
    temp_r3_3 = (s32) ((temp_r4 >> 0x1FU) + temp_r4) >> 1;
    sp54 = M2C_FIELD(arg1, s32 *, 4) + temp_r3_3;
    temp_r4_2 = (s32) (((u32) temp_r3_3 >> 0x1FU) + temp_r3_3) >> 1;
    sp58 = M2C_FIELD(arg1, s32 *, 0x14) + temp_r4_2;
    sp60 = temp_r5;
    sp5C = M2C_FIELD(arg1, s32 *, 0x24) + temp_r4_2;
    sp64 = M2C_FIELD(arg1, s32 *, 0x18);
    sp68[0] = M2C_FIELD(arg1, s32 *, 0x28);
    sp3C = arg2;
    sp40 = M2C_FIELD(arg1, s32 *, 0x44);
    temp_r3_4 = M2C_FIELD(arg1, u32 *, 0x48);
    sp44 = (s32) ((temp_r3_4 >> 0x1FU) + temp_r3_4) >> 1;
    temp_r3_5 = M2C_FIELD(arg0, s32 *, 0xC);
    if (temp_r3_5 == 0) {
        sp48 = temp_r5 * 4;
    } else if ((s32) M2C_FIELD(arg0, s32 *, 0x14) == 0) {
        sp48 = temp_r3_5 / 4;
    } else {
        *((s32 *) &sp48) = temp_r3_5;
    }
    if (fn_801ADC34() == 1) {
        var_r5 = M2C_FIELD(arg0, s32 *, 0x40);
    } else {
        var_r5 = 0;
    }
    return fn_801E81C8((s32) &sp54, (s32) &sp3C, var_r5);
}
