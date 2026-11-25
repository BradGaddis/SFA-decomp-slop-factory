#include "types.h"

extern u32 fn_8011497C();                                  /* extern */
__declspec(section ".data") extern M2C_UNK lbl_12_data_980;
__declspec(section ".data") extern s32 lbl_12_rodata_B10;
__declspec(section ".data") extern const f32 lbl_12_rodata_B1C;
__declspec(section ".data") extern const f32 lbl_12_rodata_B20;
__declspec(section ".data") extern f32 lbl_12_rodata_B24;
__declspec(section ".data") extern const f32 lbl_12_rodata_B28;
__declspec(section ".data") extern f32 lbl_12_rodata_B2C;
__declspec(section ".data") extern f32 lbl_12_rodata_B30;
__declspec(section ".data") extern const f32 lbl_12_rodata_B34;
__declspec(section ".data") extern f32 lbl_12_rodata_B38;
__declspec(section ".data") extern f32 lbl_12_rodata_B3C;
__declspec(section ".data") extern const f32 lbl_12_rodata_B40;
__declspec(section ".data") extern f32 lbl_12_rodata_B44;
__declspec(section ".data") extern const f32 lbl_12_rodata_B48;
__declspec(section ".data") extern f32 lbl_12_rodata_B4C;
__declspec(section ".data") extern f64 lbl_12_rodata_B50;
extern M2C_UNK lbl_80223CE8;
extern M2C_UNK lbl_802A3050;
extern M2C_UNK lbl_802B2900;
extern volatile f32 lbl_80385B08;

extern f32 fn_80026E48();
extern f32 fn_80028700();
extern f32 fn_8015ECBC();
void fn_12_1BD54(u8 *arg0) {
    f32 __m2c_bw1;
    u8 sp_low[16] __attribute__((aligned(16)));
    u8 sp_frame[248] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_low + 0x0))
#define arg_sp14 (*(s32 *)(sp_low + 0x4))
#define arg_sp18 (*(s8 *)(sp_low + 0x8))
#define arg_sp19 (*(s8 *)(sp_low + 0x9))
#define arg_sp1A (*(s8 *)(sp_low + 0xA))
#define arg_sp1B (*(s8 *)(sp_low + 0xB))
#define arg_sp1C (*(M2C_UNK *)(sp_low + 0xC))
#define arg_sp24 (*(u32* *)(sp_frame + 0x4))
#define arg_sp28 (*(s32 *)(sp_frame + 0x8))
#define arg_sp2C (*(u32* *)(sp_frame + 0xC))
#define arg_sp30 (*(s32 *)(sp_frame + 0x10))
#define arg_sp34 (*(u32* *)(sp_frame + 0x14))
#define arg_sp38 (*(s32 *)(sp_frame + 0x18))
#define arg_sp3C (*(u32* *)(sp_frame + 0x1C))
#define arg_sp40 (*(s32 *)(sp_frame + 0x20))
#define arg_sp44 (*(M2C_UNK *)(sp_frame + 0x24))
#define arg_sp50 (*(M2C_UNK *)(sp_frame + 0x30))
#define arg_sp60 (*(f32 *)(sp_frame + 0x40))
#define arg_sp64 (*(f32 *)(sp_frame + 0x44))
#define arg_sp68 (*(f32 *)(sp_frame + 0x48))
#define arg_sp70 (*(s32 *)(sp_frame + 0x50))
#define arg_sp74 (*(s32 *)(sp_frame + 0x54))
#define arg_sp78 (*(s32 *)(sp_frame + 0x58))
#define arg_sp80 (*(M2C_UNK *)(sp_frame + 0x60))
#define arg_sp90 (*(f32 *)(sp_frame + 0x70))
#define arg_sp94 (*(f32 *)(sp_frame + 0x74))
#define arg_sp98 (*(f32 *)(sp_frame + 0x78))
#define arg_spA0 (*(M2C_UNK *)(sp_frame + 0x80))

    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f3_5;
    f32 temp_f3_6;
    f32 temp_f3_7;
    f32 temp_f3_8;
    f32 temp_f3_9;
    u32 *temp_r3_2;
    u32 *temp_r3_3;
    u32 *temp_r4;
    u32 temp_r3_5;
    u32 temp_r3_6;
    u32 temp_r3_8;
    u8 temp_r0;
    u8 var_r4;
    u8 var_r4_2;
    u8 *temp_r3;
    u8 *temp_r3_4;
    u8 *temp_r3_7;
    u8 s241;
    s32 v158;
    s32 *p158;

    fn_801243BC(arg0 + 0xE8);
    fn_80106FBC(&arg_spA0);
    if (!(M2C_FIELD(arg0, u16 *, 0x100) & 0x4000)) {
        fn_8001DA20(0U, (u32) &arg_sp90);
        s241 = M2C_FIELD(arg0, u8 *, 0x241);
        p158 = M2C_FIELD(arg0, s32 **, 0x158);
        v158 = *p158;
        if ((s241 != 6) && (v158 & 1)) {
            M2C_FIELD(arg0, u8 *, 0x241) = 6U;
            M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_12_rodata_B28;
            M2C_FIELD(arg0, f32 *, 0x1DC) = (f32) lbl_12_rodata_B1C;
        }
        temp_r0 = M2C_FIELD(arg0, u8 *, 0x241);
        switch (temp_r0) {
        case 0:
            M2C_FIELD(arg0, f32 *, 0x1E4) = (f32) (M2C_FIELD(arg0, f32 *, 0x1E4) + lbl_80385B08);
            0;
            if (M2C_FIELD(arg0, f32 *, 0x1E4) >= lbl_12_rodata_B20) {
                M2C_FIELD(arg0, f32 *, 0x1E4) = (f32) lbl_12_rodata_B20;
            }
            fn_800FAC34(arg0 + 0x160, arg0 + 0x1B0, arg0 + 0x1C0, arg0 + 0x1D0, M2C_FIELD(arg0, f32 *, 0x1E4));
            if (lbl_12_rodata_B20 == (*(volatile f32 *)((u8 *)arg0 + 0x1E4))) {
                M2C_FIELD(arg0, f32 *, 0x1DC) = (f32) lbl_12_rodata_B2C;
                M2C_FIELD(arg0, u8 *, 0x241) = 1U;
                fn_800D31D8(arg0 + 0x230, 1);
            }
            break;
        case 1:
            M2C_FIELD(arg0, u8 *, 0x241) = 3U;
            /* fallthrough */
        case 3:
            fn_8015E8A8(&arg_sp90, &arg_sp90, arg0 + 0x80);
            fn_8015E904(&arg_sp90, &arg_sp90);
            if (fn_8015ECBC(arg0 + 0x180, &arg_sp90) < lbl_12_rodata_B30) {
                temp_r3 = arg0 + 0x180;
                temp_f3 = M2C_FIELD(arg0, f32 *, 0x180);
                M2C_FIELD(arg0, f32 *, 0x180) = (f32) ((lbl_12_rodata_B28 * lbl_80385B08 * (arg_sp90 - temp_f3)) + temp_f3);
                temp_f3_2 = M2C_FIELD(arg0, f32 *, 0x184);
                M2C_FIELD(arg0, f32 *, 0x184) = (f32) ((lbl_12_rodata_B28 * lbl_80385B08 * (arg_sp94 - temp_f3_2)) + temp_f3_2);
                temp_f3_3 = M2C_FIELD(arg0, f32 *, 0x188);
                M2C_FIELD(arg0, f32 *, 0x188) = (f32) ((lbl_12_rodata_B28 * lbl_80385B08 * (arg_sp98 - temp_f3_3)) + temp_f3_3);
                fn_8015E904(temp_r3, temp_r3);
                fn_8011591C((s32) (arg0 + 0x180), (s32) (arg0 + 0x90));
                M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + 0x8000);
            } else {
                M2C_FIELD(arg0, u8 *, 0x241) = 2U;
                M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_12_rodata_B34;
                M2C_FIELD(arg0, u32 *, 0x224) = fn_800911D4(0xB5U, (u32) (arg0 + 0x80), 0U, 0U, lbl_12_rodata_B20, lbl_12_rodata_B1C);
                var_r4 = 0;
                temp_r3_2 = M2C_FIELD(arg0, u32 **, 0x228);
                if ((temp_r3_2 != NULL) && ((u32) *temp_r3_2 == (u32) M2C_FIELD(arg0, u32 *, 0x22C))) {
                    var_r4 = 1;
                }
                if (!var_r4) {
                    fn_800D335C((u32) &arg_sp44, (u32) (arg0 + 0x228), (u32) arg0, 0x49U, 0U, 0U, 0U, 1U, lbl_12_rodata_B20);
                    arg_sp3C = M2C_FIELD(arg0, u32 **, 0x228);
                    arg_sp40 = M2C_FIELD(arg0, u32 *, 0x22C);
                    fn_800D2D78(&arg_sp3C, (s32) (arg0 + 0x80));
                    temp_r4 = M2C_FIELD(arg0, u32 **, 0x228);
                    arg_sp34 = temp_r4;
                    arg_sp38 = M2C_FIELD(arg0, u32 *, 0x22C);
                    fn_800D2250(&arg_sp34, (s32) temp_r4, lbl_12_rodata_B28);
                    arg_sp14 = lbl_12_rodata_B10;
                    arg_sp2C = M2C_FIELD(arg0, u32 **, 0x228);
                    arg_sp30 = M2C_FIELD(arg0, u32 *, 0x22C);
                    fn_800D1834(&arg_sp2C, &arg_sp14, 0xFF);
                }
            }
            break;
        case 2:
            temp_f2 = M2C_FIELD(arg0, f32 *, 0x11C);
            if (temp_f2 > lbl_12_rodata_B1C) {
                M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (temp_f2 - lbl_80385B08);
                fn_8015EF74(&lbl_12_data_980, (u8 *)&lbl_12_data_980 + 0x10, (u8 *)&lbl_12_data_980 + 0x20, (f32) ((lbl_12_rodata_B34 - M2C_FIELD(arg0, f32 *, 0x11C)) / lbl_12_rodata_B34));
                arg_sp18 = (s8) (lbl_12_rodata_B38 * M2C_FIELD(&lbl_12_data_980, f32 *, 0));
                arg_sp19 = (s8) (lbl_12_rodata_B38 * M2C_FIELD(&lbl_12_data_980, f32 *, 4));
                arg_sp1A = (s8) (lbl_12_rodata_B38 * M2C_FIELD(&lbl_12_data_980, f32 *, 8));
                arg_sp1B = (s8) (lbl_12_rodata_B38 * M2C_FIELD(&lbl_12_data_980, f32 *, 0xC));
                arg_sp10 = (s32) (*(s32 *)(sp_frame - 0x8));
                arg_sp24 = M2C_FIELD(arg0, u32 **, 0x228);
                arg_sp28 = M2C_FIELD(arg0, u32 *, 0x22C);
                fn_800D1834(&arg_sp24, &arg_sp10, 0xFF);
            } else {
                M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_12_rodata_B1C;
                M2C_FIELD(arg0, u8 *, 0x241) = 4U;
                fn_80091020(M2C_FIELD(arg0, u32 *, 0x224), lbl_12_rodata_B1C);
                M2C_FIELD(arg0, u32 *, 0x224) = -1U;
            }
            break;
        case 4:
            temp_r3_3 = M2C_FIELD(arg0, u32 **, 0x228);
            var_r4_2 = 0;
            if ((temp_r3_3 != NULL) && ((u32) *temp_r3_3 == (u32) M2C_FIELD(arg0, u32 *, 0x22C))) {
                var_r4_2 = 1;
            }
            if (var_r4_2 != 0) {
                fn_800D31D8(arg0 + 0x228, 1, lbl_12_rodata_B24);
            }
            fn_8015E8A8(&arg_sp90, &arg_sp90, arg0 + 0x80);
            fn_8015E904(&arg_sp90, &arg_sp90);
            temp_r3_4 = arg0 + 0x180;
            temp_f3_4 = M2C_FIELD(arg0, f32 *, 0x180);
            M2C_FIELD(arg0, f32 *, 0x180) = (f32) ((lbl_12_rodata_B28 * lbl_80385B08 * (arg_sp90 - temp_f3_4)) + temp_f3_4);
            temp_f3_5 = M2C_FIELD(arg0, f32 *, 0x184);
            M2C_FIELD(arg0, f32 *, 0x184) = (f32) ((lbl_12_rodata_B28 * lbl_80385B08 * (arg_sp94 - temp_f3_5)) + temp_f3_5);
            temp_f3_6 = M2C_FIELD(arg0, f32 *, 0x188);
            M2C_FIELD(arg0, f32 *, 0x188) = (f32) ((lbl_12_rodata_B28 * lbl_80385B08 * (arg_sp98 - temp_f3_6)) + temp_f3_6);
            fn_8015E904(temp_r3_4, temp_r3_4);
            fn_8011591C((s32) (arg0 + 0x180), (s32) (arg0 + 0x90));
            M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + 0x8000);
            arg_sp70 = M2C_FIELD(arg0, s32 *, 0x80);
            arg_sp74 = M2C_FIELD(arg0, s32 *, 0x84);
            arg_sp78 = M2C_FIELD(arg0, s32 *, 0x88);
            fn_8001DA20(0U, (u32) &arg_sp90);
            temp_r3_5 = fn_8011497C();
            if (temp_r3_5 != 0) {
                fn_80030E34((u32) &arg_sp80, (u32) &arg_sp70, temp_r3_5, (u32) &arg_sp90, (f32) M2C_FIELD(&lbl_802A3050, s16 *, 0x8E8) / lbl_12_rodata_B3C);
            }
            fn_80115770((u32) &arg_sp80, (u32) &arg_sp80, lbl_12_rodata_B34);
            temp_r3_6 = fn_8001DB04(0);
            if (temp_r3_6 != 0) {
                M2C_FIELD(arg0, f32 *, 0x11C) = fn_80026E48((s32) arg0, (s32) (arg0 + 0x80), (s32) &arg_sp80, 0x39, (s32) temp_r3_6);
            } else {
                M2C_FIELD(arg0, f32 *, 0x11C) = fn_80028700((s32) arg0, (s32) (arg0 + 0x80), (s32) &arg_sp80, 0x39);
            }
            fn_800CF3D0((u32) arg0, 0x39U, 0U, (u32) (arg0 + 0x80), 1U, lbl_12_rodata_B20);
            M2C_FIELD(arg0, u8 *, 0x240) = (u8) (M2C_FIELD(arg0, u8 *, 0x240) - 1);
            M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_12_rodata_B40;
            M2C_FIELD(arg0, u8 *, 0x241) = 5U;
            break;
        case 5:
            temp_f1 = M2C_FIELD(arg0, f32 *, 0x11C);
            if (temp_f1 > lbl_12_rodata_B1C) {
                M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (temp_f1 - lbl_80385B08);
            } else {
                M2C_FIELD(arg0, u8 *, 0x241) = 3U;
            }
            break;
        case 6:
            temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x11C);
            if (temp_f1_2 > lbl_12_rodata_B1C) {
                M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (temp_f1_2 - lbl_80385B08);
                fn_8015E8A8(&arg_sp90, &arg_sp90, arg0 + 0x80);
                fn_8015E904(&arg_sp60, &arg_sp90);
                if (fn_8015ECBC(arg0 + 0x180, &arg_sp60) < lbl_12_rodata_B44) {
                    temp_f3_7 = M2C_FIELD(arg0, f32 *, 0x180);
                    M2C_FIELD(arg0, f32 *, 0x180) = (f32) ((lbl_12_rodata_B48 * lbl_80385B08 * (arg_sp60 - temp_f3_7)) + temp_f3_7);
                    temp_f3_8 = M2C_FIELD(arg0, f32 *, 0x184);
                    M2C_FIELD(arg0, f32 *, 0x184) = (f32) ((lbl_12_rodata_B48 * lbl_80385B08 * (arg_sp64 - temp_f3_8)) + temp_f3_8);
                    temp_f3_9 = M2C_FIELD(arg0, f32 *, 0x188);
                    M2C_FIELD(arg0, f32 *, 0x188) = (f32) ((lbl_12_rodata_B48 * lbl_80385B08 * (arg_sp68 - temp_f3_9)) + temp_f3_9);
                }
                temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x1DC);
                if (temp_f1_3 < lbl_12_rodata_B4C) {
                    M2C_FIELD(arg0, f32 *, 0x1DC) = (f32) (temp_f1_3 + lbl_80385B08);
                }
                fn_8015E8DC(&arg_sp60, arg0 + 0x180, M2C_FIELD(arg0, f32 *, 0x1DC));
                temp_r3_7 = arg0 + 0x160;
                fn_8015E874(temp_r3_7, temp_r3_7, &arg_sp60);
            } else {
                M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) | 0x4000);
            }
            break;
        }
        fn_8015E8A8(&arg_sp50, &arg_spA0, arg0 + 0x170);
        fn_8015E874(arg0 + 0x80, arg0 + 0x160, &arg_sp50);
        if (fn_80124060((s32) arg0, (s32) (arg0 + 0x80), 0x3F, M2C_FIELD(&lbl_80223CE8, f32 *, 0x358)) != 0) {
            M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) | 0x6000);
        }
        if ((u32) *M2C_FIELD(arg0, u32 **, 0x150) != (u32) M2C_FIELD(arg0, u32 *, 0x154)) {
            M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) | 0x6000);
        }
    }
    fn_8008C92C((u32) (arg0 + 0x80), (u32) (arg0 + 0x200), (u32) (arg0 + 0x218), (u32) (arg0 + 0x1F0), 0U, 6U, 0U);
    if (M2C_FIELD(arg0, u16 *, 0x100) & 0x4000) {
        temp_r3_8 = M2C_FIELD(arg0, u32 *, 0x224);
        if ((s32) temp_r3_8 >= 0) {
            fn_80091020(temp_r3_8, lbl_12_rodata_B1C);
            M2C_FIELD(arg0, u32 *, 0x224) = -1U;
        }
        if (M2C_FIELD(arg0, u16 *, 0x100) & 0x2000) {
            fn_8009145C(0x38U, (u32) (arg0 + 0x80), 0U, 0U, lbl_12_rodata_B20, lbl_12_rodata_B1C);
            fn_800D335C((u32) &arg_sp1C, 0U, 0U, 0x221U, (u32) (arg0 + 0x80), 0U, 0U, 1U, lbl_12_rodata_B28);
            M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) & 0xFFFFDFFF);
            return;
        }
        fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    }
}