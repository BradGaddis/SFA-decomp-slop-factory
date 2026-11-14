#include "types.h"

extern M2C_UNK fn_9_17EC();                          /* extern */
extern M2C_UNK lbl_802A2D0C;
extern f32 lbl_80385B00;
__declspec(section ".data") extern M2C_UNK lbl_9_bss_0;
__declspec(section ".data") extern M2C_UNK lbl_9_data_10;
__declspec(section ".data") extern f32 lbl_9_rodata_104;
__declspec(section ".data") extern f32 lbl_9_rodata_108;
__declspec(section ".data") extern f32 lbl_9_rodata_10C;
__declspec(section ".data") extern f32 lbl_9_rodata_110;
__declspec(section ".data") extern f32 lbl_9_rodata_114;
__declspec(section ".data") extern f32 lbl_9_rodata_118;
__declspec(section ".data") extern f32 lbl_9_rodata_11C;
__declspec(section ".data") extern f32 lbl_9_rodata_120;
__declspec(section ".data") extern f32 lbl_9_rodata_130;
__declspec(section ".data") extern f32 lbl_9_rodata_134;
__declspec(section ".data") extern f32 lbl_9_rodata_138;
__declspec(section ".data") extern f32 lbl_9_rodata_13C;
__declspec(section ".data") extern f32 lbl_9_rodata_140;
__declspec(section ".data") extern f32 lbl_9_rodata_144;
__declspec(section ".data") extern f32 lbl_9_rodata_148;
__declspec(section ".data") extern f32 lbl_9_rodata_14C;
__declspec(section ".data") extern f32 lbl_9_rodata_150;
__declspec(section ".data") extern f32 lbl_9_rodata_154;
__declspec(section ".data") extern f32 lbl_9_rodata_158;
__declspec(section ".data") extern f32 lbl_9_rodata_15C;
__declspec(section ".data") extern f32 lbl_9_rodata_160;
__declspec(section ".data") extern M2C_UNK lbl_9_rodata_164;
__declspec(section ".data") extern f32 lbl_9_rodata_CC;
__declspec(section ".data") extern f32 lbl_9_rodata_D0;
__declspec(section ".data") extern f32 lbl_9_rodata_E0;
__declspec(section ".data") extern f32 lbl_9_rodata_E4;
__declspec(section ".data") extern f32 lbl_9_rodata_E8;
__declspec(section ".data") extern f32 lbl_9_rodata_F0;
__declspec(section ".data") extern f32 lbl_9_rodata_F4;
__declspec(section ".data") extern f32 lbl_9_rodata_F8;

void fn_9_F18(u8 *arg0) {
    u8 sp_frame[32] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp2C (*(f32 *)(sp_frame + 0xC))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(s32 *)(sp_frame + 0x18))
#define arg_sp3C (*(s32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp4C (*(f32 *)(sp_frame + 0x2C))
#define arg_sp50 (*(s32 *)(sp_frame + 0x30))
#define arg_sp54 (*(s32 *)(sp_frame + 0x34))

    f32 temp_f1;
    f32 temp_f1_2;
    s32 var_r3;
    s32 var_r3_2;
    u32 temp_r29_2;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r4;
    u32 temp_r4_2;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret_5;
    u8 *temp_r29;
    u8 *temp_ret_6;

    if ((s32) M2C_FIELD(arg0, s32 *, 0x148) == 0) {
        if ((s32) M2C_FIELD(arg0, s32 *, 0x118) < 0) {
            return;
        }
        fn_801966B8(0x10, 0x36);
        fn_801966C4(0x10020000);
        fn_801966FC();
        fn_80180218(0x18E3U, lbl_9_rodata_108, lbl_9_rodata_104, lbl_9_rodata_F0);
        fn_8017703C(lbl_9_rodata_10C, lbl_9_rodata_110, lbl_9_rodata_114, lbl_9_rodata_118, lbl_9_rodata_CC, lbl_9_rodata_D0);
        fn_8015CD34();
        fn_8015D1C4();
        fn_8015D840((s32) ((u8 *)&lbl_9_bss_0 + 0x280));
        temp_r29 = (u8 *)&lbl_9_bss_0 + 0x2B0;
        temp_ret = fn_8015D484(M2C_FIELD(temp_r29, u32 *, 4));
        fn_8015D2A4(M2C_FIELD(&lbl_9_bss_0, u32 *, 0x2B0), (u32) (u64) temp_ret, (*( f32 *)(void *)&(temp_ret)));
        fn_8015E974((u8 *)&lbl_9_bss_0 + 0x290, arg0 + 0x170);
        fn_8015D1C4();
        temp_ret_2 = fn_8015D484(M2C_FIELD(temp_r29, u32 *, 4));
        fn_8015D2A4(M2C_FIELD(&lbl_9_bss_0, u32 *, 0x2B0), (u32) (u64) temp_ret_2, (*( f32 *)(void *)&(temp_ret_2)));
        fn_8015E974((u8 *)&lbl_9_bss_0 + 0x2A0, arg0 + 0x180);
        fn_8015CD98();
        fn_8015D1C4();
        fn_801800C4((u32) ((u8 *)&lbl_9_bss_0 + 0x280), (u32) ((u8 *)&lbl_9_bss_0 + 0x290), (u32) ((u8 *)&lbl_9_bss_0 + 0x2A0));
        if (((s32) M2C_FIELD(arg0, s32 *, 0xFC) != 0) && (((s32) M2C_FIELD(&lbl_9_bss_0, s32 *, 0x274) == 2) || ((s32) M2C_FIELD(&lbl_9_bss_0, s32 *, 0x274) == 5))) {
            fn_801775E4();
            if ((s32) M2C_FIELD(&lbl_9_bss_0, s32 *, 0x274) == 1) {
                arg_sp10 = lbl_9_rodata_130;
                arg_sp14 = lbl_9_rodata_134;
                arg_sp18 = lbl_9_rodata_138;
            } else {
                arg_sp10 = lbl_9_rodata_13C;
                arg_sp14 = lbl_9_rodata_140;
                arg_sp18 = lbl_9_rodata_138;
            }
            arg_sp24 = lbl_9_rodata_CC;
            arg_sp20 = lbl_9_rodata_CC;
            arg_sp28 = lbl_9_rodata_144;
            arg_sp2C = lbl_9_rodata_144;
            arg_sp38 = 0;
            arg_sp3C = 0;
            arg_sp34 = lbl_9_rodata_D0;
            arg_sp30 = lbl_9_rodata_D0;
            arg_sp40 = lbl_9_rodata_D0;
            arg_sp44 = lbl_9_rodata_D0;
            arg_sp48 = lbl_9_rodata_D0;
            temp_f1 = fn_8015F068(((fn_801EFB1C(M2C_FIELD(arg0, f32 *, 0x110), lbl_9_rodata_CC) % 30) << 0x10) / 30);
            arg_sp50 = 0x01000404;
            arg_sp54 = 0x10020001;
            arg_sp4C = (lbl_9_rodata_E4 * temp_f1) + lbl_9_rodata_E4;
            fn_8016F89C((u32) &arg_sp10);
            fn_80177604();
        }
        fn_801775E4();
        fn_80177900(1U);
        fn_8015D1C4();
        fn_8015D840((s32) &lbl_9_rodata_CC, (s32) &lbl_9_rodata_11C);
        temp_r3 = M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x1C0) + (M2C_FIELD(arg0, s32 *, 0x118) * 0x4C)), u32 *, 0x28);
        if (temp_r3 != 0U) {
            fn_800B0F90((s32) temp_r3);
        }
        if ((s32) M2C_FIELD(arg0, s32 *, 0x120) != 0) {
            var_r3 = 1;
            if (M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x1C0) + (M2C_FIELD(arg0, s32 *, 0x118) * 0x4C)), s32 *, 0x20) & 0x10000) {
                var_r3 = 4;
            }
            fn_800AC9D0(var_r3);
            fn_8015D840((s32) (M2C_FIELD(arg0, s32 *, 0x1C0) + (M2C_FIELD(arg0, s32 *, 0x118) * 0x4C)));
            temp_ret_3 = fn_8015D484((u32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x1C0) + (M2C_FIELD(arg0, s32 *, 0x118) * 0x4C)), u16 *, 0x5A));
            fn_8015D2A4((u32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x1C0) + (M2C_FIELD(arg0, s32 *, 0x118) * 0x4C)), u16 *, 0x58), (u32) (u64) temp_ret_3, (*( f32 *)(void *)&(temp_ret_3)));
            M2C_FIELD(&lbl_9_data_10, f32 *, 0) = (f32) lbl_9_rodata_CC;
            M2C_FIELD(&lbl_9_data_10, f32 *, 8) = (f32) lbl_9_rodata_E0;
            M2C_FIELD(&lbl_9_data_10, f32 *, 4) = (f32) lbl_9_rodata_148;
            M2C_FIELD(&lbl_9_data_10, f32 *, 0xC) = (f32) lbl_9_rodata_CC;
            fn_80177E7C(0, (s32) &lbl_9_rodata_148, (s32) &lbl_9_data_10, (s32) &lbl_9_rodata_CC);
            temp_r4 = M2C_FIELD(arg0, u32 *, 0x14C);
            if (M2C_FIELD(arg0, f32 *, 0x114) < (f32) temp_r4) {

            }
            if (fn_800ACDE8(M2C_FIELD((arg0 + (M2C_FIELD(arg0, s32 *, 0x120) * 4)), void **, 0x190), (s32) temp_r4) == 0) {
                fn_800ACBC0();
            }
        }
        fn_8015D1C4();
        fn_8015D840((s32) &lbl_9_rodata_CC, (s32) &lbl_9_rodata_120);
        temp_r3_2 = M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x1C0) + (M2C_FIELD(arg0, s32 *, 0x118) * 0x4C)), u32 *, 0x2C);
        if (temp_r3_2 != 0U) {
            fn_800B0F90((s32) temp_r3_2);
        }
        if ((s32) M2C_FIELD(arg0, s32 *, 0x124) != 0) {
            var_r3_2 = 4;
            if (M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x1C0) + (M2C_FIELD(arg0, s32 *, 0x118) * 0x4C)), s32 *, 0x20) & 0x10000) {
                var_r3_2 = 1;
            }
            fn_800AC9D0(var_r3_2);
            fn_8015D840((s32) (M2C_FIELD(arg0, s32 *, 0x1C0) + (M2C_FIELD(arg0, s32 *, 0x118) * 0x4C)));
            temp_ret_4 = fn_8015D484((u32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x1C0) + (M2C_FIELD(arg0, s32 *, 0x118) * 0x4C)), u16 *, 0x6A));
            fn_8015D2A4((u32) M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x1C0) + (M2C_FIELD(arg0, s32 *, 0x118) * 0x4C)), u16 *, 0x68), (u32) (u64) temp_ret_4, (*( f32 *)(void *)&(temp_ret_4)));
            M2C_FIELD(&lbl_9_data_10, f32 *, 0) = (f32) lbl_9_rodata_E4;
            M2C_FIELD(&lbl_9_data_10, f32 *, 4) = (f32) lbl_9_rodata_148;
            M2C_FIELD(&lbl_9_data_10, f32 *, 8) = (f32) lbl_9_rodata_E0;
            M2C_FIELD(&lbl_9_data_10, f32 *, 0xC) = (f32) lbl_9_rodata_CC;
            fn_80177E7C(0, (s32) &lbl_9_rodata_E0, (s32) &lbl_9_data_10, (s32) &lbl_9_data_10);
            temp_r4_2 = M2C_FIELD(arg0, u32 *, 0x14C);
            if (M2C_FIELD(arg0, f32 *, 0x114) < (f32) temp_r4_2) {

            }
            if (fn_800ACDE8(M2C_FIELD((arg0 + (M2C_FIELD(arg0, s32 *, 0x124) * 4)), void **, 0x190), (s32) temp_r4_2) == 0) {
                fn_800ACBC0();
            }
        }
        fn_80177900(1U);
        fn_80177604();
        fn_801775E4();
        fn_80180218(0x18E3U, lbl_9_rodata_108, lbl_9_rodata_104, lbl_9_rodata_F0);
        temp_ret_5 = fn_8017703C(lbl_9_rodata_10C, lbl_9_rodata_110, lbl_9_rodata_114, lbl_9_rodata_118, lbl_9_rodata_CC, lbl_9_rodata_D0);
        fn_80176218(2U, (u32) (u64) temp_ret_5, (*( f32 *)(void *)&(temp_ret_5)));
        if ((s32) M2C_FIELD(arg0, s32 *, 0x140) != 0) {
            if (((s32) M2C_FIELD(arg0, s32 *, 0x128) != (s32) M2C_FIELD(arg0, s32 *, 0x120)) || (M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x1C0) + (M2C_FIELD(arg0, s32 *, 0x118) * 0x4C)), s32 *, 0x20) & 0x20000)) {
                arg_sp10 = lbl_9_rodata_10C;
                arg_sp14 = lbl_9_rodata_14C;
                arg_sp18 = lbl_9_rodata_150;
                arg_sp24 = lbl_9_rodata_CC;
                arg_sp20 = lbl_9_rodata_CC;
                arg_sp28 = lbl_9_rodata_154;
                arg_sp2C = lbl_9_rodata_158;
                arg_sp38 = 0;
                arg_sp3C = 0;
                arg_sp30 = lbl_9_rodata_D0;
                arg_sp34 = lbl_9_rodata_D0;
                arg_sp40 = lbl_9_rodata_D0;
                arg_sp44 = lbl_9_rodata_D0;
                arg_sp48 = lbl_9_rodata_D0;
                arg_sp4C = M2C_FIELD(arg0, f32 *, 0x18C);
                arg_sp50 = 0x01000404;
                arg_sp54 = 0x10020000;
                fn_8016F89C((u32) &arg_sp10);
            }
            if (((s32) M2C_FIELD(arg0, s32 *, 0x12C) != (s32) M2C_FIELD(arg0, s32 *, 0x124)) || (M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x1C0) + (M2C_FIELD(arg0, s32 *, 0x118) * 0x4C)), s32 *, 0x20) & 0x20000)) {
                arg_sp10 = lbl_9_rodata_15C;
                arg_sp14 = lbl_9_rodata_14C;
                arg_sp18 = lbl_9_rodata_150;
                arg_sp20 = lbl_9_rodata_154;
                arg_sp24 = lbl_9_rodata_CC;
                arg_sp28 = lbl_9_rodata_154;
                arg_sp2C = lbl_9_rodata_158;
                arg_sp38 = 0;
                arg_sp3C = 0;
                arg_sp30 = lbl_9_rodata_D0;
                arg_sp34 = lbl_9_rodata_D0;
                arg_sp40 = lbl_9_rodata_D0;
                arg_sp44 = lbl_9_rodata_D0;
                arg_sp48 = lbl_9_rodata_D0;
                arg_sp4C = M2C_FIELD(arg0, f32 *, 0x18C);
                arg_sp50 = 0x01000404;
                arg_sp54 = 0x10020000;
                fn_8016F89C((u32) &arg_sp10);
            }
        }
        fn_80177604();
        fn_801775E4();
        fn_800A8D5C((void *)1);
        fn_800A6ECC(1);
        fn_80180218(0x18E3U, lbl_9_rodata_E8, lbl_9_rodata_104, lbl_9_rodata_F0);
        fn_8017703C(lbl_9_rodata_CC, lbl_9_rodata_CC, lbl_9_rodata_F4, lbl_9_rodata_F8, lbl_9_rodata_CC, lbl_9_rodata_D0);
        fn_9_17EC(arg0);
        temp_f1_2 = M2C_FIELD(arg0, f32 *, 0xF8) + (lbl_80385B00 / lbl_9_rodata_160);
        M2C_FIELD(arg0, f32 *, 0xF8) = temp_f1_2;
        if (temp_f1_2 > lbl_9_rodata_D0) {
            M2C_FIELD(arg0, f32 *, 0xF8) = (f32) lbl_9_rodata_D0;
        }
        fn_800A8E04((s32) &lbl_9_rodata_D0, (s32) &lbl_9_rodata_160, (s32) &lbl_80385B00);
        fn_800A8DF0((s32) &lbl_9_rodata_D0);
        fn_800A8E6C(0, 0xA);
        if ((u8) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) == 1) {
            fn_800A8D94(0, 0);
        } else {
            fn_800A8D94(-1, 0);
        }
        fn_801F7320((u32) ((u8 *)&lbl_9_bss_0 + 0x2EC), (u32) &lbl_9_rodata_164);
        fn_800A90E0(M2C_FIELD(M2C_FIELD(&lbl_9_bss_0, void **, 0x260), s32 *, 0xC8));
        temp_r29_2 = (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU;
        temp_ret_6 = (unsigned char *) (fn_800A9010((void *) M2C_FIELD(arg0, u32 *, 0xCC), fn_800A8F88(M2C_FIELD(arg0, u32 *, 0xCC), (u32) ((u8 *)&lbl_9_bss_0 + 0x2EC)), (s32) temp_r29_2));
        fn_800A8278(0x280U, temp_ret_6, 3U, (*( f32 *)(void *)&(temp_ret_6)));
        fn_80177604();
    }
}
