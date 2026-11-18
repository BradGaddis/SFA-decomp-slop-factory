#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80328460;

    extern M2C_UNK __attribute__((aligned(16))) fn_8018E7F0;
u32 fn_8018F080(u32 arg0) {
    s16 spC;
    s16 spA;
    s16 sp8;
    s32 temp_r19;
    s32 temp_r21;
    s32 temp_r3;
    s32 temp_r5_3;
    s32 temp_r7;
    s32 var_r19;
    s32 var_r21;
    s32 var_r22_2;
    s32 var_r3;
    s32 var_r4;
    u32 temp_r20;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r3_5;
    u32 temp_r3_6;
    u32 temp_r4;
    u32 temp_r5;
    u32 temp_r5_2;
    u32 temp_r5_4;
    u32 temp_r5_5;
    u32 var_r18;
    u32 var_r22;
    u32 var_r24;
    u32 var_r26;
    u32 var_r27;
    u32 var_r3_2;
    u32 var_r4_2;
    u8 *temp_r23;
    u8 temp_r0;
    u8 *temp_r31;

    u32 saved_reg_r21;
    var_r21 = saved_reg_r21;
    temp_r20 = M2C_FIELD(arg0, u32 *, 0);
    temp_r7 = M2C_FIELD(arg0, s32 *, 8);
    temp_r31 = (u8 *)&lbl_80328460 + (temp_r20 * 0x114);
    temp_r0 = M2C_FIELD(temp_r31, u8 *, 0x47);
    if ((s32) temp_r0 == 1) {
        if (temp_r7 != 0) {
            var_r27 = M2C_FIELD(temp_r31, u32 *, 0xA8);
        } else {
            var_r27 = M2C_FIELD(temp_r31, u32 *, 0xA4);
        }
        temp_r4 = M2C_FIELD(temp_r31, u32 *, 0x98);
        temp_r3 = (s32) ((temp_r4 >> 0x1FU) + temp_r4) >> 1;
        var_r24 = M2C_FIELD(temp_r31, u32 *, 0xA0) + temp_r3;
        var_r26 = var_r27 + temp_r3;
    } else {
  var_r24 = M2C_FIELD(temp_r31, u32 *, 0xA0) + ((s32) ((temp_r5 >> 0x1FU) + temp_r5) >> 1);
         temp_r5 = M2C_FIELD(temp_r31, u32 *, 0x98);
        if (temp_r7 != 0) {
            var_r3 = (s32) M2C_FIELD(temp_r31, s32 *, 0x9C) / 4;
        } else {
            var_r3 = 0;
        }
        var_r27 = M2C_FIELD(temp_r31, u32 *, 0xA4) + var_r3;
        if (temp_r7 != 0) {
            var_r4 = (s32) M2C_FIELD(temp_r31, s32 *, 0x9C) / 4;
        } else {
            var_r4 = 0;
        }
  var_r21 = (s32) M2C_FIELD(temp_r31, s32 *, 0x9C) / 4;
         var_r26 = M2C_FIELD(temp_r31, u32 *, 0xA8) + var_r4;
    }
    if ((s8) temp_r0 == 2) {
        var_r19 = 1;
loop_14:
        temp_r3_2 = M2C_FIELD(temp_r31, u32 *, 0xF8);
        var_r18 = M2C_FIELD(temp_r31, u16 *, 0x32) - temp_r3_2;
        if (temp_r3_2 != 0U) {
            var_r22 = temp_r3_2;
            M2C_FIELD(temp_r31, u32 *, 0xF8) = 0U;
        } else {
            var_r22 = 0U;
        }
        temp_r3_3 = M2C_FIELD(temp_r31, u32 *, 0xFC);
        if (temp_r3_3 != 0) {
            if ((u32) (temp_r3_3 + 0x10000) == 0xFFFF) {
                M2C_FIELD(temp_r31, u32 *, 0xFC) = 0U;
            } else if (temp_r3_3 < var_r18) {
                if ((u32) var_r21 < temp_r3_3) {
                    M2C_FIELD(temp_r31, u32 *, 0xFC) = (u32) (temp_r3_3 - var_r21);
                } else {
                    M2C_FIELD(temp_r31, u32 *, 0x100) = temp_r3_3;
                    var_r18 = temp_r3_3;
                    M2C_FIELD(temp_r31, u32 *, 0xFC) = -1U;
                    fn_8018CE8C(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                }
            } else {
                if ((u32) var_r21 < var_r18) {
                    M2C_FIELD(temp_r31, u32 *, 0xFC) = (u32) (temp_r3_3 - var_r21);
                } else {
                    M2C_FIELD(temp_r31, u32 *, 0xFC) = (u32) (temp_r3_3 - var_r18);
                }
                if ((u32) M2C_FIELD(temp_r31, u32 *, 0xFC) == 0) {
                    M2C_FIELD(temp_r31, u32 *, 0x100) = 0U;
                    M2C_FIELD(temp_r31, u32 *, 0xFC) = -1U;
                    fn_8018CE8C(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                }
            }
        }
        temp_r23 = (unsigned char *) (M2C_FIELD(temp_r31, u32 *, 0xF0) + var_r22);
        if ((u32) var_r21 < var_r18) {
            M2C_FIELD(temp_r31, u32 *, 0xF8) = (u32) var_r21;
            var_r18 = (u32) var_r21;
            fn_8018CE8C(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        } else {
            fn_8018CE8C(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        }
        if (var_r19 == 1) {
            if ((s32) M2C_FIELD(temp_r31, s32 *, 0xB4) == 0) {
                temp_r5_2 = M2C_FIELD(temp_r31, u32 *, 0x4C);
                temp_r19 = OSDisableInterrupts();
                sp8 = (s16) *temp_r23;
                spA = 0;
                spC = 0;
                if (temp_r5_2 != 0) {
                    fn_80148C64(temp_r5_2, (u32) &sp8);
                }
                temp_r3_4 = M2C_FIELD(temp_r31, u32 *, 0x50);
                sp8 = (s16) *(temp_r23 + M2C_FIELD(temp_r31, u16 *, 0x32));
                spA = 0;
                spC = 0;
                if (temp_r3_4 != 0) {
                    fn_80148C64(temp_r3_4, (u32) &sp8);
                }
                var_r19 = 0;
                OSRestoreInterrupts(temp_r19);
            }
        }
        M2C_FIELD(temp_r31, u32 *, 0x110) = 1U;
        fn_80145DD8((u32) (temp_r31 + 0x54), temp_r20, 0U, 1U, (u32) temp_r23, var_r27, var_r18, 0U);
        var_r3_2 = fn_80145DD8((u32) (temp_r31 + 0x74), temp_r20, 0U, 1U, (u32) (temp_r23 + M2C_FIELD(temp_r31, u16 *, 0x32)), var_r26, var_r18, (u32) fn_8018E7F0);
loop_41:
        if ((u32) M2C_FIELD(temp_r31, u32 *, 0x110) != 0U) {
            /* add `extern f32 fn_80136388(s32);` at file scope if retail shows a bare `bl` with no conversion */
            var_r3_2 = fn_80136388(var_r3_2);
            goto loop_41;
        }
        var_r27 += var_r18;
        var_r26 += var_r18;
        var_r21 -= var_r18;
        if ((u32) (M2C_FIELD(temp_r31, u32 *, 0xFC) + 0x10000) != 0xFFFF) {
            if ((u32) (var_r18 + var_r22) >= (u16) M2C_FIELD(temp_r31, u16 *, 0x32)) {
                goto block_44;
            }
        } else {
block_44:
            M2C_FIELD(temp_r31, u32 *, 0xF0) = (u32) (M2C_FIELD(temp_r31, u32 *, 0xF0) + (M2C_FIELD(temp_r31, u16 *, 0x32) * 2));
        }
        temp_r5_3 = M2C_FIELD(temp_r31, s32 *, 0xB4);
        if (temp_r5_3 == 0) {
            temp_r3_5 = M2C_FIELD(temp_r31, u32 *, 0x98);
            if ((u32) M2C_FIELD(temp_r31, u32 *, 0xF0) < (u32) (M2C_FIELD(temp_r31, u32 *, 0xA0) + ((s32) ((temp_r3_5 >> 0x1FU) + temp_r3_5) >> 1))) {
                goto block_47;
            }
            goto block_49;
        }
block_47:
        if (temp_r5_3 == 1) {
            temp_r3_6 = M2C_FIELD(temp_r31, u32 *, 0x98);
            if ((u32) M2C_FIELD(temp_r31, u32 *, 0xF0) >= (u32) (var_r24 + ((s32) ((temp_r3_6 >> 0x1FU) + temp_r3_6) >> 1))) {
block_49:
                fn_8018F520(temp_r20, M2C_FIELD(temp_r31, u32 *, 0xF0), (u32) temp_r5_3, ((s32)0), ((s32)0));
                if ((s32) M2C_FIELD(temp_r31, s32 *, 0xB4) == 0) {
                    M2C_FIELD(temp_r31, u32 *, 0xF0) = M2C_FIELD(temp_r31, u32 *, 0xA0);
                } else {
                    M2C_FIELD(temp_r31, u32 *, 0xF0) = var_r24;
                }
            }
        }
        if (var_r21 > 0) {
            goto loop_14;
        }
    } else {
        var_r22_2 = 0;
        temp_r21 = (s32) M2C_FIELD(temp_r31, s32 *, 0x9C) / (s32) M2C_FIELD(temp_r31, u32 *, 0x98);
loop_59:
        if (var_r22_2 < temp_r21) {
            if ((s32) M2C_FIELD(temp_r31, s32 *, 0xB4) == 0) {
                temp_r5_4 = M2C_FIELD(temp_r31, u32 *, 0x98);
                var_r4_2 = (u32) (u64) fn_80145DD8((u32) (temp_r31 + 0x54), temp_r20, 0U, 1U, M2C_FIELD(temp_r31, u32 *, 0xA0), var_r27 + (((s32) ((temp_r5_4 >> 0x1FU) + temp_r5_4) >> 1) * var_r22_2), temp_r5_4 >> 1U, 0U);
            } else {
                temp_r5_5 = M2C_FIELD(temp_r31, u32 *, 0x98);
                var_r4_2 = (u32) (u64) fn_80145DD8((u32) (temp_r31 + 0x54), temp_r20, 0U, 1U, var_r24, var_r27 + (((s32) ((temp_r5_5 >> 0x1FU) + temp_r5_5) >> 1) * var_r22_2), temp_r5_5 >> 1U, 0U);
            }
            fn_8018F520(temp_r20, var_r4_2, ((s32)0), ((s32)0), ((s32)0));
            var_r22_2 += 1;
            goto loop_59;
        }
    }
    M2C_FIELD(temp_r31, s32 *, 0xB0) = -1;
    return 0U;
}
