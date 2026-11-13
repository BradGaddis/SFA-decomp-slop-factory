#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern const f32 lbl_80389F64;
extern const f32 lbl_80389F70;

void fn_801066A0(u32 arg0) {
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f31;
    f32 var_f31;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r5;
    s32 temp_r5_2;
    void *temp_r3;
    void *temp_r3_2;
    u32 b0;

    M2C_FIELD(arg0, f32 *, 0x1A0) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
    M2C_FIELD(arg0, f32 *, 0x1A4) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
    M2C_FIELD(arg0, f32 *, 0x1A8) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x1C4);
    if (lbl_80389F70 != temp_f1) {
        temp_f2 = M2C_FIELD(arg0, f32 *, 0x1C8);
        temp_f31 = M2C_FIELD(arg0, f32 *, 0x1CC) + temp_f1;
        if (temp_f31 > temp_f2) {
            temp_r5 = M2C_FIELD(arg0, s32 *, 0xEC);
            temp_r4 = M2C_FIELD(arg0, s32 *, 0x1C0);
            if (temp_r4 == (s32) (temp_r5 - 1)) {
                M2C_FIELD(arg0, s32 *, 0x1C0) = temp_r5;
                return;
            }
            var_f31 = temp_f31 - temp_f2;
            M2C_FIELD(arg0, s32 *, 0x1C0) = (s32) (temp_r4 + 1);
            fn_80106A28(arg0);
            M2C_FIELD(arg0, f32 *, 0x1D0) = (f32) lbl_80389F70;
            if (var_f31 < lbl_80389F70) {
                M2C_FIELD(arg0, f32 *, 0x1D0) = (f32) lbl_80389F70;
                var_f31 = lbl_80389F70;
            }
            M2C_FIELD(arg0, f32 *, 0x1CC) = (f32) (var_f31 - M2C_FIELD(arg0, f32 *, 0x1C4));
            M2C_FIELD(arg0, f32 *, 0x1D0) = M2C_BITWISE(f32, fn_80106868(arg0 + 0x100, arg0 + 0x120, arg0 + 0x130, arg0 + 0x110, arg0));
            M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
            if (M2C_FIELD(arg0, f32 *, 0x1D0) == lbl_80389F64) {
                M2C_FIELD(arg0, f32 *, 0x1CC) = (f32) M2C_FIELD(arg0, f32 *, 0x1C8);
            }
            goto block_14;
        }
        if (temp_f31 == temp_f2) {
            temp_r5_2 = M2C_FIELD(arg0, s32 *, 0xEC);
            temp_r4_2 = M2C_FIELD(arg0, s32 *, 0x1C0);
            if (temp_r4_2 == (s32) (temp_r5_2 - 1)) {
                M2C_FIELD(arg0, s32 *, 0x1C0) = temp_r5_2;
                return;
            }
            M2C_FIELD(arg0, s32 *, 0x1C0) = (s32) (temp_r4_2 + 1);
            fn_80106A28(arg0);
            M2C_FIELD(arg0, f32 *, 0x1D0) = (f32) lbl_80389F70;
            M2C_FIELD(arg0, f32 *, 0x1CC) = (f32) lbl_80389F70;
            goto block_14;
        }
        M2C_FIELD(arg0, f32 *, 0x1D0) = M2C_BITWISE(f32, fn_80106868(arg0 + 0x100, arg0 + 0x120, arg0 + 0x130, arg0 + 0x110, arg0));
        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
        if (M2C_FIELD(arg0, f32 *, 0x1D0) == lbl_80389F64) {
            M2C_FIELD(arg0, f32 *, 0x1CC) = (f32) M2C_FIELD(arg0, f32 *, 0x1C8);
        }
block_14:
        fn_800FA944(arg0 + 0x80, arg0 + 0x100, arg0 + 0x120, arg0 + 0x130, arg0 + 0x110, M2C_ERROR(/* Read from unset register $r8 */));
        fn_8015E8A8(arg0 + 0x220, arg0 + 0x80, arg0 + 0x1A0);
        temp_r3 = (void *)(arg0 + 0x220);
        fn_8015E904(temp_r3, temp_r3);
        temp_r3_2 = (void *)(arg0 + 0x220);
        fn_8015E8DC(temp_r3_2, temp_r3_2, M2C_ERROR(/* Read from unset register $r5 */));
    }
}
