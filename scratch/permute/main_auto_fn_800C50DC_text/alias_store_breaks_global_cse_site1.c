#include "types.h"

extern M2C_UNK memcpy();              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8029C640;
__declspec(section ".data") extern M2C_UNK lbl_803358E8;
extern void *lbl_8038614C;

u32 fn_800C50DC(u32 arg0, u32 arg1, u32 arg2) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r6;
    s32 var_r3_2;
    s32 var_r4;
    s32 var_r5;
    s32 var_r5_2;
    u32 var_r3;
    u8 *temp_r31;
    void *temp_r3_3;

    var_r3 = arg0;
    if ((u32) (M2C_FIELD(arg2, s32 *, 0) + 0x10000) == 0xFFFF) {
        goto block_29;
    }
    temp_r3 = fn_801953FC(M2C_FIELD(arg2, s32 *, 0x38));
    temp_r31 = (u8 *)&lbl_8029C640 + 0x40;
    *(temp_r31 + (M2C_FIELD(arg2, s32 *, 0x44) * 0x44)) = temp_r3;
    if (temp_r3 != 0) {
        goto block_3;
    }
    if (DVDGetCommandBlockStatus((u8 *)&lbl_803358E8 + (M2C_FIELD(arg2, s32 *, 0x38) * 0x5C)) == 0) {
        goto block_4;
    }
block_3:
    return 0U;
block_4:
    temp_r0 = M2C_FIELD(arg2, s32 *, 0x34);
    if (temp_r0 >= 8) {
        goto block_8;
    }
    if (temp_r0 >= 6) {
        goto block_11;
    }
    if (temp_r0 >= 3) {
        goto block_10;
    }
    goto block_28;
block_8:
    if (temp_r0 >= 0xA) {
        goto block_28;
    }
    goto block_12;
block_10:
    M2C_FIELD(arg2, s8 *, 0x74) = 1;
    goto block_28;
block_11:
    M2C_FIELD(arg2, s32 *, 0x68) = (s32) M2C_FIELD(arg2, s32 *, 0x2C4);
    M2C_FIELD(arg2, s32 *, 0x6C) = (s32) M2C_FIELD(arg2, s32 *, 0x2C8);
    temp_r3_2 = M2C_FIELD(arg2, s32 *, 0x68) - 0x20;
    M2C_FIELD(arg2, s32 *, 0x50) = temp_r3_2;
    M2C_FIELD(arg2, s32 *, 0x54) = temp_r3_2;
    M2C_FIELD(arg2, s32 *, 0x44) = (s32) (M2C_FIELD(arg2, s32 *, 0x44) + 1);
    M2C_FIELD(arg2, s32 *, 0x34) = 8;
    goto block_28;
block_12:
    temp_r4 = M2C_FIELD(arg2, s32 *, 0x44);
    if ((s8) M2C_FIELD((arg2 + temp_r4), u8 *, 0x80) == 0) {
        goto block_20;
    }
    temp_r0_2 = M2C_FIELD(arg2, s32 *, 0x50);
    var_r5 = 0x19000;
    if (temp_r0_2 >= 0x19000) {
        goto block_15;
    }
    *((s32 *) &var_r5) = temp_r0_2;
block_15:
    memcpy(M2C_FIELD((arg2 + (M2C_FIELD(lbl_8038614C, s32 *, 0x44) * 4)), s32 *, 0xC0) + (M2C_FIELD(arg2, s32 *, 0x5C) * 0x19000), M2C_FIELD(arg2, s32 *, 0x78), var_r5, lbl_8038614C);
    temp_r4_2 = M2C_FIELD(arg2, s32 *, 0x5C) + 1;
    M2C_FIELD(arg2, s32 *, 0x5C) = temp_r4_2;
    if (temp_r4_2 < (s32) M2C_FIELD((arg2 + (M2C_FIELD(arg2, s32 *, 0x44) * 4)), s32 *, 0x1C0)) {
        goto block_17;
    }
    M2C_FIELD(arg2, s32 *, 0x5C) = 0;
block_17:
    temp_r0_3 = M2C_FIELD(arg2, s32 *, 0x50);
    var_r3_2 = 0x19000;
    if (temp_r0_3 >= 0x19000) {
        goto block_19;
    }
    var_r3_2 = temp_r0_3;
block_19:
    M2C_FIELD(arg2, s32 *, 0x58) = (s32) (M2C_FIELD(arg2, s32 *, 0x58) + var_r3_2);
    goto block_23;
block_20:
    temp_r6 = M2C_FIELD(arg2, s32 *, 0x50);
    var_r5_2 = 0x19000;
    if (temp_r6 >= 0x19000) {
        goto block_22;
    }
    var_r5_2 = temp_r6;
block_22:
    memcpy(M2C_FIELD((arg2 + (temp_r4 * 4)), s32 *, 0xC0) + (M2C_FIELD(arg2, s32 *, 0x54) - temp_r6), M2C_FIELD(arg2, s32 *, 0x78), var_r5_2);
block_23:
    var_r4 = 0x19000;
    M2C_FIELD(((u8 *)&lbl_8029C640 + (M2C_FIELD(arg2, s32 *, 0x44) * 0x44)), s16 *, 0x38) = 3;
    *(temp_r31 + (M2C_FIELD(arg2, s32 *, 0x44) * 0x44)) = 0;
    temp_r0_4 = M2C_FIELD(arg2, s32 *, 0x50);
    if (temp_r0_4 >= 0x19000) {
        goto block_25;
    }
    var_r4 = temp_r0_4;
block_25:
    temp_r3_3 = (u8 *)&lbl_8029C640 + (M2C_FIELD(arg2, s32 *, 0x44) * 0x44);
    M2C_FIELD(temp_r3_3, s32 *, 0x14) = (s32) (M2C_FIELD(temp_r3_3, s32 *, 0x14) + var_r4);
    temp_r0_5 = M2C_FIELD(arg2, s32 *, 0x50) + 0xFFFE7000;
    M2C_FIELD(arg2, s32 *, 0x50) = temp_r0_5;
    if (temp_r0_5 >= 0) {
        goto block_27;
    }
    M2C_FIELD(arg2, s32 *, 0x50) = 0;
    M2C_FIELD(arg2, s32 *, 0x34) = 0xA;
    goto block_28;
block_27:
    M2C_FIELD(arg2, s32 *, 0x34) = 8;
block_28:
    var_r3 = 0;
block_29:
    return var_r3;
}
