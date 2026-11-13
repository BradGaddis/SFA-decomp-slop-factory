#include "types.h"

extern M2C_UNK fn_801818A4();                              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802D1C40;
__declspec(section ".data") extern M2C_UNK lbl_802D1CA0;
extern const f64 lbl_80388E58;
extern const f32 lbl_80388E6C;
extern f32 lbl_80388E70;

void fn_800A8774(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1) {
    s32 sp40;
    s32 sp14;
    s32 sp10;
    s16 spE;
    s16 spC;
    s16 sp8;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f30;
    f32 temp_f31;
    s32 temp_r19;
    s16 temp_r21;
    s16 var_r20;
    s32 temp_r17;
    s32 temp_r18;
    s32 temp_r31;
    s32 temp_r3;
    s32 var_r21;
    s32 var_r22;
    s32 var_r23;
    s32 var_r24;
    s32 var_r25;
    s32 var_r26;
    s32 var_r28;
    u32 temp_r0;
    u32 temp_r3_2;
    u32 var_r27;
    u32 var_r16;

    u32 saved_reg_r21;
    u32 saved_reg_r20;
    *((s32 *) &var_r20) = saved_reg_r20;
    var_r21 = saved_reg_r21;
    if (arg0 == 0) {
        goto block_52;
    }
    temp_f30 = M2C_FIELD(&lbl_802D1CA0, f32 *, 0x18);
    temp_f31 = M2C_FIELD(&lbl_802D1CA0, f32 *, 0x1C);
    M2C_FIELD(&lbl_802D1C40, f32 *, 0x20) = temp_f30;
    temp_r18 = M2C_FIELD(&lbl_802D1CA0, s32 *, 4);
    M2C_FIELD(&lbl_802D1C40, f32 *, 0x24) = temp_f31;
    sp40 = M2C_FIELD(&lbl_802D1CA0, s32 *, 8);
    temp_r31 = fn_8017528C();
    var_r28 = 0;
    var_r25 = 0;
loop_2:
    if ((var_r28 < 4) != 0) {
        goto block_7;
    }
    fn_801818A4();
    /* add `extern f32 fn_8017528C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_8017528C();
    if (var_r25 == 0) {
        goto block_7;
    }
    sp10 = temp_r31;
    sp14 = temp_r3 - temp_r31;
    if ((u32) M2C_FIELD(&lbl_802D1CA0, u32 *, 0) == 0U) {
        goto block_6;
    }
    fn_80176734(&sp10, 1, 1);
    goto block_7;
block_6:
    fn_80176990(&sp10, 1, 1);
block_7:
    var_r22 = sp40;
    var_r23 = temp_r18;
    var_r27 = arg0;
    var_r26 = 1;
    var_r16 = -1U;
    var_r24 = 0;
    goto loop_49;
block_8:
    if ((s32) temp_r0 == -1) {
        goto block_10;
    }
    goto block_11;
block_10:
    var_r23 = temp_r18;
    var_r24 += 1;
    var_r22 += M2C_FIELD(&lbl_802D1CA0, u8 *, 0x24);
    goto block_48;
block_11:
    sp8 = (s16) temp_r0;
    temp_r17 = temp_r0 & 0xE0000000;
  temp_r19 = (temp_r3_2 >> 0x10U) & 0x1FFF;
     temp_r3_2 = M2C_FIELD(var_r27, M2C_UNK *, 0);
    if (temp_r17 == 0x20000000) {
        goto block_23;
    }
    if (temp_r17 >= 0x20000000) {
        goto block_19;
    }
    if (temp_r17 == 0xC0000000) {
        goto block_28;
    }
    if (temp_r17 >= 0xC0000000) {
        goto block_17;
    }
    if (temp_r17 >= 0x80000001) {
        goto block_47;
    }
    goto block_42;
block_17:
    if (temp_r17 == 0) {
        goto block_23;
    }
    goto block_47;
block_19:
    if (temp_r17 == 0x60000000) {
        goto block_37;
    }
    if (temp_r17 >= 0x60000000) {
        goto block_47;
    }
    if (temp_r17 == 0x40000000) {
        goto block_31;
    }
    goto block_47;
block_23:
    if (var_r28 != 0) {
        goto block_27;
    }
    if (var_r26 == 0) {
        goto block_26;
    }
    fn_800A7708((u32) temp_r17, (u32) ((u8 *)&lbl_802D1CA0 + 0x27), ((s32)0), ((s32)0), ((s32)0));
    var_r26 = 0;
    var_r25 = 1;
block_26:
    fn_800A7478((u32) (s16) var_r23, (u32) (s16) var_r22, (u32) (s16) (((sp8 - 1) % 42) * 0x18), (u32) (s16) (((sp8 - 1) / 42) * 0x18), (u32) temp_r19, 0x18U, ((s32)0), ((s32)0), ((s32)0));
block_27:
    var_r23 = (s32) ((f32) var_r23 + (((f32) temp_r19 * M2C_FIELD(&lbl_802D1C40, f32 *, 0x20)) + (f32) (s8) M2C_FIELD(&lbl_802D1CA0, u8 *, 0x26)));
    goto block_47;
block_28:
    fn_800A70F4((s32) temp_r3_2, ((s32)0));
    if (var_r28 != 4) {
        goto block_30;
    }
    spE = 0;
    spC = sp8;
    fn_800A719C(var_r23, var_r22);
    fn_800A6738(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
block_30:
    var_r23 = (s8) M2C_FIELD(&lbl_802D1CA0, u8 *, 0x26) + (fn_800A7084(&sp8) + var_r23);
    goto block_47;
block_31:
    if (var_r28 != 1) {
        goto block_47;
    }
    if (var_r26 == 0) {
        goto block_34;
    }
    fn_800A7708((u32) temp_r17, (u32) ((u8 *)&lbl_802D1CA0 + 0x27), ((s32)0), ((s32)0), ((s32)0));
    var_r26 = 0;
    var_r25 = 1;
block_34:
    if ((u32) temp_r17 == var_r16) {
        goto block_36;
    }
    var_r21 = var_r23;
    var_r20 = (s16) (((f32) var_r22 - lbl_80388E6C) + (f32) M2C_FIELD(&lbl_802D1CA0, u8 *, 0x25));
block_36:
    M2C_FIELD(&lbl_802D1C40, f32 *, 0x20) = temp_f30;
    M2C_FIELD(&lbl_802D1C40, f32 *, 0x24) = temp_f31;
    temp_f2 = (f32) (((u32) M2C_FIELD(var_r27, M2C_UNK *, 0) >> 0x18U) & 0x1F);
    temp_r21 = (s16) ((temp_f2 * temp_f30) + (f32) var_r21);
    fn_800A7478((u32) temp_r21, (u32) var_r20, (u32) (s16) ((sp8 % 15) * 0xC), (u32) (s16) ((sp8 / 15) * 0xC), 0xCU, 0xCU, (f32) lbl_80388E58, temp_f2, ((s32)0));
    temp_f2_2 = M2C_FIELD(&lbl_802D1C40, f32 *, 0x20);
    M2C_FIELD(&lbl_802D1C40, f32 *, 0x20) = temp_f30;
    M2C_FIELD(&lbl_802D1C40, f32 *, 0x24) = temp_f31;
    var_r21 = (s32) ((lbl_80388E6C * temp_f2_2) + (f32) temp_r21);
    goto block_47;
block_37:
    if (var_r28 != 2) {
        goto block_41;
    }
    M2C_FIELD(&lbl_802D1C40, f32 *, 0x20) = (f32) lbl_80388E70;
    M2C_FIELD(&lbl_802D1C40, f32 *, 0x24) = (f32) lbl_80388E70;
    if (var_r26 == 0) {
        goto block_40;
    }
    fn_800A7708((u32) temp_r17, (u32) ((u8 *)&lbl_802D1CA0 + 0x27), ((s32)0), ((s32)0), ((s32)0));
    var_r26 = 0;
    var_r25 = 1;
block_40:
    fn_800A7478((u32) (s16) var_r23, (u32) (s16) var_r22, (u32) (s16) ((sp8 % 42) * 0x18), (u32) (s16) ((sp8 / 42) * 0x18), (u32) temp_r19, 0x18U, ((s32)0), ((s32)0), ((s32)0));
    M2C_FIELD(&lbl_802D1C40, f32 *, 0x20) = temp_f30;
    M2C_FIELD(&lbl_802D1C40, f32 *, 0x24) = temp_f31;
block_41:
    var_r23 = temp_r19 + ((s8) M2C_FIELD(&lbl_802D1CA0, u8 *, 0x26) + var_r23);
    goto block_47;
block_42:
    if (var_r28 != 3) {
        goto block_46;
    }
    if (var_r26 == 0) {
        goto block_45;
    }
    fn_800A7708((u32) temp_r17, (u32) ((u8 *)&lbl_802D1CA0 + 0x27), ((s32)0), ((s32)0), ((s32)0));
    var_r26 = 0;
    var_r25 = 1;
block_45:
    fn_800A7478((u32) (s16) var_r23, (u32) (s16) var_r22, (u32) (s16) ((sp8 % 13) * 0x10), (u32) (s16) ((sp8 / 13) * 0x18), 0x10U, 0x18U, ((s32)0), ((s32)0), ((s32)0));
block_46:
    var_r23 = (s32) ((f32) var_r23 + (((f32) temp_r19 * M2C_FIELD(&lbl_802D1C40, f32 *, 0x20)) + (f32) (s8) M2C_FIELD(&lbl_802D1CA0, u8 *, 0x26)));
block_47:
    var_r16 = (u32) temp_r17;
block_48:
    var_r27 += 4;
loop_49:
    temp_r0 = M2C_FIELD(var_r27, M2C_UNK *, 0);
    if (temp_r0 == 0) {
        goto block_51;
    }
    if (var_r24 < (s32) arg1) {
        goto block_8;
    }
block_51:
    var_r28 += 1;
    if (var_r28 < 5) {
        goto loop_2;
    }
block_52:
    return;
}
