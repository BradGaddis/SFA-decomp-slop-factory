#include "types.h"

extern M2C_UNK fn_80047C18();
__declspec(section ".data") extern M2C_UNK lbl_80227990;
__declspec(section ".data") extern M2C_UNK lbl_802279D8;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern f32 lbl_80385B00;
extern f32 lbl_80385B08;
extern const f32 lbl_80387808;
extern const f32 lbl_8038780C;
extern const f32 lbl_80387810;
extern const f32 lbl_8038781C;
extern const f32 lbl_80387834;
extern const f32 lbl_80387848;
extern const f32 lbl_80387854;
extern const f32 lbl_80387880;
extern f32 lbl_8038788C;
extern const f32 lbl_8038789C;

extern f32 fn_80061F84();
u32 fn_8004D5F0(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    M2C_UNK sp2C;
    f32 sp28;
    s32 sp24;
    s32 sp20;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 var_f0;
    f32 var_f2;
    f32 var_f31;
    f32 var_f3;
    f32 var_f4;
    s32 temp_r3;
    s32 temp_r3_2;
    u32 var_r3;

    u8 *sp1C;
    u8 *sp18;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x2AC) == 0) {
        M2C_FIELD(arg0, u8 *, 0x10D) = (u8) (M2C_FIELD(arg0, u8 *, 0x10D) | 4);
        M2C_FIELD(arg0, f32 *, 0x348) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
        M2C_FIELD(arg0, f32 *, 0x34C) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
        M2C_FIELD(arg0, f32 *, 0x350) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
        M2C_FIELD(arg0, f32 *, 0x354) = (f32) lbl_8038780C;
        M2C_FIELD(arg0, u32 *, 0x3D8) = fn_80091A44((u32) M2C_FIELD(arg0, u8 *, 0xE6), 0x10FU, 0U, 0U, 0U, lbl_80387808, lbl_8038780C, farg2, farg3);
        M2C_FIELD(arg0, s32 *, 0x2AC) = (s32) (M2C_FIELD(arg0, s32 *, 0x2AC) + 1);
    }
    M2C_FIELD(arg0, f32 *, 0x204) = (f32) ((lbl_8038788C * lbl_80385B00) + M2C_FIELD(arg0, f32 *, 0x204));
    if (M2C_FIELD(arg0, f32 *, 0x204) > lbl_80387808) {
        M2C_FIELD(arg0, f32 *, 0x204) = (f32) lbl_80387808;
    }
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x2C8);
    M2C_FIELD(arg0, f32 *, 0x2C8) = (f32) -((lbl_80387848 * (lbl_80385B00 * temp_f1)) - temp_f1);
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x2CC);
    M2C_FIELD(arg0, f32 *, 0x2CC) = (f32) -((lbl_8038789C * (lbl_80385B00 * temp_f1_2)) - temp_f1_2);
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) -((lbl_80387854 * (M2C_FIELD(arg0, f32 *, 0x124) * lbl_80385B00)) - M2C_FIELD(arg0, f32 *, 0x110));
    temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x110);
    var_f0 = lbl_80387854 * M2C_FIELD(arg0, f32 *, 0x114);
    if (var_f0 > temp_f1_3) {

    } else {
        var_f0 = temp_f1_3;
    }
    M2C_FIELD(arg0, f32 *, 0x110) = var_f0;
    var_f31 = lbl_80387808;
    M2C_FIELD(arg0, f32 *, 0x354) = (f32) (M2C_FIELD(arg0, f32 *, 0x354) + lbl_80385B08);
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x354) / lbl_80387834;
    if (temp_f0 > var_f31) {

    } else {
        var_f31 = temp_f0;
    }
    sp20 = (s32) (lbl_8038781C * M2C_FIELD(arg0, f32 *, 0x2C4));
    sp24 = -(s32) (lbl_8038781C * M2C_FIELD(arg0, f32 *, 0x2C8));
    sp28 = M2C_FIELD(arg0, f32 *, 0x110) * lbl_80385B00;
    fn_8003C754(&sp14, &sp20);
    M2C_FIELD(arg0, f32 *, 0x348) = (f32) (M2C_FIELD(arg0, f32 *, 0x348) + sp14);
    M2C_FIELD(arg0, f32 *, 0x34C) = (f32) (M2C_FIELD(arg0, f32 *, 0x34C) + (u32) sp18);
    M2C_FIELD(arg0, f32 *, 0x350) = (f32) (M2C_FIELD(arg0, f32 *, 0x350) + (u32) sp1C);
    temp_f30 = M2C_FIELD(&lbl_80227990, f32 *, 0x18);
    sp8 = lbl_8038780C;
    spC = lbl_80387810;
    sp10 = lbl_8038780C;
    temp_f1_4 = M2C_BITWISE(f32, fn_80061F84(arg0 + 0x348, (u32) &sp8, (u32) &sp2C, arg0, 2U, M2C_FIELD(&lbl_80227990, f32 *, 0x1C), temp_f30, lbl_8038780C, ((s32)0), ((s32)0)));
    var_f2 = lbl_8038780C;
    if (temp_f1_4 > var_f2) {
        temp_f0_2 = temp_f30 - temp_f1_4;
        if (M2C_FIELD(&lbl_80227990, f32 *, 0x28) > temp_f0_2) {
            temp_f5 = (M2C_FIELD(&lbl_80227990, f32 *, 0x24) / lbl_80387880) * lbl_80385B00;
            if (M2C_FIELD(&lbl_80227990, f32 *, 0x20) > temp_f0_2) {
                var_f2 = temp_f5 * (M2C_FIELD(&lbl_80227990, f32 *, 0x28) - temp_f0_2);
            } else {
                temp_f4 = M2C_FIELD(&lbl_80227990, f32 *, 0x28) - temp_f0_2;
                temp_f3 = (M2C_FIELD(&lbl_80227990, f32 *, 0x2C) / lbl_80387880) * lbl_80385B00;
                var_f2 = temp_f4 * (((temp_f4 / (M2C_FIELD(&lbl_80227990, f32 *, 0x28) - M2C_FIELD(&lbl_80227990, f32 *, 0x20))) * (temp_f5 - temp_f3)) + temp_f3);
            }
        }
        var_f3 = lbl_8038780C;
        M2C_FIELD(arg0, f32 *, 0x348) = (f32) ((var_f3 * var_f2) + M2C_FIELD(arg0, f32 *, 0x348));
        if (M2C_FIELD(&lbl_80227990, f32 *, 0x28) > temp_f0_2) {
            temp_f5_2 = (M2C_FIELD(&lbl_80227990, f32 *, 0x24) / lbl_80387880) * lbl_80385B00;
            if (M2C_FIELD(&lbl_80227990, f32 *, 0x20) > temp_f0_2) {
                var_f3 = temp_f5_2 * (M2C_FIELD(&lbl_80227990, f32 *, 0x28) - temp_f0_2);
            } else {
                temp_f4_2 = M2C_FIELD(&lbl_80227990, f32 *, 0x28) - temp_f0_2;
                temp_f3_2 = (M2C_FIELD(&lbl_80227990, f32 *, 0x2C) / lbl_80387880) * lbl_80385B00;
                var_f3 = temp_f4_2 * (((temp_f4_2 / (M2C_FIELD(&lbl_80227990, f32 *, 0x28) - M2C_FIELD(&lbl_80227990, f32 *, 0x20))) * (temp_f5_2 - temp_f3_2)) + temp_f3_2);
            }
        }
        var_f4 = lbl_8038780C;
        M2C_FIELD(arg0, f32 *, 0x34C) = (f32) ((lbl_80387808 * var_f3) + M2C_FIELD(arg0, f32 *, 0x34C));
        if (M2C_FIELD(&lbl_80227990, f32 *, 0x28) > temp_f0_2) {
            temp_f4_3 = (M2C_FIELD(&lbl_80227990, f32 *, 0x24) / lbl_80387880) * lbl_80385B00;
            if (M2C_FIELD(&lbl_80227990, f32 *, 0x20) > temp_f0_2) {
                var_f4 = temp_f4_3 * (M2C_FIELD(&lbl_80227990, f32 *, 0x28) - temp_f0_2);
            } else {
                temp_f3_3 = M2C_FIELD(&lbl_80227990, f32 *, 0x28) - temp_f0_2;
                temp_f2 = (M2C_FIELD(&lbl_80227990, f32 *, 0x2C) / lbl_80387880) * lbl_80385B00;
                var_f4 = temp_f3_3 * (((temp_f3_3 / (M2C_FIELD(&lbl_80227990, f32 *, 0x28) - M2C_FIELD(&lbl_80227990, f32 *, 0x20))) * (temp_f4_3 - temp_f2)) + temp_f2);
            }
        }
        M2C_FIELD(arg0, f32 *, 0x350) = (f32) ((lbl_8038780C * var_f4) + M2C_FIELD(arg0, f32 *, 0x350));
    }
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) -sp24;
    M2C_FIELD(arg0, s32 *, 0x94) = sp20;
    M2C_FIELD(arg0, s32 *, 0x98) = (s32) (lbl_8038781C * M2C_FIELD(arg0, f32 *, 0x2CC));
    fn_8003B898(arg0 + 0x80, arg0 + 0x348, arg0 + 0x33C, 1, ((s32)0));
    var_r3 = fn_8004A6E8(arg0, 0U, ((s32)0), ((s32)0));
    ((s32)0);
    if (lbl_80387808 == var_f31) {
        fn_800472AC((s32) arg0);
        temp_r3 = M2C_FIELD(arg0, s32 *, 0x3D4);
        if ((temp_r3 >= 0) && (fn_80090D98((u32) temp_r3) != 0)) {
            M2C_FIELD(arg0, s32 *, 0x3D4) = fn_80091020((u32) M2C_FIELD(arg0, s32 *, 0x3D4), lbl_8038780C);
        }
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x154) == 0) {
            M2C_FIELD(arg0, s16 *, 0xDE) = 0;
        }
        fn_800328A8(arg0, 0U, (u32) ((u8 *)&lbl_802279D8 + (M2C_FIELD(arg0, u8 *, 0x155) * 0x18) + 0xC));
        M2C_FIELD(arg0, f32 *, 0x110) = (f32) lbl_8038780C;
        return fn_80047C18(arg0, 2);
    }
    if (M2C_FIELD(arg0, u16 *, 0x132) & 0x4000) {
        fn_800472AC((s32) arg0);
        temp_r3_2 = M2C_FIELD(arg0, s32 *, 0x3D4);
        if ((temp_r3_2 >= 0) && (fn_80090D98((u32) temp_r3_2) != 0)) {
            M2C_FIELD(arg0, s32 *, 0x3D4) = fn_80091020((u32) M2C_FIELD(arg0, s32 *, 0x3D4), lbl_8038780C);
        }
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x154) == 0) {
            M2C_FIELD(arg0, s16 *, 0xDE) = 0;
        }
        /* add `extern f32 fn_800328A8(s32);` at file scope if retail shows a bare `bl` with no conversion */
        var_r3 = fn_800328A8(arg0, 0U, (u32) ((u8 *)&lbl_802279D8 + (M2C_FIELD(arg0, u8 *, 0x155) * 0x18)));
    }
    if (!(M2C_FIELD(arg0, u16 *, 0x132) & 0x2000)) {
        M2C_FIELD(arg0, u32 *, 0x3D8) = fn_80091020(M2C_FIELD(arg0, u32 *, 0x3D8), lbl_8038780C);
        M2C_FIELD(arg0, u8 *, 0x10D) = (u8) (M2C_FIELD(arg0, u8 *, 0x10D) & ~4);
        var_r3 = fn_80047C18(arg0, 3, 0);
    }
    return var_r3;
}
