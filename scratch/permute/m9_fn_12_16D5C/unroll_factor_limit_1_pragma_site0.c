#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK fn_12_E7D4();                 /* extern */
__declspec(section ".data") extern s32 lbl_12_bss_30;
__declspec(section ".data") extern u8 lbl_12_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_12_data_870;
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_988;
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_9A0;
__declspec(section ".data") extern const f32 lbl_12_rodata_A0C;
__declspec(section ".data") extern const f32 lbl_12_rodata_A14;
__declspec(section ".data") extern f32 lbl_12_rodata_A20;
__declspec(section ".data") extern const f32 lbl_12_rodata_A28;
__declspec(section ".data") extern const f32 lbl_12_rodata_A3C;
__declspec(section ".data") extern f32 lbl_12_rodata_A40;
__declspec(section ".data") extern f32 lbl_12_rodata_A44;
__declspec(section ".data") extern f32 lbl_12_rodata_A48;
__declspec(section ".data") extern f32 lbl_12_rodata_A4C;
__declspec(section ".data") extern f32 lbl_12_rodata_A50;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B08;
extern u8 lbl_80385C90;

extern void *memcpy(...);
void fn_12_16D5C(u8 *arg0) {
    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    u8 sp_frame[592] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(s16 *)(sp_frame - 0xC))
#define arg_sp18 (*(u16 *)(sp_frame - 0x8))
#define arg_sp1C (*(u32 *)(sp_frame - 0x4))
#define arg_sp20 (*(s32 *)(sp_frame + 0x0))
#define arg_sp24 (*(s32 *)(sp_frame + 0x4))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(s32 *)(sp_frame + 0x14))
#define arg_sp38 (*(s32 *)(sp_frame + 0x18))
#define arg_sp40 (*(M2C_UNK *)(sp_frame + 0x20))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))
#define arg_sp60 (*(f32 *)(sp_frame + 0x40))
#define arg_sp64 (*(f32 *)(sp_frame + 0x44))
#define arg_sp68 (*(f32 *)(sp_frame + 0x48))
#define arg_sp70 (*(f32 *)(sp_frame + 0x50))
#define arg_sp74 (*(f32 *)(sp_frame + 0x54))
#define arg_sp78 (*(f32 *)(sp_frame + 0x58))
#define arg_sp80 (*(M2C_UNK *)(sp_frame + 0x60))
#define arg_sp90 (*(f32 *)(sp_frame + 0x70))
#define arg_sp94 (*(f32 *)(sp_frame + 0x74))
#define arg_sp98 (*(f32 *)(sp_frame + 0x78))
#define arg_spA0 (*(f32 *)(sp_frame + 0x80))
#define arg_spA4 (*(f32 *)(sp_frame + 0x84))
#define arg_spA8 (*(f32 *)(sp_frame + 0x88))
#define arg_spB0 (*(M2C_UNK *)(sp_frame + 0x90))
#define arg_spC0 (*(s32 *)(sp_frame + 0xA0))
#define arg_spC4 (*(s32 *)(sp_frame + 0xA4))
#define arg_spC8 (*(s32 *)(sp_frame + 0xA8))
#define arg_spD0 (*(f32 *)(sp_frame + 0xB0))
#define arg_spD4 (*(f32 *)(sp_frame + 0xB4))
#define arg_spD8 (*(f32 *)(sp_frame + 0xB8))
#define arg_spE0 (*(s32 *)(sp_frame + 0xC0))
#define arg_spE4 (*(s32 *)(sp_frame + 0xC4))
#define arg_spE8 (*(s32 *)(sp_frame + 0xC8))
#define arg_spEC (*(s32 *)(sp_frame + 0xCC))
#define arg_spF0 (*(s32 *)(sp_frame + 0xD0))
#define arg_spF4 (*(s32 *)(sp_frame + 0xD4))
#define arg_sp100 (*(M2C_UNK *)(sp_frame + 0xE0))
#define arg_sp10C (*(u16 *)(sp_frame + 0xEC))
#define arg_sp110 (*(f32 *)(sp_frame + 0xF0))
#define arg_sp114 (*(f32 *)(sp_frame + 0xF4))
#define arg_sp118 (*(f32 *)(sp_frame + 0xF8))
#define arg_sp120 (*(s32 *)(sp_frame + 0x100))
#define arg_sp124 (*(s32 *)(sp_frame + 0x104))
#define arg_sp128 (*(s32 *)(sp_frame + 0x108))
#define arg_sp12C (*(u16 *)(sp_frame + 0x10C))
#define arg_sp140 (*(M2C_UNK *)(sp_frame + 0x120))
#define arg_sp160 (*(f32 *)(sp_frame + 0x140))
#define arg_sp164 (*(f32 *)(sp_frame + 0x144))
#define arg_sp168 (*(f32 *)(sp_frame + 0x148))
#define arg_sp180 (*(M2C_UNK *)(sp_frame + 0x160))
#define arg_sp1AC (*(M2C_UNK *)(sp_frame + 0x18C))
#define arg_sp1B0 (*(M2C_UNK *)(sp_frame + 0x190))
#define arg_sp210 (*(f32 *)(sp_frame + 0x1F0))
#define arg_sp214 (*(f32 *)(sp_frame + 0x1F4))
#define arg_sp218 (*(f32 *)(sp_frame + 0x1F8))
#define arg_sp27C (*(s32 *)(sp_frame + 0x25C))
#define arg_sp280 (*(f32 *)(sp_frame + 0x260))

    M2C_UNK *var_r31;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f3_5;
    f32 temp_f3_6;
    s16 var_r3;
    s32 var_r28;
    u16 temp_r3_5;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r3_4;
    u32 temp_r5_2;
    u8 temp_r4;
    u8 temp_r5;
    u8 var_r0;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *var_r30;

    temp_r5 = M2C_FIELD(arg0, u8 *, 0x297);
    arg_sp10 = (s32) temp_r5;
    var_r30 = (unsigned char *) (M2C_FIELD(arg0, s32 *, 0x29C) + (temp_r5 * 0x44));
    fn_801243BC(arg0 + 0xE8);
    if ((u8) M2C_FIELD(arg0, u8 *, 0x294) == 2) {
        fn_80106FBC(&arg_sp210);
    }
    if ((s32) M2C_FIELD(arg0, u8 *, 0xFE) == 1) {
        fn_8001DA20(0U, (u32) &arg_spB0);
        fn_80106CA8(arg0 + 0x220);
        fn_8015E8A8(&arg_spA0, &arg_spB0, arg0 + 0x80);
        fn_8015ECE4();
        fn_8015E904(&arg_spA0, &arg_spA0);
        temp_r3 = arg0 + 0x1F0;
        temp_f3 = M2C_FIELD(arg0, f32 *, 0x1F0);
        M2C_FIELD(arg0, f32 *, 0x1F0) = (f32) ((lbl_12_rodata_A3C * lbl_80385B08 * (arg_spA0 - temp_f3)) + temp_f3);
        temp_f3_2 = M2C_FIELD(arg0, f32 *, 0x1F4);
        M2C_FIELD(arg0, f32 *, 0x1F4) = (f32) ((lbl_12_rodata_A3C * lbl_80385B08 * (arg_spA4 - temp_f3_2)) + temp_f3_2);
        temp_f3_3 = M2C_FIELD(arg0, f32 *, 0x1F8);
        M2C_FIELD(arg0, f32 *, 0x1F8) = (f32) ((lbl_12_rodata_A3C * lbl_80385B08 * (arg_spA8 - temp_f3_3)) + temp_f3_3);
        fn_8015E904(temp_r3, temp_r3);
        fn_80123F20((s32) &arg_spC0, (s32) (arg0 + 0x1F0));
        arg_sp14 = (s16) arg_spC0;
        arg_sp14 = (s16) arg_spC4;
        arg_sp18 = (s16) arg_spC8;
        fn_80012D7C(&arg_sp180, &arg_sp14);
        fn_8015E8A8(&arg_sp90, arg0 + 0x80, &arg_spB0);
        fn_8015E904(&arg_sp90, &arg_sp90);
        temp_f3_4 = M2C_FIELD(arg0, f32 *, 0x200);
        M2C_FIELD(arg0, f32 *, 0x200) = (f32) ((lbl_12_rodata_A3C * lbl_80385B08 * (arg_sp90 - temp_f3_4)) + temp_f3_4);
        temp_f3_5 = M2C_FIELD(arg0, f32 *, 0x204);
        M2C_FIELD(arg0, f32 *, 0x204) = (f32) ((lbl_12_rodata_A3C * lbl_80385B08 * (arg_sp94 - temp_f3_5)) + temp_f3_5);
        temp_f3_6 = M2C_FIELD(arg0, f32 *, 0x208);
        M2C_FIELD(arg0, f32 *, 0x208) = (f32) ((lbl_12_rodata_A3C * lbl_80385B08 * (arg_sp98 - temp_f3_6)) + temp_f3_6);
        temp_r0 = M2C_FIELD(arg0, u32 *, 0x2A4);
        switch (temp_r0) {
        case 0:
            M2C_FIELD(arg0, f32 *, 0x2A8) = (f32) lbl_12_rodata_A0C;
            M2C_FIELD(arg0, s32 *, 0x2B4) = 0;
            fn_80094AB0(M2C_FIELD(arg0, s32 *, 0x150), 6, (s32) &lbl_12_rodata_A3C);
            M2C_FIELD(arg0, u32 *, 0x2A4) = 3U;
            /* fallthrough */
        case 3:
        case 8:
            if (fn_800F9FC0((u32) M2C_FIELD(arg0, u8 *, 0x295), (u32) &arg_sp10, (u32) (arg0 + 0x298), 2U, 1U, M2C_FIELD(arg0, f32 *, 0x2A0)) != 0) {
                fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
                return;
            }
            M2C_FIELD(arg0, u8 *, 0x297) = (u8) arg_sp10;
            temp_r4 = M2C_FIELD(arg0, u8 *, 0x297);
            temp_r5_2 = M2C_FIELD(arg0, u32 *, 0x2A4);
            var_r30 = (unsigned char *) (M2C_FIELD(arg0, s32 *, 0x29C) + (temp_r4 * 0x44));
            if (temp_r5_2 == 3) {
                if (temp_r4 == 6) {
                    M2C_FIELD(arg0, f32 *, 0x2A0) = (f32) lbl_12_rodata_A20;
                    M2C_FIELD(arg0, u32 *, 0x2A4) = 1U;
                    M2C_FIELD(arg0, f32 *, 0x24C) = (f32) *((u8 *)&lbl_12_data_870 + 8 + (lbl_80385C90 * 4));
                    M2C_FIELD(arg0, f32 *, 0x250) = (f32) *((u8 *)&lbl_12_data_870 + 0x18 + (lbl_80385C90 * 4));
                    fn_80094A80(M2C_FIELD(arg0, s32 *, 0x150));
                } else if ((temp_r4 == 5) && (M2C_FIELD(arg0, f32 *, 0x298) >= lbl_12_rodata_A44)) {
                    M2C_FIELD(arg0, f32 *, 0x2A0) = fn_8003C180(0, (s32) &lbl_12_rodata_A0C, (s32) &lbl_12_rodata_A20);
                }
            } else if (temp_r5_2 == 8) {
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x1D) {
                    if (((f32) arg_sp27C + arg_sp280) >= lbl_12_rodata_A4C) {
                        M2C_FIELD(arg0, u32 *, 0x2A4) = 9U;
                    }
                    fn_80094A80(M2C_FIELD(arg0, s32 *, 0x150));
                    M2C_FIELD(arg0, f32 *, 0x1D0) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
                    M2C_FIELD(arg0, f32 *, 0x1D4) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
                    M2C_FIELD(arg0, f32 *, 0x1D8) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
                    M2C_FIELD(arg0, f32 *, 0x2A8) = (f32) lbl_12_rodata_A28;
                }
                if ((u8) M2C_FIELD(arg0, u8 *, 0x297) == 0) {
                    M2C_FIELD(arg0, u32 *, 0x2A4) = 0U;
                    M2C_FIELD(arg0, f32 *, 0x2A8) = (f32) lbl_12_rodata_A0C;
                }
            }
        default:
block_77:
            fn_80124060((s32) arg0, (s32) (arg0 + 0x80), 0x40);
            fn_800FA944(&arg_spD0, var_r30, var_r30 + 0xC, var_r30 + 0x18, var_r30 + 0x24);
            temp_r0_2 = M2C_FIELD(arg0, u32 *, 0x2A4);
            if ((s32) temp_r0_2 != 8) {
                if ((s32) temp_r0_2 < 8) {
                    if ((s32) temp_r0_2 != 3) {
                        goto block_82;
                    }
                    goto block_81;
                }
block_82:
                fn_80123F20((s32) (arg0 + 0x1A0), (s32) (arg0 + 0x200));
                temp_r3_2 = arg0 + 0x90;
                fn_8003B5A8((u32) temp_r3_2, (u32) temp_r3_2, (u32) (arg0 + 0x1A0), 1U, lbl_12_rodata_A40);
            } else {
block_81:
                fn_800FA9E0((u32) (arg0 + 0x1A0), M2C_FIELD(arg0, f32 *, 0x298));
                M2C_FIELD(arg0, s32 *, 0x1A8) = 0;
                fn_8015D1C4();
                arg_sp1C = M2C_FIELD(arg0, u32 *, 0x1A0);
                arg_sp20 = M2C_FIELD(arg0, u32 *, 0x1A4);
                arg_sp24 = M2C_FIELD(arg0, s32 *, 0x1A8);
                fn_800FB880(&arg_sp1C);
                fn_8015D974();
                fn_8015D25C(&arg_sp140);
                M2C_FIELD(arg0, u32 *, 0x1A0) = fn_8015F33C();
                M2C_FIELD(arg0, u32 *, 0x1A4) = fn_8015F1BC(arg_sp160, arg_sp168);
                M2C_FIELD(arg0, s32 *, 0x1A8) = 0;
                M2C_FIELD(arg0, u32 *, 0x90) = (u32) M2C_FIELD(arg0, u32 *, 0x1A0);
                M2C_FIELD(arg0, u32 *, 0x94) = (u32) M2C_FIELD(arg0, u32 *, 0x1A4);
                M2C_FIELD(arg0, s32 *, 0x98) = (s32) M2C_FIELD(arg0, s32 *, 0x1A8);
            }
            arg_sp50 = arg_spD0;
            arg_sp54 = arg_spD4;
            arg_sp58 = arg_spD8;
            fn_800131C4(&arg_sp50, &arg_sp50, arg0 + 0x120);
            arg_spD0 = arg_sp50;
            arg_spD4 = arg_sp54;
            arg_spD8 = arg_sp58;
            fn_8015E874(arg0 + 0x80, arg0 + 0x1C0, &arg_spD0);
            M2C_FIELD(arg0, s32 *, 0x2CC) = (s32) (M2C_FIELD(arg0, s32 *, 0x2CC) + (lbl_80385AFC * 5));
            if ((s32) M2C_FIELD(arg0, s32 *, 0x2CC) >= 0x10000) {
                M2C_FIELD(arg0, f32 *, 0x2D0) = fn_8003C92C((s32) &lbl_12_rodata_A48, (s32) &lbl_12_rodata_A28);
                M2C_FIELD(arg0, s32 *, 0x2CC) = (s32) (M2C_FIELD(arg0, s32 *, 0x2CC) + 0xFFFF0000);
            }
            M2C_FIELD(arg0, f32 *, 0x2C4) = (f32) (M2C_FIELD(arg0, f32 *, 0x2D0) * fn_8015F068(M2C_FIELD(arg0, s32 *, 0x2CC)));
            M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + M2C_FIELD(arg0, f32 *, 0x2C0));
            M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + M2C_FIELD(arg0, f32 *, 0x2C4));
            M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + M2C_FIELD(arg0, f32 *, 0x2C8));
            if ((u8) M2C_FIELD(arg0, u8 *, 0x294) == 2) {
                fn_80106FBC(&arg_sp210);
                if ((u32) M2C_FIELD(arg0, u32 *, 0x2A4) != 9) {
                    fn_8015E8A8(&arg_sp40, &arg_sp210, arg0 + 0x210);
                    temp_r3_3 = arg0 + 0x80;
                    fn_8015E874(temp_r3_3, temp_r3_3, &arg_sp40);
                } else {
                    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x1D0);
                    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x1D4);
                    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x1D8);
                }
            }
            goto block_91;
        case 1:
            M2C_FIELD(arg0, f32 *, 0x2A8) = (f32) (M2C_FIELD(arg0, f32 *, 0x2A8) + lbl_80385B08);
            temp_f1 = M2C_FIELD(arg0, f32 *, 0x2A8);
            temp_f0 = M2C_FIELD(arg0, f32 *, 0x254);
            if ((temp_f1 >= temp_f0) || ((s16) M2C_FIELD(arg0, s16 *, 0xDE) <= 0xDAC)) {
                if (temp_f1 >= temp_f0) {
                    var_r0 = 1;
                } else {
                    var_r0 = 0;
                }
                M2C_FIELD(arg0, u8 *, 0x34C) = var_r0;
                M2C_FIELD(arg0, u32 *, 0x2A4) = 4U;
                fn_80094A80(M2C_FIELD(arg0, s32 *, 0x150));
                M2C_FIELD(arg0, f32 *, 0x2A8) = (f32) lbl_12_rodata_A0C;
            } else {
                M2C_FIELD(arg0, f32 *, 0x2AC) = (f32) (M2C_FIELD(arg0, f32 *, 0x2AC) + lbl_80385B08);
                if (M2C_FIELD(arg0, f32 *, 0x2AC) >= M2C_FIELD(arg0, f32 *, 0x24C)) {
                    M2C_FIELD(arg0, u32 *, 0x2A4) = 2U;
                    M2C_FIELD(arg0, f32 *, 0x2AC) = (f32) lbl_12_rodata_A0C;
                } else {
                    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x1D) {
                        if (((f32) arg_sp27C + arg_sp280) >= lbl_12_rodata_A4C) {
                            M2C_FIELD(arg0, u32 *, 0x2A4) = 9U;
                        }
                        fn_80094A80(M2C_FIELD(arg0, s32 *, 0x150));
                        M2C_FIELD(arg0, f32 *, 0x1D0) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
                        M2C_FIELD(arg0, f32 *, 0x1D4) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
                        M2C_FIELD(arg0, f32 *, 0x1D8) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
                        M2C_FIELD(arg0, f32 *, 0x2A8) = (f32) lbl_12_rodata_A28;
                    }
                    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x11C);
                    if (temp_f1_2 > lbl_12_rodata_A0C) {
                        M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (temp_f1_2 - lbl_80385B08);
                    }
                    if (fn_8015ECBC(arg0 + 0x1F0, &arg_spA0) > lbl_12_rodata_A44) {
                        arg_spE0 = M2C_FIELD(&lbl_12_rodata_988, s32 *, 0);
                        arg_spE4 = M2C_FIELD(&lbl_12_rodata_988, s32 *, 4);
                        arg_spE8 = M2C_FIELD(&lbl_12_rodata_988, s32 *, 8);
                        arg_spEC = M2C_FIELD(&lbl_12_rodata_988, s32 *, 0xC);
                        arg_spF0 = M2C_FIELD(&lbl_12_rodata_988, s32 *, 0x10);
                        arg_spF4 = M2C_FIELD(&lbl_12_rodata_988, s32 *, 0x14);
                        if (M2C_FIELD(arg0, f32 *, 0x11C) <= lbl_12_rodata_A0C) {
                            if ((s8) lbl_12_bss_34 == 0) {
                                lbl_12_bss_34 = 1;
                                lbl_12_bss_30 = 0;
                            }
                            if ((s32) lbl_12_bss_30 != 0) {
                                fn_8015D214((s32) (arg0 + 0x40));
                                fn_8015EA1C(&arg_sp80, &arg_spE0, ((s32)0), ((s32)0), ((s32)0));
                                fn_80115770((u32) &arg_spA0, (u32) (arg0 + 0x1F0), lbl_12_rodata_A14);
                                __m2c_bw1 = (fn_800284DC((u32) arg0, (u32) &arg_sp80, (u32) &arg_spA0, 0x32U));
                                M2C_FIELD(arg0, f32 *, 0x11C) = (*( f32 *)(void *)&__m2c_bw1);
                                fn_800CF3D0((u32) arg0, 0x32U, (u32) (arg0 + 0x40), (u32) &arg_spE0, 1U, lbl_12_rodata_A14);
                                M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_12_rodata_A50;
                            } else {
                                fn_8015D214((s32) (arg0 + 0x40));
                                fn_8015EA1C(&arg_sp80, &arg_spEC, ((s32)0), ((s32)0), ((s32)0));
                                fn_80115770((u32) &arg_spA0, (u32) (arg0 + 0x1F0), lbl_12_rodata_A14);
                                __m2c_bw2 = (fn_800284DC((u32) arg0, (u32) &arg_sp80, (u32) &arg_spA0, 0x32U));
                                M2C_FIELD(arg0, f32 *, 0x11C) = (*( f32 *)(void *)&__m2c_bw2);
                                fn_800CF3D0((u32) arg0, 0x32U, (u32) (arg0 + 0x40), (u32) &arg_spEC, 1U, lbl_12_rodata_A14);
                                M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_12_rodata_A50;
                            }
                            temp_r0_3 = lbl_12_bss_30 + 1;
                            temp_r3_4 = temp_r0_3 >> 0x1FU;
                            lbl_12_bss_30 = ((temp_r0_3 & 1) ^ temp_r3_4) - temp_r3_4;
                        }
                    }
                }
            }
            goto block_77;
        case 2:
            M2C_FIELD(arg0, f32 *, 0x2A8) = (f32) (M2C_FIELD(arg0, f32 *, 0x2A8) + lbl_80385B08);
            M2C_FIELD(arg0, f32 *, 0x2AC) = (f32) (M2C_FIELD(arg0, f32 *, 0x2AC) + lbl_80385B08);
            if (M2C_FIELD(arg0, f32 *, 0x2AC) >= M2C_FIELD(arg0, f32 *, 0x250)) {
                M2C_FIELD(arg0, u32 *, 0x2A4) = 1U;
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x1D) {
                    if (((f32) arg_sp27C + arg_sp280) >= lbl_12_rodata_A4C) {
                        M2C_FIELD(arg0, u32 *, 0x2A4) = 9U;
                    }
                    fn_80094A80(M2C_FIELD(arg0, s32 *, 0x150));
                    M2C_FIELD(arg0, f32 *, 0x1D0) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
                    M2C_FIELD(arg0, f32 *, 0x1D4) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
                    M2C_FIELD(arg0, f32 *, 0x1D8) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
                    M2C_FIELD(arg0, f32 *, 0x2A8) = (f32) lbl_12_rodata_A28;
                }
                M2C_FIELD(arg0, f32 *, 0x2AC) = (f32) lbl_12_rodata_A0C;
                M2C_FIELD(arg0, s32 *, 0x2B4) = 0;
            }
            goto block_77;
        case 4:
            M2C_FIELD(arg0, s32 *, 0x2B4) = (s32) (M2C_FIELD(arg0, s32 *, 0x2B4) + 1);
            if ((s32) M2C_FIELD(arg0, s32 *, 0x2B4) >= 0x7F) {
                M2C_FIELD(arg0, u32 *, 0x2A4) = 5U;
                fn_80094A80(M2C_FIELD(arg0, s32 *, 0x150));
                M2C_FIELD(arg0, s32 *, 0x2B4) = 0;
            }
            goto block_77;
        case 5:
            M2C_FIELD(arg0, s32 *, 0x2B4) = (s32) (M2C_FIELD(arg0, s32 *, 0x2B4) + 1);
            if ((s32) M2C_FIELD(arg0, s32 *, 0x2B4) >= 0x87) {
                M2C_FIELD(arg0, u32 *, 0x2A4) = 6U;
                M2C_FIELD(arg0, f32 *, 0x250) = (f32) *((u8 *)&lbl_12_data_870 + 0x28 + (lbl_80385C90 * 4));
                fn_80094A80(M2C_FIELD(arg0, s32 *, 0x150));
                M2C_FIELD(arg0, s32 *, 0x2B4) = 0;
            }
            goto block_77;
        case 6:
            M2C_FIELD(arg0, f32 *, 0x2A8) = (f32) (M2C_FIELD(arg0, f32 *, 0x2A8) + lbl_80385B08);
            M2C_FIELD(arg0, s32 *, 0x2B4) = (s32) (M2C_FIELD(arg0, s32 *, 0x2B4) + 1);
            if ((M2C_FIELD(arg0, f32 *, 0x2A8) >= M2C_FIELD(arg0, f32 *, 0x254)) && ((s32) M2C_FIELD(arg0, s32 *, 0x2B4) >= 0x4C)) {
                M2C_FIELD(arg0, u32 *, 0x2A4) = 8U;
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x1D) {
                    if (((f32) arg_sp27C + arg_sp280) >= lbl_12_rodata_A4C) {
                        M2C_FIELD(arg0, u32 *, 0x2A4) = 9U;
                    }
                    fn_80094A80(M2C_FIELD(arg0, s32 *, 0x150));
                    M2C_FIELD(arg0, f32 *, 0x1D0) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
                    M2C_FIELD(arg0, f32 *, 0x1D4) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
                    M2C_FIELD(arg0, f32 *, 0x1D8) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
                    M2C_FIELD(arg0, f32 *, 0x2A8) = (f32) lbl_12_rodata_A28;
                }
                fn_80094A80(M2C_FIELD(arg0, s32 *, 0x150));
                M2C_FIELD(arg0, s32 *, 0x2B4) = 0;
            } else {
                if ((s32) M2C_FIELD(arg0, s32 *, 0x2B4) == 0x24) {
                    M2C_STRUCT_COPY((s32) &arg_sp1AC + 4, (s32) (&lbl_12_rodata_9A0 - 4) + 4, 0x60);
                    var_r28 = 0;
                    var_r31 = &arg_sp1B0;
                    do {
                        arg_sp70 = M2C_FIELD(var_r31, f32 *, 0);
                        arg_sp74 = M2C_FIELD(var_r31, f32 *, 4);
                        arg_sp78 = M2C_FIELD(var_r31, f32 *, 8);
                        fn_800131C4(&arg_sp70, &arg_sp70, &arg_sp180);
                        arg_sp60 = arg_sp70;
                        arg_sp64 = arg_sp74;
                        arg_sp68 = arg_sp78;
                        fn_8015D214((s32) (arg0 + 0x160));
                        fn_8015EAE8(&arg_sp60, &arg_sp60);
                        fn_8015E904(&arg_sp60, &arg_sp60);
                        fn_80125C0C((u32) arg0, (u32) (arg0 + 0x80), (u32) &arg_sp60, 0x35U);
                        var_r28 += 1;
                        var_r31 += 0xC;
                    } while (var_r28 < 8);
                }
                if ((s32) M2C_FIELD(arg0, s32 *, 0x2B4) >= 0x4C) {
                    fn_80094A80(M2C_FIELD(arg0, s32 *, 0x150));
                    M2C_FIELD(arg0, u32 *, 0x2A4) = 7U;
                    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x1D) {
                        if (((f32) arg_sp27C + arg_sp280) >= lbl_12_rodata_A4C) {
                            M2C_FIELD(arg0, u32 *, 0x2A4) = 9U;
                        }
                        fn_80094A80(M2C_FIELD(arg0, s32 *, 0x150));
                        M2C_FIELD(arg0, f32 *, 0x1D0) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
                        M2C_FIELD(arg0, f32 *, 0x1D4) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
                        M2C_FIELD(arg0, f32 *, 0x1D8) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
                        M2C_FIELD(arg0, f32 *, 0x2A8) = (f32) lbl_12_rodata_A28;
                    }
                    M2C_FIELD(arg0, f32 *, 0x2AC) = (f32) lbl_12_rodata_A0C;
                    M2C_FIELD(arg0, s32 *, 0x2B4) = 0;
                }
            }
            goto block_77;
        case 7:
            M2C_FIELD(arg0, f32 *, 0x2A8) = (f32) (M2C_FIELD(arg0, f32 *, 0x2A8) + lbl_80385B08);
            M2C_FIELD(arg0, f32 *, 0x2AC) = (f32) (M2C_FIELD(arg0, f32 *, 0x2AC) + lbl_80385B08);
            if (M2C_FIELD(arg0, f32 *, 0x2AC) >= M2C_FIELD(arg0, f32 *, 0x250)) {
                fn_80094A80(M2C_FIELD(arg0, s32 *, 0x150));
                M2C_FIELD(arg0, u32 *, 0x2A4) = 6U;
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x1D) {
                    if (((f32) arg_sp27C + arg_sp280) >= lbl_12_rodata_A4C) {
                        M2C_FIELD(arg0, u32 *, 0x2A4) = 9U;
                    }
                    fn_80094A80(M2C_FIELD(arg0, s32 *, 0x150));
                    M2C_FIELD(arg0, f32 *, 0x1D0) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
                    M2C_FIELD(arg0, f32 *, 0x1D4) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
                    M2C_FIELD(arg0, f32 *, 0x1D8) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
                    M2C_FIELD(arg0, f32 *, 0x2A8) = (f32) lbl_12_rodata_A28;
                }
                M2C_FIELD(arg0, f32 *, 0x2AC) = (f32) lbl_12_rodata_A0C;
                M2C_FIELD(arg0, s32 *, 0x2B4) = 0;
            }
            goto block_77;
        case 9:
            M2C_FIELD(arg0, f32 *, 0x2A8) = (f32) (M2C_FIELD(arg0, f32 *, 0x2A8) - lbl_80385B08);
            if (M2C_FIELD(arg0, f32 *, 0x2A8) < lbl_12_rodata_A0C) {
                fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
                return;
            }
            goto block_77;
        }
    } else {
        if ((u8) M2C_FIELD(arg0, u8 *, 0x294) == 2) {
            M2C_FIELD(arg0, f32 *, 0x210) = arg_sp210;
            M2C_FIELD(arg0, f32 *, 0x214) = arg_sp214;
            M2C_FIELD(arg0, f32 *, 0x218) = arg_sp218;
        }
block_91:
        __m2c_bw3 = (fn_80094624(M2C_FIELD(arg0, s32 *, 0x150)));
        fn_8008C92C((u32) (arg0 + 0x80), (u32) (arg0 + 0x270), (u32) (arg0 + 0x288), (u32) (arg0 + 0x260), 0U, 6U, 0U, (*( f32 *)(void *)&__m2c_bw3));
        temp_r3_5 = M2C_FIELD(arg0, u16 *, 0x100);
        if (temp_r3_5 & 0x4000) {
            if (temp_r3_5 & 0x2000) {
                arg_sp30 = M2C_FIELD(arg0, f32 *, 0x80);
                arg_sp34 = M2C_FIELD(arg0, f32 *, 0x84);
                arg_sp38 = M2C_FIELD(arg0, f32 *, 0x88);
                fn_80112F24(M2C_FIELD(arg0, u32 *, 0x10), (u32) &arg_sp30, 6U, 0U);
                fn_8009145C(0x39U, (u32) (arg0 + 0x80), 0U, 0U, lbl_12_rodata_A14, lbl_12_rodata_A0C);
                fn_80121C0C((u32) (arg0 + 0x80), (u32) (arg0 + 0x220), 0U);
                M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) & 0xFFFFDFFF);
                if ((s8) M2C_FIELD(arg0, u8 *, 0x34C) == 0) {
                    var_r3 = 2;
                    arg_sp110 = lbl_12_rodata_A0C;
                    arg_sp114 = lbl_12_rodata_A0C;
                    arg_sp118 = lbl_12_rodata_A0C;
                    arg_sp120 = 0;
                    arg_sp124 = 0;
                    arg_sp128 = 0;
                    arg_sp12C = (s16) arg_sp27C;
                    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x1D) {
                        var_r3 = 4;
                    }
                    arg_sp10C = var_r3;
                    fn_12_E7D4(M2C_FIELD(arg0, u32 *, 0x10), &arg_sp100);
                }
            } else {
                fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
            }
        }
    }
}
