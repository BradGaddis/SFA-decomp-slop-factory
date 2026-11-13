#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8020A190;
__declspec(section ".data") extern M2C_UNK lbl_802A2B50;
extern f32 lbl_80385AF8;
extern const f32 lbl_803871EC;
extern const f32 lbl_803871F4;
extern const f32 lbl_803871F8;
extern f32 lbl_80387200;
extern f32 lbl_80387240;
extern const f32 lbl_80387248;
extern const f32 lbl_80387264;

    extern M2C_UNK arg_sp68;
    extern M2C_UNK arg_sp64;
u32 fn_8002CF00(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, void *arg_sp0, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, M2C_UNK arg_sp30, f32 arg_sp40, f32 arg_sp44, f32 arg_sp48, M2C_UNK arg_sp50, f32 arg_sp60, f32 arg_sp70, f32 arg_sp74, f32 arg_sp78, f32 arg_sp80, f32 arg_sp84, f32 arg_sp88, M2C_UNK arg_sp90, M2C_UNK arg_spC4, f32 arg_spCC, f32 arg_spD0, f32 arg_spD4, M2C_UNK arg_sp100, M2C_UNK arg_sp118, M2C_UNK arg_sp124) {
    M2C_UNK *var_r30;
    M2C_UNK *var_r31;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 var_f1;
    s32 var_r28;
    s32 var_r29;

    u8 *sp;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0x160 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    var_r28 = 0;
    arg_sp88 = lbl_803871EC;
    arg_sp84 = lbl_803871EC;
    arg_sp80 = lbl_803871EC;
    arg_sp70 = M2C_FIELD(&lbl_802A2B50, f32 *, 0);
    arg_sp74 = M2C_FIELD(&lbl_802A2B50, f32 *, 4);
    arg_sp78 = M2C_FIELD(&lbl_802A2B50, f32 *, 8);
    arg_sp60 = lbl_803871EC;
    arg_sp64 = lbl_803871F4;
    arg_sp68 = lbl_803871EC;
    fn_8015D214(arg0 + 0x40);
    fn_8015EA1C(&arg_sp60, &arg_sp60, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_f31 = lbl_803871EC;
    var_r31 = &lbl_8020A190;
    var_r30 = &arg_sp100;
    var_r29 = 0;
    do {
        fn_8015EAE8(var_r30, var_r31);
        var_f1 = M2C_BITWISE(f32, fn_80061F84((u32) &arg_sp60, (u32) &arg_sp50, (u32) &arg_spC4, arg0, 0x40CU, lbl_80387248, M2C_BITWISE(f32, fn_80020510(((s32)0), ((s32)0))), ((s32)0), ((s32)0), ((s32)0)));
        if (var_f1 > temp_f31) {
            var_r28 += 1;
            fn_8015E8DC(&arg_sp40, &arg_sp50, ((s32)0));
            var_f1 = arg_sp78;
            arg_sp80 += arg_sp40;
            arg_sp84 += arg_sp44;
            arg_sp88 += arg_sp48;
            arg_sp70 += arg_spCC;
            arg_sp74 += arg_spD0;
            arg_sp78 = var_f1 + arg_spD4;
        }
        var_r29 += 1;
        var_r30 += 0xC;
        var_r31 += 0xC;
    } while (var_r29 < 4);
    if (var_r28 <= 0) {
        fn_8015E8A8(&arg_sp20, &arg_sp124, &arg_sp118);
        temp_f31_2 = M2C_BITWISE(f32, fn_80020510(((s32)0), ((s32)0)));
        fn_8015E874(&arg_sp30, &arg_sp60, &arg_sp118);
        var_f1 = M2C_BITWISE(f32, fn_80061F84((u32) &arg_sp30, (u32) &arg_sp20, (u32) &arg_sp90, arg0, 0x40CU, lbl_80387248, temp_f31_2, ((s32)0), ((s32)0), ((s32)0)));
        if (var_f1 > lbl_803871EC) {
            if (fn_8015ECBC(arg0 + 0x20C, arg0 + 0x200) > lbl_803871EC) {
                fn_8015E8DC(&arg_sp10, arg0 + 0x200, ((s32)0));
                M2C_FIELD(arg0, f32 *, 0x20C) = (f32) (M2C_FIELD(arg0, f32 *, 0x20C) - arg_sp10);
                M2C_FIELD(arg0, f32 *, 0x210) = (f32) (M2C_FIELD(arg0, f32 *, 0x210) - arg_sp14);
                M2C_FIELD(arg0, f32 *, 0x214) = (f32) (M2C_FIELD(arg0, f32 *, 0x214) - arg_sp18);
            }
            fn_8015E8DC(&arg_sp20, arg0 + 0x200, ((s32)0));
            var_r28 += 1;
            var_f1 = arg_sp88;
            arg_sp80 += arg_sp20;
            arg_sp84 += arg_sp24;
            arg_sp88 = var_f1 + arg_sp28;
        }
    }
    if (var_r28 != 0) {
        temp_f1 = lbl_80385AF8 * M2C_BITWISE(f32, fn_8015ECE4(var_f1, ((s32)0), ((s32)0), ((s32)0)));
        ((s32)0);
        if (temp_f1 == lbl_80387264) {
            temp_f3 = lbl_80387264 / temp_f1;
            arg_sp80 *= temp_f3;
            arg_sp84 *= temp_f3;
            arg_sp88 *= temp_f3;
        }
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg_sp80);
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp84);
        var_f1 = M2C_FIELD(arg0, f32 *, 0x88);
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) (var_f1 + arg_sp88);
    }
    if (var_r28 != 0) {
        temp_f1_2 = M2C_BITWISE(f32, fn_8015ECE4(var_f1, ((s32)0), ((s32)0), ((s32)0)));
        if (temp_f1_2 > lbl_803871F8) {
            temp_f3_2 = lbl_80387200 / temp_f1_2;
            arg_sp70 *= temp_f3_2;
            arg_sp74 *= temp_f3_2;
            arg_sp78 *= temp_f3_2;
            if (fn_8015ECBC(&arg_sp70, arg0 + 0x20C) < lbl_803871EC) {
                fn_8015E8DC(&arg_sp70, &arg_sp70, ((s32)0));
                arg_sp74 = lbl_803871EC;
                M2C_FIELD(arg0, f32 *, 0x20C) = (f32) (M2C_FIELD(arg0, f32 *, 0x20C) + arg_sp70);
                M2C_FIELD(arg0, f32 *, 0x210) = (f32) (M2C_FIELD(arg0, f32 *, 0x210) + arg_sp74);
                M2C_FIELD(arg0, f32 *, 0x214) = (f32) (M2C_FIELD(arg0, f32 *, 0x214) + arg_sp78);
                M2C_FIELD(arg0, f32 *, 0x20C) = (f32) (M2C_FIELD(arg0, f32 *, 0x20C) * lbl_80387240);
                M2C_FIELD(arg0, f32 *, 0x214) = (f32) (M2C_FIELD(arg0, f32 *, 0x214) * lbl_80387240);
            }
        }
    }
    return (u32) var_r28;
}
