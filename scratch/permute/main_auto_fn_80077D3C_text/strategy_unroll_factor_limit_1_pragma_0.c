#pragma ppc_unroll_factor_limit 1
#include "types.h"

M2C_UNK fn_80011CCC(M2C_UNK *, M2C_UNK *);          /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8022BB20;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern const f32 lbl_80388178;
extern const f32 lbl_8038817C;
extern f32 lbl_803881B0;

void fn_80077D3C(u32 arg0, f32 farg0, void *arg_sp0, M2C_UNK arg_sp10, M2C_UNK arg_sp50) {
    M2C_UNK *var_r4;
    M2C_UNK *var_r5;
    f32 var_f31;
    s32 temp_r0;
    s32 temp_r3;
    void *temp_r6;
    u8 *var_r31;

    u8 *sp;
    u32 saved_reg_r30;
    u32 saved_reg_r31;
    u32 saved_reg_f30;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0xB0 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(sp, s32 *, -0x24) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -0x28) = (s32) saved_reg_r30;
    var_r5 = &lbl_8022BB20;
    var_r4 = &lbl_8022BB20;
    var_r31 = (u8 *)&lbl_8022BB20 + 0x338;
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 0) {
        var_r31 = (u8 *)&lbl_8022BB20 + 0x320;
    }
    temp_r6 = M2C_FIELD(arg0, void **, 0x104);
    if (temp_r6 != NULL) {
        temp_r3 = (s16) M2C_FIELD(temp_r6, s16 *, 0x210) >> 1;
        if ((temp_r3 >= 0) && (temp_r3 < 4)) {
            var_r5 = (int *) ((u8 *)&lbl_8022BB20 + 0x3B0);
            var_r4 = (int *) (((s8) M2C_FIELD(arg0, u8 *, 0x1FB) << 5) + (temp_r3 * 8));
        }
        var_f31 = M2C_FIELD(temp_r6, f32 *, 0x214);
    } else {
        var_f31 = lbl_80388178;
    }
    fn_80160D18(0, (s32) var_r4, (s32) var_r5);
    if ((s16) *(var_r31 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 4)) != 0) {
        fn_800134B4(M2C_BITWISE(f32, fn_80014538(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        fn_80011CCC(&arg_sp10, &arg_sp50);
        fn_8015D214((s32) &arg_sp10);
        if (var_f31 < lbl_8038817C) {
            fn_801621B0((s32) *(var_r31 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 4)), ((s32)0));
        } else {
            ((s32)0);
            if (var_f31 == lbl_803881B0) {
                temp_r0 = (s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 4;
                fn_80162250((void *) *(var_r31 + temp_r0), (void *) M2C_FIELD((var_r31 + temp_r0), s16 *, 2), ((s32)0), ((s32)0));
            } else {
                fn_801621B0((s32) M2C_FIELD((var_r31 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 4)), s16 *, 2), ((s32)0));
            }
        }
        fn_80160D18(0, ((s32)0), ((s32)0));
    }
}
