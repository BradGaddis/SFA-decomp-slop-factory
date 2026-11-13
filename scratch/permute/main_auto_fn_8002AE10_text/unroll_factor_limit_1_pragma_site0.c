#pragma ppc_unroll_factor_limit 1
#include "types.h"

u64 fn_8015D214(s32);                               /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80225830;
extern const f32 lbl_803871EC;
extern f32 lbl_803871F0;
extern f32 lbl_803871F4;
extern f32 lbl_803871F8;
extern const f32 lbl_803871FC;
extern const f32 lbl_80387200;

void fn_8002AE10(u32 arg0, u32 arg1) {
    s32 var_r29;
    f32 var_f30;
    f32 var_f31;
    s16 temp_r30;
    f32 temp_f3;
    u32 *var_r31;
    u8 temp_r0;
    u32 temp_ret;

    var_r31 = M2C_FIELD(arg0, u32 **, 0xC0);
    if ((var_r31 != NULL) && ((u32) *var_r31 == (u32) M2C_FIELD(arg0, u32 *, 0xC4))) {

    } else {
        var_r31 = NULL;
    }
    if (var_r31 != NULL) {
        temp_r0 = M2C_FIELD(var_r31, u8 *, 0x30E);
        var_r29 = 0;
        var_f31 = M2C_FIELD(var_r31, f32 *, 0x2AC);
        if (temp_r0 < 3U) {
            temp_r30 = *((u8 *)&lbl_80225830 + (temp_r0 * 0x1A) + (M2C_FIELD(arg0, s32 *, 0xC8) * 2));
            if (temp_r30 != -1) {
                fn_80019A1C(0U, (u32) (u64) fn_80019BE0(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */)), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
                fn_80019C50(var_r31 + 0x330);
                fn_80019808(0U, (u32) (var_r31 + 0x358), (u32) (var_r31 + 0x340));
                temp_f3 = M2C_FIELD(var_r31, f32 *, 0x3B0);
                if (temp_f3 > lbl_803871EC) {
                    var_f30 = lbl_803871F4 - temp_f3;
                    var_f31 = lbl_803871F0 - temp_f3;
                    if (var_f30 < lbl_803871EC) {
                        var_f30 = lbl_803871F8;
                    }
                    fn_80162610(1);
                    temp_ret = fn_8016255C(0U, lbl_803871EC, lbl_803871FC * var_f30);
                    fn_801625C0(temp_ret, (s32) (u32) (u64) temp_ret, M2C_ERROR(/* Read from unset register $r5 */));
                    var_r29 = 1;
                }
                M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                if (var_f31 == lbl_80387200) {
                    fn_8015D214(arg0 + 0x40);
                    fn_80162108((u32) temp_r30);
                } else if (var_f31 > lbl_803871EC) {
                    fn_801621B0((s32) temp_r30, (s32) (u32) fn_8015D214(arg0 + 0x40));
                }
                if (var_r29 != 0) {
                    fn_8008ABB4();
                    fn_80162610(0);
                }
                fn_800198B8(M2C_ERROR(/* Read from unset register $r3 */), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
                fn_80019B90();
            }
        }
    } else {
        fn_8015D214(arg0 + 0x40);
        fn_80162108((u32) M2C_FIELD(((u8 *)&lbl_80225830 + (M2C_FIELD(arg0, s32 *, 0xC8) * 2)), s16 *, 0x34));
    }
}
