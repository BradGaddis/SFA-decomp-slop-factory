#include "types.h"

extern M2C_UNK __ptmf_scall(); /* extern */
extern s32 fn_801EF7D0();           /* extern */
extern M2C_UNK lbl_8021C890;
__declspec(section ".data") extern u8 lbl_8_bss_4B9;
__declspec(section ".data") extern M2C_UNK lbl_8_data_2638;

void fn_8_4F388(void const * __restrict arg0) {
    void const *self = arg0;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 *temp_r30;
    s32 temp_r4;
    s32 temp_r5;
    void *temp_r10;
    u8 *temp_r29;
    void *temp_r31;
    void *temp_r6;
    void *temp_r6_2;

    temp_r6 = M2C_FIELD(self, void **, 0x20);
    temp_r29 = M2C_FIELD(self, void **, 0xB8);
    temp_r31 = (void *) (M2C_FIELD(temp_r6, s32 *, 0) + M2C_FIELD(temp_r29, s32 *, 4));
    temp_r30 = (int *) (M2C_FIELD(temp_r6, s32 *, 0x20) + (M2C_FIELD(temp_r31, s32 *, 8) * 8));
    if ((s8) lbl_8_bss_4B9 != 0) {
        goto block_2;
    }
    temp_r10 = (u8 *)&lbl_8_data_2638 + 0x15C;
    sp8 = M2C_FIELD(&lbl_8021C890, s32 *, 0);
    spC = M2C_FIELD(&lbl_8021C890, s32 *, 4);
    sp10 = M2C_FIELD(&lbl_8021C890, s32 *, 8);
    M2C_FIELD(&lbl_8_data_2638, s32 *, 0x15C) = (s32) M2C_FIELD(&lbl_8021C890, s32 *, 0);
    M2C_FIELD(&lbl_8_data_2638, s32 *, 0x160) = (s32) M2C_FIELD(&lbl_8021C890, s32 *, 4);
    M2C_FIELD(&lbl_8_data_2638, s32 *, 0x164) = (s32) M2C_FIELD(&lbl_8021C890, s32 *, 8);
    M2C_FIELD(temp_r10, s32 *, 0xC) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x144);
    M2C_FIELD(temp_r10, s32 *, 0x10) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x148);
    M2C_FIELD(temp_r10, s32 *, 0x14) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x14C);
    M2C_FIELD(temp_r10, s32 *, 0x18) = (s32) M2C_FIELD(&lbl_8021C890, s32 *, 0);
    M2C_FIELD(temp_r10, s32 *, 0x1C) = (s32) M2C_FIELD(&lbl_8021C890, s32 *, 4);
    M2C_FIELD(temp_r10, s32 *, 0x20) = (s32) M2C_FIELD(&lbl_8021C890, s32 *, 8);
    M2C_FIELD(temp_r10, s32 *, 0x24) = (s32) M2C_FIELD(&lbl_8021C890, s32 *, 0);
    M2C_FIELD(temp_r10, s32 *, 0x28) = (s32) M2C_FIELD(&lbl_8021C890, s32 *, 4);
    M2C_FIELD(temp_r10, s32 *, 0x2C) = (s32) M2C_FIELD(&lbl_8021C890, s32 *, 8);
    M2C_FIELD(temp_r10, s32 *, 0x30) = (s32) M2C_FIELD(&lbl_8021C890, s32 *, 0);
    M2C_FIELD(temp_r10, s32 *, 0x34) = (s32) M2C_FIELD(&lbl_8021C890, s32 *, 4);
    M2C_FIELD(temp_r10, s32 *, 0x38) = (s32) M2C_FIELD(&lbl_8021C890, s32 *, 8);
    M2C_FIELD(temp_r10, s32 *, 0x3C) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x150);
    M2C_FIELD(temp_r10, s32 *, 0x40) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x154);
    M2C_FIELD(temp_r10, s32 *, 0x44) = (s32) M2C_FIELD(&lbl_8_data_2638, s32 *, 0x158);
    lbl_8_bss_4B9 = 1;
block_2:
    temp_r6_2 = (u8 *)&lbl_8_data_2638 + 0x15C + (*temp_r30 * 0xC);
    temp_r5 = M2C_FIELD(temp_r6_2, s32 *, 0);
    temp_r4 = M2C_FIELD(temp_r6_2, s32 *, 4);
    sp14 = temp_r5;
    sp18 = temp_r4;
    sp1C = M2C_FIELD(temp_r6_2, s32 *, 8);
    if (fn_801EF7D0(&sp14, temp_r4, temp_r5, temp_r6_2) == 0) {
        goto block_4;
    }
    __ptmf_scall(self, temp_r30, temp_r31, temp_r29);
block_4:
    M2C_FIELD(self, void **, 0xB8) = (void *) (temp_r29 + 0x2C);
    return;
}
