#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80215AB0;
__declspec(section ".data") extern M2C_UNK lbl_80215ABC;
__declspec(section ".data") extern M2C_UNK lbl_802A3050;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_80385B08;
extern volatile s32 lbl_80386444;
extern u8 lbl_80386448;
extern const s32 lbl_8038A5C0;
extern const u16 lbl_8038A5C4;
extern const s32 lbl_8038A5C8;
extern const f32 lbl_8038A5D4;
extern const f32 lbl_8038A5D8;
extern f32 lbl_8038A5E8;
extern const f32 lbl_8038A600;
extern const f32 lbl_8038A608;
extern volatile f32 lbl_8038A618;
extern f32 lbl_8038A668;
extern f32 lbl_8038A66C;

    extern M2C_UNK arg_sp130;
    extern M2C_UNK arg_sp138;
    extern M2C_UNK arg_sp134;
    extern M2C_UNK arg_sp178;
    extern M2C_UNK arg_sp11C;
    extern M2C_UNK arg_sp118;
    extern M2C_UNK arg_spAC;
    extern M2C_UNK arg_spB4;
    extern M2C_UNK arg_spB0;
    extern M2C_UNK arg_sp190;
    extern M2C_UNK arg_sp174;
    extern M2C_UNK arg_sp18C;
    extern M2C_UNK arg_sp188;
    extern M2C_UNK arg_sp184;
    extern M2C_UNK arg_sp180;
    extern M2C_UNK arg_sp17C;
    extern M2C_UNK arg_sp10C;
    extern M2C_UNK arg_spF0;
    extern M2C_UNK arg_sp108;
    extern M2C_UNK arg_sp104;
    extern M2C_UNK arg_sp100;
    extern M2C_UNK arg_spFC;
    extern M2C_UNK arg_spF8;
    extern M2C_UNK arg_spF4;
    extern M2C_UNK arg_sp98;
    extern M2C_UNK arg_sp94;
    extern M2C_UNK arg_sp84;
    extern M2C_UNK arg_sp80;
    extern M2C_UNK arg_sp7C;
    extern M2C_UNK arg_sp78;
    extern M2C_UNK arg_sp74;
    extern M2C_UNK arg_sp34;
    extern M2C_UNK arg_sp2C;
    extern M2C_UNK arg_sp50;
    extern M2C_UNK arg_sp4C;
    extern M2C_UNK arg_sp1C;
    extern M2C_UNK arg_sp44;
    extern M2C_UNK arg_sp3C;
    extern M2C_UNK arg_sp88;
u32 fn_80118B0C(u32 arg0, f32 farg0, void * __restrict arg_sp0, s32 arg_sp10, s32 arg_sp14, s32 arg_sp18, M2C_UNK arg_sp20, u32 * __restrict arg_sp28, u32 * __restrict arg_sp30, u32 * __restrict arg_sp38, u32 * __restrict arg_sp40, s32 arg_sp48, f32 arg_sp60, f32 arg_sp64, f32 arg_sp68, s32 arg_sp70, u32 arg_sp8C, f32 arg_sp90, f32 arg_sp9C, s16 arg_spB8, s16 arg_spBC, f32 arg_spC0, f32 arg_spC4, f32 arg_spC8, f32 arg_spCC, f32 arg_spD0, f32 arg_spD4, f32 arg_spE4, u32 arg_spE8, u32 arg_spEC, u32 arg_sp110, f32 arg_sp114, f32 arg_sp120, s16 arg_sp13C, s16 arg_sp140, f32 arg_sp144, f32 arg_sp148, f32 arg_sp14C, f32 arg_sp150, f32 arg_sp154, f32 arg_sp158, f32 arg_sp168, u32 arg_sp16C, u32 arg_sp170) {
    void *self = arg_sp0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 var_f1;
    f32 var_f31;
    s32 temp_r29;
    s32 temp_r30_2;
    s32 temp_r7;
    s32 temp_r7_2;
    s32 temp_r8;
    u32 *temp_r3;
    u32 *temp_r5;
    u32 temp_r29_2;
    u32 temp_r30;
    u8 var_r4;

    u8 *sp;
    u32 saved_reg_r28;
    u32 saved_reg_r29;
    u32 saved_reg_r30;
    u32 saved_reg_r31;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0x1C0 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, s32 *, -0x14) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -0x18) = (s32) saved_reg_r30;
    M2C_FIELD(sp, s32 *, -0x1C) = (s32) saved_reg_r29;
    M2C_FIELD(sp, s32 *, -0x20) = (s32) saved_reg_r28;
    temp_f3 = M2C_FIELD(arg0, f32 *, 0xDC);
    M2C_FIELD(arg0, f32 *, 0xD4) = (f32) -((temp_f3 * (lbl_8038A5E8 * (lbl_8038A618 * lbl_80385B08 * lbl_80385B08))) - M2C_FIELD(arg0, f32 *, 0xD4));
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + M2C_FIELD(arg0, f32 *, 0xD0));
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + M2C_FIELD(arg0, f32 *, 0xD4));
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + M2C_FIELD(arg0, f32 *, 0xD8));
    if (M2C_FIELD(arg0, u8 *, 0xFC) & 1) {
        arg_sp60 = M2C_FIELD(arg0, f32 *, 0x80) - M2C_FIELD(arg0, f32 *, 0xF0);
        arg_sp64 = M2C_FIELD(arg0, f32 *, 0x84) - M2C_FIELD(arg0, f32 *, 0xF4);
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x88);
        arg_sp68 = temp_f1 - M2C_FIELD(arg0, f32 *, 0xF8);
        var_f31 = M2C_BITWISE(f32, fn_8015ECE4(temp_f1, lbl_8038A5E8, temp_f3, lbl_80385B08));
        fn_8015E904(&arg_sp60, &arg_sp60);
        if (var_f31 < lbl_8038A608) {
            var_f31 = lbl_8038A608;
        }
        temp_f1_2 = M2C_BITWISE(f32, fn_80063274(arg0 + 0xF0, (u32) &arg_sp60, arg0 + 0x100, arg0, 0xFU, lbl_8038A5D4, var_f31));
        if (temp_f1_2 > lbl_8038A5D8) {
            temp_f3_2 = M2C_FIELD(arg0, f32 *, 0x108) * temp_f1_2;
            arg_sp60 = temp_f3_2;
            arg_sp64 = M2C_FIELD(arg0, f32 *, 0x10C) * temp_f1_2;
            arg_sp68 = M2C_FIELD(arg0, f32 *, 0x110) * temp_f1_2;
            M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + temp_f3_2);
            M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp64);
            M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_sp68);
            if ((s32) M2C_FIELD(arg0, s32 *, 0x34) < 0) {
                temp_f3_3 = lbl_8038A668 * fn_8015ECBC(arg0 + 0x108, arg0 + 0xD0);
                temp_f2 = M2C_FIELD(arg0, f32 *, 0x108) * temp_f3_3;
  arg_sp64 = M2C_FIELD(arg0, f32 *, 0x10C) * temp_f3_3;
                 arg_sp60 = temp_f2;
                arg_sp68 = M2C_FIELD(arg0, f32 *, 0x110) * temp_f3_3;
                M2C_FIELD(arg0, f32 *, 0xD0) = (f32) (M2C_FIELD(arg0, f32 *, 0xD0) + temp_f2);
                M2C_FIELD(arg0, f32 *, 0xD4) = (f32) (M2C_FIELD(arg0, f32 *, 0xD4) + arg_sp64);
                M2C_FIELD(arg0, f32 *, 0xD8) = (f32) (M2C_FIELD(arg0, f32 *, 0xD8) + arg_sp68);
                M2C_FIELD(arg0, f32 *, 0xD0) = (f32) (lbl_8038A5E8 * M2C_FIELD(arg0, f32 *, 0xD0));
                M2C_FIELD(arg0, f32 *, 0xD4) = (f32) (lbl_8038A5E8 * M2C_FIELD(arg0, f32 *, 0xD4));
                M2C_FIELD(arg0, f32 *, 0xD8) = (f32) (lbl_8038A5E8 * M2C_FIELD(arg0, f32 *, 0xD8));
                goto block_10;
            }
            temp_r29 = M2C_FIELD(arg0, s32 *, 0xE0);
            temp_r30 = M2C_FIELD(arg0, u32 *, 0xE4);
            fn_8009145C(0x8EU, arg0 + 0x80, 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_8038A5D4, lbl_8038A5D8);
            fn_800CDEF4(0U, temp_r30, 0U, arg0 + 0x80, 0U, 1U, lbl_8038A5D4, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            arg_sp110 = arg0;
            arg_sp134 = 0xF70;
            arg_sp138 = (s16) temp_r30;
            arg_sp130 = 1;
            arg_sp138 = (s8) temp_r29;
            arg_sp114 = M2C_FIELD(arg0, f32 *, 0x80);
            arg_sp118 = M2C_FIELD(arg0, f32 *, 0x84);
            temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x88);
            arg_sp11C = temp_f1_3;
            arg_sp120 = (f32) M2C_FIELD(((u8 *)&lbl_802A3050 + ((u16) temp_r30 * 0x28)), s16 *, 6);
            if (fn_80025264((u32) &arg_sp110, temp_f1_3) == 0) {
                arg_sp13C = -1;
                arg_sp16C = 0U;
                fn_80065284((u32) &arg_sp114, (u32) &arg_sp13C, arg0, 0x1FFU, arg_sp120);
                if (arg_sp16C != 0U) {
                    arg_sp170 = arg_sp16C;
                    arg_sp178 = arg_sp150;
                    arg_sp17C = arg_sp154;
                    arg_sp180 = arg_sp158;
                    arg_sp184 = arg_sp144;
                    arg_sp188 = arg_sp148;
                    arg_sp18C = arg_sp14C;
                    arg_sp174 = arg_sp168;
                    arg_sp190 = (s8) arg_sp140;
                    fn_80025960((s32) &arg_sp110, (s32) &arg_sp170);
                }
            }
            return M2C_BITWISE(u32, M2C_BITWISE(f32, fn_8003CFD0((u32) &lbl_802B2900, arg0)));
        }
block_10:
        M2C_FIELD(arg0, f32 *, 0xF0) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
        M2C_FIELD(arg0, f32 *, 0xF4) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
        M2C_FIELD(arg0, f32 *, 0xF8) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
        goto block_11;
    }
block_11:
    M2C_FIELD(arg0, u8 *, 0xFC) = (u8) (M2C_FIELD(arg0, u8 *, 0xFC) + 1);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x34) < 0) {
        M2C_FIELD(arg0, f32 *, 0xE8) = (f32) (M2C_FIELD(arg0, f32 *, 0xE8) - lbl_80385B08);
        ((s32)0);
        if (M2C_FIELD(arg0, f32 *, 0xE8) == lbl_8038A5D8) {
            temp_r30_2 = M2C_FIELD(arg0, s32 *, 0xE0);
            temp_r29_2 = M2C_FIELD(arg0, u32 *, 0xE4);
            fn_8009145C(0x81U, arg0 + 0x80, 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_8038A5D4, lbl_8038A5D8);
            fn_800CDEF4(0U, temp_r29_2, 0U, arg0 + 0x80, 0U, 1U, lbl_8038A5D4, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            arg_sp8C = arg0;
            arg_spB0 = 0xF70;
            arg_spB4 = (s16) temp_r29_2;
            arg_spAC = 1;
            arg_spB4 = (s8) temp_r30_2;
            arg_sp90 = M2C_FIELD(arg0, f32 *, 0x80);
            arg_sp94 = M2C_FIELD(arg0, f32 *, 0x84);
            temp_f1_4 = M2C_FIELD(arg0, f32 *, 0x88);
            arg_sp98 = temp_f1_4;
            arg_sp9C = (f32) M2C_FIELD(((u8 *)&lbl_802A3050 + ((u16) temp_r29_2 * 0x28)), s16 *, 6);
            if (fn_80025264((u32) &arg_sp8C, temp_f1_4) == 0) {
                arg_spB8 = -1;
                arg_spE8 = 0U;
                fn_80065284((u32) &arg_sp90, (u32) &arg_spB8, arg0, 0x1FFU, arg_sp9C);
                if (arg_spE8 != 0U) {
                    arg_spEC = arg_spE8;
                    arg_spF4 = arg_spCC;
                    arg_spF8 = arg_spD0;
                    arg_spFC = arg_spD4;
                    arg_sp100 = arg_spC0;
                    arg_sp104 = arg_spC4;
                    arg_sp108 = arg_spC8;
                    arg_spF0 = arg_spE4;
                    arg_sp10C = (s8) arg_spBC;
                    fn_80025960((s32) &arg_sp8C, (s32) &arg_spEC);
                }
            }
            return M2C_BITWISE(u32, M2C_BITWISE(f32, fn_8003CFD0((u32) &lbl_802B2900, arg0)));
        }
        goto block_33;
    }
    temp_r3 = M2C_FIELD(arg0, u32 **, 0xC0);
    var_r4 = 0;
    if ((temp_r3 != NULL) && ((u32) *temp_r3 == (u32) M2C_FIELD(arg0, u32 *, 0xC4))) {
        var_r4 = 1;
    }
    if (var_r4 == 0) {
        M2C_FIELD(arg0, f32 *, 0xEC) = (f32) (M2C_FIELD(arg0, f32 *, 0xEC) - lbl_80385B08);
        if (M2C_FIELD(arg0, f32 *, 0xEC) < lbl_8038A5D8) {
            if ((s32) M2C_FIELD(arg0, u8 *, 0xFE) == 1) {
                arg_sp18 = lbl_8038A5C0;
                arg_sp1C = lbl_8038A5C4;
                arg_sp48 = M2C_FIELD(&lbl_80215AB0, s32 *, 0);
                arg_sp4C = M2C_FIELD(&lbl_80215AB0, s32 *, 4);
                arg_sp50 = M2C_FIELD(&lbl_80215AB0, s32 *, 8);
                fn_800D335C((u32) &arg_sp20, arg0 + 0xC0, arg0, 0x16AU, (u32) &arg_sp48, (u32) &arg_sp18, 0U, 1U, lbl_8038A5D4);
                arg_sp28 = M2C_FIELD(arg0, u32 **, 0xC0);
                arg_sp2C = M2C_FIELD(arg0, u32 *, 0xC4);
                fn_800D2EF8(&arg_sp28, arg0 + 0x40);
                temp_r5 = M2C_FIELD(arg0, u32 **, 0xC0);
                arg_sp30 = temp_r5;
                arg_sp34 = M2C_FIELD(arg0, u32 *, 0xC4);
                fn_800D32DC(&arg_sp30, 1, (s32) temp_r5, ((s32)0));
                if ((s32) M2C_FIELD(arg0, u32 *, 0xE4) == 0xA) {
                    arg_sp70 = M2C_FIELD(&lbl_80215ABC, s32 *, 0);
                    arg_sp74 = M2C_FIELD(&lbl_80215ABC, s32 *, 4);
                    arg_sp78 = M2C_FIELD(&lbl_80215ABC, s32 *, 8);
                    arg_sp7C = M2C_FIELD(&lbl_80215ABC, s32 *, 0xC);
                    arg_sp80 = M2C_FIELD(&lbl_80215ABC, s32 *, 0x10);
                    arg_sp84 = M2C_FIELD(&lbl_80215ABC, s32 *, 0x14);
                    arg_sp88 = M2C_FIELD(&lbl_80215ABC, s32 *, 0x18);
                    if ((s8) lbl_80386448 == 0) {
                        lbl_80386444 = 0;
                        lbl_80386448 = 1;
                    }
                    temp_r8 = lbl_80386444 + 1;
                    temp_r7 = (lbl_80386444 + 1) / 7;
                    temp_r7_2 = temp_r8 - (((u32) (((u32) (temp_r8 - temp_r7) >> 1U) + temp_r7) >> 2U) * 7);
                    lbl_80386444 = temp_r7_2;
                    arg_sp10 = (&arg_sp70)[temp_r7_2];
                    arg_sp38 = M2C_FIELD(arg0, u32 **, 0xC0);
                    arg_sp3C = M2C_FIELD(arg0, u32 *, 0xC4);
                    fn_800D1834(&arg_sp38, &arg_sp10, -1);
                } else {
                    arg_sp14 = lbl_8038A5C8;
                    arg_sp40 = M2C_FIELD(arg0, u32 **, 0xC0);
                    arg_sp44 = M2C_FIELD(arg0, u32 *, 0xC4);
                    fn_800D1834(&arg_sp40, &arg_sp14, -1);
                }
            }
            M2C_FIELD(arg0, f32 *, 0xEC) = (f32) lbl_8038A600;
        }
    } else {
        M2C_FIELD(arg0, f32 *, 0xEC) = (f32) (M2C_FIELD(arg0, f32 *, 0xEC) - lbl_80385B08);
        if (M2C_FIELD(arg0, f32 *, 0xEC) < lbl_8038A5D8) {
            if ((s32) M2C_FIELD(arg0, u8 *, 0xFE) == 1) {
                fn_800D31D8(arg0 + 0xC0, 1, ((s32)0));
                M2C_FIELD(arg0, u8 *, 0xFE) = 0U;
            }
            M2C_FIELD(arg0, f32 *, 0xEC) = (f32) lbl_8038A5D8;
        }
    }
block_33:
    var_f1 = M2C_FIELD(arg0, f32 *, 0x84);
    if (var_f1 < lbl_8038A66C) {
        var_f1 = M2C_BITWISE(f32, fn_8003CFD0((u32) &lbl_802B2900, arg0));
    }
    return M2C_BITWISE(u32, var_f1);
}
