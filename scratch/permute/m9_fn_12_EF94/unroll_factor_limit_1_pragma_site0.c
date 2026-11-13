#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern f32 lbl_12_rodata_6F0;
__declspec(section ".data") extern const f32 lbl_12_rodata_710;
__declspec(section ".data") extern const f32 lbl_12_rodata_714;
__declspec(section ".data") extern const f32 lbl_12_rodata_718;
__declspec(section ".data") extern f32 lbl_12_rodata_71C;
__declspec(section ".data") extern f32 lbl_12_rodata_724;
__declspec(section ".data") extern f32 lbl_12_rodata_728;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_12_EF94(u8 *arg0) {
    f32 __m2c_bw1;
    u8 sp_frame[96] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(s32 *)(sp_frame - 0xC))
#define arg_sp18 (*(s32 *)(sp_frame - 0x8))
#define arg_sp1C (*(s32 *)(sp_frame - 0x4))
#define arg_sp20 (*(s32 *)(sp_frame + 0x0))
#define arg_sp24 (*(s32 *)(sp_frame + 0x4))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))
#define arg_sp3C (*(f32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))

    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 var_f2;
    f32 var_f2_2;
    f32 var_f3;
    u16 temp_r3_2;
    u16 temp_r3_6;
    u32 *temp_r31;
    u32 *temp_r4;
    u32 *temp_r7;
    u32 *temp_r8;
    u8 temp_r3;
    u8 temp_r4_2;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    u8 *temp_r3_5;

    temp_r4 = M2C_FIELD(arg0, u32 **, 0x10);
    if (((u32) M2C_FIELD((u32) arg0, u32 *, 0x214) != (u32) temp_r4) || ((u32) M2C_FIELD(arg0, u32 *, 0x218) != (u32) *temp_r4)) {
        fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
        return;
    }
    fn_80106FBC(&arg_sp30);
    temp_r31 = M2C_FIELD(arg0, u32 **, 0x10);
    fn_801243BC(arg0 + 0xE8);
    var_f2 = M2C_FIELD(arg0, f32 *, 0x11C);
    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (var_f2 + lbl_80385B08);
    if (M2C_FIELD(arg0, f32 *, 0x11C) > lbl_12_rodata_710) {
        M2C_FIELD(arg0, u8 *, 0x213) = 1U;
    }
    temp_r3 = M2C_FIELD(temp_r31, u8 *, 0x111);
    if ((s8) temp_r3 != 0) {
        M2C_FIELD(arg0, u8 *, 0x213) = temp_r3;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x213) != 0) {
        temp_r4_2 = M2C_FIELD(arg0, u8 *, 0x212);
        if ((s8) temp_r4_2 < 2) {
            var_f2_2 = arg_sp3C;
        } else if ((s8) temp_r4_2 > 3) {
            var_f2_2 = arg_sp40;
        } else {
            var_f2_2 = lbl_12_rodata_6F0;
        }
        if (temp_r4_2 & 1) {
            var_f3 = arg_sp48;
        } else {
            var_f3 = arg_sp44;
        }
        var_f2 = lbl_12_rodata_714 * var_f2_2;
        M2C_FIELD(arg0, f32 *, 0x200) = var_f2;
        M2C_FIELD(arg0, f32 *, 0x204) = (f32) (lbl_12_rodata_714 * var_f3);
        M2C_FIELD(arg0, f32 *, 0x208) = (f32) lbl_12_rodata_718;
        temp_r3_2 = M2C_FIELD(arg0, u16 *, 0x100);
        if (!(temp_r3_2 & 0x100)) {
            M2C_FIELD(arg0, u16 *, 0x100) = (u16) (temp_r3_2 | 0x4000);
            M2C_FIELD(temp_r31, s8 *, 0x110) = -1;
        }
    }
    fn_800315D8((u32) (arg0 + 0x80), (u32) (arg0 + 0x200), 0x96U, lbl_12_rodata_71C, var_f2);
    M2C_FIELD(arg0, s16 *, 0x1DC) = 0x4000;
    if ((s8) M2C_FIELD(arg0, u8 *, 0x211) != 0) {
        M2C_FIELD(arg0, s32 *, 0x98) = (s32) -M2C_FIELD(temp_r31, s32 *, 0x11C);
    }
    M2C_FIELD(arg0, f32 *, 0x1F0) = (f32) (M2C_FIELD(arg0, f32 *, 0x200) - M2C_FIELD(arg0, f32 *, 0x80));
    M2C_FIELD(arg0, f32 *, 0x1F4) = (f32) (M2C_FIELD(arg0, f32 *, 0x204) - M2C_FIELD(arg0, f32 *, 0x84));
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x208);
    M2C_FIELD(arg0, f32 *, 0x1F8) = (f32) (temp_f1 - M2C_FIELD(arg0, f32 *, 0x88));
    __m2c_bw1 = (fn_8015ECE4(temp_f1));
    if (lbl_12_rodata_6F0 != (*( f32 *)(void *)&__m2c_bw1)) {
        temp_r3_3 = arg0 + 0x1F0;
        fn_8015E904(temp_r3_3, temp_r3_3);
    }
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x20C);
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) ((temp_f2 * lbl_80385B08) + M2C_FIELD(arg0, f32 *, 0x180));
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x20C);
    if (M2C_FIELD(arg0, f32 *, 0x180) > temp_f1_2) {
        M2C_FIELD(arg0, f32 *, 0x180) = temp_f1_2;
    }
    fn_800315D8((u32) (arg0 + 0x110), (u32) (arg0 + 0x1F0), 0x1AEU, lbl_12_rodata_71C, temp_f2);
    temp_r3_4 = arg0 + 0x110;
    fn_8015E904(temp_r3_4, temp_r3_4);
    temp_r3_5 = arg0 + 0x110;
    fn_8015E8DC(temp_r3_5, temp_r3_5);
    fn_8008C92C((u32) (arg0 + 0x70), (u32) (arg0 + 0x1A0), (u32) (arg0 + 0x1B8), (u32) (arg0 + 0x190), (u32) arg0, 6U, 0U);
    temp_r3_6 = M2C_FIELD(arg0, u16 *, 0x100);
    if (temp_r3_6 & 0x4000) {
        if (temp_r3_6 & 0x2000) {
            M2C_FIELD(M2C_FIELD(arg0, u32 **, 0x10), f32 *, 0x120) = (f32) M2C_FIELD(arg0, f32 *, 0x70);
            temp_r8 = M2C_FIELD(arg0, u32 **, 0x10);
            M2C_FIELD(temp_r8, f32 *, 0x124) = (f32) M2C_FIELD(arg0, f32 *, 0x74);
            temp_r7 = M2C_FIELD(arg0, u32 **, 0x10);
            M2C_FIELD(temp_r7, f32 *, 0x128) = (f32) M2C_FIELD(arg0, f32 *, 0x78);
            fn_8009145C(0x39U, (u32) (arg0 + 0x70), 0U, 0U, (u32) temp_r7, (u32) temp_r8, lbl_12_rodata_724, lbl_12_rodata_6F0);
            fn_800D335C((u32) &arg_sp18, 0U, 0U, 1U, (u32) (arg0 + 0x70), 0U, 0U, 1U, lbl_12_rodata_728);
            arg_sp20 = arg_sp18;
            arg_sp24 = arg_sp1C;
            arg_sp10 = arg_sp18;
            arg_sp14 = arg_sp1C;
            fn_800D2044(&arg_sp10, 1);
            M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) & 0xFFFFDFFF);
            return;
        }
        fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    }
}
