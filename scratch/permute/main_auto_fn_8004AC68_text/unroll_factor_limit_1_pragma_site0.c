#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern s32 lbl_80385AE8;
extern u32 lbl_80385B14;
extern const f32 lbl_80387808;
extern const f32 lbl_8038780C;
extern f32 lbl_80387818;

u32 fn_8004AC68(u32 arg0) {
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 var_f31;
    u32 temp_r31;
    u32 temp_ret;
    u32 var_r3;
    u8 var_r4;

    var_r3 = arg0;
    temp_r31 = var_r3;
    var_r4 = M2C_FIELD(var_r3, u8 *, 0xE6);
    if ((u32) lbl_80385B14 == var_r4) {
        fn_8003285C((void *) var_r3);
        var_r4 = (u8) (u32) (u64) fn_80046740(temp_r31);
        temp_f0 = M2C_FIELD(temp_r31, f32 *, 0x330) / lbl_80387818;
        var_r3 = (u32) ((u8 *)&lbl_802A2B60 + (M2C_FIELD(temp_r31, u8 *, 0xE6) * 0x48));
        M2C_FIELD(var_r3, f32 *, 0x20) = temp_f0;
    } else if (((u8) M2C_FIELD(temp_r31, u8 *, 0x156) != 0) && ((s32) M2C_FIELD(temp_r31, s32 *, 0x34) >= 2)) {
        temp_ret = fn_8005DF68((u32) var_r4, temp_r31 + 0x80, M2C_FIELD(temp_r31, s32 *, 0x2C0) + 0x38, temp_r31, (u32) M2C_FIELD(temp_r31, u8 *, 0x154), M2C_ERROR(/* Read from unset register $f1 */));
        var_r3 = temp_ret;
        var_r4 = (u8) (u32) (u64) temp_ret;
    }
    if ((u8) M2C_FIELD(temp_r31, u8 *, 0x156) != 0) {
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        if ((M2C_FIELD(temp_r31, f32 *, 0x270) == lbl_8038780C) || (lbl_80385AE8 & 1) || ((s16) M2C_FIELD(temp_r31, s16 *, 0x268) <= 0)) {
            fn_80070C78(temp_r31 + 0x80, (s32) var_r4, M2C_ERROR(/* Read from unset register $r5 */));
            temp_f1 = M2C_BITWISE(f32, fn_80070B80(M2C_ERROR(/* Read from unset register $f1 */)));
            var_f31 = temp_f1;
            if (temp_f1 > lbl_8038780C) {
                temp_f1_2 = M2C_FIELD(M2C_FIELD(temp_r31, void **, 0x2C0), f32 *, 0x90);
                if (temp_f1_2 < lbl_80387808) {
                    var_f31 = temp_f1_2;
                }
                fn_8004980C(temp_r31, (u32) (u64) fn_80047394(temp_r31, M2C_BITWISE(f32, fn_8008C260(temp_r31 + 0x370, temp_r31 + 0x3A0, temp_r31 + 0x360, (s32) M2C_FIELD(temp_r31, s16 *, 0x3C4)))), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
                fn_800493AC(temp_r31, var_f31, M2C_FIELD(M2C_FIELD(temp_r31, void **, 0x2C0), f32 *, 0x94), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
                fn_8008C238();
            }
        }
        var_r3 = 1;
        M2C_FIELD(temp_r31, u8 *, 0x10D) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x10D) | 1);
    }
    return var_r3;
}
