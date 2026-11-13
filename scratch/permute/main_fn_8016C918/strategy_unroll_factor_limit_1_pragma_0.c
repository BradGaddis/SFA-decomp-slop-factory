#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;
__declspec(section ".data") extern M2C_UNK lbl_802FA2B0;
extern const f32 lbl_8038ACDC;
extern const f32 lbl_8038ACE4;
extern const f32 lbl_8038ACE8;

    extern M2C_UNK fn_8016AE58;
    extern M2C_UNK arg_sp18;
    extern M2C_UNK arg_sp14;
    extern M2C_UNK arg_sp24;
    extern M2C_UNK arg_sp20;
void fn_8016C918(u32 arg0, f32 farg0, f32 farg1, void const *arg_sp0, f32 arg_sp10, f32 arg_sp1C, f32 arg_sp28, f32 arg_sp30, M2C_UNK arg_sp34, M2C_UNK arg_sp40, M2C_UNK arg_sp4C, M2C_UNK arg_sp60, M2C_UNK arg_sp90, M2C_UNK arg_spA0) {
    f32 temp_f31;
    f32 temp_f31_2;
    s32 var_r28;
    u16 var_r31;
    void *temp_r30;
    void *temp_r31;
    void *temp_r3;
    u8 *var_r25;
    u8 *var_r26;
    u8 *var_r28_2;

    u8 *sp;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0x110 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    temp_r31 = M2C_FIELD(arg0, void **, 0x8C);
    temp_r30 = (void *) (M2C_FIELD(temp_r31, s32 *, 0x1C) + (M2C_FIELD(M2C_FIELD(arg0, void **, 0x88), u8 *, 0x19) * 8));
    fn_8015D25C(&arg_spA0);
    if ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) * (M2C_FIELD(&lbl_802FA0B0, f32 *, 0) * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14))) < lbl_8038ACE8) {
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) = (f32) lbl_8038ACE4;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) = (f32) lbl_8038ACE4;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0) = (f32) lbl_8038ACE4;
    }
    fn_8015D214((s32) &lbl_802FA2B0);
    fn_8015DE64(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015D25C(&arg_sp60);
    fn_8015D214((s32) &arg_spA0);
    temp_r3 = M2C_FIELD(temp_r31, void **, 0x24);
    var_r26 = M2C_FIELD(temp_r30, void **, 0);
    if ((temp_r3 != NULL) && ((s8) M2C_FIELD(temp_r3, u8 *, 0xA) != 0)) {
        ((s32)0);
        fn_8015CDF8();
        temp_f31 = lbl_8038ACDC;
        var_r28 = 0;
loop_6:
        if (var_r28 < (s32) M2C_FIELD(temp_r31, u16 *, 0x64)) {
            arg_sp1C = ((s32)0);
            arg_sp20 = ((s32)0);
            arg_sp24 = ((s32)0);
            arg_sp10 = ((s32)0);
            arg_sp14 = ((s32)0);
            arg_sp18 = ((s32)0);
            fn_8015EA1C(&arg_sp4C, &arg_sp1C, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            fn_8015EAE8(&arg_sp40, &arg_sp10);
            fn_8013B38C((u32) &arg_sp34, (u32) &arg_sp40, (u32) &arg_sp28, M2C_BITWISE(f32, PSVECSubtract(&arg_sp4C, &arg_sp90, &arg_sp34)));
            var_r28 += 1;
            M2C_FIELD(var_r26, f32 *, 4) = (f32) ((temp_f31 * arg_sp30) + temp_f31);
            M2C_FIELD(var_r26, f32 *, 0) = (f32) ((temp_f31 * arg_sp28) + temp_f31);
            var_r26 += 8;
            goto loop_6;
        }
        ((s32)0);
    } else {
        var_r25 = M2C_FIELD(temp_r31, void **, 0x60);
        var_r28_2 = M2C_FIELD(temp_r31, void **, 0x68);
        var_r31 = M2C_FIELD(temp_r31, u16 *, 0x64);
        temp_f31_2 = lbl_8038ACDC;
loop_10:
        if ((s32) var_r31 != 0) {
            fn_8015EA1C(&arg_sp4C, var_r25, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            fn_8015EAE8(&arg_sp40, var_r28_2);
            fn_8013B38C((u32) &arg_sp34, (u32) &arg_sp40, (u32) &arg_sp28, M2C_BITWISE(f32, PSVECSubtract(&arg_sp4C, &arg_sp90, &arg_sp34)));
            var_r31 -= 1;
            var_r25 += 0xC;
            var_r28_2 += 0xC;
            M2C_FIELD(var_r26, f32 *, 4) = (f32) ((temp_f31_2 * arg_sp30) + temp_f31_2);
            M2C_FIELD(var_r26, f32 *, 0) = (f32) ((temp_f31_2 * arg_sp28) + temp_f31_2);
            var_r26 += 8;
            goto loop_10;
        }
    }
    DCFlushRange(M2C_FIELD(temp_r30, void **, 0), M2C_FIELD(temp_r30, u16 *, 4) * 8);
    fn_80189934();
    if ((s32) *(M2C_FIELD(arg0, u8 ***, 0x80) + (M2C_FIELD(arg0, s32 *, 0) * 4)) != 0xD) {
        fn_8016B1E8(arg0, (u32) fn_8016AE58);
        return;
    }
    fn_8016B5B0((s32) arg0, fn_8016AE58);
}
