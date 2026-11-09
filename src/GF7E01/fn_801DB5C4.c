#include "types.h"

typedef struct S_fn_801DB5C4_1 {
    s32 f_000;
    s32 f_004;
    s32 f_008;
    s32 f_00C;
    s32 f_010;
    s32 f_014;
    s32 f_018;
    s32 f_01C;
    s32 f_020;
    u8 pad_024[0x20];
    s32 f_044;
    s32 f_048;
    s32 f_04C;
    s32 f_050;
    s32 f_054;
    s32 f_058;
    s32 f_05C;
    s32 f_060;
    s32 f_064;
    u8 pad_068[0x20];
    s32 f_088;
    s32 f_08C;
    s32 f_090;
    s32 f_094;
    s32 f_098;
    s32 f_09C;
    s32 f_0A0;
    s32 f_0A4;
    s32 f_0A8;
} S_fn_801DB5C4_1;
extern s32 fn_801DB3FC(void *, void *);
extern void fn_801CEB3C(s32, s32);

s32 fn_801DB5C4(s32 arg0, void *arg1, s32 *arg2) {
    s32 temp_r0;
    s32 var_ctr;
    void *temp_r8;
    u8 *var_r4;
    u8 *var_r7;

    var_r4 = arg1;
    temp_r8 = (void *)(*arg2);
    var_r7 = temp_r8;
    for (var_ctr = 3; var_ctr != 0; var_ctr--) {
        M2C_FIELD(var_r4, s32 *, 8) = 0;
        M2C_FIELD(var_r4, s32 *, 4) = 0;
        M2C_FIELD(var_r4, s32 *, 0) = 0;
        M2C_FIELD(var_r4, s32 *, 0xC) = (s32) M2C_FIELD(var_r7, s32 *, 0);
        M2C_FIELD(var_r4, s32 *, 0x10) = 8;
        M2C_FIELD(var_r4, s32 *, 0x14) = 8;
        M2C_FIELD(var_r4, s32 *, 0x18) = 8;
        M2C_FIELD(var_r4, s32 *, 0x1C) = 8;
        M2C_FIELD(var_r4, s32 *, 0x20) = -1;
        M2C_FIELD(var_r4, s32 *, 0x4C) = 0;
        M2C_FIELD(var_r4, s32 *, 0x48) = 0;
        M2C_FIELD(var_r4, s32 *, 0x44) = 0;
        M2C_FIELD(var_r4, s32 *, 0x50) = (s32) M2C_FIELD(var_r7, s32 *, 4);
        M2C_FIELD(var_r4, s32 *, 0x54) = 8;
        M2C_FIELD(var_r4, s32 *, 0x58) = 8;
        M2C_FIELD(var_r4, s32 *, 0x5C) = 8;
        M2C_FIELD(var_r4, s32 *, 0x60) = 8;
        M2C_FIELD(var_r4, s32 *, 0x64) = -1;
        M2C_FIELD(var_r4, s32 *, 0x90) = 0;
        temp_r0 = M2C_FIELD(var_r7, s32 *, 8);
        var_r7 += 0xC;
        M2C_FIELD(var_r4, s32 *, 0x8C) = 0;
        M2C_FIELD(var_r4, s32 *, 0x88) = 0;
        M2C_FIELD(var_r4, s32 *, 0x94) = temp_r0;
        M2C_FIELD(var_r4, s32 *, 0x98) = 8;
        M2C_FIELD(var_r4, s32 *, 0x9C) = 8;
        M2C_FIELD(var_r4, s32 *, 0xA0) = 8;
        M2C_FIELD(var_r4, s32 *, 0xA4) = 8;
        M2C_FIELD(var_r4, s32 *, 0xA8) = -1;
        var_r4 += 0xCC;
    }
    if (fn_801DB3FC((void *) arg0, temp_r8) != 0) {
        fn_801CEB3C(arg0, -0xFFFCFE);
    } else {
        return 0;
    }
}
