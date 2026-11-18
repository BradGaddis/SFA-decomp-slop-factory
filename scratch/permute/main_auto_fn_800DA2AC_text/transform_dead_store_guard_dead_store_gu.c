#include "types.h"



 M2C_UNK fabs(M2C_UNK);

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
 M2C_UNK fn_8015D25C(void *);
 M2C_UNK fn_8015D974(M2C_UNK, M2C_UNK);
 M2C_UNK fn_8015EFD0(M2C_UNK);
 M2C_UNK fn_8015F068(M2C_UNK);
 M2C_UNK fn_8015F33C(M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_80213D00;
__declspec(section ".data") extern M2C_UNK lbl_80213D40;
__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;
__declspec(section ".data") extern M2C_UNK lbl_802FA2B0;
 const f32 lbl_803894F0;
 const f32 lbl_803894F4;

 void fn_800DA2AC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    u8 sp_frame[144] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x28))
#define arg_sp10 (*(f32 *)(sp_frame - 0x18))
#define arg_sp14 (*(f32 *)(sp_frame - 0x14))
#define arg_sp18 (*(f32 *)(sp_frame - 0x10))
#define arg_sp20 (*(f32 *)(sp_frame - 0x8))
#define arg_sp24 (*(f32 *)(sp_frame - 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x0))
#define arg_sp30 (*(f32 *)(sp_frame + 0x8))
#define arg_sp34 (*(f32 *)(sp_frame + 0xC))
#define arg_sp38 (*(f32 *)(sp_frame + 0x10))
#define arg_sp40 (*(f32 *)(sp_frame + 0x18))
#define arg_sp44 (*(f32 *)(sp_frame + 0x1C))
#define arg_sp48 (*(f32 *)(sp_frame + 0x20))
#define arg_sp50 (*(f32 *)(sp_frame + 0x28))
#define arg_sp54 (*(f32 *)(sp_frame + 0x2C))
#define arg_sp58 (*(f32 *)(sp_frame + 0x30))
#define arg_sp60 (*(f32 *)(sp_frame + 0x38))
#define arg_sp64 (*(f32 *)(sp_frame + 0x3C))
#define arg_sp68 (*(f32 *)(sp_frame + 0x40))
#define arg_sp70 (*(f64 *)(sp_frame + 0x48))
#define arg_sp74 (*(f32 *)(sp_frame + 0x4C))
#define arg_sp78 (*(f64 *)(sp_frame + 0x50))
#define arg_sp80 (*(f32 *)(sp_frame + 0x58))
#define arg_sp84 (*(f32 *)(sp_frame + 0x5C))
#define arg_sp88 (*(f32 *)(sp_frame + 0x60))
#define arg_sp90 (*(f32 *)(sp_frame + 0x68))
#define arg_sp94 (*(f32 *)(sp_frame + 0x6C))
#define arg_sp98 (*(f32 *)(sp_frame + 0x70))
#define arg_spA0 (*(f32 *)(sp_frame + 0x78))
#define arg_spA4 (*(f32 *)(sp_frame + 0x7C))
#define arg_spA8 (*(f32 *)(sp_frame + 0x80))
#define arg_spB0 (*(f32 *)(sp_frame + 0x88))
#define arg_spB4 (*(f32 *)(sp_frame + 0x8C))
#define arg_spB8 (*(f32 *)(sp_frame + 0x90))

    f32 temp_f0;
    f32 temp_f10;
    f32 temp_f11;
    f32 temp_f11_2;
    f32 temp_f11_3;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f13;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f7;
    f32 temp_f9;
    f32 var_f0;
    f32 var_f6;
    s32 temp_r31;
    s32 temp_r3;
    s32 var_r6;

    fn_8015D25C(&arg_sp80);
    temp_f3 = (f32) -M2C_FIELD(&lbl_802FA2B0, f32 *, 0x34);
    temp_f11 = (f32) -M2C_FIELD(&lbl_802FA2B0, f32 *, 0x30);
  temp_f12 = (f32) -M2C_FIELD(&lbl_802FA2B0, f32 *, 0x38);
     arg_sp70 = M2C_FIELD(&lbl_80213D00, f64 *, 0x30);
  arg_sp78 = M2C_FIELD(&lbl_80213D00, f64 *, 0x38);
   arg_sp40 = M2C_FIELD(&lbl_80213D00, f64 *, 0);
    arg_sp10 = M2C_FIELD(arg2, f32 *, 0) - ((f32) arg_sp70 + ((temp_f12 * M2C_FIELD(&lbl_802FA2B0, f32 *, 8)) + ((temp_f11 * M2C_FIELD(&lbl_802FA2B0, f32 *, 0)) + (temp_f3 * M2C_FIELD(&lbl_802FA2B0, f32 *, 4)))));
    arg_sp14 = M2C_FIELD(arg2, f32 *, 4) - (arg_sp74 + ((temp_f12 * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x18)) + ((temp_f11 * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x10)) + (temp_f3 * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x14)))));
    arg_sp18 = M2C_FIELD(arg2, f32 *, 8) - ((f32) arg_sp78 + ((temp_f12 * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x28)) + ((temp_f11 * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x20)) + (temp_f3 * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x24)))));
    arg_sp30 = arg_sp10;
    arg_sp50 = M2C_FIELD(&lbl_80213D00, f64 *, 0x10);
    arg_sp60 = M2C_FIELD(&lbl_80213D00, f64 *, 0x20);
    arg_sp34 = arg_sp14;
    var_f6 = lbl_803894F0;
    arg_sp38 = arg_sp18;
    arg_sp48 = M2C_FIELD(&lbl_80213D00, f64 *, 8);
    arg_sp58 = M2C_FIELD(&lbl_80213D00, f64 *, 0x18);
    arg_sp68 = M2C_FIELD(&lbl_80213D00, f64 *, 0x28);
    temp_f7 = (arg_sp38 * arg_sp38) + ((arg_sp30 * arg_sp30) + (arg_sp34 * arg_sp34));
    arg_sp40 = M2C_FIELD(&lbl_802FA2B0, f32 *, 0);
    arg_sp44 = M2C_FIELD(&lbl_802FA2B0, f32 *, 0x10);
    arg_sp48 = M2C_FIELD(&lbl_802FA2B0, f32 *, 0x20);
    arg_sp50 = M2C_FIELD(&lbl_802FA2B0, f32 *, 4);
    arg_sp54 = M2C_FIELD(&lbl_802FA2B0, f32 *, 0x14);
    arg_sp58 = M2C_FIELD(&lbl_802FA2B0, f32 *, 0x24);
    arg_sp60 = M2C_FIELD(&lbl_802FA2B0, f32 *, 8);
    arg_sp64 = M2C_FIELD(&lbl_802FA2B0, f32 *, 0x18);
    arg_sp68 = M2C_FIELD(&lbl_802FA2B0, f32 *, 0x28);
    if (temp_f7 != var_f6) {
        var_f6 = (f32) __frsqrte(temp_f7);
    }
    var_f0 = lbl_803894F0;
    temp_f11_2 = arg_spB4 + ((lbl_803894F4 * arg_spA4) + ((var_f0 * arg_sp84) + (var_f0 * arg_sp94)));
    temp_f5 = arg_spB0 + ((lbl_803894F4 * arg_spA0) + ((var_f0 * arg_sp80) + (var_f0 * arg_sp90)));
    arg_sp34 *= var_f6;
    temp_f2 = arg_spB8 + ((lbl_803894F4 * arg_spA8) + ((var_f0 * arg_sp88) + (var_f0 * arg_sp98)));
    arg_sp38 *= var_f6;
    arg_sp30 *= var_f6;
    temp_f1 = (temp_f2 * temp_f2) + ((temp_f5 * temp_f5) + (temp_f11_2 * temp_f11_2));
    if (temp_f1 != var_f0) {
        var_f0 = (f32) __frsqrte(temp_f1);
    }
    temp_f30 = temp_f11_2 * var_f0;
    temp_f31 = temp_f5 * var_f0;
    temp_f27 = temp_f2 * var_f0;
    temp_r3 = fn_8015F33C( (M2C_UNK)((*( s32 *)(void *)&(arg_sp14))) );
    if (fabs((f64) temp_r3) < (f32) (f64) arg1) {
        var_r6 = -(arg1 + temp_r3);
        if (temp_r3 > 0) {
            var_r6 = arg1 - temp_r3;
        }
        arg_sp20 = M2C_FIELD(&lbl_80213D40, f32 *, 0);
        temp_r31 = -var_r6;
        arg_sp24 = M2C_FIELD(&lbl_80213D40, f32 *, 4);
        arg_sp28 = M2C_FIELD(&lbl_80213D40, f32 *, 8);
        arg_sp20 = (arg_sp34 * temp_f27) - (arg_sp38 * temp_f30);
        arg_sp24 = (arg_sp38 * temp_f31) - (arg_sp30 * temp_f27);
        arg_sp28 = (arg_sp30 * temp_f30) - (arg_sp34 * temp_f31);
        temp_f28 = fn_8015EFD0(temp_r31);
  temp_f0 = lbl_803894F4 - temp_f28;
         temp_f1_2 = fn_8015F068(temp_r31);
        temp_f11_3 = arg_sp20 * temp_f1_2;
        temp_f2_2 = temp_f0 * arg_sp20;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0xC) = (f32) lbl_803894F0;
        temp_f13 = temp_f0 * arg_sp28;
        temp_f10 = temp_f0 * arg_sp24;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x1C) = (f32) lbl_803894F0;
        temp_f4 = arg_sp24 * temp_f2_2;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x2C) = (f32) lbl_803894F0;
        temp_f3_2 = arg_sp28 * temp_f1_2;
        temp_f12_2 = arg_sp28 * temp_f10;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x30) = (f32) lbl_803894F0;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x34) = (f32) lbl_803894F0;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0) = (f32) (temp_f28 + (arg_sp20 * temp_f2_2));
        temp_f2_3 = temp_f12_2 - temp_f11_3;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 4) = (f32) (temp_f4 + temp_f3_2);
        temp_f9 = arg_sp20 * temp_f13;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10) = (f32) (temp_f4 - temp_f3_2);
        temp_f1_3 = arg_sp24 * temp_f1_2;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) = (f32) ((arg_sp24 * temp_f10) + temp_f28);
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18) = (f32) (temp_f12_2 + temp_f11_3);
        temp_f1_4 = temp_f9 + temp_f1_3;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24) = temp_f2_3;
        if (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24)) M2C_FIELD(&lbl_802FA0B0, f32 *, 8) = (f32) (temp_f9 - temp_f1_3);
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20) = temp_f1_4;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) = (f32) ((arg_sp28 * temp_f13) + temp_f28);
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x38) = (f32) lbl_803894F0;
        M2C_FIELD(&lbl_802FA0B0, f32 *, 0x3C) = (f32) lbl_803894F4;
        fn_8015D974(temp_f1_4, temp_f2_3);
    }
}
