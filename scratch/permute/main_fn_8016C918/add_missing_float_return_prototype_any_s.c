#include "types.h"

f32 fn_8015D214(M2C_UNK *);                         /* extern */
f32 fn_8015EAE8(M2C_UNK *, f32 *);                  /* extern */
M2C_UNK fn_80189934();                              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;
__declspec(section ".data") extern M2C_UNK lbl_802FA2B0;
extern f32 lbl_8038ACDC;
extern const f32 lbl_8038ACE4;
extern f32 lbl_8038ACE8;

    extern M2C_UNK fn_8016AE58;
u32 fn_8016C918(u32 arg0, f32 farg0, f32 farg1) {
    M2C_UNK spA0;
    M2C_UNK sp90;
    M2C_UNK sp60;
    M2C_UNK sp4C;
    M2C_UNK sp40;
    M2C_UNK sp34;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 *var_r28_2;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 var_f1;
    s32 var_r28;
    u16 var_r31;
    void *temp_r30;
    void *temp_r31;
    void *temp_r3;
    u8 *var_r26;
    u32 b0;

    u32 sp30;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    M2C_FIELD(((u8 *)0), s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(((u8 *)0), f64 *, -0x10) = (f64) saved_reg_f31;
    temp_r31 = M2C_FIELD(arg0, void **, 0x8C);
    temp_r30 = (void *) (M2C_FIELD(temp_r31, s32 *, 0x1C) + (M2C_FIELD(M2C_FIELD(arg0, void **, 0x88), u8 *, 0x19) * 8));
    fn_8015D25C(farg0);
    if ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) * (M2C_FIELD(&lbl_802FA0B0, f32 *, 0) * M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14))) < lbl_8038ACE8) {
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) = (f32) lbl_8038ACE4;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) = (f32) lbl_8038ACE4;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0) = (f32) lbl_8038ACE4;
    }
    fn_8015D25C(M2C_BITWISE(f32, fn_8015DE64(fn_8015D214(&lbl_802FA2B0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))));
    /* add `extern f32 fn_8015D214(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_f1 = fn_8015D214(&spA0);
    temp_r3 = M2C_FIELD(temp_r31, void **, 0x24);
    var_r26 = M2C_FIELD(temp_r30, void **, 0);
    if ((temp_r3 != NULL) && ((s8) M2C_FIELD(temp_r3, u8 *, 0xA) != 0)) {
        ((s32)0);
        fn_8015CDF8();
        temp_f31 = lbl_8038ACDC;
        var_r28 = 0;
loop_6:
        if (var_r28 < (s32) M2C_FIELD(temp_r31, u16 *, 0x64)) {
            sp1C = ((s32)0);
            sp20 = ((s32)0);
            sp24 = ((s32)0);
            sp10 = ((s32)0);
            sp14 = ((s32)0);
            sp18 = ((s32)0);
            fn_8015EA1C(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            fn_8013B38C((u32) &sp34, (u32) &sp40, (u32) &sp28, M2C_BITWISE(f32, fn_8013B2C8(fn_8015EAE8(&sp40, &sp10), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))));
            var_r28 += 1;
            M2C_FIELD(var_r26, f32 *, 4) = (f32) ((temp_f31 * sp30) + temp_f31);
            M2C_FIELD(var_r26, f32 *, 0) = (f32) ((temp_f31 * sp28) + temp_f31);
            var_r26 += 8;
            goto loop_6;
        }
        ((s32)0);
    } else {
        var_r28_2 = M2C_FIELD(temp_r31, f32 **, 0x68);
        var_r31 = M2C_FIELD(temp_r31, u16 *, 0x64);
        temp_f31_2 = lbl_8038ACDC;
loop_10:
        if ((s32) var_r31 != 0) {
            fn_8015EA1C(var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            var_f1 = M2C_BITWISE(f32, fn_8013B38C((u32) &sp34, (u32) &sp40, (u32) &sp28, M2C_BITWISE(f32, fn_8013B2C8(fn_8015EAE8(&sp40, var_r28_2), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)))));
            var_r31 -= 1;
            var_r28_2 += 0xC;
            M2C_FIELD(var_r26, f32 *, 4) = (f32) ((temp_f31_2 * sp30) + temp_f31_2);
            M2C_FIELD(var_r26, f32 *, 0) = (f32) ((temp_f31_2 * sp28) + temp_f31_2);
            var_r26 += 8;
            goto loop_10;
        }
    }
    DCFlushRange((u32) M2C_FIELD(temp_r30, void **, 0), M2C_FIELD(temp_r30, u16 *, 4) * 8, ((s32)0));
    fn_80189934();
    if ((s32) M2C_FIELD(M2C_FIELD(arg0, s32 *, 0x80) + (M2C_FIELD(arg0, s32 *, 0) * 4), M2C_UNK *, 0) != 0xD) {
        return fn_8016B1E8(arg0, (u32) fn_8016AE58);
    }
    return fn_8016B5B0(arg0, (u32) fn_8016AE58);
}
