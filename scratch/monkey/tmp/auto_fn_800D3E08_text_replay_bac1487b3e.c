#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8025ACA0;
__declspec(section ".data") extern M2C_UNK lbl_802D28C0;

extern void *memcpy(...);
u32 fn_800D3E08(u32 arg0) {
    u32 *temp_r3;
    u32 *temp_r3_2;
    u32 var_r0;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 var_r4;
    void *temp_r3_3;
    void *var_r7;
    void *var_r8;

    var_r4 = 0;
    temp_r3_2 = M2C_FIELD(arg0, u32 **, 0x1AC);
    if (temp_r3_2 == NULL) {
        goto block_3;
    }
    if ((u32) *temp_r3_2 != (u32) M2C_FIELD(arg0, u32 *, 0x1B0)) {
        goto block_3;
    }
    var_r4 = 1;
block_3:
    if (var_r4 == 0) {
        goto block_5;
    }
    fn_800D5E48(arg0);
block_5:
    temp_r3_3 = M2C_FIELD(arg0, void **, 0x6C);
    temp_r0 = M2C_FIELD(temp_r3_3, u8 *, 7);
    if (temp_r0 == 0) {
        goto block_7;
    }
    var_r7 = (void *) (arg0 + temp_r0 + 0x6C);
    goto block_8;
block_7:
    var_r7 = NULL;
block_8:
    temp_r0_2 = M2C_FIELD(temp_r3_3, u8 *, 9);
    if (temp_r0_2 == 0) {
        goto block_10;
    }
    var_r8 = (void *) (arg0 + temp_r0_2 + 0x6C);
    goto block_11;
block_10:
    var_r8 = NULL;
block_11:
    M2C_FIELD(var_r8, s32 *, 0) = (s32) M2C_FIELD(var_r7, s32 *, 0);
    M2C_FIELD(var_r8, s32 *, 4) = (s32) M2C_FIELD(var_r7, s32 *, 4);
    M2C_STRUCT_COPY(var_r8, var_r7, 0x28);
    M2C_FIELD(arg0, M2C_UNK **, 0xE0) = &lbl_8025ACA0;
    M2C_FIELD(arg0, M2C_UNK **, 0xE4) = &lbl_802D28C0;
    M2C_FIELD(arg0, u16 *, 0x44) = (u16) (M2C_FIELD(arg0, u16 *, 0x44) & 0xFFFFFF7F);
    fn_800D5E48(arg0);
    M2C_FIELD(arg0, u32 **, 0x1AC) = NULL;
    temp_r3 = M2C_FIELD(arg0, u32 **, 0x1AC);
    if (temp_r3 == NULL) {
        goto block_13;
    }
    var_r0 = *temp_r3;
    goto block_14;
block_13:
    var_r0 = -1U;
block_14:
    M2C_FIELD(arg0, u32 *, 0x1B0) = var_r0;
    return (u32) temp_r3;
}
