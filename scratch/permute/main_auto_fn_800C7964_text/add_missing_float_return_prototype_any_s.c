#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021293C;
__declspec(section ".data") extern M2C_UNK lbl_8021294C;
extern M2C_UNK *lbl_80386154;
extern u8 lbl_80386158;
extern M2C_UNK *lbl_8038615C;
extern u8 lbl_80386160;
extern const f32 lbl_80389204;
extern const f32 lbl_80389208;
extern const f32 lbl_8038920C;
extern f32 lbl_8038921C;
extern f32 lbl_80389220;
extern const f32 lbl_8038922C;
extern const f32 lbl_80389230;
extern const f32 lbl_80389268;
extern const f32 lbl_8038926C;
extern f32 lbl_80389270;
extern f32 lbl_80389274;
extern f32 lbl_80389278;
extern const f32 lbl_8038927C;
extern const f32 lbl_80389280;
extern const f32 lbl_80389284;
extern const f32 lbl_80389288;
extern const f32 lbl_8038928C;
extern f32 lbl_80389290;

u32 fn_800C7964(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    s32 sp8;
    f32 temp_f18;
    f32 temp_f18_2;
    f32 temp_f19;
    f32 temp_f19_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f20;
    u32 temp_ret;
    f32 temp_f22;
    f32 temp_f23;
    f32 temp_f24;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f30;
    s32 temp_r22;
    s32 temp_r22_2;
    s32 temp_r25;
    s32 temp_r26;
    s32 temp_r26_2;
    u32 temp_r3;
    u32 temp_r4;
    u32 temp_r4_2;
    f32 temp_f21;
    u32 temp_ret_2;
    s32 phi_r4;
    u32 phi_r27;
    s32 phi_r28;
    s32 phi_r4_2;
    u32 phi_r27_2;
    s32 phi_r25;

    __typeof__(fn_8017703C(lbl_8038920C, lbl_8038920C, lbl_80389270, lbl_80389274, lbl_8038920C, lbl_80389208)) __m2c_bw1;
    if ((s8) lbl_80386158 == 0) {
        lbl_80386158 = 1;
        lbl_80386154 = &lbl_8021293C;
    }
    if ((s8) lbl_80386160 == 0) {
        lbl_80386160 = 1;
        lbl_8038615C = &lbl_8021294C;
    }
    fn_801803D0(0x2000U, lbl_80389268, lbl_8038926C, lbl_8038922C);
    __m2c_bw1 = (fn_8017703C(lbl_8038920C, lbl_8038920C, lbl_80389270, lbl_80389274, lbl_8038920C, lbl_80389208));
    fn_800C7DC0(arg0, (*( f32 *)(void *)&__m2c_bw1), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    temp_f23 = lbl_8038921C;
    temp_f24 = lbl_80389230;
    temp_f26 = lbl_8038927C;
    temp_f28 = lbl_80389204;
    temp_f29 = lbl_80389290;
    temp_f30 = lbl_80389280;
    temp_f22 = lbl_80389284;
    temp_f20 = lbl_80389278;
    temp_f21 = lbl_80389220;
    temp_f25 = lbl_8038928C;
    phi_r4 = 0x01000000;
    phi_r28 = 0;
    phi_r25 = 0;
    do {
        phi_r27 = 0U;
loop_7:
        temp_ret = strlen((s32) lbl_80386154, phi_r4);
        temp_r4 = (u32) (u64) temp_ret;
        phi_r4_2 = (s32) temp_r4;
        if (phi_r27 < temp_ret) {
            temp_f18 = temp_f28 * M2C_FIELD(arg0, f32 *, 0x3C);
            temp_r26 = ((s32) ((temp_f20 * (temp_f21 + (f32) phi_r28)) / temp_f26) + (phi_r27 * (0x31C7U / strlen((s32) lbl_80386154, (s32) temp_r4)))) - M2C_FIELD(arg0, s32 *, 0x54);
            temp_r22 = fn_800C91A4((s32) *(lbl_80386154 + phi_r27));
            temp_f19 = (temp_f22 * fn_8015F068(temp_r26)) + temp_f30;
            temp_f1 = (temp_f22 * -fn_8015EFD0(temp_r26)) + temp_f30;
            sp8 = 0x01000714;
            phi_r4 = (s32) (u32) (u64) fn_800A1460(0x10003A1DU, (u32) (s32) temp_f19, (u32) (s32) temp_f1, 0x8CU, 0x50U, 0xF0U, (u32) temp_r26, 4U, lbl_8038922C, temp_f18, lbl_80389288, lbl_80389288, temp_f23 * (f32) (temp_r22 % 13), temp_f24 * (f32) (temp_r22 / 13), temp_f23, temp_f24);
            phi_r27 += 1;
            goto loop_7;
        }
        phi_r27_2 = 0U;
loop_10:
        temp_ret_2 = strlen((s32) lbl_8038615C, phi_r4_2);
        temp_r3 = temp_ret_2;
        temp_r4_2 = (u32) (u64) temp_ret_2;
        phi_r4 = (s32) temp_r4_2;
        if (phi_r27_2 < temp_r3) {
            temp_f19_2 = temp_f28 * M2C_FIELD(arg0, f32 *, 0x3C);
            temp_r26_2 = ((s32) ((temp_f20 * (temp_f25 + (f32) phi_r28)) / temp_f26) + (phi_r27_2 * (0x4000U / strlen((s32) lbl_8038615C, (s32) temp_r4_2)))) - M2C_FIELD(arg0, s32 *, 0x54);
            /* add `extern f32 fn_800C91A4(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_r22_2 = fn_800C91A4((s32) *(lbl_8038615C + phi_r27_2));
            temp_f18_2 = (temp_f29 * fn_8015F068(temp_r26_2)) + temp_f30;
            temp_f1_2 = (temp_f29 * -fn_8015EFD0(temp_r26_2)) + temp_f30;
            sp8 = 0x01000714;
            phi_r4_2 = (s32) (u32) (u64) fn_800A1460(0x10003A1DU, (u32) (s32) temp_f18_2, (u32) (s32) temp_f1_2, 0x8CU, 0x50U, 0xF0U, (u32) temp_r26_2, 4U, lbl_8038922C, temp_f19_2, lbl_80389208, lbl_80389208, temp_f23 * (f32) (temp_r22_2 % 13), temp_f24 * (f32) (temp_r22_2 / 13), temp_f23, temp_f24);
            phi_r27_2 += 1;
            goto loop_10;
        }
        temp_r25 = phi_r25 + 1;
        phi_r28 += 0xB4;
        phi_r25 = temp_r25;
    } while (temp_r25 < 2);
    return temp_r3;
}
