#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802CD9C0;
extern void *lbl_80385190;
extern const f32 lbl_80388680;
extern const f32 lbl_80388684;
extern f64 lbl_80388688;
extern const f32 lbl_80388690;
extern const f32 lbl_80388694;

extern void *memcpy(...);
extern M2C_UNK fn_8015EFD0(...);
extern M2C_UNK fn_8015F068(...);
extern M2C_UNK fn_800139B8(...);
extern M2C_UNK fn_8015F1BC(...);
    extern M2C_UNK fn_8015D1C4();
    extern M2C_UNK fn_801775E4();
    extern M2C_UNK fn_80177604();
extern M2C_UNK fn_801723C0(...);
void fn_80095C00(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    f32 temp_f5;
    f32 sp18;
    f32 temp_f29_2;
    f32 sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    M2C_UNK *var_r30;
    M2C_UNK *var_r30_2;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f23;
    f32 temp_f24;
    f32 temp_f26;
    f32 temp_f27;
    f32 var_f5;
    f32 temp_f28;
    f32 temp_f28_2;
    f32 temp_f29;
    f32 sp14;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f4_5;
    f32 sp1C;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f7;
    f32 temp_f8;
    f32 temp_f9;
    f32 temp_f9_2;
    f32 var_f1;
    f32 var_f1_2;
    f32 temp_f27_2;
    f32 var_f7;
    f64 var_f0;
    f64 var_f0_2;
    s32 var_r28;
    s32 var_r29_2;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret_5;
    u32 temp_ret_6;
    u32 var_r28_2;
    u32 var_r29;
    u32 var_r4_2;
    u32 var_r4;

    u32 sp44;
    u32 sp40;
    u32 sp24;
    u32 sp20;
    u32 sp28;
    u32 sp48;
    u32 sp30;
    u32 sp2C;
    temp_f4 = M2C_FIELD(lbl_80385190, f32 *, 0);
    temp_f5 = M2C_FIELD(lbl_80385190, f32 *, 4);
    temp_f28 = M2C_FIELD(arg0, f32 *, 0) - temp_f4;
    temp_f6 = M2C_FIELD(lbl_80385190, f32 *, 8);
    temp_f7 = M2C_FIELD(arg0, f32 *, 4) - temp_f5;
    temp_f29 = M2C_FIELD(arg0, f32 *, 8) - temp_f6;
    temp_f9 = temp_f28 * temp_f28;
    temp_f8 = temp_f29 * temp_f29;
    temp_f9_2 = temp_f9 + temp_f8;
    temp_f3 = temp_f8 + ((temp_f7 * temp_f7) + temp_f9);
    temp_f27 = lbl_80388684 - ((farg0 * farg0) / temp_f3);
    sp10 = (temp_f28 * temp_f27) + temp_f4;
    sp14 = (temp_f7 * temp_f27) + temp_f5;
    sp18 = (temp_f29 * temp_f27) + temp_f6;
    if (lbl_80388680 == temp_f9_2) {
        var_f0 = lbl_80388688;
    } else {
        var_f0 = (f64) temp_f9_2 * __frsqrte(temp_f9_2);
    }
    sp8 = fn_8015F1BC(-temp_f7, (f32) var_f0, temp_f3);
    temp_f26 = __fres(farg0);
    spA = fn_8015F1BC(temp_f28, temp_f29, ((s32)0));
    spC = 0;
    if (lbl_80388680 == temp_f27) {
        var_f0_2 = lbl_80388688;
    } else {
        var_f0_2 = (f64) temp_f27 * __frsqrte(temp_f27);
    }
    temp_f0 = (f32) var_f0_2;
    temp_f24 = farg0 * temp_f0;
    temp_ret = fn_800139B8((u32) &sp1C, (u32) &sp8, 4U, (u32) &sp10);
    var_f1 = M2C_BITWISE(f32, temp_ret);
    var_r4 = (u32) (u64) temp_ret;
    temp_f27_2 = temp_f24 + (farg1 / temp_f0);
    temp_f28_2 = lbl_80388680;
    temp_f29_2 = lbl_80388684;
    var_r30 = &lbl_802CD9C0;
    temp_f30 = lbl_80388690;
    *((s32 *) &temp_f31) = lbl_80388694;
    var_r28 = 0;
    var_r29 = 0;
    do {
  temp_f1 = M2C_BITWISE(f32, temp_ret_2);
         temp_ret_2 = fn_8015F068(var_r29, var_r4, var_f1);
        temp_ret_3 = fn_8015EFD0(var_r29, (u32) (u64) temp_ret_2, temp_f1);
        temp_f1_2 = M2C_BITWISE(f32, temp_ret_3);
        var_r4 = (u32) (u64) temp_ret_3;
        temp_f0_2 = (temp_f1_2 * sp1C) + (temp_f1 * sp28);
        temp_f2 = (temp_f1_2 * sp20) + (temp_f1 * sp2C);
        temp_f1_3 = (temp_f1_2 * sp24) + (temp_f1 * sp30);
        M2C_FIELD(var_r30, f32 *, 0) = (f32) ((temp_f0_2 * temp_f24) + sp40);
        M2C_FIELD(var_r30, f32 *, 4) = (f32) ((temp_f2 * temp_f24) + sp44);
        M2C_FIELD(var_r30, f32 *, 8) = (f32) ((temp_f1_3 * temp_f24) + sp48);
        var_f7 = temp_f26 * ((M2C_FIELD(arg2, f32 *, 8) * (M2C_FIELD(var_r30, f32 *, 8) - M2C_FIELD(arg0, f32 *, 8))) + ((M2C_FIELD(arg2, f32 *, 0) * (M2C_FIELD(var_r30, f32 *, 0) - M2C_FIELD(arg0, f32 *, 0))) + (M2C_FIELD(arg2, f32 *, 4) * (M2C_FIELD(var_r30, f32 *, 4) - M2C_FIELD(arg0, f32 *, 4)))));
        if (var_f7 < temp_f28_2) {
            var_f7 = temp_f28_2;
        }
        if (var_f7 > temp_f29_2) {
            var_f7 = temp_f29_2;
        }
        temp_f3_2 = temp_f30 * var_f7;
        M2C_FIELD(var_r30, f32 *, 0x1C) = (f32) ((M2C_FIELD(arg3, f32 *, 0xC) * (temp_f29_2 - var_f7)) + (M2C_FIELD(arg1, f32 *, 0xC) * var_f7));
        M2C_FIELD(var_r30, f32 *, 0x10) = (f32) ((M2C_FIELD(arg1, f32 *, 0) * temp_f3_2) + M2C_FIELD(arg3, f32 *, 0));
        M2C_FIELD(var_r30, f32 *, 0x14) = (f32) ((M2C_FIELD(arg1, f32 *, 4) * temp_f3_2) + M2C_FIELD(arg3, f32 *, 4));
        M2C_FIELD(var_r30, f32 *, 0x18) = (f32) ((M2C_FIELD(arg1, f32 *, 8) * temp_f3_2) + M2C_FIELD(arg3, f32 *, 8));
        if (M2C_FIELD(var_r30, f32 *, 0x10) < temp_f28_2) {
            M2C_FIELD(var_r30, f32 *, 0x10) = temp_f28_2;
        }
        if (M2C_FIELD(var_r30, f32 *, 0x14) < temp_f28_2) {
            M2C_FIELD(var_r30, f32 *, 0x14) = temp_f28_2;
        }
        if (M2C_FIELD(var_r30, f32 *, 0x18) < temp_f28_2) {
            M2C_FIELD(var_r30, f32 *, 0x18) = temp_f28_2;
        }
        temp_f6_2 = M2C_FIELD(var_r30, f32 *, 0x10);
        var_f5 = lbl_80388680;
        if (temp_f6_2 > temp_f29_2) {
            var_f5 += temp_f6_2 - temp_f29_2;
        }
        temp_f4_2 = M2C_FIELD(var_r30, f32 *, 0x14);
        if (temp_f4_2 > temp_f29_2) {
            var_f5 += temp_f4_2 - temp_f29_2;
        }
        temp_f4_3 = M2C_FIELD(var_r30, f32 *, 0x18);
        if (temp_f4_3 > temp_f29_2) {
            var_f5 += temp_f4_3 - temp_f29_2;
        }
        if (temp_f29_2 > temp_f6_2) {
            M2C_FIELD(var_r30, f32 *, 0x10) = (f32) (M2C_FIELD(var_r30, f32 *, 0x10) + var_f5);
            if (M2C_FIELD(var_r30, f32 *, 0x10) > temp_f29_2) {
                M2C_FIELD(var_r30, f32 *, 0x10) = temp_f29_2;
            }
        }
        temp_f4_4 = M2C_FIELD(var_r30, f32 *, 0x14);
        if (temp_f4_4 < temp_f29_2) {
            M2C_FIELD(var_r30, f32 *, 0x14) = (f32) (temp_f4_4 + var_f5);
            if (M2C_FIELD(var_r30, f32 *, 0x14) > temp_f29_2) {
                M2C_FIELD(var_r30, f32 *, 0x14) = temp_f29_2;
            }
        }
        temp_f4_5 = M2C_FIELD(var_r30, f32 *, 0x18);
        if (temp_f4_5 < temp_f29_2) {
            M2C_FIELD(var_r30, f32 *, 0x18) = (f32) (temp_f4_5 + var_f5);
            if (M2C_FIELD(var_r30, f32 *, 0x18) > temp_f29_2) {
                M2C_FIELD(var_r30, f32 *, 0x18) = temp_f29_2;
            }
        }
        M2C_FIELD(var_r30, f32 *, 0x20) = temp_f31;
        M2C_FIELD(var_r30, f32 *, 0x24) = temp_f31;
        M2C_FIELD(var_r30, f32 *, 0x30) = (f32) ((temp_f0_2 * temp_f27_2) + sp40);
        M2C_FIELD(var_r30, f32 *, 0x34) = (f32) ((temp_f2 * temp_f27_2) + sp44);
        M2C_FIELD(var_r30, f32 *, 0x38) = (f32) ((temp_f1_3 * temp_f27_2) + sp48);
        M2C_FIELD(var_r30, f32 *, 0x4C) = temp_f28_2;
        M2C_FIELD(var_r30, f32 *, 0x40) = (f32) ((M2C_FIELD(arg1, f32 *, 0) * temp_f3_2) + M2C_FIELD(arg3, f32 *, 0));
        M2C_FIELD(var_r30, f32 *, 0x44) = (f32) ((M2C_FIELD(arg1, f32 *, 4) * temp_f3_2) + M2C_FIELD(arg3, f32 *, 4));
        M2C_FIELD(var_r30, f32 *, 0x48) = (f32) ((M2C_FIELD(arg1, f32 *, 8) * temp_f3_2) + M2C_FIELD(arg3, f32 *, 8));
        if (M2C_FIELD(var_r30, f32 *, 0x40) < temp_f28_2) {
            M2C_FIELD(var_r30, f32 *, 0x40) = temp_f28_2;
        }
        if (M2C_FIELD(var_r30, f32 *, 0x44) < temp_f28_2) {
            M2C_FIELD(var_r30, f32 *, 0x44) = temp_f28_2;
        }
        if (M2C_FIELD(var_r30, f32 *, 0x48) < temp_f28_2) {
            M2C_FIELD(var_r30, f32 *, 0x48) = temp_f28_2;
        }
        temp_f2_2 = M2C_FIELD(var_r30, f32 *, 0x40);
        var_f1 = lbl_80388680;
        if (temp_f2_2 > temp_f29_2) {
            var_f1 += temp_f2_2 - temp_f29_2;
        }
        temp_f0_3 = M2C_FIELD(var_r30, f32 *, 0x44);
        if (temp_f0_3 > temp_f29_2) {
            var_f1 += temp_f0_3 - temp_f29_2;
        }
        temp_f0_4 = M2C_FIELD(var_r30, f32 *, 0x48);
        if (temp_f0_4 > temp_f29_2) {
            var_f1 += temp_f0_4 - temp_f29_2;
        }
        if (temp_f29_2 > temp_f2_2) {
            M2C_FIELD(var_r30, f32 *, 0x40) = (f32) (M2C_FIELD(var_r30, f32 *, 0x40) + var_f1);
            if (M2C_FIELD(var_r30, f32 *, 0x40) > temp_f29_2) {
                M2C_FIELD(var_r30, f32 *, 0x40) = temp_f29_2;
            }
        }
        temp_f0_5 = M2C_FIELD(var_r30, f32 *, 0x44);
        if (temp_f0_5 < temp_f29_2) {
            M2C_FIELD(var_r30, f32 *, 0x44) = (f32) (temp_f0_5 + var_f1);
            if (M2C_FIELD(var_r30, f32 *, 0x44) > temp_f29_2) {
                M2C_FIELD(var_r30, f32 *, 0x44) = temp_f29_2;
            }
        }
        temp_f0_6 = M2C_FIELD(var_r30, f32 *, 0x48);
        if (temp_f0_6 < temp_f29_2) {
            M2C_FIELD(var_r30, f32 *, 0x48) = (f32) (temp_f0_6 + var_f1);
            if (M2C_FIELD(var_r30, f32 *, 0x48) > temp_f29_2) {
                M2C_FIELD(var_r30, f32 *, 0x48) = temp_f29_2;
            }
        }
        M2C_FIELD(var_r30, f32 *, 0x50) = temp_f31;
        var_r28 += 1;
        var_r29 += 0x555;
        M2C_FIELD(var_r30, f32 *, 0x54) = temp_f31;
        var_r30 += 0x60;
    } while (var_r28 < 0x30);
    M2C_STRUCT_COPY(var_r30, &lbl_802CD9C0, 0xC);
    M2C_FIELD(var_r30, s32 *, 0xC) = (s32) M2C_FIELD(&lbl_802CD9C0, s32 *, 0xC);
    M2C_STRUCT_COPY(var_r30, &lbl_802CD9C0, 0x10);
    M2C_FIELD(var_r30, f32 *, 0x20) = (f32) M2C_FIELD(&lbl_802CD9C0, f32 *, 0x20);
    M2C_FIELD(var_r30, f32 *, 0x24) = (f32) M2C_FIELD(&lbl_802CD9C0, f32 *, 0x24);
    M2C_STRUCT_COPY(var_r30, &lbl_802CD9C0, 0x14);
    M2C_FIELD(var_r30, s32 *, 0x3C) = (s32) M2C_FIELD(&lbl_802CD9C0, s32 *, 0x3C);
    M2C_STRUCT_COPY(var_r30, &lbl_802CD9C0, 0x10);
    M2C_FIELD(var_r30, f32 *, 0x50) = (f32) M2C_FIELD(&lbl_802CD9C0, f32 *, 0x50);
    M2C_FIELD(var_r30, f32 *, 0x54) = (f32) M2C_FIELD(&lbl_802CD9C0, f32 *, 0x54);
    M2C_STRUCT_COPY(var_r30, &lbl_802CD9C0, 8);
    fn_8015D1C4();
    temp_ret_4 = fn_801723C0((u32) &lbl_802CD9C0, 0x62U, 0x100001B5U, 0x01000754U);
    var_f1_2 = M2C_BITWISE(f32, temp_ret_4);
    var_r4_2 = (u32) (u64) temp_ret_4;
    temp_f23 = temp_f24 - (farg2 / temp_f0);
    var_r29_2 = 0;
    var_r30_2 = &lbl_802CD9C0;
    var_r28_2 = 0;
    do {
        temp_ret_5 = fn_8015F068(var_r28_2, var_r4_2, var_f1_2);
        temp_f1_4 = M2C_BITWISE(f32, temp_ret_5);
        /* add `extern f32 fn_8015EFD0(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_ret_6 = fn_8015EFD0(var_r28_2, (u32) (u64) temp_ret_5, temp_f1_4);
        temp_f1_5 = M2C_BITWISE(f32, temp_ret_6);
        var_r4_2 = (u32) (u64) temp_ret_6;
        var_r29_2 += 1;
        var_r28_2 += 0x555;
        var_f1_2 = (((temp_f1_5 * sp20) + (temp_f1_4 * sp2C)) * temp_f23) + sp44;
        M2C_FIELD(var_r30_2, f32 *, 0x30) = (f32) ((((temp_f1_5 * sp1C) + (temp_f1_4 * sp28)) * temp_f23) + sp40);
        M2C_FIELD(var_r30_2, f32 *, 0x34) = var_f1_2;
        M2C_FIELD(var_r30_2, f32 *, 0x38) = (f32) ((((temp_f1_5 * sp24) + (temp_f1_4 * sp30)) * temp_f23) + sp48);
        var_r30_2 += 0x60;
    } while (var_r29_2 < 0x30);
    M2C_FIELD(var_r30_2, s32 *, 0) = (s32) M2C_FIELD(&lbl_802CD9C0, s32 *, 0);
    M2C_FIELD(var_r30_2, s32 *, 4) = (s32) M2C_FIELD(&lbl_802CD9C0, s32 *, 4);
    M2C_FIELD(var_r30_2, s32 *, 8) = (s32) M2C_FIELD(&lbl_802CD9C0, s32 *, 8);
    M2C_FIELD(var_r30_2, s32 *, 0xC) = (s32) M2C_FIELD(&lbl_802CD9C0, s32 *, 0xC);
    M2C_STRUCT_COPY(var_r30_2, &lbl_802CD9C0, 0x10);
    M2C_FIELD(var_r30_2, f32 *, 0x20) = (f32) M2C_FIELD(&lbl_802CD9C0, f32 *, 0x20);
    M2C_FIELD(var_r30_2, f32 *, 0x24) = (f32) M2C_FIELD(&lbl_802CD9C0, f32 *, 0x24);
    M2C_STRUCT_COPY(var_r30_2, &lbl_802CD9C0, 0x14);
    M2C_FIELD(var_r30_2, s32 *, 0x3C) = (s32) M2C_FIELD(&lbl_802CD9C0, s32 *, 0x3C);
    M2C_STRUCT_COPY(var_r30_2, &lbl_802CD9C0, 0x10);
    M2C_FIELD(var_r30_2, f32 *, 0x50) = (f32) M2C_FIELD(&lbl_802CD9C0, f32 *, 0x50);
    M2C_FIELD(var_r30_2, f32 *, 0x54) = (f32) M2C_FIELD(&lbl_802CD9C0, f32 *, 0x54);
    M2C_STRUCT_COPY(var_r30_2, &lbl_802CD9C0, 8);
    fn_801723C0((u32) &lbl_802CD9C0, 0x62U, 0x100001B5U, 0x01000754U);
    fn_80177604();
    fn_801775E4();
}
