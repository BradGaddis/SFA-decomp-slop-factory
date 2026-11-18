#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;
extern s32 lbl_80386298;
extern s32 lbl_8038629C;
extern const f32 lbl_80389A14;
extern const f32 lbl_80389A18;
extern f32 lbl_80389A24;
extern f32 lbl_80389A28;
extern const f32 lbl_80389A38;
extern const f32 lbl_80389A68;
extern const f32 lbl_80389A6C;
extern const f32 lbl_80389A88;
extern f32 lbl_80389A8C;
extern f32 lbl_80389A90;
extern f32 lbl_80389A94;
extern const f32 lbl_80389AA0;

u32 fn_800F373C(u32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f25;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f24;
    f32 temp_f24_2;
    f32 temp_f1_4;
    f32 temp_f31;
    u8 *temp_r3;
    f32 var_f26;
    f32 var_f27;
    f32 var_f28;
    s32 temp_r27;
    s32 var_r26;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 var_r3;
    u32 var_r4;
    u8 temp_r0;
    f32 temp_f30;
    u8 *temp_r4;
    void *__restrict var_r3_2;

    var_r3 = arg0;
    if ((u8) M2C_FIELD(var_r3, u8 *, 0xB) != 0) {
        fn_800D6DB4();
        temp_r4 = M2C_FIELD(var_r3, void **, 0x1C0);
        fn_800D6D7C((s32) var_r3, (s32) (temp_r4 + 0x40), M2C_FIELD(temp_r4, s32 *, 0x38));
        fn_800D6D7C((s32) var_r3, lbl_80386298, lbl_8038629C);
        var_r4 = (u32) (u64) fn_800D6CA0(var_r3, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
        temp_f1 = M2C_FIELD(var_r3, f32 *, 0x1C);
        if (temp_f1 > lbl_80389A6C) {
            var_f27 = lbl_80389A38;
        } else {
            temp_f1_2 = lbl_80389A88 * (temp_f1 - lbl_80389A68);
            temp_ret = fn_8015EFD0((u32) (s32) (temp_f1_2 * lbl_80389A28), var_r4, temp_f1_2);
            temp_f1_3 = M2C_BITWISE(f32, temp_ret);
            var_r4 = (u32) (u64) temp_ret;
            var_f27 = (lbl_80389A14 * temp_f1_3) + lbl_80389A38;
        }
        if (var_f27 > lbl_80389A14) {
            var_f28 = lbl_80389A8C;
        } else {
            temp_f1_4 = lbl_80389A88 * (var_f27 - lbl_80389A38);
            /* add `extern f32 fn_8015F068(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_ret_2 = fn_8015F068((u32) (s32) (temp_f1_4 / lbl_80389A90), var_r4, temp_f1_4);
            temp_f1_5 = M2C_BITWISE(f32, temp_ret_2);
            var_r4 = (u32) (u64) temp_ret_2;
            var_f28 = lbl_80389A8C * temp_f1_5;
        }
        temp_f1_6 = lbl_80389A94 * M2C_FIELD(var_r3, f32 *, 0x38);
        temp_f24 = M2C_FIELD(var_r3, f32 *, 0x30);
        temp_ret_3 = fn_8015EFD0((u32) (s32) (temp_f1_6 / M2C_FIELD(var_r3, f32 *, 0x3C)), var_r4, temp_f1_6);
        fn_801FFD00(temp_ret_3, (s32) (u32) (u64) temp_ret_3, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */));
        var_f26 = (f32) M2C_ERROR(/* Read from unset register $f1 */);
        if (lbl_80389A38 == var_f27) {
            var_f26 = lbl_80389A18;
        }
        temp_f30 = lbl_80389A24;
        var_r26 = 0;
        temp_f31 = lbl_80389A18;
        temp_f24_2 = lbl_80389A38;
        temp_f25 = lbl_80389AA0;
        temp_r27 = (s32) (f32) M2C_BITWISE(f64, fn_801FF45C(M2C_ERROR(/* Read from unset register $r3 */), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), var_f27));
loop_16:
        if (var_r26 < temp_r27) {
            if (var_f26 > ((f32) temp_r27 * temp_f30)) {
                var_f26 -= (f32) temp_r27;
            }
            temp_r3 = M2C_FIELD(var_r3, void **, 4);
            temp_r0 = M2C_FIELD(M2C_FIELD(temp_r3, void **, 0x6C), u8 *, 7);
            if (temp_r0 != 0) {
                var_r3_2 = temp_r3 + 0x6C + temp_r0;
            } else {
                var_r3_2 = NULL;
            }
            M2C_FIELD(&lbl_802FA0B0, f32 *, 0) = (f32) M2C_FIELD(var_r3_2, f32 *, 0);
            M2C_FIELD(&lbl_802FA0B0, f32 *, 4) = (f32) M2C_FIELD(var_r3_2, f32 *, 4);
            M2C_FIELD(&lbl_802FA0B0, f32 *, 8) = (f32) M2C_FIELD(var_r3_2, f32 *, 8);
            M2C_FIELD(&lbl_802FA0B0, f32 *, 0xC) = temp_f31;
            M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10) = (f32) M2C_FIELD(var_r3_2, f32 *, 0xC);
            M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) = (f32) M2C_FIELD(var_r3_2, f32 *, 0x10);
            M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18) = (f32) M2C_FIELD(var_r3_2, f32 *, 0x14);
            M2C_FIELD(&lbl_802FA0B0, f32 *, 0x1C) = temp_f31;
            M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20) = (f32) M2C_FIELD(var_r3_2, f32 *, 0x18);
            M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24) = (f32) M2C_FIELD(var_r3_2, f32 *, 0x1C);
            M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) = (f32) M2C_FIELD(var_r3_2, f32 *, 0x20);
            M2C_FIELD(&lbl_802FA0B0, f32 *, 0x2C) = temp_f31;
            M2C_FIELD(&lbl_802FA0B0, f32 *, 0x30) = (f32) M2C_FIELD(var_r3_2, f32 *, 0x24);
            M2C_FIELD(&lbl_802FA0B0, f32 *, 0x34) = (f32) M2C_FIELD(var_r3_2, f32 *, 0x28);
            M2C_FIELD(&lbl_802FA0B0, f32 *, 0x38) = (f32) M2C_FIELD(var_r3_2, f32 *, 0x2C);
            M2C_FIELD(&lbl_802FA0B0, f32 *, 0x3C) = temp_f24_2;
            fn_8015D8DC((s32) M2C_FIELD(var_r3, void **, 4), (s32) (u32) (u64) fn_8015D840(M2C_FIELD(M2C_FIELD(var_r3, void **, 4), f32 *, 0xE8) * (var_f26 * var_f28), temp_f31, temp_f31, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)), M2C_ERROR(/* Read from unset register $r5 */));
            fn_800D7534(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
            fn_800F2E50(var_r3, (u32) (u64) fn_8018898C((u32) &lbl_802FA0B0, 0U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */)), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), var_f27, var_f26, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
            var_f26 += temp_f24_2;
            var_r26 += 1;
            goto loop_16;
        }
        var_r3 = fn_800D6B68(M2C_FIELD(M2C_FIELD(var_r3, void **, 4), f32 *, 0x188));
    }
}
