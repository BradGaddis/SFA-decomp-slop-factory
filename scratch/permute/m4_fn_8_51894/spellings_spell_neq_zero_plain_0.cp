#include "types.h"





#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" M2C_UNK __ptmf_scall(void *, void *, M2C_UNK);      /* extern */
extern "C" s32 fn_801EF7D0(void *, M2C_UNK, M2C_UNK, void *);           /* extern */
extern "C" M2C_UNK lbl_8021C890;
__declspec(section ".data") extern u8 lbl_8_bss_4C1;
__declspec(section ".data") extern u8 lbl_8_data_2978[];

extern "C" void fn_8_51894(void *arg0) {
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r4;
    s32 temp_r5;
    void *temp_r23;
    u8 *temp_r31;
    void *temp_r6;

    temp_r31 = (unsigned char *) (M2C_FIELD(arg0, void **, 0xB8));
    if ((s8) lbl_8_bss_4C1) {
        goto block_2;
    }
    temp_r23 = (u8 *)&lbl_8_data_2978 + 0xFC;
    M2C_FIELD(&lbl_8_data_2978, s32 *, 0xFC) = (s32) M2C_FIELD(&lbl_8_data_2978, s32 *, 0xC0);
    M2C_FIELD(&lbl_8_data_2978, s32 *, 0x100) = (s32) M2C_FIELD(&lbl_8_data_2978, s32 *, 0xC4);
    M2C_FIELD(&lbl_8_data_2978, s32 *, 0x104) = (s32) M2C_FIELD(&lbl_8_data_2978, s32 *, 0xC8);
    M2C_FIELD(temp_r23, s32 *, 0xC) = (s32) M2C_FIELD(&lbl_8_data_2978, s32 *, 0xCC);
    M2C_FIELD(temp_r23, s32 *, 0x10) = (s32) M2C_FIELD(&lbl_8_data_2978, s32 *, 0xD0);
    M2C_FIELD(temp_r23, s32 *, 0x14) = (s32) M2C_FIELD(&lbl_8_data_2978, s32 *, 0xD4);
    M2C_FIELD(temp_r23, s32 *, 0x18) = (s32) M2C_FIELD(&lbl_8_data_2978, s32 *, 0xD8);
    M2C_FIELD(temp_r23, s32 *, 0x1C) = (s32) M2C_FIELD(&lbl_8_data_2978, s32 *, 0xDC);
    M2C_FIELD(temp_r23, s32 *, 0x20) = (s32) M2C_FIELD(&lbl_8_data_2978, s32 *, 0xE0);
    M2C_FIELD(temp_r23, s32 *, 0x24) = (s32) M2C_FIELD(&lbl_8_data_2978, s32 *, 0xE4);
    M2C_FIELD(temp_r23, s32 *, 0x28) = (s32) M2C_FIELD(&lbl_8_data_2978, s32 *, 0xE8);
    M2C_FIELD(temp_r23, s32 *, 0x2C) = (s32) M2C_FIELD(&lbl_8_data_2978, s32 *, 0xEC);
    M2C_FIELD(temp_r23, s32 *, 0x30) = (s32) M2C_FIELD(&lbl_8021C890, s32 *, 0);
    M2C_FIELD(temp_r23, s32 *, 0x34) = (s32) M2C_FIELD(&lbl_8021C890, s32 *, 4);
    M2C_FIELD(temp_r23, s32 *, 0x38) = (s32) M2C_FIELD(&lbl_8021C890, s32 *, 8);
    M2C_FIELD(temp_r23, s32 *, 0x3C) = (s32) M2C_FIELD(&lbl_8_data_2978, s32 *, 0xF0);
    M2C_FIELD(temp_r23, s32 *, 0x40) = (s32) M2C_FIELD(&lbl_8_data_2978, s32 *, 0xF4);
    M2C_FIELD(temp_r23, s32 *, 0x44) = (s32) M2C_FIELD(&lbl_8_data_2978, s32 *, 0xF8);
    lbl_8_bss_4C1 = 1;
block_2:
  temp_r6 = (u8 *)&lbl_8_data_2978 + 0xFC + (*((u8 *) M2C_FIELD(M2C_FIELD((u32) arg0, u8 **, 0x20), s32 *, 0x20) + (M2C_FIELD((u32) temp_r31, u32 *, 8) * 8)) * 0xC);
   temp_r5 = M2C_FIELD(temp_r6, s32 *, 0);
    temp_r4 = M2C_FIELD(temp_r6, s32 *, 4);
    sp8 = temp_r5;
    *((s32 *) &spC) = temp_r4;
    sp10 = M2C_FIELD(temp_r6, s32 *, 8);
    if (fn_801EF7D0((void *)((void *)((void *)(&sp8))),temp_r4,temp_r5,(void *)((void *)((void *)((void *)(M2C_UNK)(temp_r6))))) == 0) {
        goto block_4;
    }
    __ptmf_scall((void *)((void *)((void *)((void *)(M2C_UNK)(arg0)))),(void *)((void *)((void *)((void *)(M2C_UNK)(temp_r31)))),0);
block_4:
    M2C_FIELD(arg0, void **, 0xB8) = (void *) (temp_r31 + 0x28);
    return;
}
