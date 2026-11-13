#include "types.h"

M2C_UNK memset(s32, M2C_UNK, M2C_UNK);              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802199F0;

void fn_801AC364(u32 arg0, u32 arg1) {
    s32 temp_cr0_eq;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_r0;
    s32 var_r27;
    s32 var_r7;
    s32 var_r8;
    s32 var_r8_2;
    u32 var_r28;
    u32 var_r29;
    u32 var_r30;
    u32 var_r4;
    void **temp_r3;
    void __restrict[0] temp_r4;

    temp_cr0_eq = arg0 == 0;
    if (temp_cr0_eq != 0) {
        goto block_32;
    }
    if ((temp_cr0_eq == 0)) {
        goto block_3;
    }
    var_r0 = -1;
    goto block_4;
block_3:
    var_r0 = M2C_FIELD(arg0, u8 *, 1) & 1;
block_4:
    if ((s32) arg1 == var_r0) {
        goto block_32;
    }
    if ((s32) arg1 != 1) {
        goto block_10;
    }
    fn_801AB718();
    var_r30 = arg0;
    var_r29 = arg0;
    var_r28 = arg0;
    var_r27 = 0;
    goto loop_8;
block_7:
    temp_r3 = M2C_FIELD(var_r30, void ***, 0x38);
    temp_r4 = *temp_r3;
    M2C_FIELD(temp_r4, M2C_UNK (**)(void **, void *), 0x14)(temp_r3, temp_r4);
    memset(var_r29 + 0x40, 0, 8);
    memset(var_r29 + 0x50, 0, 8);
    memset(var_r28 + 0xA8, 0, 0x20);
    var_r28 += 0x20;
    M2C_FIELD(var_r30, s32 *, 0x60) = 0;
    var_r30 += 4;
    var_r27 += 1;
    var_r29 += 8;
loop_8:
    if (var_r27 < (s8) M2C_FIELD(arg0, u8 *, 3)) {
        goto block_7;
    }
    M2C_FIELD(arg0, s32 *, 0x68) = 0;
    M2C_FIELD(arg0, s32 *, 0x6C) = 0;
    M2C_FIELD(arg0, s32 *, 0x78) = 0;
    M2C_FIELD(arg0, s32 *, 0x7C) = 0;
    M2C_FIELD(arg0, s32 *, 4) = -1;
    M2C_FIELD(arg0, u8 *, 1) = (u8) (M2C_FIELD(arg0, u8 *, 1) | 1);
    fn_801AB6F8();
    return;
block_10:
    if ((s32) arg1 != 0) {
        goto block_31;
    }
    var_r4 = arg0;
    var_r7 = 0;
    goto loop_29;
block_12:
    var_r8 = 0;
loop_13:
    if ((s32) M2C_FIELD(var_r4, s32 *, 0x60) == 0) {
        goto block_18;
    }
    if (0 >= 0x186A0) {
        goto block_17;
    }
    var_ctr = 0x30D4;
    if (0x186A0 <= 0) {
        goto block_17;
    }
loop_16:
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_16;
    }
block_17:
    var_r8 += 1;
    if (var_r8 < 0xC8) {
        goto loop_13;
    }
block_18:
    if (var_r8 != 0xC8) {
        goto block_20;
    }
    fn_801AB68C((s32) ((u8 *)&lbl_802199F0 + 0x64));
    return;
block_20:
    var_r8_2 = 0;
loop_21:
    if ((s32) M2C_FIELD(var_r4, s32 *, 0x70) == 0) {
        goto block_26;
    }
    if (0 >= 0x186A0) {
        goto block_25;
    }
    var_ctr_2 = 0x30D4;
    if (0x186A0 <= 0) {
        goto block_25;
    }
loop_24:
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_24;
    }
block_25:
    var_r8_2 += 1;
    if (var_r8_2 < 0xC8) {
        goto loop_21;
    }
block_26:
    if (var_r8_2 != 0xC8) {
        goto block_28;
    }
    fn_801AB68C((s32) ((u8 *)&lbl_802199F0 + 0x9C));
    return;
block_28:
    var_r4 += 4;
    var_r7 += 1;
loop_29:
    if (var_r7 < (s8) M2C_FIELD(arg0, u8 *, 3)) {
        goto block_12;
    }
    M2C_FIELD(arg0, u8 *, 1) = (u8) (M2C_FIELD(arg0, u8 *, 1) & 2);
    return;
block_31:
    fn_801AB68C((s32) ((u8 *)&lbl_802199F0 + 0xD4));
block_32:
    return;
}
