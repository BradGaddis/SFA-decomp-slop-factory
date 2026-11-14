#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80215AB0;
__declspec(section ".data") extern M2C_UNK lbl_80215ABC;
__declspec(section ".data") extern M2C_UNK lbl_802A3050;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_80385B08;
extern s32 lbl_80386444;
extern u8 lbl_80386448;
extern const s32 lbl_8038A5C0;
extern const u16 lbl_8038A5C4;
extern const s32 lbl_8038A5C8;
extern const f32 lbl_8038A5D4;
extern const f32 lbl_8038A5D8;
extern const f32 lbl_8038A5E8;
extern const f32 lbl_8038A600;
extern const f32 lbl_8038A608;
extern const f32 lbl_8038A618;
extern const f32 lbl_8038A668;
extern f32 lbl_8038A66C;

extern f32 fn_80063274();
extern f32 fn_8015ECBC();
extern f32 fn_8015ECE4();
u32 fn_80118B0C(u32 arg0, f32 farg0) {
    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    f32 __m2c_bw4;
    f32 __m2c_bw5;
    f32 __m2c_bw6;
    f32 __m2c_bw7;
    u8 sp_frame[348] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x30))
#define arg_sp10 (*(s32 *)(sp_frame - 0x20))
#define arg_sp14 (*(s32 *)(sp_frame - 0x1C))
#define arg_sp18 (*(s32 *)(sp_frame - 0x18))
#define arg_sp1C (*(u16 *)(sp_frame - 0x14))
#define arg_sp20 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp28 (*(u32* *)(sp_frame - 0x8))
#define arg_sp2C (*(s32 *)(sp_frame - 0x4))
#define arg_sp30 (*(u32* *)(sp_frame + 0x0))
#define arg_sp34 (*(s32 *)(sp_frame + 0x4))
#define arg_sp38 (*(u32* *)(sp_frame + 0x8))
#define arg_sp3C (*(s32 *)(sp_frame + 0xC))
#define arg_sp40 (*(u32* *)(sp_frame + 0x10))
#define arg_sp44 (*(s32 *)(sp_frame + 0x14))
#define arg_sp48 (*(s32 *)(sp_frame + 0x18))
#define arg_sp4C (*(s32 *)(sp_frame + 0x1C))
#define arg_sp50 (*(s32 *)(sp_frame + 0x20))
#define arg_sp60 (*(f32 *)(sp_frame + 0x30))
#define arg_sp64 (*(f32 *)(sp_frame + 0x34))
#define arg_sp68 (*(f32 *)(sp_frame + 0x38))
#define arg_sp70 (*(s32 *)(sp_frame + 0x40))
#define arg_sp74 (*(s32 *)(sp_frame + 0x44))
#define arg_sp78 (*(s32 *)(sp_frame + 0x48))
#define arg_sp7C (*(s32 *)(sp_frame + 0x4C))
#define arg_sp80 (*(s32 *)(sp_frame + 0x50))
#define arg_sp84 (*(s32 *)(sp_frame + 0x54))
#define arg_sp88 (*(s32 *)(sp_frame + 0x58))
#define arg_sp8C (*(u32 *)(sp_frame + 0x5C))
#define arg_sp90 (*(f32 *)(sp_frame + 0x60))
#define arg_sp94 (*(f32 *)(sp_frame + 0x64))
#define arg_sp98 (*(f32 *)(sp_frame + 0x68))
#define arg_sp9C (*(f32 *)(sp_frame + 0x6C))
#define arg_spAC (*(u8 *)(sp_frame + 0x7C))
#define arg_spB0 (*(s32 *)(sp_frame + 0x80))
#define arg_spB4 (*(u16 *)(sp_frame + 0x84))
#define arg_spB8 (*(s16 *)(sp_frame + 0x88))
#define arg_spBC (*(s16 *)(sp_frame + 0x8C))
#define arg_spC0 (*(f32 *)(sp_frame + 0x90))
#define arg_spC4 (*(f32 *)(sp_frame + 0x94))
#define arg_spC8 (*(f32 *)(sp_frame + 0x98))
#define arg_spCC (*(f32 *)(sp_frame + 0x9C))
#define arg_spD0 (*(f32 *)(sp_frame + 0xA0))
#define arg_spD4 (*(f32 *)(sp_frame + 0xA4))
#define arg_spE4 (*(f32 *)(sp_frame + 0xB4))
#define arg_spE8 (*(u32 *)(sp_frame + 0xB8))
#define arg_spEC (*(u32 *)(sp_frame + 0xBC))
#define arg_spF0 (*(f32 *)(sp_frame + 0xC0))
#define arg_spF4 (*(f32 *)(sp_frame + 0xC4))
#define arg_spF8 (*(f32 *)(sp_frame + 0xC8))
#define arg_spFC (*(f32 *)(sp_frame + 0xCC))
#define arg_sp100 (*(f32 *)(sp_frame + 0xD0))
#define arg_sp104 (*(f32 *)(sp_frame + 0xD4))
#define arg_sp108 (*(f32 *)(sp_frame + 0xD8))
#define arg_sp10C (*(u8 *)(sp_frame + 0xDC))
#define arg_sp110 (*(u32 *)(sp_frame + 0xE0))
#define arg_sp114 (*(f32 *)(sp_frame + 0xE4))
#define arg_sp118 (*(f32 *)(sp_frame + 0xE8))
#define arg_sp11C (*(f32 *)(sp_frame + 0xEC))
#define arg_sp120 (*(f32 *)(sp_frame + 0xF0))
#define arg_sp130 (*(u8 *)(sp_frame + 0x100))
#define arg_sp134 (*(s32 *)(sp_frame + 0x104))
#define arg_sp138 (*(u16 *)(sp_frame + 0x108))
#define arg_sp13C (*(s16 *)(sp_frame + 0x10C))
#define arg_sp140 (*(s16 *)(sp_frame + 0x110))
#define arg_sp144 (*(f32 *)(sp_frame + 0x114))
#define arg_sp148 (*(f32 *)(sp_frame + 0x118))
#define arg_sp14C (*(f32 *)(sp_frame + 0x11C))
#define arg_sp150 (*(f32 *)(sp_frame + 0x120))
#define arg_sp154 (*(f32 *)(sp_frame + 0x124))
#define arg_sp158 (*(f32 *)(sp_frame + 0x128))
#define arg_sp168 (*(f32 *)(sp_frame + 0x138))
#define arg_sp16C (*(u32 *)(sp_frame + 0x13C))
#define arg_sp170 (*(u32 *)(sp_frame + 0x140))
#define arg_sp174 (*(f32 *)(sp_frame + 0x144))
#define arg_sp178 (*(f32 *)(sp_frame + 0x148))
#define arg_sp17C (*(f32 *)(sp_frame + 0x14C))
#define arg_sp180 (*(f32 *)(sp_frame + 0x150))
#define arg_sp184 (*(f32 *)(sp_frame + 0x154))
#define arg_sp188 (*(f32 *)(sp_frame + 0x158))
#define arg_sp18C (*(f32 *)(sp_frame + 0x15C))
#define arg_sp190 (*(u8 *)(sp_frame + 0x160))

    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f3_2;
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

    M2C_FIELD(arg0, f32 *, 0xD4) = (f32) -((M2C_FIELD(arg0, f32 *, 0xDC) * (lbl_8038A5E8 * (lbl_8038A618 * lbl_80385B08 * lbl_80385B08))) - M2C_FIELD(arg0, f32 *, 0xD4));
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + M2C_FIELD(arg0, f32 *, 0xD0));
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + M2C_FIELD(arg0, f32 *, 0xD4));
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + M2C_FIELD(arg0, f32 *, 0xD8));
    if (M2C_FIELD(arg0, u8 *, 0xFC) & 1) {
        arg_sp60 = M2C_FIELD(arg0, f32 *, 0x80) - M2C_FIELD(arg0, f32 *, 0xF0);
        arg_sp64 = M2C_FIELD(arg0, f32 *, 0x84) - M2C_FIELD(arg0, f32 *, 0xF4);
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x88);
        arg_sp68 = temp_f1 - M2C_FIELD(arg0, f32 *, 0xF8);
        __m2c_bw1 = (fn_8015ECE4(temp_f1));
        var_f31 = (*( f32 *)(void *)&__m2c_bw1);
        fn_8015E904(&arg_sp60, &arg_sp60);
        if (var_f31 < lbl_8038A608) {
            var_f31 = lbl_8038A608;
        }
        __m2c_bw2 = (fn_80063274(arg0 + 0xF0, (u32) &arg_sp60, arg0 + 0x100, arg0, 0xFU, lbl_8038A5D4, var_f31));
        temp_f1_2 = (*( f32 *)(void *)&__m2c_bw2);
        if (temp_f1_2 > lbl_8038A5D8) {
            temp_f3 = M2C_FIELD(arg0, f32 *, 0x108) * temp_f1_2;
            arg_sp60 = temp_f3;
            arg_sp64 = M2C_FIELD(arg0, f32 *, 0x10C) * temp_f1_2;
            arg_sp68 = M2C_FIELD(arg0, f32 *, 0x110) * temp_f1_2;
            M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + temp_f3);
            M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp64);
            M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_sp68);
            if ((s32) M2C_FIELD(arg0, s32 *, 0x34) < 0) {
                temp_f3_2 = lbl_8038A668 * fn_8015ECBC(arg0 + 0x108, arg0 + 0xD0);
                temp_f2 = M2C_FIELD(arg0, f32 *, 0x108) * temp_f3_2;
                arg_sp60 = temp_f2;
                arg_sp64 = M2C_FIELD(arg0, f32 *, 0x10C) * temp_f3_2;
                arg_sp68 = M2C_FIELD(arg0, f32 *, 0x110) * temp_f3_2;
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
            fn_8009145C(0x8EU, arg0 + 0x80, 0U, 0U, lbl_8038A5D4);
            fn_800CDEF4(0U, temp_r30, 0U, arg0 + 0x80, 0U, 1U, lbl_8038A5D4);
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
            __m2c_bw4 = (fn_8003CFD0((u32) &lbl_802B2900, arg0));
            __m2c_bw3 = ((*( f32 *)(void *)&__m2c_bw4));
            return (*( u32 *)(void *)&__m2c_bw3);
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
        if (M2C_FIELD(arg0, f32 *, 0xE8) <= lbl_8038A5D8) {
            temp_r30_2 = M2C_FIELD(arg0, s32 *, 0xE0);
            temp_r29_2 = M2C_FIELD(arg0, u32 *, 0xE4);
            fn_8009145C(0x81U, arg0 + 0x80, 0U, 0U, lbl_8038A5D4);
            fn_800CDEF4(0U, temp_r29_2, 0U, arg0 + 0x80, 0U, 1U, lbl_8038A5D4);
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
            __m2c_bw6 = (fn_8003CFD0((u32) &lbl_802B2900, arg0));
            __m2c_bw5 = ((*( f32 *)(void *)&__m2c_bw6));
            return (*( u32 *)(void *)&__m2c_bw5);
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
                fn_800D32DC(&arg_sp30, 1, (s32) temp_r5);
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
                fn_800D31D8(arg0 + 0xC0, 1);
                M2C_FIELD(arg0, u8 *, 0xFE) = 0U;
            }
            M2C_FIELD(arg0, f32 *, 0xEC) = (f32) lbl_8038A5D8;
        }
    }
block_33:
    var_f1 = M2C_FIELD(arg0, f32 *, 0x84);
    if (var_f1 < lbl_8038A66C) {
        __m2c_bw7 = (fn_8003CFD0((u32) &lbl_802B2900, arg0));
        var_f1 = (*( f32 *)(void *)&__m2c_bw7);
    }
    return (*( u32 *)(void *)&(var_f1));
}
