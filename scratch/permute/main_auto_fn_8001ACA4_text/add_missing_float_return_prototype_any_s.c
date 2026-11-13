#include "types.h"
extern u32 fn_8001AFD8();
extern u32 fn_8001B098();

__declspec(section ".data") extern M2C_UNK lbl_80209A90;
__declspec(section ".data") extern M2C_UNK lbl_8029E220;
__declspec(section ".data") extern M2C_UNK lbl_8029E440;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const M2C_UNK lbl_80386DB8;

u32 fn_8001ACA4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    M2C_UNK *var_r3_3;
    M2C_UNK *var_r6;
    s32 *var_r5;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r4;
    s32 temp_r5;
    u32 var_r3_2;
    s32 var_ctr_2;
    s32 var_ctr_5;
    s32 var_r3;
    s32 var_r4_3;
    u32 temp_r0_3;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_ret;
    u32 var_ctr;
    u32 var_ctr_3;
    u32 var_ctr_4;
    u32 var_r27;
    s32 temp_r6;
    u32 var_r4;
    void *temp_r3_3;
    u8 *var_r4_2;
    u8 *var_r5_2;

    var_r27 = arg3;
    if (arg1 == 0) {
        fn_8012FE48((u32) &lbl_80209A90, 0xEBU, (u32) ((u8 *)&lbl_80209A90 + 0xC), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    }
    temp_ret = fn_8015FFD4(M2C_FIELD(arg1, s32 *, 0x20));
    temp_r3_2 = temp_ret;
    if (temp_r3_2 == 0) {
        fn_8012FE48((u32) &lbl_80209A90, 0xEEU, (u32) ((u8 *)&lbl_80209A90 + 0x1C), M2C_BITWISE(f32, temp_ret), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    }
    fn_80133BFC((s32) arg1, (s32) temp_r3_2);
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x94U);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, u32 (**)(u32), 0x28) = fn_8001B098;
        M2C_FIELD(temp_r3, void (**)(void *), 0x20) = (void (*)(void *))(fn_8001AFD8);
        M2C_FIELD(temp_r3, u32 *, 0x38) = arg1;
        M2C_FIELD(temp_r3, u32 *, 0x3C) = temp_r3_2;
        M2C_FIELD(&lbl_8029E440, u32 *, 0) = temp_r3;
        if ((s32) var_r27 > 4) {
            var_r27 = 4;
        }
        var_r3 = 0;
        if ((s32) var_r27 > 0) {
            temp_r5 = var_r27 - 8;
            if ((s32) var_r27 > 8) {
                var_r6 = &lbl_8029E440;
                var_r4 = arg4;
                var_ctr = (u32) (temp_r5 + 7) >> 3U;
                if (temp_r5 > 0) {
                    do {
                        var_r3 += 8;
                        M2C_FIELD(var_r6, s32 *, 0xC) = (s32) M2C_FIELD(var_r4, s32 *, 0);
                        M2C_FIELD(var_r6, s32 *, 0x10) = (s32) M2C_FIELD(var_r4, s32 *, 4);
                        M2C_FIELD(var_r6, s32 *, 0x14) = (s32) M2C_FIELD(var_r4, s32 *, 8);
                        M2C_FIELD(var_r6, s32 *, 0x18) = (s32) M2C_FIELD(var_r4, s32 *, 0xC);
                        M2C_FIELD(var_r6, s32 *, 0x1C) = (s32) M2C_FIELD(var_r4, s32 *, 0x10);
                        M2C_FIELD(var_r6, s32 *, 0x20) = (s32) M2C_FIELD(var_r4, s32 *, 0x14);
                        M2C_FIELD(var_r6, s32 *, 0x24) = (s32) M2C_FIELD(var_r4, s32 *, 0x18);
                        temp_r0 = M2C_FIELD(var_r4, s32 *, 0x1C);
                        var_r4 += 0x20;
                        M2C_FIELD(var_r6, s32 *, 0x28) = temp_r0;
                        var_r6 += 0x20;
                        var_ctr -= 1;
                    } while (var_ctr != 0);
                }
            }
            temp_r6 = var_r3 * 4;
            var_r5 = (int *)(arg4 + temp_r6);
            var_r4_2 = (u8 *)&temp_r6 + lbl_8029E440;
            var_ctr_2 = var_r27 - var_r3;
            if (var_r3 < (s32) var_r27) {
                do {
                    temp_r0_2 = *var_r5;
                    var_r5 += 4;
                    var_r3 += 1;
                    M2C_FIELD(var_r4_2, s32 *, 0xC) = temp_r0_2;
                    var_r4_2 += 4;
                    var_ctr_2 -= 1;
                } while (var_ctr_2 != 0);
            }
        }
        var_r3_2 = 4 - var_r3;
        var_r5_2 = (u8 *)&lbl_8029E440 + (var_r3 * 4);
        if (var_r3 < 4) {
            temp_r0_3 = var_r3_2 >> 3U;
            *((s32 *) &var_ctr_3) = temp_r0_3;
            if (temp_r0_3 != 0) {
                do {
                    M2C_FIELD(var_r5_2, s32 *, 0xC) = 0;
                    M2C_FIELD(var_r5_2, s32 *, 0x10) = 0;
                    M2C_FIELD(var_r5_2, s32 *, 0x14) = 0;
                    M2C_FIELD(var_r5_2, s32 *, 0x18) = 0;
                    M2C_FIELD(var_r5_2, s32 *, 0x1C) = 0;
                    M2C_FIELD(var_r5_2, s32 *, 0x20) = 0;
                    M2C_FIELD(var_r5_2, s32 *, 0x24) = 0;
                    M2C_FIELD(var_r5_2, s32 *, 0x28) = 0;
                    var_r5_2 += 0x20;
                    var_ctr_3 -= 1;
                } while (var_ctr_3 != 0);
                var_r3_2 &= 7;
                if (var_r3_2 != 0) {
                    goto block_17;
                }
            } else {
block_17:
                var_ctr_4 = var_r3_2;
                do {
                    M2C_FIELD(var_r5_2, s32 *, 0xC) = 0;
                    var_r5_2 += 4;
                    var_ctr_4 -= 1;
                } while (var_ctr_4 != 0);
            }
        }
        M2C_FIELD(&lbl_8029E440, u32 *, 8) = var_r27;
        var_r3_3 = &lbl_8029E220;
        var_r4_3 = 0;
        var_ctr_5 = 0xA;
loop_20:
        if ((u32) M2C_FIELD(var_r3_3, u32 *, 4) == 0U) {
            temp_r4 = var_r4_3 * 0x10;
            *((u8 *)&lbl_8029E220 + temp_r4) = (unsigned char)(&lbl_80386DB8);
            temp_r3_3 = (u8 *)&lbl_8029E220 + temp_r4;
            M2C_FIELD(temp_r3_3, u32 *, 4) = arg1;
            M2C_FIELD(temp_r3_3, u32 *, 8) = temp_r3_2;
            M2C_FIELD(temp_r3_3, u32 *, 0xC) = arg2;
        } else {
            var_r3_3 += 0x10;
            var_r4_3 += 1;
            var_ctr_5 -= 1;
            if (var_ctr_5 != 0) {
                goto loop_20;
            }
        }
        M2C_FIELD(arg1, M2C_UNK (**)(), 0x34)();
    } else {
        fn_80160030((s32) temp_r3_2);
    }
    return temp_r3;
}
