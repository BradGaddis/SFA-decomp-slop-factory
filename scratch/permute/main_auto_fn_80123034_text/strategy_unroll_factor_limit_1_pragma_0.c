#pragma ppc_unroll_factor_limit 1
#include "types.h"

M2C_UNK fn_8015D214(s32);                           /* extern */
extern const f32 lbl_8038A804;
extern f32 lbl_8038A80C;

void fn_80123034(u32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    f32 sp10;
    f32 sp8;
    f32 spC;
    M2C_UNK (*temp_r12)(u32);
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f30;
    f32 var_f31;
    s16 temp_r3;
    s16 temp_r3_2;
    s16 temp_r3_3;
    u32 temp_ret;
    u32 var_r4;

    var_f31 = fn_80070990(M2C_FIELD(arg0, void **, 0xA8), arg0 + 0x40, M2C_ERROR(/* Read from unset register $r5 */));
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x184);
    if (temp_f0 < var_f31) {
        var_f31 = temp_f0;
    }
    if (lbl_8038A80C == var_f31) {
        M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) & 0xFFFFFEFF);
        return;
    }
    M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) | 0x100);
    if (M2C_FIELD(arg0, u16 *, 0x100) & 0x1000) {
        fn_8015D214(arg0 + 0x40);
        fn_80019BE0();
        fn_80019A1C(1U, (u32) (u64) fn_80019A1C(0U, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */)), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
        if (lbl_8038A80C == M2C_FIELD(arg0, f32 *, 0xE8)) {
            fn_80019C50(arg0 + 0x190);
            fn_80019808(NULL, arg0 + 0x1B8, arg0 + 0x1A0);
            fn_80019898();
        } else {
            fn_80162610(1);
            temp_f30 = (lbl_8038A804 * M2C_FIELD(arg0, f32 *, 0xE8)) + lbl_8038A804;
            fn_8001DA20(0U, (u32) &sp8);
            sp8 = M2C_FIELD(arg0, f32 *, 0x70) - sp8;
            temp_f2 = M2C_FIELD(arg0, f32 *, 0x74);
            spC = temp_f2 - spC;
            temp_f1 = M2C_FIELD(arg0, f32 *, 0x78);
            sp10 = temp_f1 - sp10;
            temp_f1_2 = M2C_BITWISE(f32, fn_8015ECE4(temp_f1, temp_f2, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
            if (temp_f1_2 < lbl_8038A80C) {
                var_r4 = (u32) (u64) fn_8015ECE4(temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
            } else {
                var_r4 = (u32) (u64) fn_8015ECE4(temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
            }
            fn_8016255C(0, (s32) var_r4, M2C_ERROR(/* Read from unset register $r5 */));
            fn_801625C0(M2C_ERROR(/* Read from unset register $r3 */), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
        }
        temp_r3 = M2C_FIELD(arg0, s16 *, 0x1DC);
        if (temp_r3 != 0) {
            fn_8015D2A4((u32) temp_r3, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        }
        temp_r3_2 = M2C_FIELD(arg0, s16 *, 0x1DE);
        if (temp_r3_2 != 0) {
            fn_8015D484((u32) temp_r3_2, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        }
        temp_r3_3 = M2C_FIELD(arg0, s16 *, 0x1E0);
        if (temp_r3_3 != 0) {
            fn_8015D660((u32) temp_r3_3, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        }
        fn_801621B0((s32) M2C_FIELD(arg0, void **, 0xA8), M2C_ERROR(/* Read from unset register $r4 */));
        temp_r12 = M2C_FIELD(arg0, M2C_UNK (**)(u32), 0x1D8);
        if (temp_r12 != NULL) {
            temp_r12(arg0);
        }
        fn_8008ABB4();
        fn_80162610(0);
        temp_ret = fn_800198B8(M2C_ERROR(/* Read from unset register $r3 */), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
        fn_800198B8(temp_ret, (u32) (u64) temp_ret, M2C_ERROR(/* Read from unset register $r5 */));
        fn_80019B90();
    }
}
