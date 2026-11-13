#include "types.h"

extern M2C_UNK memset();            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8021B150;
__declspec(section ".data") extern M2C_UNK lbl_802981A8;

u32 fn_801E167C(u32 arg0) {
    f32 temp_f2;
    s32 *temp_r3_11;
    s32 *temp_r3_18;
    s32 *temp_r3_25;
    s32 *temp_r3_2;
    s32 *temp_r3_32;
    s32 *temp_r3_39;
    s32 *temp_r3_3;
    s32 *temp_r3_46;
    s32 *temp_r3_53;
    s32 *var_r29;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r0_6;
    s32 temp_r0_7;
    s32 temp_r0_8;
    s32 temp_r23_2;
    s32 temp_r25_2;
    s32 temp_r27;
    s32 temp_r3;
    s32 temp_r4_4;
    s32 temp_ret_4;
    s32 var_r0;
    s32 var_r23;
    s32 var_r24;
    s32 var_r24_2;
    s32 var_r24_3;
    s32 var_r24_4;
    s32 var_r24_5;
    s32 var_r24_6;
    s32 var_r24_7;
    s32 var_r27;
    s32 var_r3;
    s32 var_r3_2;
    s32 var_r4;
    u32 temp_r23;
    u32 temp_r23_3;
    u32 temp_r23_4;
    u32 temp_r23_5;
    u32 temp_r23_6;
    u32 temp_r23_7;
    u32 temp_r23_8;
    u32 temp_r24;
    u32 temp_r24_2;
    u32 temp_r25;
    u32 temp_r3_10;
    u32 temp_r3_12;
    u32 temp_r3_14;
    u32 temp_r3_17;
    u32 temp_r3_19;
    u32 temp_r3_21;
    u32 temp_r3_24;
    u32 temp_r3_26;
    u32 temp_r3_28;
    u32 temp_r3_31;
    u32 temp_r3_33;
    u32 temp_r3_35;
    u32 temp_r3_38;
    u32 temp_r3_40;
    u32 temp_r3_42;
    u32 temp_r3_45;
    u32 temp_r3_47;
    u32 temp_r3_49;
    u32 temp_r3_4;
    u32 temp_r3_52;
    u32 temp_r3_5;
    u32 temp_r3_7;
    u32 temp_r5;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 var_r4_2;
    u32 var_r4_3;
    u32 var_r4_4;
    u32 var_r4_5;
    u32 var_r4_6;
    u32 var_r4_7;
    u32 var_r4_8;
    void **temp_r3_15;
    void **temp_r3_16;
    void **temp_r3_22;
    void **temp_r3_23;
    void **temp_r3_29;
    void **temp_r3_30;
    void **temp_r3_36;
    void **temp_r3_37;
    void **temp_r3_43;
    void **temp_r3_44;
    void **temp_r3_50;
    void **temp_r3_51;
    void **temp_r3_8;
    void **temp_r3_9;
    void *temp_r3_13;
    void *temp_r3_20;
    void *temp_r3_27;
    void *temp_r3_34;
    void *temp_r3_41;
    void *temp_r3_48;
    void *temp_r3_6;
    void *temp_r4;
    void *temp_r4_10;
    void *temp_r4_11;
    void *temp_r4_12;
    void *temp_r4_13;
    void *temp_r4_14;
    void *temp_r4_15;
    void *temp_r4_16;
    void *temp_r4_2;
    void *temp_r4_3;
    void *temp_r4_5;
    void *temp_r4_6;
    void *temp_r4_7;
    void *temp_r4_8;
    void *temp_r4_9;

    if (arg0 != 0) {
        goto block_2;
    }
    fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x18C), ((s32)0));
    return 0U;
block_2:
    temp_r3 = M2C_FIELD(arg0, s32 *, 0x24);
    var_r0 = 1;
    if (temp_r3 == 0) {
        goto block_5;
    }
    if (temp_r3 == 3) {
        goto block_5;
    }
    fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x168), ((s32)0));
    var_r0 = 0;
block_5:
    if (var_r0 == 1) {
        goto block_7;
    }
    return 0U;
block_7:
    temp_r3_2 = (int *) (fn_801E420C());
    var_r3 = 0;
    var_r29 = temp_r3_2 + 0x6C;
    if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0x70) == 0) {
        goto block_16;
    }
    var_r29 = temp_r3_2 + 0x324;
    var_r3 = 1;
    if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0x328) == 0) {
        goto block_16;
    }
    var_r29 = temp_r3_2 + 0x5DC;
    var_r3 = 2;
    if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0x5E0) == 0) {
        goto block_16;
    }
    var_r29 = temp_r3_2 + 0x894;
    var_r3 = 3;
    if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0x898) == 0) {
        goto block_16;
    }
    var_r29 = temp_r3_2 + 0xB4C;
    var_r3 = 4;
    if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xB50) == 0) {
        goto block_16;
    }
    var_r29 = temp_r3_2 + 0xE04;
    var_r3 = 5;
    if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xE08) == 0) {
        goto block_16;
    }
    var_r29 = temp_r3_2 + 0x10BC;
    var_r3 = 6;
    if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0x10C0) == 0) {
        goto block_16;
    }
    var_r29 = temp_r3_2 + 0x1374;
    var_r3 = 7;
    if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0x1378) == 0) {
        goto block_16;
    }
    var_r3 = 8;
block_16:
    if (var_r3 != 8) {
        goto block_18;
    }
    fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x1B8), (s32) (u32) (u64) fn_801E3E14(-0xB));
    return 0U;
block_18:
    temp_r3_3 = (int *) (fn_801E420C());
    var_r4 = 0;
    if ((u32) M2C_FIELD(arg0, u32 *, 0x18) != 0U) {
        goto block_23;
    }
    if ((u32) M2C_FIELD(temp_r3_3, u32 *, 0x28) != 0U) {
        goto block_21;
    }
    var_r4 = -1;
block_21:
    if ((u32) M2C_FIELD(temp_r3_3, u32 *, 0x2C) != 0U) {
        goto block_23;
    }
    var_r4 = -1;
block_23:
    if (var_r4 != -1) {
        goto block_25;
    }
    fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x208), var_r4);
    return 0U;
block_25:
    if (var_r29 == NULL) {
        goto block_27;
    }
    memset(var_r29, 0, 0x2B8);
block_27:
    M2C_FIELD(var_r29, u32 *, 0x200) = (u32) M2C_FIELD(arg0, u32 *, 0x18);
    M2C_FIELD(var_r29, s32 *, 0x204) = (s32) M2C_FIELD(arg0, s32 *, 0x1C);
    M2C_FIELD(var_r29, u32 *, 0x208) = (u32) M2C_FIELD(arg0, u32 *, 0x18);
    M2C_FIELD(var_r29, s32 *, 0x20C) = 0;
    M2C_FIELD(var_r29, s32 *, 0x210) = 0;
    if (0 >= 0x20) {
        goto block_29;
    }
    M2C_FIELD(var_r29, s32 *, 0x214) = 0;
    M2C_FIELD(var_r29, s32 *, 0x218) = 0;
    M2C_FIELD(var_r29, s32 *, 0x21C) = 0;
    M2C_FIELD(var_r29, s32 *, 0x220) = 0;
    M2C_FIELD(var_r29, s32 *, 0x224) = 0;
    M2C_FIELD(var_r29, s32 *, 0x228) = 0;
    M2C_FIELD(var_r29, s32 *, 0x22C) = 0;
    M2C_FIELD(var_r29, s32 *, 0x230) = 0;
    M2C_FIELD(var_r29, s32 *, 0x234) = 0;
    M2C_FIELD(var_r29, s32 *, 0x238) = 0;
    M2C_FIELD(var_r29, s32 *, 0x23C) = 0;
    M2C_FIELD(var_r29, s32 *, 0x240) = 0;
    M2C_FIELD(var_r29, s32 *, 0x244) = 0;
    M2C_FIELD(var_r29, s32 *, 0x248) = 0;
    M2C_FIELD(var_r29, s32 *, 0x24C) = 0;
    M2C_FIELD(var_r29, s32 *, 0x250) = 0;
    M2C_FIELD(var_r29, s32 *, 0x254) = 0;
    M2C_FIELD(var_r29, s32 *, 0x258) = 0;
    M2C_FIELD(var_r29, s32 *, 0x25C) = 0;
    M2C_FIELD(var_r29, s32 *, 0x260) = 0;
    M2C_FIELD(var_r29, s32 *, 0x264) = 0;
    M2C_FIELD(var_r29, s32 *, 0x268) = 0;
    M2C_FIELD(var_r29, s32 *, 0x26C) = 0;
    M2C_FIELD(var_r29, s32 *, 0x270) = 0;
    M2C_FIELD(var_r29, s32 *, 0x274) = 0;
    M2C_FIELD(var_r29, s32 *, 0x278) = 0;
    M2C_FIELD(var_r29, s32 *, 0x27C) = 0;
    M2C_FIELD(var_r29, s32 *, 0x280) = 0;
    M2C_FIELD(var_r29, s32 *, 0x284) = 0;
    M2C_FIELD(var_r29, s32 *, 0x288) = 0;
    M2C_FIELD(var_r29, s32 *, 0x28C) = 0;
    M2C_FIELD(var_r29, s32 *, 0x290) = 0;
block_29:
    M2C_FIELD(var_r29, s32 *, 0xC) = (s32) M2C_FIELD(arg0, s32 *, 0);
    M2C_FIELD(var_r29, s32 *, 0x10) = (s32) M2C_FIELD(arg0, s32 *, 4);
    M2C_FIELD(var_r29, s32 *, 0x14) = (s32) M2C_FIELD(arg0, s32 *, 8);
    M2C_FIELD(var_r29, s32 *, 0x18) = (s32) M2C_FIELD(arg0, s32 *, 0xC);
    M2C_FIELD(var_r29, s32 *, 0x1C) = (s32) M2C_FIELD(arg0, s32 *, 0x10);
    M2C_FIELD(var_r29, s32 *, 0x20) = (s32) M2C_FIELD(arg0, s32 *, 0x14);
    M2C_FIELD(var_r29, u32 *, 0x24) = (u32) M2C_FIELD(arg0, u32 *, 0x18);
    M2C_FIELD(var_r29, s32 *, 0x28) = (s32) M2C_FIELD(arg0, s32 *, 0x1C);
    M2C_FIELD(var_r29, s32 *, 0x2C) = (s32) M2C_FIELD(arg0, s32 *, 0x20);
    M2C_FIELD(var_r29, s32 *, 0x30) = (s32) M2C_FIELD(arg0, s32 *, 0x24);
    temp_r5 = M2C_FIELD(arg0, u32 *, 0x28);
    M2C_FIELD(var_r29, u32 *, 0x34) = temp_r5;
    M2C_FIELD(var_r29, s32 *, 0x38) = (s32) M2C_FIELD(arg0, s32 *, 0x2C);
    temp_ret = fn_801E27F4((u32) var_r29, arg0, temp_r5, ((s32)0), ((s32)0), ((s32)0));
    temp_r3_4 = temp_ret;
    M2C_FIELD(var_r29, u32 *, 0x40) = temp_r3_4;
    if ((u32) M2C_FIELD(var_r29, u32 *, 0x40) != 0) {
        goto block_54;
    }
    fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x244), (s32) (u32) (u64) temp_ret);
    if (var_r29 == NULL) {
        goto block_53;
    }
    fn_801E4588(var_r29);
    M2C_FIELD(var_r29, s32 *, 4) = 0;
    fn_801E0D0C(var_r29);
    temp_r3_5 = M2C_FIELD(var_r29, u32 *, 0xAC);
    if (temp_r3_5 == 0U) {
        goto block_33;
    }
    fn_801E1178((s32) temp_r3_5);
block_33:
    temp_r3_6 = M2C_FIELD(var_r29, void **, 0x4C);
    if (temp_r3_6 == NULL) {
        goto block_35;
    }
    fn_801A8644(temp_r3_6);
block_35:
    temp_r3_7 = M2C_FIELD(var_r29, u32 *, 0x44);
    if (temp_r3_7 == 0U) {
        goto block_37;
    }
    fn_801E088C((s32) temp_r3_7);
block_37:
    temp_r3_8 = M2C_FIELD(var_r29, void ***, 0x1D4);
    if (temp_r3_8 == NULL) {
        goto block_39;
    }
    temp_r4 = *temp_r3_8;
    M2C_FIELD(temp_r4, M2C_UNK (**)(void *), 0xC)(temp_r4);
block_39:
    temp_r3_9 = M2C_FIELD(var_r29, void ***, 0x1F4);
    if (temp_r3_9 == NULL) {
        goto block_41;
    }
    temp_r4_2 = *temp_r3_9;
    M2C_FIELD(temp_r4_2, M2C_UNK (**)(void *), 0xC)(temp_r4_2);
block_41:
    temp_r3_10 = M2C_FIELD(var_r29, u32 *, 0x40);
    if (temp_r3_10 == 0) {
        goto block_44;
    }
    if (fn_801D71A0(temp_r3_10) == 0) {
        goto block_44;
    }
    fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0xE4), (s32) (u32) (u64) fn_801E3E14(-0x132));
block_44:
    var_r4_2 = (u32) (u64) fn_801E5BFC((u32) (var_r29 + 0x294));
    var_r24 = 0;
loop_45:
    temp_r0 = 0x1F - var_r24;
    temp_r23 = M2C_FIELD(&var_r29[temp_r0], u32 *, 0x214);
    if (temp_r23 == 0U) {
        goto block_49;
    }
    if ((u32) M2C_FIELD(var_r29, u32 *, 0x200) != 0U) {
        goto block_48;
    }
    temp_r3_11 = (int *) (fn_801E420C());
    var_r4_2 = (u32) M2C_FIELD(temp_r3_11, u64 (**)(s32, u32), 0x2C)(M2C_FIELD(temp_r3_11, s32 *, 0x30), temp_r23);
block_48:
    M2C_FIELD(var_r29, s32 *, 0x210) = (s32) (M2C_FIELD(var_r29, s32 *, 0x210) - 1);
    M2C_FIELD(&var_r29[temp_r0], s32 *, 0x214) = 0;
block_49:
    var_r24 += 1;
    if (var_r24 < 0x20) {
        goto loop_45;
    }
    if ((s32) M2C_FIELD(var_r29, s32 *, 0x210) == 0) {
        goto block_52;
    }
    fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x104), (s32) var_r4_2);
block_52:
    memset(var_r29, 0, 0x2B8);
    M2C_FIELD(var_r29, s32 *, 4) = 0;
    M2C_FIELD(var_r29, s32 *, 0) = (s32) &lbl_802981A8;
block_53:
    return 0U;
block_54:
    temp_r4_3 = M2C_FIELD(var_r29, void **, 0x17C);
    if (temp_r4_3 != NULL) {
        goto block_56;
    }
    fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x268), (s32) temp_r4_3);
    goto block_60;
block_56:
    temp_r27 = M2C_FIELD(var_r29, s32 *, 0x1C);
    temp_r25 = M2C_FIELD(temp_r4_3, u32 *, 8);
    temp_r24 = M2C_FIELD(temp_r4_3, u32 *, 0);
    if ((s32) M2C_FIELD(temp_r4_3, s32 *, 4) >= (s32) ((temp_r27 + 3) * temp_r25)) {
        goto block_58;
    }
    fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x2A0), (s32) temp_r4_3);
    goto block_60;
block_58:
    if (fn_801E3EE8() != 1) {
        goto block_60;
    }
    fn_801D5984(M2C_FIELD(var_r29, u32 *, 0x40), temp_r24, temp_r27 + 3, temp_r25);
block_60:
    var_r3_2 = M2C_FIELD(arg0, s32 *, 0x14);
    temp_r4_4 = M2C_FIELD(arg0, s32 *, 0);
    temp_r0_2 = M2C_FIELD(arg0, s32 *, 4);
    if (var_r3_2 > 0) {
        goto block_62;
    }
    var_r3_2 = 1;
block_62:
    if (temp_r4_4 != 2) {
        goto block_64;
    }
    var_r27 = var_r3_2 * (((temp_r0_2 / 16384) + M2C_CARRY) << 0xB);
    goto block_67;
block_64:
    if (temp_r4_4 != 3) {
        goto block_66;
    }
    var_r27 = var_r3_2 * (((temp_r0_2 / 16384) + M2C_CARRY) << 0xB);
    goto block_67;
block_66:
    var_r27 = var_r3_2 * (((temp_r0_2 / 16384) + M2C_CARRY) << 0xB);
block_67:
    temp_r24_2 = M2C_FIELD(var_r29, u32 *, 0x40);
    temp_r23_2 = M2C_FIELD(temp_r3_2, s32 *, 0xC);
    temp_r25_2 = M2C_FIELD(temp_r3_2, s32 *, 8);
    fn_801D95B8(temp_r24_2, 8U, 0U);
    fn_801D95B8(temp_r24_2, 1U, 1U);
    fn_801D95B8(temp_r24_2, 0U, 0U);
    fn_801D95B8(temp_r24_2, 0x17U, 4U);
    temp_f2 = M2C_FIELD(&lbl_8021B150, f32 *, 0x2DC) + (f32) (temp_r25_2 * temp_r23_2 * 0x3E8);
    var_r23 = (s32) temp_f2;
    if (!((f32) var_r23 > temp_f2)) {
        goto block_69;
    }
    var_r23 -= 1;
block_69:
    fn_801D95B8(temp_r24_2, 0x2DU, (u32) var_r23);
    fn_801D95B8(temp_r24_2, 0x2CU, (u32) var_r23);
    fn_801D95B8(temp_r24_2, 0x2AU, (u32) var_r23);
    fn_801D95B8(temp_r24_2, 0xFU, 2U);
    fn_801D95B8(temp_r24_2, 0x33U, 0U);
    fn_801D95B8(temp_r24_2, 0xEU, 0U);
    fn_801D95B8(temp_r24_2, 0x1CU, 0U);
    fn_801D5C94((s32) temp_r24_2, 5, 0);
    temp_ret_2 = fn_801AA304(M2C_FIELD(var_r29, u32 *, 0x1D8), M2C_FIELD(var_r29, u32 *, 0x1DC), M2C_FIELD(var_r29, u32 *, 0x1E0));
    M2C_FIELD(var_r29, void ***, 0x1D4) = (void **) (temp_ret_2);
    if ((void **) M2C_FIELD(var_r29, void ***, 0x1D4) != NULL) {
        goto block_94;
    }
    fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x2E0), (s32) (u32) (u64) temp_ret_2);
    if (var_r29 == NULL) {
        goto block_93;
    }
    fn_801E4588(var_r29);
    M2C_FIELD(var_r29, s32 *, 4) = 0;
    fn_801E0D0C(var_r29);
    temp_r3_12 = M2C_FIELD(var_r29, u32 *, 0xAC);
    if (temp_r3_12 == 0U) {
        goto block_73;
    }
    fn_801E1178((s32) temp_r3_12);
block_73:
    temp_r3_13 = M2C_FIELD(var_r29, void **, 0x4C);
    if (temp_r3_13 == NULL) {
        goto block_75;
    }
    fn_801A8644(temp_r3_13);
block_75:
    temp_r3_14 = M2C_FIELD(var_r29, u32 *, 0x44);
    if (temp_r3_14 == 0U) {
        goto block_77;
    }
    fn_801E088C((s32) temp_r3_14);
block_77:
    temp_r3_15 = M2C_FIELD(var_r29, void ***, 0x1D4);
    if (temp_r3_15 == NULL) {
        goto block_79;
    }
    temp_r4_5 = *temp_r3_15;
    M2C_FIELD(temp_r4_5, M2C_UNK (**)(void *), 0xC)(temp_r4_5);
block_79:
    temp_r3_16 = M2C_FIELD(var_r29, void ***, 0x1F4);
    if (temp_r3_16 == NULL) {
        goto block_81;
    }
    temp_r4_6 = *temp_r3_16;
    M2C_FIELD(temp_r4_6, M2C_UNK (**)(void *), 0xC)(temp_r4_6);
block_81:
    temp_r3_17 = M2C_FIELD(var_r29, u32 *, 0x40);
    if (temp_r3_17 == 0) {
        goto block_84;
    }
    if (fn_801D71A0(temp_r3_17) == 0) {
        goto block_84;
    }
    fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0xE4), (s32) (u32) (u64) fn_801E3E14(-0x132));
block_84:
    var_r4_3 = (u32) (u64) fn_801E5BFC((u32) (var_r29 + 0x294));
    var_r24_2 = 0;
loop_85:
    temp_r0_3 = 0x1F - var_r24_2;
    temp_r23_3 = M2C_FIELD(&var_r29[temp_r0_3], u32 *, 0x214);
    if (temp_r23_3 == 0U) {
        goto block_89;
    }
    if ((u32) M2C_FIELD(var_r29, u32 *, 0x200) != 0U) {
        goto block_88;
    }
    temp_r3_18 = (int *) (fn_801E420C());
    var_r4_3 = (u32) M2C_FIELD(temp_r3_18, u64 (**)(s32, u32), 0x2C)(M2C_FIELD(temp_r3_18, s32 *, 0x30), temp_r23_3);
block_88:
    M2C_FIELD(var_r29, s32 *, 0x210) = (s32) (M2C_FIELD(var_r29, s32 *, 0x210) - 1);
    M2C_FIELD(&var_r29[temp_r0_3], s32 *, 0x214) = 0;
block_89:
    var_r24_2 += 1;
    if (var_r24_2 < 0x20) {
        goto loop_85;
    }
    if ((s32) M2C_FIELD(var_r29, s32 *, 0x210) == 0) {
        goto block_92;
    }
    fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x104), (s32) var_r4_3);
block_92:
    memset(var_r29, 0, 0x2B8);
    M2C_FIELD(var_r29, s32 *, 4) = 0;
    M2C_FIELD(var_r29, s32 *, 0) = (s32) &lbl_802981A8;
block_93:
    return 0U;
block_94:
    temp_ret_3 = fn_801A94D4(0U, 0U);
    M2C_FIELD(var_r29, void ***, 0x1F4) = (void **) (temp_ret_3);
    if ((void **) M2C_FIELD(var_r29, void ***, 0x1F4) != NULL) {
        goto block_119;
    }
    fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x304), (s32) (u32) (u64) temp_ret_3);
    if (var_r29 == NULL) {
        goto block_118;
    }
    fn_801E4588(var_r29);
    M2C_FIELD(var_r29, s32 *, 4) = 0;
    fn_801E0D0C(var_r29);
    temp_r3_19 = M2C_FIELD(var_r29, u32 *, 0xAC);
    if (temp_r3_19 == 0U) {
        goto block_98;
    }
    fn_801E1178((s32) temp_r3_19);
block_98:
    temp_r3_20 = M2C_FIELD(var_r29, void **, 0x4C);
    if (temp_r3_20 == NULL) {
        goto block_100;
    }
    fn_801A8644(temp_r3_20);
block_100:
    temp_r3_21 = M2C_FIELD(var_r29, u32 *, 0x44);
    if (temp_r3_21 == 0U) {
        goto block_102;
    }
    fn_801E088C((s32) temp_r3_21);
block_102:
    temp_r3_22 = M2C_FIELD(var_r29, void ***, 0x1D4);
    if (temp_r3_22 == NULL) {
        goto block_104;
    }
    temp_r4_7 = *temp_r3_22;
    M2C_FIELD(temp_r4_7, M2C_UNK (**)(void *), 0xC)(temp_r4_7);
block_104:
    temp_r3_23 = M2C_FIELD(var_r29, void ***, 0x1F4);
    if (temp_r3_23 == NULL) {
        goto block_106;
    }
    temp_r4_8 = *temp_r3_23;
    M2C_FIELD(temp_r4_8, M2C_UNK (**)(void *), 0xC)(temp_r4_8);
block_106:
    temp_r3_24 = M2C_FIELD(var_r29, u32 *, 0x40);
    if (temp_r3_24 == 0) {
        goto block_109;
    }
    if (fn_801D71A0(temp_r3_24) == 0) {
        goto block_109;
    }
    fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0xE4), (s32) (u32) (u64) fn_801E3E14(-0x132));
block_109:
    var_r4_4 = (u32) (u64) fn_801E5BFC((u32) (var_r29 + 0x294));
    var_r24_3 = 0;
loop_110:
    temp_r0_4 = 0x1F - var_r24_3;
    temp_r23_4 = M2C_FIELD(&var_r29[temp_r0_4], u32 *, 0x214);
    if (temp_r23_4 == 0U) {
        goto block_114;
    }
    if ((u32) M2C_FIELD(var_r29, u32 *, 0x200) != 0U) {
        goto block_113;
    }
    temp_r3_25 = (int *) (fn_801E420C());
    var_r4_4 = (u32) M2C_FIELD(temp_r3_25, u64 (**)(s32, u32), 0x2C)(M2C_FIELD(temp_r3_25, s32 *, 0x30), temp_r23_4);
block_113:
    M2C_FIELD(var_r29, s32 *, 0x210) = (s32) (M2C_FIELD(var_r29, s32 *, 0x210) - 1);
    M2C_FIELD(&var_r29[temp_r0_4], s32 *, 0x214) = 0;
block_114:
    var_r24_3 += 1;
    if (var_r24_3 < 0x20) {
        goto loop_110;
    }
    if ((s32) M2C_FIELD(var_r29, s32 *, 0x210) == 0) {
        goto block_117;
    }
    fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x104), (s32) var_r4_4);
block_117:
    memset(var_r29, 0, 0x2B8);
    M2C_FIELD(var_r29, s32 *, 4) = 0;
    M2C_FIELD(var_r29, s32 *, 0) = (s32) &lbl_802981A8;
block_118:
    return 0U;
block_119:
    M2C_FIELD(var_r29, s32 *, 0) = (s32) &lbl_802981A8;
    M2C_FIELD(var_r29, s32 *, 0x5C) = var_r27;
    M2C_FIELD(var_r29, s32 *, 0x3C) = 1;
    M2C_FIELD(var_r29, s32 *, 0x6C) = 0;
    M2C_FIELD(var_r29, s32 *, 8) = 0;
    M2C_FIELD(var_r29, s32 *, 0x50) = (s32) M2C_FIELD(arg0, s32 *, 0x20);
    M2C_FIELD(var_r29, s32 *, 0x54) = (s32) M2C_FIELD(arg0, s32 *, 0x20);
    if (fn_801D93E0((void *) temp_r3_4, 3, var_r29 + 0x48) == 0) {
        goto block_121;
    }
    M2C_FIELD(var_r29, s32 *, 0x48) = 0;
block_121:
    M2C_FIELD(var_r29, s32 *, 0x70) = 1;
    M2C_FIELD(var_r29, s8 *, 0x74) = 0;
    M2C_FIELD(var_r29, s8 *, 0x75) = 0;
    M2C_FIELD(var_r29, s8 *, 0x76) = 0;
    M2C_FIELD(var_r29, s8 *, 0x77) = 0;
    M2C_FIELD(var_r29, s32 *, 0x60) = 0;
    fn_801E53E4(var_r29, 0);
    fn_801E53DC(var_r29, 0);
    M2C_FIELD(var_r29, s32 *, 0x58) = 1;
    M2C_FIELD(var_r29, s32 *, 0x88) = 0;
    fn_801E08AC((s32) M2C_FIELD(var_r29, void ***, 0x1D4));
    M2C_FIELD(var_r29, u32 *, 0x44) = (u32) ((s32)0);
    if ((u32) M2C_FIELD(var_r29, u32 *, 0x44) != 0U) {
        goto block_146;
    }
    if (var_r29 == NULL) {
        goto block_145;
    }
    fn_801E4588(var_r29);
    M2C_FIELD(var_r29, s32 *, 4) = 0;
    fn_801E0D0C(var_r29);
    temp_r3_26 = M2C_FIELD(var_r29, u32 *, 0xAC);
    if (temp_r3_26 == 0U) {
        goto block_125;
    }
    fn_801E1178((s32) temp_r3_26);
block_125:
    temp_r3_27 = M2C_FIELD(var_r29, void **, 0x4C);
    if (temp_r3_27 == NULL) {
        goto block_127;
    }
    fn_801A8644(temp_r3_27);
block_127:
    temp_r3_28 = M2C_FIELD(var_r29, u32 *, 0x44);
    if (temp_r3_28 == 0U) {
        goto block_129;
    }
    fn_801E088C((s32) temp_r3_28);
block_129:
    temp_r3_29 = M2C_FIELD(var_r29, void ***, 0x1D4);
    if (temp_r3_29 == NULL) {
        goto block_131;
    }
    temp_r4_9 = *temp_r3_29;
    M2C_FIELD(temp_r4_9, M2C_UNK (**)(void *), 0xC)(temp_r4_9);
block_131:
    temp_r3_30 = M2C_FIELD(var_r29, void ***, 0x1F4);
    if (temp_r3_30 == NULL) {
        goto block_133;
    }
    temp_r4_10 = *temp_r3_30;
    M2C_FIELD(temp_r4_10, M2C_UNK (**)(void *), 0xC)(temp_r4_10);
block_133:
    temp_r3_31 = M2C_FIELD(var_r29, u32 *, 0x40);
    if (temp_r3_31 == 0) {
        goto block_136;
    }
    if (fn_801D71A0(temp_r3_31) == 0) {
        goto block_136;
    }
    fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0xE4), (s32) (u32) (u64) fn_801E3E14(-0x132));
block_136:
    var_r4_5 = (u32) (u64) fn_801E5BFC((u32) (var_r29 + 0x294));
    var_r24_4 = 0;
loop_137:
    temp_r0_5 = 0x1F - var_r24_4;
    temp_r23_5 = M2C_FIELD(&var_r29[temp_r0_5], u32 *, 0x214);
    if (temp_r23_5 == 0U) {
        goto block_141;
    }
    if ((u32) M2C_FIELD(var_r29, u32 *, 0x200) != 0U) {
        goto block_140;
    }
    temp_r3_32 = (int *) (fn_801E420C());
    var_r4_5 = (u32) M2C_FIELD(temp_r3_32, u64 (**)(s32, u32), 0x2C)(M2C_FIELD(temp_r3_32, s32 *, 0x30), temp_r23_5);
block_140:
    M2C_FIELD(var_r29, s32 *, 0x210) = (s32) (M2C_FIELD(var_r29, s32 *, 0x210) - 1);
    M2C_FIELD(&var_r29[temp_r0_5], s32 *, 0x214) = 0;
block_141:
    var_r24_4 += 1;
    if (var_r24_4 < 0x20) {
        goto loop_137;
    }
    if ((s32) M2C_FIELD(var_r29, s32 *, 0x210) == 0) {
        goto block_144;
    }
    fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x104), (s32) var_r4_5);
block_144:
    memset(var_r29, 0, 0x2B8);
    M2C_FIELD(var_r29, s32 *, 4) = 0;
    M2C_FIELD(var_r29, s32 *, 0) = (s32) &lbl_802981A8;
block_145:
    return 0U;
block_146:
    fn_801E4264((s32) var_r29, ((s32)0));
    M2C_FIELD(var_r29, void **, 0x4C) = (void *) (fn_801A871C((u32) M2C_FIELD(var_r29, void ***, 0x1D4)));
    M2C_FIELD(var_r29, s32 *, 0x78) = 0;
    fn_801A863C(M2C_FIELD(var_r29, void **, 0x4C), (s32) M2C_FIELD(var_r29, u32 *, 0x44));
    if (fn_801E13B8((u32) var_r29) != -1) {
        goto block_171;
    }
    if (var_r29 == NULL) {
        goto block_170;
    }
    fn_801E4588(var_r29);
    M2C_FIELD(var_r29, s32 *, 4) = 0;
    fn_801E0D0C(var_r29);
    temp_r3_33 = M2C_FIELD(var_r29, u32 *, 0xAC);
    if (temp_r3_33 == 0U) {
        goto block_150;
    }
    fn_801E1178((s32) temp_r3_33);
block_150:
    temp_r3_34 = M2C_FIELD(var_r29, void **, 0x4C);
    if (temp_r3_34 == NULL) {
        goto block_152;
    }
    fn_801A8644(temp_r3_34);
block_152:
    temp_r3_35 = M2C_FIELD(var_r29, u32 *, 0x44);
    if (temp_r3_35 == 0U) {
        goto block_154;
    }
    fn_801E088C((s32) temp_r3_35);
block_154:
    temp_r3_36 = M2C_FIELD(var_r29, void ***, 0x1D4);
    if (temp_r3_36 == NULL) {
        goto block_156;
    }
    temp_r4_11 = *temp_r3_36;
    M2C_FIELD(temp_r4_11, M2C_UNK (**)(void *), 0xC)(temp_r4_11);
block_156:
    temp_r3_37 = M2C_FIELD(var_r29, void ***, 0x1F4);
    if (temp_r3_37 == NULL) {
        goto block_158;
    }
    temp_r4_12 = *temp_r3_37;
    M2C_FIELD(temp_r4_12, M2C_UNK (**)(void *), 0xC)(temp_r4_12);
block_158:
    temp_r3_38 = M2C_FIELD(var_r29, u32 *, 0x40);
    if (temp_r3_38 == 0) {
        goto block_161;
    }
    if (fn_801D71A0(temp_r3_38) == 0) {
        goto block_161;
    }
    fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0xE4), (s32) (u32) (u64) fn_801E3E14(-0x132));
block_161:
    var_r4_6 = (u32) (u64) fn_801E5BFC((u32) (var_r29 + 0x294));
    var_r24_5 = 0;
loop_162:
    temp_r0_6 = 0x1F - var_r24_5;
    temp_r23_6 = M2C_FIELD(&var_r29[temp_r0_6], u32 *, 0x214);
    if (temp_r23_6 == 0U) {
        goto block_166;
    }
    if ((u32) M2C_FIELD(var_r29, u32 *, 0x200) != 0U) {
        goto block_165;
    }
    temp_r3_39 = (int *) (fn_801E420C());
    var_r4_6 = (u32) M2C_FIELD(temp_r3_39, u64 (**)(s32, u32), 0x2C)(M2C_FIELD(temp_r3_39, s32 *, 0x30), temp_r23_6);
block_165:
    M2C_FIELD(var_r29, s32 *, 0x210) = (s32) (M2C_FIELD(var_r29, s32 *, 0x210) - 1);
    M2C_FIELD(&var_r29[temp_r0_6], s32 *, 0x214) = 0;
block_166:
    var_r24_5 += 1;
    if (var_r24_5 < 0x20) {
        goto loop_162;
    }
    if ((s32) M2C_FIELD(var_r29, s32 *, 0x210) == 0) {
        goto block_169;
    }
    fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x104), (s32) var_r4_6);
block_169:
    memset(var_r29, 0, 0x2B8);
    M2C_FIELD(var_r29, s32 *, 4) = 0;
    M2C_FIELD(var_r29, s32 *, 0) = (s32) &lbl_802981A8;
block_170:
    return 0U;
block_171:
    fn_801E1198(M2C_FIELD(var_r29, s32 *, 0xB0), M2C_FIELD(var_r29, s32 *, 0xB4));
    if ((u32) ((s32)0) != 0U) {
        goto block_196;
    }
    fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x328), ((s32)0));
    if (var_r29 == NULL) {
        goto block_195;
    }
    fn_801E4588(var_r29);
    M2C_FIELD(var_r29, s32 *, 4) = 0;
    fn_801E0D0C(var_r29);
    temp_r3_40 = M2C_FIELD(var_r29, u32 *, 0xAC);
    if (temp_r3_40 == 0U) {
        goto block_175;
    }
    fn_801E1178((s32) temp_r3_40);
block_175:
    temp_r3_41 = M2C_FIELD(var_r29, void **, 0x4C);
    if (temp_r3_41 == NULL) {
        goto block_177;
    }
    fn_801A8644(temp_r3_41);
block_177:
    temp_r3_42 = M2C_FIELD(var_r29, u32 *, 0x44);
    if (temp_r3_42 == 0U) {
        goto block_179;
    }
    fn_801E088C((s32) temp_r3_42);
block_179:
    temp_r3_43 = M2C_FIELD(var_r29, void ***, 0x1D4);
    if (temp_r3_43 == NULL) {
        goto block_181;
    }
    temp_r4_13 = *temp_r3_43;
    M2C_FIELD(temp_r4_13, M2C_UNK (**)(void *), 0xC)(temp_r4_13);
block_181:
    temp_r3_44 = M2C_FIELD(var_r29, void ***, 0x1F4);
    if (temp_r3_44 == NULL) {
        goto block_183;
    }
    temp_r4_14 = *temp_r3_44;
    M2C_FIELD(temp_r4_14, M2C_UNK (**)(void *), 0xC)(temp_r4_14);
block_183:
    temp_r3_45 = M2C_FIELD(var_r29, u32 *, 0x40);
    if (temp_r3_45 == 0) {
        goto block_186;
    }
    if (fn_801D71A0(temp_r3_45) == 0) {
        goto block_186;
    }
    fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0xE4), (s32) (u32) (u64) fn_801E3E14(-0x132));
block_186:
    var_r4_7 = (u32) (u64) fn_801E5BFC((u32) (var_r29 + 0x294));
    var_r24_6 = 0;
loop_187:
    temp_r0_7 = 0x1F - var_r24_6;
    temp_r23_7 = M2C_FIELD(&var_r29[temp_r0_7], u32 *, 0x214);
    if (temp_r23_7 == 0U) {
        goto block_191;
    }
    if ((u32) M2C_FIELD(var_r29, u32 *, 0x200) != 0U) {
        goto block_190;
    }
    temp_r3_46 = (int *) (fn_801E420C());
    var_r4_7 = (u32) M2C_FIELD(temp_r3_46, u64 (**)(s32, u32), 0x2C)(M2C_FIELD(temp_r3_46, s32 *, 0x30), temp_r23_7);
block_190:
    M2C_FIELD(var_r29, s32 *, 0x210) = (s32) (M2C_FIELD(var_r29, s32 *, 0x210) - 1);
    M2C_FIELD(&var_r29[temp_r0_7], s32 *, 0x214) = 0;
block_191:
    var_r24_6 += 1;
    if (var_r24_6 < 0x20) {
        goto loop_187;
    }
    if ((s32) M2C_FIELD(var_r29, s32 *, 0x210) == 0) {
        goto block_194;
    }
    fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x104), (s32) var_r4_7);
block_194:
    memset(var_r29, 0, 0x2B8);
    M2C_FIELD(var_r29, s32 *, 4) = 0;
    M2C_FIELD(var_r29, s32 *, 0) = (s32) &lbl_802981A8;
block_195:
    return 0U;
block_196:
    M2C_FIELD(var_r29, u32 *, 0xAC) = (u32) ((s32)0);
    fn_801E0EE0(var_r29);
    M2C_FIELD(var_r29, u32 *, 0x190) = fn_801E0D44((s32) var_r29);
    temp_ret_4 = fn_801E0CA0(var_r29);
    if (temp_ret_4 == 0) {
        goto block_221;
    }
    fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x344), (s32) (u32) (u64) temp_ret_4);
    if (var_r29 == NULL) {
        goto block_220;
    }
    fn_801E4588(var_r29);
    M2C_FIELD(var_r29, s32 *, 4) = 0;
    fn_801E0D0C(var_r29);
    temp_r3_47 = M2C_FIELD(var_r29, u32 *, 0xAC);
    if (temp_r3_47 == 0U) {
        goto block_200;
    }
    fn_801E1178((s32) temp_r3_47);
block_200:
    temp_r3_48 = M2C_FIELD(var_r29, void **, 0x4C);
    if (temp_r3_48 == NULL) {
        goto block_202;
    }
    fn_801A8644(temp_r3_48);
block_202:
    temp_r3_49 = M2C_FIELD(var_r29, u32 *, 0x44);
    if (temp_r3_49 == 0U) {
        goto block_204;
    }
    fn_801E088C((s32) temp_r3_49);
block_204:
    temp_r3_50 = M2C_FIELD(var_r29, void ***, 0x1D4);
    if (temp_r3_50 == NULL) {
        goto block_206;
    }
    temp_r4_15 = *temp_r3_50;
    M2C_FIELD(temp_r4_15, M2C_UNK (**)(void *), 0xC)(temp_r4_15);
block_206:
    temp_r3_51 = M2C_FIELD(var_r29, void ***, 0x1F4);
    if (temp_r3_51 == NULL) {
        goto block_208;
    }
    temp_r4_16 = *temp_r3_51;
    M2C_FIELD(temp_r4_16, M2C_UNK (**)(void *), 0xC)(temp_r4_16);
block_208:
    temp_r3_52 = M2C_FIELD(var_r29, u32 *, 0x40);
    if (temp_r3_52 == 0) {
        goto block_211;
    }
    if (fn_801D71A0(temp_r3_52) == 0) {
        goto block_211;
    }
    fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0xE4), (s32) (u32) (u64) fn_801E3E14(-0x132));
block_211:
    var_r4_8 = (u32) (u64) fn_801E5BFC((u32) (var_r29 + 0x294));
    var_r24_7 = 0;
loop_212:
    temp_r0_8 = 0x1F - var_r24_7;
    temp_r23_8 = M2C_FIELD(&var_r29[temp_r0_8], u32 *, 0x214);
    if (temp_r23_8 == 0U) {
        goto block_216;
    }
    if ((u32) M2C_FIELD(var_r29, u32 *, 0x200) != 0U) {
        goto block_215;
    }
    temp_r3_53 = (int *) (fn_801E420C());
    var_r4_8 = (u32) M2C_FIELD(temp_r3_53, u64 (**)(s32, u32), 0x2C)(M2C_FIELD(temp_r3_53, s32 *, 0x30), temp_r23_8);
block_215:
    M2C_FIELD(var_r29, s32 *, 0x210) = (s32) (M2C_FIELD(var_r29, s32 *, 0x210) - 1);
    M2C_FIELD(&var_r29[temp_r0_8], s32 *, 0x214) = 0;
block_216:
    var_r24_7 += 1;
    if (var_r24_7 < 0x20) {
        goto loop_212;
    }
    if ((s32) M2C_FIELD(var_r29, s32 *, 0x210) == 0) {
        goto block_219;
    }
    fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x104), (s32) var_r4_8);
block_219:
    memset(var_r29, 0, 0x2B8);
    M2C_FIELD(var_r29, s32 *, 4) = 0;
    M2C_FIELD(var_r29, s32 *, 0) = (s32) &lbl_802981A8;
block_220:
    return 0U;
block_221:
    fn_801E0C84(var_r29);
    fn_801DFB98(var_r29);
    fn_801DFB40((s32) var_r29);
    M2C_FIELD(var_r29, s32 *, 4) = 1;
    return (u32) var_r29;
}
