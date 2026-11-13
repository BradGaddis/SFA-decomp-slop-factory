#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80328460;

u32 fn_8018F87C(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    f32 sp20;
    s16 sp1C;
    s16 sp1A;
    s16 sp18;
    s16 sp16;
    s16 sp14;
    u16 sp12;
    s16 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f1;
    s16 var_r22;
    s32 temp_r0;
    s32 var_r21;
    s32 var_r28;
    u16 var_r23;
    u32 temp_r20;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r4;
    u32 temp_r4_2;
    u32 temp_r5;
    u32 temp_r5_2;
    u32 temp_r6;
    u32 temp_r8;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 var_r24;
    u32 var_r3;
    u32 var_r4;
    u8 temp_r3;
    u8 temp_r5_3;
    u8 *temp_r19;
    u8 *var_r29;
    void *__restrict temp_r26;

    temp_r26 = (u8 *)&lbl_80328460 + (arg0 * 0x114);
    temp_ret = fn_80194654(arg1, 1U, 0U, 1U, 0U);
    M2C_FIELD(temp_r26, u32 *, 0x94) = temp_ret;
    if ((s32) M2C_FIELD(temp_r26, u32 *, 0x94) < 0) {
        fn_8018CEDC(M2C_BITWISE(f32, temp_ret), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        return 0x80000000U;
    }
    do {

    } while (fn_80194BD4(M2C_FIELD(temp_r26, u32 *, 0x94), arg2, 1U) < 0);
    do {
        temp_ret_2 = fn_801949DC(M2C_FIELD(temp_r26, u32 *, 0x94), M2C_FIELD(temp_r26, u32 *, 0xA0), 0x20U, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
    } while (temp_ret_2 < 0);
    temp_r4 = M2C_FIELD(temp_r26, u32 *, 0xA0);
    M2C_FIELD(temp_r26, s32 *, 0x2C) = (s32) M2C_FIELD(temp_r4, s32 *, 0);
    M2C_FIELD(temp_r26, s32 *, 0x30) = (s32) M2C_FIELD(temp_r4, s32 *, 4);
    M2C_FIELD(temp_r26, s32 *, 0x34) = (s32) M2C_FIELD(temp_r4, s32 *, 8);
    M2C_FIELD(temp_r26, s32 *, 0x38) = (s32) M2C_FIELD(temp_r4, s32 *, 0xC);
    M2C_FIELD(temp_r26, u32 *, 0x3C) = (u32) M2C_FIELD(temp_r4, u32 *, 0x10);
    M2C_FIELD(temp_r26, s32 *, 0x40) = (s32) M2C_FIELD(temp_r4, s32 *, 0x14);
    M2C_FIELD(temp_r26, s32 *, 0x44) = (s32) M2C_FIELD(temp_r4, s32 *, 0x18);
    M2C_FIELD(temp_r26, s32 *, 0x48) = (s32) M2C_FIELD(temp_r4, s32 *, 0x1C);
    if ((u16) M2C_FIELD(temp_r26, s32 *, 0x30) != 0x66) {
        fn_8018CEDC(M2C_BITWISE(f32, temp_ret_2), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        return 0x80000000U;
    }
    if ((s8) (u8) M2C_FIELD(temp_r26, s32 *, 0x48) == 0) {
        do {

        } while (fn_801949DC(M2C_FIELD(temp_r26, u32 *, 0x94), M2C_FIELD(temp_r26, u32 *, 0xA0), (s8) M2C_FIELD(temp_r26, u8 *, 0x47) * 0x60, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */)) < 0);
    }
    var_r29 = temp_r26;
    var_r21 = 0;
    var_r28 = 0;
loop_42:
    temp_r3 = M2C_FIELD(temp_r26, u8 *, 0x47);
    if (var_r21 >= (s8) temp_r3) {
        if ((s8) (u8) M2C_FIELD(temp_r26, s32 *, 0x48) == 0) {
            M2C_FIELD(temp_r26, u32 *, 0xBC) = (u32) ((M2C_FIELD(temp_r26, u32 *, 0xA4) * 2) + 2);
        } else {
            M2C_FIELD(temp_r26, u32 *, 0xBC) = (u32) ((u32) M2C_FIELD(temp_r26, u32 *, 0xA4) >> 1U);
        }
        return 0U;
    }
    if ((s8) (u8) M2C_FIELD(temp_r26, s32 *, 0x48) == 0) {
        if ((s8) temp_r3 == 1) {
            temp_r3_2 = M2C_FIELD(temp_r26, u32 *, 0x9C);
            temp_r6 = M2C_FIELD(temp_r26, u32 *, 0xA4);
            var_r3 = M2C_FIELD(temp_r26, u32 *, 0xAC) * 2;
            var_r24 = (temp_r6 * 2) + 2;
            var_r23 = var_r3 - 1;
            M2C_FIELD(temp_r26, u32 *, 0xC0) = (u32) ((temp_r6 + ((s32) ((temp_r3_2 >> 0x1FU) + temp_r3_2) >> 1)) * 2);
        } else if (var_r21 == 0) {
            temp_r5 = M2C_FIELD(temp_r26, u32 *, 0xA4);
            var_r3 = M2C_FIELD(temp_r26, u32 *, 0xA8) * 2;
            var_r24 = (temp_r5 * 2) + 2;
            M2C_FIELD(temp_r26, u32 *, 0xC0) = (u32) ((temp_r5 + ((s32) M2C_FIELD(temp_r26, u32 *, 0x9C) / 4)) * 2);
            var_r23 = var_r3 - 1;
        } else {
  var_r3 = M2C_FIELD(temp_r26, u32 *, 0xAC) * 2;
   var_r24 = (M2C_FIELD(temp_r26, u32 *, 0xA8) * 2) + 2;
            var_r23 = var_r3 - 1;
        }
    } else if ((s8) temp_r3 == 1) {
        temp_r3_3 = M2C_FIELD(temp_r26, u32 *, 0x9C);
        temp_r5_2 = M2C_FIELD(temp_r26, u32 *, 0xA4);
        var_r24 = temp_r5_2 >> 1U;
        var_r3 = (u32) M2C_FIELD(temp_r26, u32 *, 0xAC) >> 1U;
        var_r23 = var_r3 - 1;
        M2C_FIELD(temp_r26, u32 *, 0xC0) = (u32) ((u32) (temp_r5_2 + ((s32) ((temp_r3_3 >> 0x1FU) + temp_r3_3) >> 1)) >> 1U);
    } else if (var_r21 == 0) {
        temp_r4_2 = M2C_FIELD(temp_r26, u32 *, 0xA4);
        var_r24 = temp_r4_2 >> 1U;
        var_r3 = (u32) M2C_FIELD(temp_r26, u32 *, 0xA8) >> 1U;
        M2C_FIELD(temp_r26, u32 *, 0xC0) = (u32) ((u32) (temp_r4_2 + ((s32) M2C_FIELD(temp_r26, u32 *, 0x9C) / 4)) >> 1U);
        var_r23 = var_r3 - 1;
    } else {
        var_r3 = (u32) M2C_FIELD(temp_r26, u32 *, 0xAC) >> 1U;
        var_r24 = (u32) M2C_FIELD(temp_r26, u32 *, 0xA8) >> 1U;
        var_r23 = var_r3 - 1;
    }
    temp_r20 = OSDisableInterrupts(var_r3);
    /* add `extern f32 fn_80146244(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret_3 = fn_80146244(0x1FU, 0U, 0U);
    var_r4 = (u32) (u64) temp_ret_3;
    M2C_FIELD(var_r29, u32 *, 0x4C) = temp_ret_3;
    if ((u32) M2C_FIELD(var_r29, u32 *, 0x4C) != 0) {
        M2C_FIELD(temp_r26, s16 *, 0x12) = (s16) (s8) (u8) M2C_FIELD(temp_r26, s32 *, 0x34);
        if (fn_8018A130((u32) M2C_FIELD(temp_r26, s16 *, 0x12), (u32) &sp20) != 0) {
            return 0x80000000U;
        }
        if ((s32) M2C_FIELD(temp_r26, u8 *, 0x47) == 2) {
            if (var_r21 == 0) {
                var_r22 = ((s8) M2C_FIELD(temp_r26, u8 *, 0x46) + M2C_FIELD(temp_r26, s32 *, 0xD8)) - 0x40;
            } else {
                var_r22 = (s8) M2C_FIELD(temp_r26, u8 *, 0x46) + M2C_FIELD(temp_r26, s32 *, 0xD8) + 0x3F;
            }
        } else {
            var_r22 = (s8) M2C_FIELD(temp_r26, u8 *, 0x46) + M2C_FIELD(temp_r26, s32 *, 0xD8);
        }
        temp_r5_3 = M2C_FIELD(temp_r26, u8 *, 0x36);
        switch ((s8) temp_r5_3) {                   /* irregular */
        case 1:
            break;
        case 2:
            break;
        }
        sp8 = 0;
        spC = 1;
        temp_f1 = M2C_BITWISE(f32, fn_80191B34(M2C_FIELD(var_r29, u32 *, 0x4C), 0U));
        temp_r3_4 = M2C_FIELD(temp_r26, u32 *, 0x3C);
        temp_r19 = (unsigned char *)(M2C_FIELD(temp_r26, u32 *, 0xA0) + var_r28);
        if ((u32) (temp_r3_4 + 0x10000) != -1U) {
            M2C_FIELD(temp_r26, u32 *, 0xC) = temp_r3_4;
            M2C_FIELD(temp_r26, u32 *, 0xEC) = arg2;
            M2C_FIELD(temp_r26, u32 *, 0xC4) = (u32) ((M2C_FIELD(temp_r19, u16 *, 0x14) << 0x10) + M2C_FIELD(temp_r19, u16 *, 0x16));
            if ((s32) M2C_FIELD(temp_r26, u8 *, 0x47) == 2) {
                M2C_FIELD(temp_r26, u32 *, 0) = (u32) M2C_FIELD(temp_r26, u32 *, 0xC4);
            }
            if ((s32) M2C_FIELD(temp_r26, u8 *, 0x47) == 1) {
                M2C_FIELD(temp_r26, u32 *, 0) = (u32) ((u32) M2C_FIELD(temp_r26, u32 *, 0xC4) >> 1U);
            }
        } else {
            M2C_FIELD(temp_r26, u32 *, 0xEC) = arg2;
            M2C_FIELD(temp_r26, u32 *, 0xC) = (u32) M2C_FIELD(temp_r26, u32 *, 0x3C);
            M2C_FIELD(temp_r26, u32 *, 0) = (u32) (((u32) M2C_FIELD(temp_r19, u32 *, 4) >> 1U) * (s8) M2C_FIELD(temp_r26, u8 *, 0x47));
        }
        M2C_FIELD(temp_r26, s32 *, 0xF8) = 0;
        M2C_FIELD(temp_r26, s32 *, 0x100) = 0;
        M2C_FIELD(temp_r26, s32 *, 0xFC) = 0;
        fn_8018CE8C(M2C_BITWISE(f32, fn_8018CE8C(temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        M2C_FIELD(temp_r26, s32 *, 4) = (s32) M2C_FIELD(temp_r19, s32 *, 8);
        temp_r8 = var_r24 >> 0x10U;
        M2C_FIELD(temp_r26, s16 *, 0x14) = (s16) (s8) M2C_FIELD(temp_r26, u8 *, 0x35);
        M2C_FIELD(temp_r26, s16 *, 0x16) = var_r22;
        M2C_FIELD(temp_r19, s16 *, 0xC) = 1;
        M2C_FIELD(temp_r19, s16 *, 0xE) = 0;
        M2C_FIELD(temp_r19, s16 *, 0x10) = (s16) temp_r8;
        M2C_FIELD(temp_r19, s16 *, 0x12) = (s16) var_r24;
        M2C_FIELD(temp_r19, u16 *, 0x14) = (u16) (var_r23 >> 0x10U);
        M2C_FIELD(temp_r19, u16 *, 0x16) = var_r23;
        M2C_FIELD(temp_r19, s16 *, 0x18) = (s16) temp_r8;
        M2C_FIELD(temp_r19, s16 *, 0x1A) = (s16) var_r24;
        temp_r0 = M2C_FIELD(temp_r19, s32 *, 8);
        sp14 = 0;
        sp16 = 0;
        sp18 = 0;
        sp1A = 0;
        sp10 = (temp_r0 << 0x10) / 2097152000;
        sp12 = (temp_r0 << 0x10) / 32000;
        sp1C = 0;
        fn_80148934(M2C_FIELD(var_r29, u32 *, 0x4C), 1U);
        fn_80148980(M2C_FIELD(var_r29, u32 *, 0x4C), (u32) (temp_r19 + 0xC));
        fn_80148814((void *) M2C_FIELD(var_r29, u32 *, 0x4C), 1);
        fn_80148B34(M2C_FIELD(var_r29, u32 *, 0x4C), (u32) &sp10);
        var_r4 = (u32) (u64) fn_80148A90(M2C_FIELD(var_r29, u32 *, 0x4C), (u32) (temp_r19 + 0x1C));
        goto block_41;
    }
block_41:
    OSRestoreInterrupts(temp_r20, var_r4, M2C_ERROR(/* Read from unset register $r5 */));
    var_r29 += 4;
    var_r28 += 0x60;
    var_r21 += 1;
    goto loop_42;
}
