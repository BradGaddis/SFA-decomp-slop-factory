#include "types.h"

s32 fn_8_4E4C(s32, M2C_UNK *, void *, void *, f64 *, f32); /* extern */
extern void *lbl_7_bss_20;
__declspec(section ".data") extern M2C_UNK lbl_7_data_CE8;
__declspec(section ".data") extern M2C_UNK lbl_7_data_CF8;
__declspec(section ".data") extern f32 lbl_7_rodata_2E0;
__declspec(section ".data") extern f32 lbl_7_rodata_2EC;
__declspec(section ".data") extern f64 lbl_7_rodata_320;

void fn_7_9888(s32 arg0, void *arg1, void *arg_sp0, f32 arg_sp10, f32 arg_sp50) {
    M2C_UNK (*temp_r12)();
    f32 temp_f1;
    f32 temp_f1_2;
    s32 temp_r4;
    void *temp_r4_2;
    void *temp_r5;
    void *temp_r6;
    void *temp_r6_2;

    *(sp + (-0xC0 - ((s32) sp & 0xF))) = sp;
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, s32 *, -4) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -8) = (s32) saved_reg_r30;
    temp_r4 = M2C_FIELD(lbl_7_bss_20, s32 *, 0x74) + 1;
    M2C_FIELD(lbl_7_bss_20, s32 *, 0x74) = temp_r4;
    if (temp_r4 >= (s8) M2C_FIELD(((u8 *)&lbl_7_data_CE8 + (M2C_FIELD(lbl_7_bss_20, s32 *, 0x68) * 0x10)), u8 *, 7)) {
        temp_r4_2 = (u8 *)&lbl_7_data_CE8 + (M2C_FIELD(lbl_7_bss_20, s32 *, 0x68) * 0x10);
        temp_r12 = M2C_FIELD(temp_r4_2, M2C_UNK (**)(), 0xC);
        if ((temp_r12 != NULL) && ((s8) M2C_FIELD(temp_r4_2, u8 *, 8) == 0)) {
            temp_r12();
        }
    }
    arg_sp50 = lbl_7_rodata_2E0;
    arg_sp54 = lbl_7_rodata_2E0;
    arg_sp58 = lbl_7_rodata_2E0;
    arg_sp60 = lbl_7_rodata_2E0;
    arg_sp64 = lbl_7_rodata_2E0;
    arg_sp68 = (f32) M2C_FIELD(arg1, s32 *, 4);
    arg_sp70 = lbl_7_rodata_2EC;
    arg_sp74 = lbl_7_rodata_2EC;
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
    arg_sp90 = *((u8 *)&lbl_7_data_CF8 + (M2C_FIELD(arg1, s32 *, 0xC) * 4)) | 0x514;
    arg_sp94 = *(fn_8_4E4C(arg0, &lbl_7_data_CF8, temp_r5, temp_r6, &lbl_7_rodata_320, temp_f1) + (M2C_FIELD(arg1, s32 *, 0) * 4));
    fn_8015CD34();
    temp_r6_2 = M2C_FIELD(arg1, void **, 0x18);
    arg_sp10 = M2C_FIELD(temp_r6_2, f32 *, 0);
    arg_sp20 = M2C_FIELD(temp_r6_2, f32 *, 4);
    arg_sp30 = lbl_7_rodata_2E0;
    arg_sp40 = M2C_FIELD(temp_r6_2, f32 *, 0x10);
    arg_sp14 = M2C_FIELD(temp_r6_2, f32 *, 8);
    arg_sp34 = lbl_7_rodata_2E0;
    arg_sp24 = -M2C_FIELD(temp_r6_2, f32 *, 0xC);
    temp_f1_2 = M2C_FIELD(temp_r6_2, f32 *, 0x14);
    arg_sp44 = temp_f1_2;
    arg_sp18 = lbl_7_rodata_2E0;
    arg_sp28 = lbl_7_rodata_2E0;
    arg_sp38 = lbl_7_rodata_2EC;
    arg_sp48 = lbl_7_rodata_2E0;
    arg_sp1C = lbl_7_rodata_2E0;
    arg_sp2C = lbl_7_rodata_2E0;
    arg_sp3C = lbl_7_rodata_2E0;
    arg_sp4C = lbl_7_rodata_2EC;
    fn_8015D974(temp_f1_2, lbl_7_rodata_2E0);
    fn_80170E18(&arg_sp50);
    fn_8015CD98();
}
