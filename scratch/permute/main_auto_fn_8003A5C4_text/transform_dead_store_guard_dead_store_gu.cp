#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8003CFD0(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800D1834(void *, void *, M2C_UNK);
extern "C" M2C_UNK fn_8015EFD0(M2C_UNK);

extern "C" u8 sp[];

__declspec(section ".data") extern M2C_UNK lbl_8020A3D8;
__declspec(section ".data") extern M2C_UNK lbl_8020A418;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern "C" f32 lbl_80385B08;
extern "C" const f32 lbl_80387438;
extern "C" const f32 lbl_8038743C;
extern "C" const f32 lbl_80387448;
extern "C" const f32 lbl_8038744C;
extern "C" f32 lbl_80387450;
extern "C" const f32 lbl_80387454;
extern "C" const f32 lbl_80387458;
extern "C" f32 lbl_8038745C;
extern "C" f32 lbl_80387460;
extern "C" const f32 lbl_80387464;
extern "C" f32 lbl_80387468;
extern "C" const f32 lbl_8038746C;
extern "C" const f32 lbl_80387470;

    extern M2C_UNK arg_sp60;
    extern M2C_UNK arg_sp5C;
    extern M2C_UNK arg_sp58;
    extern M2C_UNK arg_sp54;
    extern M2C_UNK arg_sp50;
    extern M2C_UNK arg_sp4C;
    extern M2C_UNK arg_sp3C;
    extern M2C_UNK arg_sp1C;
    extern M2C_UNK arg_sp28;
    extern M2C_UNK arg_sp24;
    extern M2C_UNK arg_sp6C;
    extern M2C_UNK arg_sp68;
    extern M2C_UNK arg_sp64;
extern "C" u32 fn_8003A5C4(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, void *arg_sp0, s32 arg_sp10, s8 arg_sp14, s32 arg_sp18, f32 arg_sp20, s32 arg_sp30, s32 arg_sp34, s32 arg_sp38, s32 arg_sp40, s32 arg_sp44, s32 arg_sp48) {
    f32 *var_r21;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 var_f31;
    s16 temp_r3;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 var_r20;
    u32 *var_r4;

    u32 saved_reg_f31;
    u32 saved_reg_lr;
    M2C_FIELD(sp + (-0xD0 - ((s32) sp & 0xF)), M2C_UNK *, 0) = (int) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    if (M2C_FIELD(sp, s32 *, 4)) M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    var_r4 = M2C_FIELD(arg0, u32 **, 0xF8);
    if ((var_r4 != NULL) && ((u32) *var_r4 == (u32) M2C_FIELD(arg0, u32 *, 0xFC))) {

    } else {
        var_r4 = (u32 *) 0;
    }
    if (var_r4 == NULL) {
        return fn_8003CFD0((u32) &lbl_802B2900, arg0);
    }
    temp_f1 = M2C_FIELD(arg0, f32 *, 0xF0);
    if (temp_f1 > lbl_80387438) {
        M2C_FIELD(arg0, f32 *, 0xF0) = (f32) (temp_f1 - lbl_80385B08);
    }
    M2C_FIELD(arg0, f32 *, 0xEC) = (f32) -((lbl_8038744C * lbl_80385B08) - M2C_FIELD(arg0, f32 *, 0xEC));
    if (M2C_FIELD(arg0, f32 *, 0xEC) <= lbl_80387438) {
        return fn_8003CFD0((u32) &lbl_802B2900, arg0);
    }
    var_r21 = &arg_sp20;
    var_r20 = 0;
    arg_sp30 = M2C_FIELD(&lbl_8020A3D8, s32 *, 0);
    arg_sp34 = M2C_FIELD(&lbl_8020A3D8, s32 *, 4);
    arg_sp38 = M2C_FIELD(&lbl_8020A3D8, s32 *, 8);
    arg_sp3C = M2C_FIELD(&lbl_8020A3D8, s32 *, 0xC);
    arg_sp40 = M2C_FIELD(&lbl_8020A3D8, s32 *, 0x10);
    arg_sp44 = M2C_FIELD(&lbl_8020A3D8, s32 *, 0x14);
    arg_sp48 = M2C_FIELD(&lbl_8020A3D8, s32 *, 0x18);
    arg_sp4C = M2C_FIELD(&lbl_8020A3D8, s32 *, 0x1C);
    arg_sp50 = M2C_FIELD(&lbl_8020A3D8, s32 *, 0x20);
    arg_sp54 = M2C_FIELD(&lbl_8020A3D8, s32 *, 0x24);
    arg_sp58 = M2C_FIELD(&lbl_8020A3D8, s32 *, 0x28);
    arg_sp5C = M2C_FIELD(&lbl_8020A3D8, s32 *, 0x2C);
    arg_sp60 = M2C_FIELD(&lbl_8020A3D8, s32 *, 0x30);
    arg_sp64 = M2C_FIELD(&lbl_8020A3D8, s32 *, 0x34);
    arg_sp68 = M2C_FIELD(&lbl_8020A3D8, s32 *, 0x38);
    arg_sp6C = M2C_FIELD(&lbl_8020A3D8, s32 *, 0x3C);
    arg_sp20 = M2C_FIELD(&lbl_8020A418, f32 *, 0);
    arg_sp24 = M2C_FIELD(&lbl_8020A418, s32 *, 4);
    arg_sp28 = M2C_FIELD(&lbl_8020A418, s32 *, 8);
loop_12:
    if ((var_r20 < 2) && (M2C_FIELD(arg0, f32 *, 0xEC) < *var_r21)) {
        var_r21 += 4;
        var_r20 += 1;
        goto loop_12;
    }
    temp_f0 = M2C_FIELD(arg0, f32 *, 0xEC);
    temp_f7 = temp_f0 - (&arg_sp20)[var_r20];
    if (temp_f7 > lbl_80387450) {
        temp_r0 = var_r20 * 0x10;
        arg_sp14 = (s8) (lbl_80387454 * *(&arg_sp30 + temp_r0));
        arg_sp14 = (s8) (lbl_80387454 * *(&arg_sp34 + temp_r0));
        arg_sp14 = (s8) (lbl_80387454 * *(&arg_sp38 + temp_r0));
    } else {
        temp_f7_2 = temp_f7 / lbl_80387450;
        temp_r0_2 = var_r20 * 0x10;
        temp_f4 = *(&arg_sp40 + temp_r0_2);
        temp_f5 = *(&arg_sp44 + temp_r0_2);
        temp_f6 = *(&arg_sp48 + temp_r0_2);
        arg_sp14 = (s8) (lbl_80387454 * ((temp_f7_2 * (*(&arg_sp30 + temp_r0_2) - temp_f4)) + temp_f4));
        arg_sp14 = (s8) (lbl_80387454 * ((temp_f7_2 * (*(&arg_sp34 + temp_r0_2) - temp_f5)) + temp_f5));
        arg_sp14 = (s8) (lbl_80387454 * ((temp_f7_2 * (*(&arg_sp38 + temp_r0_2) - temp_f6)) + temp_f6));
    }
    var_f31 = lbl_80387448;
    if (temp_f0 <= lbl_80387460) {
        var_f31 = -((lbl_80387458 * ((lbl_80387448 - fn_8015EFD0((s32) (lbl_8038745C * (lbl_80387460 - temp_f0)))) * lbl_80387464)) - var_f31);
    }
    temp_f2 = M2C_FIELD(arg0, f32 *, 0xEC);
    if (temp_f2 > lbl_8038746C) {
        var_f31 *= (lbl_80387468 - temp_f2) / lbl_8038743C;
    }
    if (temp_f2 <= lbl_8038743C) {
        var_f31 *= temp_f2 / lbl_8038743C;
    }
    arg_sp14 = (s8) (lbl_80387470 * var_f31);
    arg_sp10 = (s32) arg_sp14;
    arg_sp18 = M2C_FIELD(arg0, s32 *, 0xE4);
    arg_sp1C = M2C_FIELD(arg0, s32 *, 0xE8);
    fn_800D1834(&arg_sp18, &arg_sp10, -1);
    temp_r3 = M2C_FIELD(arg0, s16 *, 0x106);
    if (temp_r3 > 0) {
        M2C_FIELD(arg0, s16 *, 0x106) = (s16) (temp_r3 - 1);
    }
    return (u32) temp_r3;
}
