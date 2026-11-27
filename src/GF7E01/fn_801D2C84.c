#include "types.h"
extern s64 fn_801DF658(s64, s64, s64);

__declspec(section ".rodata") extern u32 lbl_8021A4D0[];
__declspec(section ".data") extern M2C_UNK lbl_8021A4F4;
__declspec(section ".data") extern M2C_UNK lbl_8021A514;
__declspec(section ".rodata") extern u32 lbl_8021A6D0[];

void fn_801D2C84(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    M2C_UNK *var_r5;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r29;
    s32 temp_r31;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r3_5;
    s32 temp_r4_2;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 temp_r7;
    s32 temp_r7_2;
    s32 temp_r8;
    s32 var_r0;
    s32 var_r4;
    s32 var_r6;
    s32 var_r8;
    s32 var_r8_2;
    u32 temp_r4;

    temp_r31 = lbl_8021A4D0[arg2];
    temp_r29 = lbl_8021A6D0[arg2];
    temp_r0_2 = temp_r29 * 2;
    temp_r4 = (u32) fn_801DF658((s64) (((u64) arg0 << 32) | arg1), (s64) (s32) temp_r0_2, 0x055D4A80LL);
            var_r5 = &lbl_8021A4F4;
    temp_r3 = ((s32) temp_r4 >> 1) - arg4;
    M2C_FIELD(arg5, s16 *, 0x1E) = (s16) (temp_r4 & 1);
    M2C_FIELD(arg5, u32 *, 0) = arg2;
    temp_r0_3 = (s32) (-temp_r3 & ~temp_r3) >> 0x1F;
    M2C_FIELD(arg5, u32 *, 4) = arg3;
    temp_r8 = temp_r3 & temp_r0_3;
    if (((s32) arg3 != 0) && ((temp_r29 == 0x7512) || (((u32) temp_r29 + 0U) == 0xEA24U))) {
        if (temp_r29 == 0x7512) {
            var_r5 = &lbl_8021A4F4;
        } else {
            var_r5 = &lbl_8021A514;
        }
        temp_r3_2 = M2C_FIELD(var_r5, s32 *, 0);
        temp_r4_2 = M2C_FIELD(var_r5, s32 *, 4);
        var_r0 = temp_r8 / temp_r3_2;
        temp_r6 = M2C_FIELD(var_r5, s32 *, 8);
        temp_r7 = ((temp_r3 & temp_r0_3) % temp_r3_2) % temp_r4_2;
        if (temp_r7 < temp_r6) {
            temp_r3_3 = M2C_FIELD(var_r5, s32 *, 0x14);
            var_r8 = 0;
            var_r4 = temp_r7 / temp_r3_3;
            var_r6 = (((temp_r3 & temp_r0_3) % temp_r3_2) % temp_r4_2) % temp_r3_3;
        } else {
            temp_r3_4 = M2C_FIELD(var_r5, s32 *, 0xC);
            temp_r6_2 = M2C_FIELD(var_r5, s32 *, 0x10);
            var_r8 = ((s32) (temp_r7 - temp_r6) / temp_r3_4) + 1;
            temp_r7_2 = (temp_r7 - temp_r6) % temp_r3_4;
            if (temp_r7_2 < temp_r6_2) {
                var_r4 = 0;
                var_r6 = temp_r7_2 + M2C_FIELD(var_r5, s32 *, 0x1C);
            } else {
                temp_r3_5 = M2C_FIELD(var_r5, s32 *, 0x14);
                var_r4 = ((s32) (temp_r7_2 - temp_r6_2) / temp_r3_5) + 1;
                var_r6 = (temp_r7_2 - temp_r6_2) % temp_r3_5;
            }
        }
        var_r8_2 = var_r8 + (M2C_FIELD(var_r5, s32 *, 0x18) * ((s32) ((temp_r3 & temp_r0_3) % temp_r3_2) / temp_r4_2));
    } else {
        var_r0 = (s32) (((temp_r8 / temp_r31) / 60) / 60);
        var_r6 = (temp_r3 & temp_r0_3) % temp_r31;
  var_r8_2 = ((temp_r8 / temp_r31) / 60) % 60;
         var_r4 = (temp_r8 / temp_r31) % 60;
    }
    M2C_FIELD(arg5, s32 *, 8) = var_r0;
    M2C_FIELD(arg5, s32 *, 0xC) = var_r8_2;
    M2C_FIELD(arg5, s32 *, 0x10) = var_r4;
    M2C_FIELD(arg5, s32 *, 0x14) = var_r6;
}
