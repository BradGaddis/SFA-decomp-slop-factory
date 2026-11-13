#include "types.h"

extern s32 fn_8_4E4C(); /* extern */
extern lbl_7_bss_10 * void;
__declspec(section ".data") extern M2C_UNK lbl_7_data_BB8;
__declspec(section ".data") extern f32 lbl_7_rodata_1B4;
__declspec(section ".data") extern f32 lbl_7_rodata_1BC;
__declspec(section ".data") extern f64 lbl_7_rodata_278;

void fn_7_84D0(s32 arg0, void *arg1) {
    u8 sp_frame[96] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp1C (*(f32 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp2C (*(f32 *)(sp_frame + 0xC))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp3C (*(f32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp4C (*(f32 *)(sp_frame + 0x2C))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))
#define arg_sp60 (*(f32 *)(sp_frame + 0x40))
#define arg_sp64 (*(f32 *)(sp_frame + 0x44))
#define arg_sp68 (*(f32 *)(sp_frame + 0x48))
#define arg_sp6C (*(f32 *)(sp_frame + 0x4C))
#define arg_sp70 (*(f32 *)(sp_frame + 0x50))
#define arg_sp74 (*(f32 *)(sp_frame + 0x54))
#define arg_sp78 (*(s32 *)(sp_frame + 0x58))
#define arg_sp7C (*(s32 *)(sp_frame + 0x5C))
#define arg_sp80 (*(f32 *)(sp_frame + 0x60))
#define arg_sp84 (*(f32 *)(sp_frame + 0x64))
#define arg_sp88 (*(f32 *)(sp_frame + 0x68))
#define arg_sp8C (*(f32 *)(sp_frame + 0x6C))
#define arg_sp90 (*(s32 *)(sp_frame + 0x70))
#define arg_sp94 (*(s32 *)(sp_frame + 0x74))

    M2C_UNK (*temp_r12)();
    f32 temp_f1;
    f32 temp_f1_2;
    s32 temp_r4;
    temp_r4_2 * u8;
    u8 *temp_r5;
    u8 *temp_r6;
    u8 *temp_r6_2;

    temp_r4 = M2C_FIELD(lbl_7_bss_10, s32 *, 0xB8) + 1;
    M2C_FIELD(lbl_7_bss_10, s32 *, 0xB8) = temp_r4;
    if (temp_r4 < (s8) M2C_FIELD((M2C_FIELD(M2C_FIELD(lbl_7_bss_10, void **, 0x2CC), s32 *, 0x10) + (M2C_FIELD(lbl_7_bss_10, s32 *, 0xAC) * 0x10)), u8 *, 7)) {
        goto block_4;
    }
    temp_r4_2 = M2C_FIELD(M2C_FIELD(lbl_7_bss_10, void **, 0x2CC), s32 *, 0x10) + (M2C_FIELD(lbl_7_bss_10, s32 *, 0xAC) * 0x10);
    temp_r12 = M2C_FIELD(temp_r4_2, M2C_UNK (**)(), 0xC);
    if (temp_r12 == NULL) {
        goto block_4;
    }
    if ((s8) M2C_FIELD(temp_r4_2, u8 *, 8) != 0) {
        goto block_4;
    }
    temp_r12();
block_4:
    arg_sp50 = lbl_7_rodata_1BC;
    arg_sp54 = lbl_7_rodata_1BC;
    arg_sp58 = lbl_7_rodata_1BC;
    arg_sp60 = lbl_7_rodata_1BC;
    arg_sp64 = lbl_7_rodata_1BC;
    arg_sp68 = (f32) M2C_FIELD(arg1, s32 *, 4);
    arg_sp70 = lbl_7_rodata_1B4;
    arg_sp74 = lbl_7_rodata_1B4;
    arg_sp78 = 0;
    arg_sp6C = (f32) M2C_FIELD(arg1, s32 *, 8);
    arg_sp7C = 0;
    temp_r6 = M2C_FIELD(arg1, void **, 0x10);
    arg_sp80 = M2C_FIELD(temp_r6, f32 *, 0);
    arg_sp84 = M2C_FIELD(temp_r6, f32 *, 4);
    arg_sp88 = M2C_FIELD(temp_r6, f32 *, 8);
    temp_r5 = M2C_FIELD(arg1, void **, 0x14);
    temp_f1 = M2C_FIELD(temp_r6, f32 *, 0xC);
    arg_sp8C = temp_f1 + M2C_FIELD(temp_r5, f32 *, 0xC);
    arg_sp90 = *((u8 *)&lbl_7_data_BB8 + (M2C_FIELD(arg1, s32 *, 0xC) * 4)) | 0x514;
    arg_sp94 = *(fn_8_4E4C(arg0, &lbl_7_data_BB8, temp_r5, temp_r6, &lbl_7_rodata_278, temp_f1) + (M2C_FIELD(arg1, s32 *, 0) * 4));
    fn_8015CD34();
    temp_r6_2 = M2C_FIELD(arg1, void **, 0x18);
    arg_sp10 = M2C_FIELD(temp_r6_2, f32 *, 0);
    arg_sp20 = M2C_FIELD(temp_r6_2, f32 *, 4);
    arg_sp30 = lbl_7_rodata_1BC;
    arg_sp40 = M2C_FIELD(temp_r6_2, f32 *, 0x10);
    arg_sp14 = M2C_FIELD(temp_r6_2, f32 *, 8);
    arg_sp34 = lbl_7_rodata_1BC;
    arg_sp24 = -M2C_FIELD(temp_r6_2, f32 *, 0xC);
    temp_f1_2 = M2C_FIELD(temp_r6_2, f32 *, 0x14);
    arg_sp44 = temp_f1_2;
    arg_sp18 = lbl_7_rodata_1BC;
    arg_sp28 = lbl_7_rodata_1BC;
    arg_sp38 = lbl_7_rodata_1B4;
    arg_sp48 = lbl_7_rodata_1BC;
    arg_sp1C = lbl_7_rodata_1BC;
    arg_sp2C = lbl_7_rodata_1BC;
    arg_sp3C = lbl_7_rodata_1BC;
    arg_sp4C = lbl_7_rodata_1B4;
    fn_8015D974(temp_f1_2, lbl_7_rodata_1BC);
    fn_80170E18(&arg_sp50);
    fn_8015CD98();
    return;
}
