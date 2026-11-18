#pragma ppc_unroll_factor_limit 1
#include "types.h"

u64 fn_6_C1B8(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK *); /* extern */
__declspec(section ".data") extern f32 lbl_6_rodata_A00;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_A18;
__declspec(section ".data") extern f32 lbl_6_rodata_BB8;
__declspec(section ".data") extern f32 lbl_6_rodata_CBC;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_CE4;
__declspec(section ".data") extern f32 lbl_6_rodata_CEC;
__declspec(section ".data") extern f32 lbl_6_rodata_CF0;
__declspec(section ".data") extern f32 lbl_6_rodata_CF4;
__declspec(section ".data") extern f32 lbl_6_rodata_CF8;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_CFC;

void fn_6_150DC(void const *__restrict arg0, s32 arg2, s32 arg3) {
    M2C_UNK sp8;
    u32 b0;
    f32 *var_r3;
    u8 temp_r0;
    f32 temp_f26;
    s32 temp_r26;
    s32 temp_r24;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f29;
    f32 temp_f27;
    s32 temp_r27;
    s32 temp_r30;
    s32 var_r25;
    f32 temp_f25;
    u32 var_r4;

    fn_800A7134((s32) arg0, (s32) &lbl_6_rodata_A00, arg2, arg3);
    fn_800A7134((s32) &lbl_6_rodata_A00, (s32) (u32) fn_6_C1B8(0, 9, 0x280, &lbl_6_rodata_A18), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
    fn_6_C1B8(0x17, 0x42, 0xDA, &lbl_6_rodata_CE4);
    temp_r0 = M2C_FIELD(arg0, u8 *, 0x50);
    if ((s32) temp_r0 < 0x68) {
        if ((s32) temp_r0 < 0x66) {

        } else {
            /* add `extern f32 fn_8001CC7C(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_r24 = fn_8001CC7C() + 1;
            temp_f26 = lbl_6_rodata_CEC;
            temp_r27 = (s32) temp_f26;
            temp_f27 = lbl_6_rodata_CF4;
            temp_f29 = lbl_6_rodata_CF0;
            temp_r30 = temp_r24 - 1;
            temp_f30 = lbl_6_rodata_CF8;
            temp_f31 = lbl_6_rodata_BB8;
            var_r25 = 0;
loop_13:
            if (var_r25 < temp_r24) {
                temp_f25 = (temp_f27 * (f32) (var_r25 % 7)) + temp_f29;
                temp_r26 = (s32) ((temp_f26 * (f32) (var_r25 / 7)) + temp_f30);
                fn_800A719C(temp_r26, (s32) (temp_f31 + temp_f25));
                if (var_r25 == temp_r30) {
                    var_r4 = (u32) (u64) fn_801FA8E4((u32) &sp8, fn_8001C924(-1U), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
                } else {
                    var_r4 = (u32) (u64) fn_801FA8E4((u32) &sp8, fn_8001C924((u32) var_r25), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
                }
                if (var_r25 == 0x14) {
                    var_r3 = &lbl_6_rodata_CBC;
                } else {
                    var_r3 = &lbl_6_rodata_A00;
                }
                fn_800A7134((s32) var_r3, (s32) var_r4, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
                fn_800A6CF4((u32) temp_r27, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                if (var_r25 == (s8) M2C_FIELD(arg0, u8 *, 0x14D)) {
                    fn_800A1160(0x1002008FU, (u32) temp_r26, (u32) (s32) temp_f25, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_FIELD(arg0, f32 *, 0xB4), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
                }
                var_r25 += 1;
                goto loop_13;
            }
        }
    }
    if ((s32) M2C_FIELD(arg0, u8 *, 0x50) != 0x67) {
        return;
    }
    fn_800A03A4(M2C_FIELD(arg0, u32 *, 0x4C), fn_8001C924((u32) (s8) M2C_FIELD(arg0, u8 *, 0x14D)), (u32) &lbl_6_rodata_CFC, (s8) M2C_FIELD(arg0, u8 *, 0x15B) + 1, M2C_FIELD(arg0, f32 *, 0xB4));
}
