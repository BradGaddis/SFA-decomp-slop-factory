#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8020A140;
__declspec(section ".data") extern M2C_UNK lbl_802A2B50;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A3050;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AE4;
extern f32 lbl_80385B08;
extern const s32 lbl_80387184;
extern const f32 lbl_80387188;
extern const f32 lbl_80387190;
extern const f32 lbl_803871A0;
extern const f32 lbl_803871A4;
extern const f32 lbl_803871A8;
extern const f32 lbl_803871AC;
extern const f32 lbl_803871B0;
extern f32 lbl_803871B4;
extern f32 lbl_803871B8;
extern f32 lbl_803871BC;
extern const f32 lbl_803871C0;
extern const f32 lbl_803871C4;

void fn_8002A2FC(u32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    u8 sp_frame[176] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(s32 *)(sp_frame - 0xC))
#define arg_sp18 (*(s32 *)(sp_frame - 0x8))
#define arg_sp1C (*(s32 *)(sp_frame - 0x4))
#define arg_sp20 (*(s32 *)(sp_frame + 0x0))
#define arg_sp24 (*(s32 *)(sp_frame + 0x4))
#define arg_sp28 (*(M2C_UNK *)(sp_frame + 0x8))
#define arg_sp30 (*(s32 *)(sp_frame + 0x10))
#define arg_sp34 (*(s32 *)(sp_frame + 0x14))
#define arg_sp38 (*(s32 *)(sp_frame + 0x18))
#define arg_sp3C (*(s32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(s32 *)(sp_frame + 0x20))
#define arg_sp44 (*(s32 *)(sp_frame + 0x24))
#define arg_sp50 (*(M2C_UNK *)(sp_frame + 0x30))
#define arg_sp60 (*(f32 *)(sp_frame + 0x40))
#define arg_sp64 (*(f32 *)(sp_frame + 0x44))
#define arg_sp68 (*(f32 *)(sp_frame + 0x48))
#define arg_sp70 (*(f32 *)(sp_frame + 0x50))
#define arg_sp74 (*(f32 *)(sp_frame + 0x54))
#define arg_sp78 (*(f32 *)(sp_frame + 0x58))
#define arg_sp80 (*(u32 *)(sp_frame + 0x60))
#define arg_sp84 (*(f32 *)(sp_frame + 0x64))
#define arg_sp88 (*(f32 *)(sp_frame + 0x68))
#define arg_sp8C (*(f32 *)(sp_frame + 0x6C))
#define arg_sp90 (*(f32 *)(sp_frame + 0x70))
#define arg_spA0 (*(u8 *)(sp_frame + 0x80))
#define arg_spA4 (*(s32 *)(sp_frame + 0x84))
#define arg_spA8 (*(u16 *)(sp_frame + 0x88))
#define arg_spAC (*(u32 *)(sp_frame + 0x8C))
#define arg_spB0 (*(f32 *)(sp_frame + 0x90))
#define arg_spB4 (*(f32 *)(sp_frame + 0x94))
#define arg_spB8 (*(f32 *)(sp_frame + 0x98))
#define arg_spBC (*(f32 *)(sp_frame + 0x9C))
#define arg_spCC (*(u8 *)(sp_frame + 0xAC))
#define arg_spD0 (*(s32 *)(sp_frame + 0xB0))
#define arg_spD4 (*(u16 *)(sp_frame + 0xB4))

    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f31;
    s32 var_r30;
    u16 temp_r4;
    u8 *temp_r3;

    if ((s32) M2C_FIELD(arg0, s32 *, 0x34) == 0) {
        M2C_FIELD(arg0, f32 *, 0xE0) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
        M2C_FIELD(arg0, f32 *, 0xE4) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
        M2C_FIELD(arg0, f32 *, 0xE8) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
        M2C_FIELD(arg0, f32 *, 0xEC) = (f32) lbl_803871A0;
        M2C_FIELD(arg0, f32 *, 0xF8) = (f32) lbl_80387188;
        fn_80031484(arg0 + 0x110);
        M2C_FIELD(arg0, s32 *, 0x34) = 3;
    }
    ((s32)0);
    if (M2C_FIELD(arg0, f32 *, 0xEC) == lbl_80387190) {
        temp_f31 = (lbl_803871A4 + fn_8015F068((s32) (lbl_803871A8 * M2C_FIELD(arg0, f32 *, 0x13C)))) * lbl_803871AC;
        arg_sp14 = lbl_80387184;
        arg_sp14 = (s8) (lbl_803871B0 * ((lbl_803871B8 * temp_f31) + lbl_803871B4));
        arg_sp10 = arg_sp14;
        arg_sp38 = M2C_FIELD(arg0, s32 *, 0x134);
        arg_sp3C = M2C_FIELD(arg0, s32 *, 0x138);
        fn_800D1834(&arg_sp38, &arg_sp10, -1);
        arg_sp30 = M2C_FIELD(arg0, s32 *, 0x134);
        arg_sp34 = M2C_FIELD(arg0, s32 *, 0x138);
        fn_800D27A8(&arg_sp30);
        M2C_FIELD(arg0, f32 *, 0x13C) = (f32) (M2C_FIELD(arg0, f32 *, 0x13C) + lbl_80385B08);
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x34) == 3) {
        if ((s8) M2C_FIELD(arg0, u8 *, 0x130) != 0) {
            M2C_FIELD(arg0, f32 *, 0xE4) = (f32) -((lbl_803871BC * lbl_80385B08) - M2C_FIELD(arg0, f32 *, 0xE4));
            fn_8015E8DC(&arg_sp70, arg0 + 0xE0, ((s32)0));
            M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg_sp70);
            M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp74);
            M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_sp78);
            if (fn_800312A0(arg0 + 0x110, arg0 + 0x80, arg0 + 0xE0, arg0, M2C_FIELD(arg0, f32 *, 0xF8), arg_sp74) != 0) {
                M2C_FIELD(arg0, f32 *, 0xE4) = (f32) lbl_80387190;
                if ((u32) M2C_FIELD(arg0, u32 *, 0x110) == 0U) {
                    M2C_FIELD(arg0, u8 *, 0x130) = 0U;
                }
            }
        }
        temp_f2 = M2C_FIELD(arg0, f32 *, 0xEC);
        { f32 var_lim = lbl_80387190; f32 *var_dec = &lbl_80385B08;
    if (temp_f2 > var_lim) { M2C_FIELD(arg0, f32 *, 0xEC) = (f32) (temp_f2 - *var_dec);
            if (M2C_FIELD(arg0, f32 *, 0xEC) < lbl_803871B4) {
                M2C_FIELD(arg0, f32 *, 0xF8) = fn_800317AC(0x2F8, ((s32)0), ((s32)0), ((s32)0));
            }
        } else {
            if ((u32) (lbl_80385AE4 & 3) == (u32) (M2C_FIELD(arg0, u16 *, 0x102) & 3)) {
                arg_spAC = arg0;
                var_r30 = 0;
                arg_spD0 = 0x170;
                arg_spD4 = 0xFFFF;
                arg_spCC = 1;
                arg_spB0 = M2C_FIELD(arg0, f32 *, 0x80);
                arg_spB4 = M2C_FIELD(arg0, f32 *, 0x84);
                temp_f1 = M2C_FIELD(arg0, f32 *, 0x88);
                arg_spB8 = temp_f1;
                arg_spBC = lbl_803871C0;
                if (fn_8002516C((u32) &arg_spAC, temp_f1) != 0) {
                    var_r30 = 1;
                } else if (((u32) M2C_FIELD(&lbl_802A2B60, u32 *, 0x18C) == 0U) || ((temp_r4 = M2C_FIELD(arg0, u16 *, 0xFE), (((u8) M2C_FIELD((M2C_FIELD(&lbl_802A2B60, u32 *, 0x18C) + temp_r4), u8 *, 0x38) > 8U) != 0)) && ((u16) M2C_FIELD((M2C_FIELD(&lbl_802A2B60, u32 *, 0x18C) + (temp_r4 * 0x14)), u16 *, 0x3E) == (u16) M2C_FIELD(arg0, u16 *, 0x102)))) {
                    var_r30 = 1;
                }
                if (var_r30 != 0) {
                    M2C_FIELD(arg0, f32 *, 0xF0) = (f32) lbl_803871AC;
                    M2C_FIELD(arg0, f32 *, 0xE4) = (f32) lbl_803871C4;
                    fn_800D31D8(arg0 + 0x134, 0, ((s32)0));
                    arg_sp60 = M2C_FIELD(&lbl_8020A140, f32 *, 0);
                    arg_sp64 = M2C_FIELD(&lbl_8020A140, f32 *, 4);
                    arg_sp68 = M2C_FIELD(&lbl_8020A140, f32 *, 8);
                    arg_sp60 = M2C_FIELD(arg0, f32 *, 0x70);
                    arg_sp64 = M2C_FIELD(arg0, f32 *, 0x74);
                    arg_sp68 = M2C_FIELD(arg0, f32 *, 0x78);
                    arg_sp40 = 0;
                    arg_sp44 = -1;
                    fn_800D335C((u32) &arg_sp28, (u32) &arg_sp40, 0U, 0x188U, (u32) &arg_sp60, 0U, 0U, 1U, lbl_803871A4);
                    arg_sp20 = arg_sp40;
                    arg_sp24 = arg_sp44;
                    fn_800D27A8(&arg_sp20);
                    arg_sp18 = arg_sp40;
                    arg_sp1C = arg_sp44;
                    fn_800D1680(&arg_sp18, -1, arg_sp40);
                    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
                }
            }
            M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + 0x430);
        }
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x34) == 4) {
        M2C_FIELD(arg0, f32 *, 0xE4) = (f32) -((lbl_803871BC * lbl_80385B08) - M2C_FIELD(arg0, f32 *, 0xE4));
        fn_8015E8DC(&arg_sp50, arg0 + 0xE0, ((s32)0));
        temp_r3 = (unsigned char *) (arg0 + 0x80);
        fn_8015E874(temp_r3, temp_r3, &arg_sp50);
        M2C_FIELD(arg0, f32 *, 0xF0) = (f32) (M2C_FIELD(arg0, f32 *, 0xF0) - lbl_80385B08);
        ((s32)0);
        if (M2C_FIELD(arg0, f32 *, 0xF0) == lbl_80387190) {
            M2C_FIELD(arg0, u8 *, 0xFC) = 1U;
            M2C_FIELD(arg0, f32 *, 0xF4) = (f32) lbl_80387190;
            M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
        }
        M2C_FIELD(arg0, s32 *, 0x90) = (s32) (M2C_FIELD(arg0, s32 *, 0x90) + 0x810);
        M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + 0x430);
        M2C_FIELD(arg0, s32 *, 0x98) = (s32) (M2C_FIELD(arg0, s32 *, 0x98) + 0x240);
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0xFC) != 0) {
        temp_f2_2 = M2C_FIELD(arg0, f32 *, 0xF4);
        M2C_FIELD(arg0, f32 *, 0xF4) = (f32) (temp_f2_2 - lbl_80385B08);
        ((s32)0);
        if (M2C_FIELD(arg0, f32 *, 0xF4) == lbl_80387190) {
            fn_800CDEF4(0U, 7U, 0x1EU, arg0 + 0x80, 0U, 1U, lbl_803871A4, temp_f2_2, ((s32)0), ((s32)0), ((s32)0));
            arg_spA4 = 0xF70;
            arg_sp80 = arg0;
            arg_spA8 = 7;
            arg_spA8 = (s8) M2C_FIELD(arg0, u16 *, 0x100);
            arg_spA0 = 1;
            arg_sp84 = M2C_FIELD(arg0, f32 *, 0x80);
            arg_sp88 = M2C_FIELD(arg0, f32 *, 0x84);
            temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x88);
            arg_sp8C = temp_f1_2;
            arg_sp90 = (f32) M2C_FIELD(((u8 *)&lbl_802A3050 + (7 * 0x28)), s16 *, 6);
            fn_80025264((u32) &arg_sp80, temp_f1_2);
            fn_8009145C(0x82U, arg0 + 0x80, 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_803871A4, lbl_80387190);
            fn_8003CFD0((u32) &lbl_802B2900, arg0);
        }
    }
}
