#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

__declspec(section ".data") extern M2C_UNK lbl_802D2D40;
__declspec(section ".data") extern M2C_UNK lbl_802D3010;
__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;
extern "C" f32 lbl_80385600;
extern "C" void *lbl_80386AF0;
extern "C" const s32 lbl_80389858;
extern "C" f32 lbl_80389864;
extern "C" const f32 lbl_80389868;
extern "C" const f32 lbl_80389890;
extern "C" f32 lbl_80389894;
extern "C" const f32 lbl_80389898;
extern "C" const f32 lbl_8038989C;
extern "C" f32 lbl_803898A0;
extern "C" f32 lbl_803898A4;
extern "C" const f32 lbl_803898A8;
extern "C" f32 lbl_803898AC;
extern "C" const f32 lbl_803898B0;
extern "C" const f32 lbl_803898B4;
extern "C" const f32 lbl_803898B8;
extern "C" const f32 lbl_803898BC;

extern "C" M2C_UNK fn_8018898C(...);
extern "C" M2C_UNK fn_800D7534(...);
extern "C" M2C_UNK fn_8015D8DC(...);
extern "C" M2C_UNK fn_8015F068(...);
extern "C" M2C_UNK fn_8015EFD0(...);
    extern M2C_UNK fn_8015D1C4();
extern "C" u32 fn_800ED308(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7, f32 farg0, f32 farg1, f32 farg2) {
    s32 sp30;
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f24;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 var_f0;
    f32 var_f1;
    f32 var_f2;
    s32 temp_r6;
    s32 temp_r7;
    s32 var_ctr;
    s8 *temp_r4;
    s8 *temp_r4_2;
    s8 *temp_r6_2;
    s8 *temp_r6_3;
    s8 *temp_r6_4;
    s8 *temp_r6_5;
    s8 *temp_r7_2;
    s8 *temp_r7_3;
    s8 *temp_r7_4;
    s8 *temp_r7_5;
    s8 *temp_r7_6;
    s8 *temp_r7_7;
    s8 *temp_r7_8;
    s8 *temp_r7_9;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 var_r5;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 *temp_r3;
    u8 *temp_r5;
    void *temp_r9;
    void *var_r3;
    void *var_r3_2;
    void *var_r4;

    u32 unksp33;
    temp_r3 = (unsigned char *) (M2C_FIELD(arg0, void **, 4));
    temp_f27 = M2C_FIELD(temp_r3, f32 *, 0xE8);
    temp_r5 = temp_r3 + 0x6C;
    temp_f3 = lbl_80389890 * temp_f27;
    temp_r0 = M2C_FIELD(M2C_FIELD(temp_r3, void **, 0x6C), u8 *, 7);
    temp_f26 = temp_f3 * lbl_80385600;
    temp_f25 = temp_f3 - temp_f26;
    if (temp_r0 != 0) {
        var_r4 = temp_r5 + temp_r0;
    } else {
        var_r4 = (void *) 0;
    }
    temp_r0_2 = M2C_FIELD(M2C_FIELD(temp_r3, void **, 0x6C), u8 *, 7);
    temp_f31 = farg1 + M2C_FIELD(var_r4, f32 *, 0x2C);
    if (temp_r0_2 != 0) {
        var_r3 = temp_r5 + temp_r0_2;
    } else {
        var_r3 = (void *) 0;
    }
    temp_f6 = M2C_FIELD(var_r3, f32 *, 0x28);
    if (temp_r0_2 != 0) {
        var_r3_2 = temp_r5 + temp_r0_2;
    } else {
        var_r3_2 = (void *) 0;
    }
    temp_f29 = farg0 + M2C_FIELD(var_r3_2, f32 *, 0x24);
    if ((temp_f29 < lbl_80389894) || (((s32)0), ((temp_f29 == lbl_80389898) != 0)) || (temp_f31 < lbl_8038989C) || (((s32)0), ((temp_f31 == lbl_803898A0) != 0))) {
        var_f0 = lbl_80389864;
    } else {
        var_f0 = (f32) *((u8 *)&lbl_802D3010 + ((s32) (((lbl_803898A4 + temp_f31) - lbl_8038989C) / lbl_803898A8) * 0x30) + (s32) (((lbl_803898A4 + temp_f29) - lbl_80389894) / lbl_803898A8)) * lbl_803898AC;
    }
    var_f1 = var_f0 - temp_f6;
    if (var_f1 > lbl_803898A8) {
        return 0U;
    }
    if (var_f1 < lbl_80389864) {
        var_f1 *= lbl_80389868;
    }
    if (var_f1 < lbl_803898B0) {
        var_f1 = lbl_803898B0;
    }
    fn_8015D1C4();
    temp_f1 = lbl_803898B4 * -M2C_FIELD(arg0, f32 *, 0x38);
    temp_ret = fn_8015EFD0((u32) (s32) (temp_f1 / lbl_803898B8), ((s32)0), temp_f1);
    temp_f1_2 = lbl_803898B4 * -M2C_FIELD(arg0, f32 *, 0x38);
    temp_ret_2 = fn_8015F068((u32) (s32) (temp_f1_2 / lbl_803898B8), (u32) (u64) temp_ret, temp_f1_2);
    temp_f24 = M2C_BITWISE(f32, temp_ret_2) / M2C_BITWISE(f32, temp_ret);
    temp_f1_3 = lbl_803898B4 * M2C_FIELD(arg0, f32 *, 0x34);
    temp_ret_3 = fn_8015EFD0((u32) (s32) (temp_f1_3 / lbl_803898B8), (u32) (u64) temp_ret_2, temp_f1_3);
    temp_f30 = temp_f24 * M2C_BITWISE(f32, temp_ret_3);
    temp_f1_4 = lbl_803898B4 * M2C_FIELD(arg0, f32 *, 0x34);
    /* add `extern f32 fn_8015F068(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret_4 = fn_8015F068((u32) (s32) (temp_f1_4 / lbl_803898B8), (u32) (u64) temp_ret_3, temp_f1_4);
    temp_f1_5 = temp_f24 * M2C_BITWISE(f32, temp_ret_4);
    var_f2 = lbl_80389864;
    temp_f0 = (temp_f30 * temp_f30) + ((temp_f1_5 * temp_f1_5) + lbl_803898BC);
    if (temp_f0 != var_f2) {
        var_f2 = (f32) __frsqrte(temp_f0);
    }
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x30) = temp_f29;
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10) = (f32) (temp_f1_5 * var_f2);
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) = (f32) (lbl_803898BC * var_f2);
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18) = (f32) (temp_f30 * var_f2);
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x34) = (f32) (temp_f6 + var_f1 + temp_f26);
    M2C_FIELD(&lbl_802FA0B0, f32 *, 0x38) = temp_f31;
    fn_8015D8DC((s32) &lbl_802FA0B0, (s32) (u32) (u64) temp_ret_4, ((s32)0));
    fn_800D7534(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8018898C((u32) &lbl_802FA0B0, 0U, ((s32)0), ((s32)0));
    sp30 = lbl_80389858;
    var_r5 = arg1;
    temp_r4 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4 + 1);
    *temp_r4 = 0xA8;
    temp_r4_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
    temp_r7 = (s32) (M2C_FIELD(arg0, f32 *, 0x28) * farg2);
    M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r4_2 + 2);
    *temp_r4_2 = (s16) ((temp_r7 * 2) & 0xFFFE);
    var_ctr = temp_r7;
    if (temp_r7 > 0) {
        do {
            if ((s32) var_r5 >= 0x3C) {
                var_r5 = 0;
            }
            temp_r6 = var_r5 * 0xC;
            temp_r0_3 = M2C_FIELD(arg0 + (var_r5 + 0x40), M2C_UNK *, 0);
            var_r5 += 1;
            sp1C = lbl_80389864;
            temp_r9 = (u8 *)&lbl_802D2D40 + temp_r6;
            temp_f4 = M2C_FIELD(temp_r9, f32 *, 0);
            temp_f5 = M2C_FIELD(temp_r9, f32 *, 8);
            temp_r6_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            temp_f1_6 = M2C_FIELD(temp_r9, f32 *, 4);
            sp2C = temp_f4;
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r6_2 + 4);
            sp28 = temp_f1_6 - temp_f26;
            *temp_r6_2 = sp2C;
            sp24 = temp_f5;
            temp_r6_3 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            sp18 = temp_f4;
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r6_3 + 4);
            *temp_r6_3 = sp28;
            unksp33 = (s8) ((s32) (temp_r0_3 * (u8) (s32) ((f32) unksp33 * farg2)) >> 8);
            temp_r7_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            *((s32 *) &sp20) = lbl_80389864;
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r7_2 + 4);
            *temp_r7_2 = sp24;
            sp14 = temp_f1_6 + temp_f25;
            temp_r7_3 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            *((s32 *) &sp10) = temp_f5;
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r7_3 + 4);
            *temp_r7_3 = sp30;
            spC = lbl_80389864;
            temp_r7_4 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            sp8 = lbl_803898BC;
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r7_4 + 4);
            *temp_r7_4 = sp20;
            temp_r7_5 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r7_5 + 4);
            *temp_r7_5 = sp1C;
            temp_r7_6 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r7_6 + 4);
            *temp_r7_6 = sp18;
            temp_r7_7 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r7_7 + 4);
            *temp_r7_7 = sp14;
            temp_r7_8 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r7_8 + 4);
            *temp_r7_8 = sp10;
            temp_r7_9 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r7_9 + 4);
            *temp_r7_9 = sp30;
            temp_r6_4 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r6_4 + 4);
            *temp_r6_4 = spC;
            temp_r6_5 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r6_5 + 4);
            *temp_r6_5 = sp8;
            var_ctr -= 1;
        } while (var_ctr != 0);
    }
    return 1U;
}
