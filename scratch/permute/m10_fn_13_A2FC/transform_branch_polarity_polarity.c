#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_13_bss_478;
__declspec(section ".data") extern f32 lbl_13_rodata_724;

s32 fn_13_A2FC(void *arg1) {
    s16 temp_r30;
    s32 temp_r3;
    s32 temp_r5;
    void *temp_r29;
    u8 *temp_r8;

    temp_r30 = M2C_FIELD(arg1, s16 *, 2);
    if (!(temp_r30 < 0)) {
        return 0;
    }
        goto block_2;
        }
        if (temp_r30 <= 0x14) {
        goto block_3;
        }
        block_2:
        return 0;
        block_3:
        if ((s16) M2C_FIELD(&lbl_13_bss_478, s16 *, 0x2D8) < 0x96) {
        goto block_5;
block_5:
    temp_r29 = (u8 *)&lbl_13_bss_478 + 0x2DC + (M2C_FIELD(&lbl_13_bss_478, s16 *, 0x2D8) * 0x18);
    temp_r3 = fn_80030E00((s32) &lbl_13_bss_478);
    M2C_FIELD(temp_r29, s32 *, 0) = temp_r3;
    M2C_FIELD(temp_r29, s32 *, 4) = fn_80030E00(temp_r3);
    M2C_FIELD(temp_r29, f32 *, 8) = (f32) M2C_FIELD(arg1, f32 *, 0x10);
    temp_r5 = temp_r30 * 2;
    temp_r8 = (u8 *)&lbl_13_bss_478 + 0x2B0;
    M2C_FIELD(temp_r29, f32 *, 0xC) = (f32) ((f32) M2C_FIELD(arg1, s16 *, 0x14) / lbl_13_rodata_724);
    M2C_FIELD(temp_r29, s16 *, 0x10) = (s16) M2C_FIELD(arg1, s16 *, 0x16);
    M2C_FIELD(temp_r29, s16 *, 0x12) = (s16) M2C_FIELD(arg1, s16 *, 0x18);
    M2C_FIELD(temp_r29, s16 *, 0x14) = (s16) M2C_FIELD(arg1, s16 *, 0x1A);
    M2C_FIELD(&lbl_13_bss_478, s16 *, 0x2D8) = (s16) (M2C_FIELD(&lbl_13_bss_478, s16 *, 0x2D8) + 1);
    if ((s16) *(temp_r8 + temp_r5) != 0) {
        goto block_7;
    }
    *((u8 *)&lbl_13_bss_478 + 0x260 + (temp_r30 * 4)) = (unsigned char) (temp_r29);
block_7:
    *(temp_r8 + temp_r5) = *(temp_r8 + temp_r5) + 1;
    return 0;
}
