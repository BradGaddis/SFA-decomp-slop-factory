#pragma ppc_unroll_factor_limit 1
#include "types.h"

s32 fn_11_35280(s32);                               /* extern */
u32 fn_11_35370(s32);                               /* extern */
f32 fn_80011C68(M2C_UNK *, void *);                 /* extern */
M2C_UNK fn_8001FD28(void *);                        /* extern */
M2C_UNK fn_8015D214(void *);                        /* extern */
__declspec(section ".data") extern M2C_UNK lbl_11_data_1D50;
__declspec(section ".data") extern f32 lbl_11_rodata_15C8;
__declspec(section ".data") extern f32 lbl_11_rodata_15D8;
extern void *lbl_80386450;

extern M2C_UNK arg_sp44;
extern M2C_UNK arg_sp48;
void fn_11_3E04C(u8 *arg0, s32 arg1, M2C_UNK *arg2, u32 arg3, u32 arg4, void *arg5, void *arg_sp0, M2C_UNK arg_sp10, M2C_UNK arg_sp20, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp3C, f32 arg_sp40, M2C_UNK arg_sp50, M2C_UNK arg_sp68, M2C_UNK arg_sp98) {
    M2C_UNK *var_r24;
    f32 temp_f31;
    f32 var_f1;
    s32 temp_cr0_eq;
    s32 temp_r25;
    s32 temp_r30;
    s32 temp_ret;
    u16 temp_r0;
    u16 temp_r10;
    u16 var_r29;
    void *temp_r28;
    void *temp_r6;

extern u8 sp[];
    u32 saved_reg_lr;
    u32 saved_reg_f31;
    M2C_FIELD(sp + (-0x4A0 - ((s32) sp & 0xF)), M2C_UNK *, 0) = (int) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    temp_r30 = arg1 * 0x14;
    temp_r28 = lbl_80386450;
    var_r24 = arg2;
    temp_r10 = *((u8 *)&lbl_11_data_1D50 + temp_r30);
    var_r29 = temp_r10;
    if (!(M2C_FIELD(((u8 *)&lbl_11_data_1D50 + temp_r30), u8 *, 0x10) & 2)) {
        fn_80160E14((u32) temp_r10, -1U, (u32) &arg_sp30);
        arg_sp40 = arg_sp30;
        arg_sp44 = arg_sp34;
        arg_sp48 = arg_sp38;
        arg_sp40 = arg_sp30 + M2C_FIELD(arg0, f32 *, 0x80);
        arg_sp44 = arg_sp34 + M2C_FIELD(arg0, f32 *, 0x84);
        arg_sp48 = arg_sp38 + M2C_FIELD(arg0, f32 *, 0x88);
        fn_80070C78(&arg_sp40, (s32) &lbl_11_rodata_15C8, M2C_ERROR(/* Read from unset register $r5 */));
    }
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_ERROR(/* Read from unset register $f1 */) == lbl_11_rodata_15D8) {
        M2C_FIELD(temp_r28, f32 *, 0x1EC) = (f32) lbl_11_rodata_15C8;
        return;
    }
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if ((M2C_ERROR(/* Read from unset register $f1 */) == M2C_FIELD(lbl_80386450, f32 *, 0x1E0)) || (temp_r0 = M2C_FIELD(((u8 *)&lbl_11_data_1D50 + temp_r30), u16 *, 2), ((temp_r0 == 0) != 0))) {
        var_r29 = *((u8 *)&lbl_11_data_1D50 + temp_r30);
    } else {
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        if (M2C_ERROR(/* Read from unset register $f1 */) == lbl_11_rodata_15C8) {
            temp_cr0_eq = (temp_r0 == 0);
            if (temp_cr0_eq == 0) {
                if (temp_cr0_eq == 0) {
                    var_r29 = temp_r0;
                } else {
                    var_r29 = *((u8 *)&lbl_11_data_1D50 + temp_r30);
                }
            }
        }
    }
    if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) <= 0) {
        M2C_FIELD(lbl_80386450, s8 *, 0x1D8) = 1;
    }
    if (arg5 == NULL) {
        fn_8015D214(arg0 + 0x40);
        var_f1 = fn_80011C68(&arg_sp68, arg0 + 0x40);
    } else {
        fn_8015D214(arg5);
        var_f1 = fn_80011C68(&arg_sp68, arg5);
    }
    if ((var_r24 == NULL) && (arg3 != 0) && (arg4 != 0)) {
        var_f1 = M2C_BITWISE(f32, fn_80093594((u32) &arg_sp98, arg3, arg4, M2C_FIELD(((u8 *)&lbl_11_data_1D50 + temp_r30), u32 *, 8)));
        var_r24 = &arg_sp98;
    }
    if ((void *) lbl_80386450 != NULL) {
        fn_8008C92C((u32) (arg0 + 0x80), (u32) &arg_sp50, (u32) &arg_sp20, (u32) &arg_sp10, 0U, 0x10U, 0U, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
        fn_80019BE0();
        fn_80019A1C(0U, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
        fn_80019C50(&arg_sp10);
        fn_80019808(NULL, &arg_sp20, &arg_sp50);
        fn_8001FD28(arg0);
    }
    temp_r6 = (u8 *)&lbl_11_data_1D50 + temp_r30;
    if (((M2C_UNK (*)(void *, s32, void *)) M2C_FIELD(temp_r6, M2C_UNK (**)(void *, s32, void *), 4)) == NULL) {
        temp_ret = fn_11_35280(arg1);
        temp_r25 = temp_ret;
        if ((var_r24 != NULL) && (temp_r25 != 0)) {
            temp_f31 = M2C_FIELD(temp_r28, f32 *, 0x1EC);
            if (lbl_11_rodata_15C8 == temp_f31) {
                fn_80093448((u32) var_r29, (u32) &arg_sp68, (u32) temp_r25, (u32) var_r24, fn_11_35370(arg1));
            } else {
                fn_8009338C((u32) var_r29, (u32) &arg_sp68, (u32) temp_r25, (u32) var_r24, fn_11_35370(arg1), temp_f31);
            }
        } else if (lbl_11_rodata_15C8 == M2C_FIELD(temp_r28, f32 *, 0x1EC)) {
            fn_80162108();
        } else {
            fn_801621B0((s32) var_r29, (s32) (u32) (u64) temp_ret);
        }
    } else {
        M2C_FIELD(lbl_80386450, s32 *, 0x1DC) = (s32) var_r29;
        M2C_FIELD(temp_r6, M2C_UNK (**)(void *, s32, void *), 4)(arg0, arg1, lbl_80386450);
    }
    if ((void *) lbl_80386450 != NULL) {
        fn_8001FCF0(arg0);
        fn_800198B8(M2C_ERROR(/* Read from unset register $r3 */), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
        fn_80019B90();
    }
    M2C_FIELD(temp_r28, f32 *, 0x1EC) = (f32) lbl_11_rodata_15C8;
}
