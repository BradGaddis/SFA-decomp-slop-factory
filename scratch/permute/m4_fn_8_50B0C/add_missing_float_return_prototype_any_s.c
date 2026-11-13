#include "types.h"

extern M2C_UNK __ptmf_scall();                          /* extern */
extern s32 fn_801EF7D0();                            /* extern */
extern M2C_UNK lbl_8021C890;
__declspec(section ".data") extern u8 lbl_8_bss_4C0;
__declspec(section ".data") extern M2C_UNK lbl_8_data_2978;

void fn_8_50B0C(void *arg0, void *arg1) {
    s32 temp_r28;
    s32 var_r29;
    u32 temp_r3_2;
    void **temp_r3;
    void **temp_r3_3;
    void *temp_r27;
    void *temp_r4;

    temp_r3 = M2C_FIELD(arg0, void ***, 0x10);
    /* add `extern f32 fn_801EF850(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3_2 = fn_801EF850(M2C_FIELD(*temp_r3, u32 (**)(void **, s32, M2C_UNK *), 0x10)(temp_r3, M2C_FIELD(arg1, s32 *, 4), &lbl_8_data_2978), 8U, (u32) ((u8 *)&lbl_8_data_2978 + 0x19C), (u32) ((u8 *)&lbl_8_data_2978 + 0x174), 0U);
    if (temp_r3_2 == 0) {
        goto block_11;
    }
    if ((u8) M2C_FIELD(temp_r3_2, u8 *, 0x9B) == 0) {
        goto block_11;
    }
    M2C_FIELD(temp_r3_2, s32 *, 0xF4) = (s32) M2C_FIELD(arg0, s32 *, 0xF4);
    temp_r27 = (u8 *)&lbl_8_data_2978 + 0x48;
    var_r29 = 0;
    M2C_FIELD(temp_r3_2, s32 *, 0xF8) = (s32) M2C_FIELD(arg0, s32 *, 0xF8);
    temp_r4 = (void *) (M2C_FIELD(temp_r3_2, s32 *, 0x28) + (M2C_FIELD(temp_r3_2, s32 *, 0xA0) * 8));
    temp_r28 = M2C_FIELD(temp_r4, s32 *, 4);
    M2C_FIELD(temp_r3_2, s32 **, 0xB8) = (s32 *) (*M2C_FIELD(temp_r3_2, s32 **, 0x20) + M2C_FIELD(temp_r4, s32 *, 0));
    goto loop_8;
block_3:
    if ((s8) lbl_8_bss_4C0 != 0) {
        goto block_5;
    }
    M2C_FIELD(&lbl_8_data_2978, s32 *, 0x48) = (s32) M2C_FIELD(&lbl_8_data_2978, s32 *, 0);
    M2C_FIELD(&lbl_8_data_2978, s32 *, 0x4C) = (s32) M2C_FIELD(&lbl_8_data_2978, s32 *, 4);
    M2C_FIELD(&lbl_8_data_2978, s32 *, 0x50) = (s32) M2C_FIELD(&lbl_8_data_2978, s32 *, 8);
    M2C_FIELD(temp_r27, s32 *, 0xC) = (s32) M2C_FIELD(&lbl_8_data_2978, s32 *, 0xC);
    M2C_FIELD(temp_r27, s32 *, 0x10) = (s32) M2C_FIELD(&lbl_8_data_2978, s32 *, 0x10);
    M2C_FIELD(temp_r27, s32 *, 0x14) = (s32) M2C_FIELD(&lbl_8_data_2978, s32 *, 0x14);
    M2C_FIELD(temp_r27, s32 *, 0x18) = (s32) M2C_FIELD(&lbl_8_data_2978, s32 *, 0x18);
    M2C_FIELD(temp_r27, s32 *, 0x1C) = (s32) M2C_FIELD(&lbl_8_data_2978, s32 *, 0x1C);
    M2C_FIELD(temp_r27, s32 *, 0x20) = (s32) M2C_FIELD(&lbl_8_data_2978, s32 *, 0x20);
    M2C_FIELD(temp_r27, s32 *, 0x24) = (s32) M2C_FIELD(&lbl_8_data_2978, s32 *, 0x24);
    M2C_FIELD(temp_r27, s32 *, 0x28) = (s32) M2C_FIELD(&lbl_8_data_2978, s32 *, 0x28);
    M2C_FIELD(temp_r27, s32 *, 0x2C) = (s32) M2C_FIELD(&lbl_8_data_2978, s32 *, 0x2C);
    M2C_FIELD(temp_r27, s32 *, 0x30) = (s32) M2C_FIELD(&lbl_8_data_2978, s32 *, 0x30);
    M2C_FIELD(temp_r27, s32 *, 0x34) = (s32) M2C_FIELD(&lbl_8_data_2978, s32 *, 0x34);
    M2C_FIELD(temp_r27, s32 *, 0x38) = (s32) M2C_FIELD(&lbl_8_data_2978, s32 *, 0x38);
    M2C_FIELD(temp_r27, s32 *, 0x3C) = (s32) M2C_FIELD(&lbl_8_data_2978, s32 *, 0x3C);
    M2C_FIELD(temp_r27, s32 *, 0x40) = (s32) M2C_FIELD(&lbl_8_data_2978, s32 *, 0x40);
    M2C_FIELD(temp_r27, s32 *, 0x44) = (s32) M2C_FIELD(&lbl_8_data_2978, s32 *, 0x44);
    M2C_FIELD(temp_r27, s32 *, 0x48) = (s32) M2C_FIELD(&lbl_8021C890, s32 *, 0);
    M2C_FIELD(temp_r27, s32 *, 0x4C) = (s32) M2C_FIELD(&lbl_8021C890, s32 *, 4);
    M2C_FIELD(temp_r27, s32 *, 0x50) = (s32) M2C_FIELD(&lbl_8021C890, s32 *, 8);
    M2C_FIELD(temp_r27, s32 *, 0x54) = (s32) M2C_FIELD(&lbl_8021C890, s32 *, 0);
    M2C_FIELD(temp_r27, s32 *, 0x58) = (s32) M2C_FIELD(&lbl_8021C890, s32 *, 4);
    M2C_FIELD(temp_r27, s32 *, 0x5C) = (s32) M2C_FIELD(&lbl_8021C890, s32 *, 8);
    M2C_FIELD(temp_r27, s32 *, 0x60) = (s32) M2C_FIELD(&lbl_8021C890, s32 *, 0);
    M2C_FIELD(temp_r27, s32 *, 0x64) = (s32) M2C_FIELD(&lbl_8021C890, s32 *, 4);
    M2C_FIELD(temp_r27, s32 *, 0x68) = (s32) M2C_FIELD(&lbl_8021C890, s32 *, 8);
    M2C_FIELD(temp_r27, s32 *, 0x6C) = (s32) M2C_FIELD(&lbl_8021C890, s32 *, 0);
    M2C_FIELD(temp_r27, s32 *, 0x70) = (s32) M2C_FIELD(&lbl_8021C890, s32 *, 4);
    M2C_FIELD(temp_r27, s32 *, 0x74) = (s32) M2C_FIELD(&lbl_8021C890, s32 *, 8);
    lbl_8_bss_4C0 = 1;
block_5:
    if (fn_801EF7D0((u8 *)&lbl_8_data_2978 + 0x48 + (*M2C_FIELD(temp_r3_2, s32 **, 0xB8) * 0xC)) == 0) {
        goto block_7;
    }
    __ptmf_scall(temp_r3_2);
block_7:
    var_r29 += 1;
loop_8:
    if (var_r29 < temp_r28) {
        goto block_3;
    }
    temp_r3_3 = M2C_FIELD(temp_r3_2, void ***, 0x110);
    if (temp_r3_3 == NULL) {
        goto block_11;
    }
    M2C_FIELD(*temp_r3_3, M2C_UNK (**)(), 0x10)();
block_11:
    return;
}
