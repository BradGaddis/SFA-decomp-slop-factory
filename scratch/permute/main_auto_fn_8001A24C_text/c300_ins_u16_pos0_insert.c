#include "types.h"

extern s32 fn_8013CA64();                       /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802995B0;
__declspec(section ".data") extern M2C_UNK lbl_8029C640;
__declspec(section ".data") extern M2C_UNK lbl_803358E8;
extern s32 lbl_80385AFC;
extern s32 lbl_80385C40;
extern s32 lbl_80385C4C;
extern s32 lbl_80385C50;
extern s32 lbl_80385C54;

u32 fn_8001A24C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    u16 s0;
    M2C_UNK *var_r30_3;
    s16 temp_r0;
    s32 temp_r0_2;
    s32 temp_r31;
    s32 temp_r3_2;
    s32 temp_r4_3;
    s32 temp_r4_4;
    s32 var_r28;
    s32 var_r30;
    s32 var_r30_2;
    s32 var_r31;
    s32 var_r7;
    u32 temp_r4;
    u32 temp_r4_2;
    void *temp_r29;
    void *temp_r29_2;
    void *temp_r29_3;
    void *temp_r3;

    if ((s32) lbl_80385C50 != 0) {
        goto block_29;
    }
    temp_r31 = lbl_80385C4C;
    var_r28 = temp_r31 - 1;
    if (var_r28 >= 0) {
        goto block_3;
    }
    var_r28 = 0x5F;
block_3:
    temp_r4 = var_r28 * 0x44;
    temp_r29 = (u8 *)&lbl_8029C640 + temp_r4;
    if ((s16) M2C_FIELD(temp_r29, s16 *, 0x38) == 2) {
        goto block_11;
    }
    if ((s16) M2C_FIELD(temp_r29, s16 *, 0x3C) != 1) {
        goto block_11;
    }
    var_r30 = 0;
    if (((s32 (*)(s32)) M2C_FIELD(temp_r29, s32 (**)(s32), 8)) == NULL) {
        goto block_7;
    }
    fn_80135BAC((u32) &lbl_802995B0, temp_r4);
    var_r30 = M2C_FIELD(temp_r29, s32 (**)(s32), 8)(var_r28);
    fn_80135BAC((u32) &lbl_802995B0, (u32) &lbl_802995B0);
block_7:
    if (var_r30 != 0) {
        goto block_9;
    }
    M2C_FIELD(temp_r29, s16 *, 0x3C) = 3;
    M2C_FIELD(temp_r29, s32 *, 0x10) = -1;
    lbl_80385C40 -= 1;
    goto block_34;
block_9:
    if (var_r30 >= 0) {
        goto block_34;
    }
    M2C_FIELD(temp_r29, s16 *, 0x3C) = -1;
    M2C_FIELD(temp_r29, s32 *, 0x10) = -1;
    lbl_80385C40 -= 1;
    goto block_34;
block_11:
    temp_r3 = (u8 *)&lbl_8029C640 + (temp_r31 * 0x44);
    if ((s16) M2C_FIELD(temp_r3, s16 *, 0x38) == 1) {
        goto block_13;
    }
    if ((s16) M2C_FIELD(temp_r3, s16 *, 0x3C) != 1) {
        goto block_34;
    }
block_13:
    if ((s32) lbl_80385C40 > 0) {
        goto block_15;
    }
    var_r30_2 = -1;
    goto block_27;
block_15:
    if (temp_r31 < 0) {
        goto block_17;
    }
    if (temp_r31 < 0x60) {
        goto block_18;
    }
block_17:
    var_r30_2 = -2;
    goto block_27;
block_18:
    temp_r4_2 = temp_r31 * 0x44;
    temp_r29_2 = (u8 *)&lbl_8029C640 + temp_r4_2;
    temp_r0 = M2C_FIELD(temp_r29_2, s16 *, 0x38);
    if (temp_r0 == 1) {
        goto block_26;
    }
    if (temp_r0 == 2) {
        goto block_26;
    }
    var_r30_2 = 0;
    if (((s32 (*)(s32)) M2C_FIELD(temp_r29_2, s32 (**)(s32), 8)) == NULL) {
        goto block_22;
    }
    fn_80135BAC((u32) &lbl_802995B0, temp_r4_2);
    var_r30_2 = M2C_FIELD(temp_r29_2, s32 (**)(s32), 8)(temp_r31);
    fn_80135BAC((u32) &lbl_802995B0, (u32) &lbl_802995B0);
block_22:
    if (var_r30_2 != 0) {
        goto block_24;
    }
    M2C_FIELD(temp_r29_2, s16 *, 0x3C) = 3;
    M2C_FIELD(temp_r29_2, s32 *, 0x10) = -1;
    lbl_80385C40 -= 1;
    goto block_27;
block_24:
    if (var_r30_2 >= 0) {
        goto block_27;
    }
    M2C_FIELD(temp_r29_2, s16 *, 0x3C) = -1;
    M2C_FIELD(temp_r29_2, s32 *, 0x10) = -1;
    lbl_80385C40 -= 1;
    goto block_27;
block_26:
    var_r30_2 = fn_80019F64((u32) temp_r31, temp_r4_2);
block_27:
    lbl_80385C54 = var_r30_2;
    temp_r0_2 = lbl_80385C4C + 1;
    lbl_80385C4C = temp_r0_2;
    if (temp_r0_2 < 0x60) {
        goto block_34;
    }
    lbl_80385C4C = 0;
    goto block_34;
block_29:
    var_r7 = lbl_80385C4C - 1;
    if (var_r7 >= 0) {
        goto block_31;
    }
    var_r7 = 0x5F;
block_31:
    temp_r29_3 = (u8 *)&lbl_8029C640 + (var_r7 * 0x44);
    if ((s16) M2C_FIELD(temp_r29_3, s16 *, 0x3A) == 1) {
        goto block_33;
    }
    goto block_34;
block_33:
    fn_80194EF4(M2C_FIELD(temp_r29_3, u32 *, 0x10), M2C_FIELD(temp_r29_3, s32 *, 0) + M2C_FIELD(temp_r29_3, s32 *, 0x1C), M2C_FIELD(temp_r29_3, u32 *, 0x20));
    M2C_FIELD(temp_r29_3, s16 *, 0x3A) = 2;
block_34:
    var_r31 = 0;
    var_r30_3 = &lbl_8029C640;
loop_35:
    temp_r3_2 = M2C_FIELD(var_r30_3, s32 *, 0x10);
    if (temp_r3_2 < 0) {
        goto block_41;
    }
    M2C_FIELD(var_r30_3, s32 *, 0x40) = fn_801953FC(temp_r3_2);
    if (fn_801953FC(M2C_FIELD(var_r30_3, s32 *, 0x10)) == 0) {
        goto block_38;
    }
    temp_r4_3 = M2C_FIELD(var_r30_3, s32 *, 0x10);
    M2C_FIELD(var_r30_3, s32 *, 0x24) = fn_8013CA64((u8 *)&lbl_803358E8 + (temp_r4_3 * 0x5C), temp_r4_3);
block_38:
    temp_r4_4 = M2C_FIELD(var_r30_3, s32 *, 0x2C);
    if (temp_r4_4 <= 0) {
        goto block_40;
    }
    M2C_FIELD(var_r30_3, s32 *, 0x28) = (s32) (M2C_FIELD(var_r30_3, s32 *, 0x28) + temp_r4_4);
    M2C_FIELD(var_r30_3, s32 *, 0x2C) = 0;
block_40:
    M2C_FIELD(var_r30_3, s32 *, 0x18) = (s32) (M2C_FIELD(var_r30_3, s32 *, 0x28) + M2C_FIELD(var_r30_3, s32 *, 0x24));
    M2C_FIELD(var_r30_3, s32 *, 0x34) = DVDGetCommandBlockStatus((u8 *)&lbl_803358E8 + (M2C_FIELD(var_r30_3, s32 *, 0x10) * 0x5C));
    M2C_FIELD(var_r30_3, s32 *, 0x30) = (s32) (M2C_FIELD(var_r30_3, s32 *, 0x30) + lbl_80385AFC);
block_41:
    var_r31 += 1;
    var_r30_3 += 0x44;
    if (var_r31 < 0x60) {
        goto loop_35;
    }
    return (u32) lbl_80385C50;
}