#include "types.h"

M2C_UNK fn_80011CCC(M2C_UNK *, M2C_UNK *);          /* extern */
u64 fn_8015D214(M2C_UNK *);                         /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8022BB20;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern const f32 lbl_80388178;
extern const f32 lbl_8038817C;
extern const f32 lbl_803881AC;
extern f32 lbl_803881B0;

u32 fn_80077D3C(u32 arg0, f32 farg0) {
    M2C_UNK sp50;
    M2C_UNK sp10;
    f32 var_f1;
    f32 var_f2;
    f32 var_f31;
    s32 temp_r0;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r4;
    u32 temp_r4_2;
    u32 temp_ret;
    u32 var_r3;
    u8 *temp_r5;
    void *temp_r6;
    u8 *var_r31;
    u32 b0;

    u32 saved_reg_lr;
    u32 saved_reg_f31;
    u32 saved_reg_f30;
    u32 saved_reg_r31;
    u32 saved_reg_r30;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -0x24) = (s32) saved_reg_r31;
    M2C_FIELD(M2C_ERROR(/* Read from unset register $r12 */), s32 *, -0x28) = (s32) saved_reg_r30;
    var_r31 = (u8 *)&lbl_8022BB20 + 0x338;
    if ((M2C_FIELD & 0xFF)(&lbl_802A2B60, u8 *, 0x13D) != 0) {
        var_r31 = (u8 *)&lbl_8022BB20 + 0x320;
    }
    temp_r6 = M2C_FIELD(arg0, void **, 0x104);
    if (temp_r6 != NULL) {
        temp_r3 = (s16) M2C_FIELD(temp_r6, s16 *, 0x210) >> 1;
        if ((temp_r3 >= 0) && (temp_r3 < 4)) {
            temp_r5 = (u8 *)&lbl_8022BB20 + 0x3B0;
            temp_r3_2 = temp_r3 * 8;
            temp_r4 = (s8) M2C_FIELD(arg0, u8 *, 0x1FB) << 5;
            var_f1 = *(temp_r5 + (temp_r3_2 + temp_r4));
            var_f2 = M2C_FIELD((temp_r5 + temp_r4 + temp_r3_2), f32 *, 4);
        } else {
            var_f2 = lbl_80388178;
            var_f1 = var_f2;
        }
        var_f31 = M2C_FIELD(temp_r6, f32 *, 0x214);
    } else {
        var_f31 = lbl_80388178;
        var_f2 = var_f31;
        var_f1 = var_f31;
    }
    temp_ret = fn_80160D18(0U, var_f1, var_f2);
    var_r3 = temp_ret;
    if ((s16) *(var_r31 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 4)) != 0) {
        fn_800134B4(M2C_BITWISE(f32, fn_80014538(M2C_BITWISE(f32, temp_ret), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        fn_80011CCC(&sp10, &sp50);
        temp_r4_2 = (u32) fn_8015D214(&sp10);
        if (var_f31 < lbl_8038817C) {
            fn_801621B0((s32) *(var_r31 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 4)), (s32) temp_r4_2);
        } else {
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (var_f31 == lbl_803881B0) {
                temp_r0 = (s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 4;
                fn_80162250((u32) *(var_r31 + temp_r0), (u32) M2C_FIELD((var_r31 + temp_r0), s16 *, 2), var_f31, lbl_803881AC * farg0);
            } else {
                fn_801621B0((s32) M2C_FIELD((var_r31 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 4)), s16 *, 2), (s32) temp_r4_2);
            }
        }
        var_r3 = fn_80160D18(0U, lbl_80388178, lbl_80388178);
    }
    return var_r3;
}
