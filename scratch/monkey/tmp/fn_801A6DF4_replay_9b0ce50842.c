#include "types.h"

extern u64 memcpy();                        /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802181E8;
__declspec(section ".data") extern M2C_UNK lbl_80359578;

u32 fn_801A6DF4(u32 arg0) {
    u8 sp134;
    u8 sp8;
    M2C_UNK *var_r4;
    s32 temp_cr0_eq;
    s32 temp_ret_3;
    s32 temp_ret_5;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_r5;
    s32 var_r6;
    s32 var_r6_2;
    u32 (*temp_r12)(u8 *);
    u32 temp_r0;
    u32 temp_r23;
    u32 temp_r23_2;
    u32 temp_r24;
    u32 temp_r3;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_6;
    u32 var_ctr_3;
    u32 var_r25;
    u32 var_r26_3;
    u32 var_r26_4;
    u32 var_r3;
    u32 var_r4_3;
    u32 var_r4_4;
    u64 (*temp_r12_2)(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    u64 temp_ret_4;
    u64 var_r3_5;
    u8 *var_r26_2;
    u8 *var_r3_2;
    u8 *var_r3_3;
    u8 *var_r4_2;
    u8 temp_r5;
    u8 temp_r5_2;
    u8 temp_r5_3;
    u8 temp_r7;
    u8 *var_r23;
    u8 *var_r24;
    void *var_r26;
    u8 *var_r27;
    void *var_r3_4;

    f32 __m2c_bw1;
    var_r4 = &lbl_802181E8;
    temp_cr0_eq = arg0 == 0;
    if (temp_cr0_eq == 0) {
        goto block_4;
    }
    if (((M2C_UNK (*)(s32, void *, M2C_UNK)) M2C_FIELD(&lbl_80359578, M2C_UNK (**)(s32, void *, M2C_UNK), 0)) == NULL) {
        goto block_3;
    }
    M2C_FIELD(&lbl_80359578, M2C_UNK (**)(s32, void *, M2C_UNK), 0)(M2C_FIELD(&lbl_80359578, s32 *, 4), (u8 *)&lbl_802181E8 + 0x824, 0);
block_3:
    return 0U;
block_4:
    if (temp_cr0_eq != 0) {
        goto block_25;
    }
    var_r3 = arg0;
    var_r4_2 = &sp134;
    var_r6 = 0;
    var_ctr = 0x63;
loop_6:
    temp_r5 = M2C_FIELD(var_r3, u8 *, 0);
    if ((s32) temp_r5 == 0x3A) {
        goto block_13;
    }
    if ((s8) temp_r5 == 0) {
        goto block_13;
    }
    M2C_FIELD(var_r4_2, u8 *, 0) = temp_r5;
    var_r6 += 1;
    temp_r5_2 = M2C_FIELD(var_r3, u8 *, 1);
    if ((s32) temp_r5_2 == 0x3A) {
        goto block_13;
    }
    if ((s8) temp_r5_2 == 0) {
        goto block_13;
    }
    M2C_FIELD(var_r4_2, u8 *, 1) = temp_r5_2;
    var_r6 += 1;
    temp_r5_3 = M2C_FIELD(var_r3, u8 *, 2);
    if ((s32) temp_r5_3 == 0x3A) {
        goto block_13;
    }
    if ((s8) temp_r5_3 == 0) {
        goto block_13;
    }
    M2C_FIELD(var_r4_2, u8 *, 2) = temp_r5_3;
    var_r4_2 += 3;
    var_r6 += 1;
    var_r3 += 3;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_6;
    }
block_13:
    if ((s8) M2C_FIELD(arg0 + var_r6, M2C_UNK *, 0) != 0) {
        goto block_15;
    }
    (&sp134)[var_r6] = 0;
    var_r4 = (M2C_UNK *) (u32) memcpy(&sp8, &sp134, strlen((s32) &sp134, (s32) var_r4_2) + 1);
    sp134 = 0;
    goto block_25;
block_15:
    (&sp134)[var_r6] = 0;
    var_r6_2 = var_r6 + 1;
    if (var_r6_2 != 2) {
        goto block_17;
    }
    var_r6_2 = 0;
    sp134 = 0;
block_17:
    var_r5 = var_r6_2;
    var_r3_2 = (unsigned char *) (arg0 + var_r6_2);
    var_ctr_2 = 0x129 - var_r6_2;
    if (var_r6_2 >= 0x129) {
        goto block_20;
    }
loop_18:
    temp_r7 = *var_r3_2;
    if ((s8) temp_r7 == 0) {
        goto block_20;
    }
    var_r3_2 += 1;
    (&sp8)[var_r5 - var_r6_2] = temp_r7;
    var_r5 += 1;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_18;
    }
block_20:
    (&sp8)[var_r5 - var_r6_2] = 0;
    temp_ret = strlen((s32) &sp134, (s32) &sp8);
    var_r4 = (M2C_UNK *) (u32) (u64) temp_ret;
    temp_r0 = temp_ret + 1;
    var_r3_3 = &sp134;
    var_ctr_3 = temp_r0;
    if (temp_r0 <= 0U) {
        goto block_25;
    }
loop_21:
    var_r4 = (M2C_UNK *) *var_r3_3;
    if ((s8) var_r4 < 0x61) {
        goto block_24;
    }
    if ((s8) var_r4 > 0x7A) {
        goto block_24;
    }
    *var_r3_3 = (u8) (var_r4 - 0x20);
block_24:
    var_r3_3 += 1;
    var_ctr_3 -= 1;
    if (var_ctr_3 != 0U) {
        goto loop_21;
    }
block_25:
    if ((s8) sp8 != 0) {
        goto block_29;
    }
    if (((M2C_UNK (*)(s32, void *, M2C_UNK)) M2C_FIELD(&lbl_80359578, M2C_UNK (**)(s32, void *, M2C_UNK), 0)) == NULL) {
        goto block_28;
    }
    M2C_FIELD(&lbl_80359578, M2C_UNK (**)(s32, void *, M2C_UNK), 0)(M2C_FIELD(&lbl_80359578, s32 *, 4), (u8 *)&lbl_802181E8 + 0x824, 0);
block_28:
    return 0U;
block_29:
    if ((s8) sp134 != 0) {
        goto block_35;
    }
    temp_ret_2 = strlen((s32) ((u8 *)&lbl_80359578 + 0x138), (s32) var_r4);
    temp_r3 = temp_ret_2;
    var_r4 = (M2C_UNK *) (u32) (u64) temp_ret_2;
    if ((s8) M2C_FIELD(&lbl_80359578, u8 *, 0x138) != 0) {
        goto block_32;
    }
    sp134 = 0;
    goto block_33;
block_32:
    var_r4 = (M2C_UNK *) (u32) memcpy(&sp134, (u8 *)&lbl_80359578 + 0x138, temp_r3 + 1);
block_33:
    if ((s8) sp134 != 0) {
        goto block_35;
    }
    var_r26 = NULL;
    goto block_66;
block_35:
    var_r26_2 = &sp134;
    if (&sp134 != NULL) {
        goto block_37;
    }
    var_r26_2 = (u8 *)&lbl_80359578 + 0x138;
block_37:
    var_r27 = (u8 *)&lbl_80359578 + 0x144;
    var_r25 = 0;
    var_r24 = var_r27;
    temp_r23 = strlen((s32) var_r26_2, (s32) var_r4);
loop_38:
    temp_ret_3 = strncmp(var_r26_2, var_r24 + 4, (s32) temp_r23);
    var_r4_3 = (u32) (u64) temp_ret_3;
    if (temp_ret_3 != 0) {
        goto block_40;
    }
    var_r3_4 = (void *) (*((u8 *)&lbl_80359578 + 0x144 + (var_r25 * 0x10)));
    goto block_42;
block_40:
    var_r25 += 1;
    var_r24 += 0x10;
    if (var_r25 < 0x20U) {
        goto loop_38;
    }
    var_r3_4 = NULL;
block_42:
    if (var_r3_4 != NULL) {
        goto block_44;
    }
    var_r3_5 = 0;
    goto block_47;
block_44:
    temp_r12_2 = M2C_FIELD(var_r3_4, u64 (**)(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK), 0x60);
    if (temp_r12_2 == NULL) {
        goto block_46;
    }
    temp_ret_4 = temp_r12_2(0, 0x64, 0, 0);
    var_r3_5 = temp_ret_4;
    var_r4_3 = (u32) temp_ret_4;
    goto block_47;
block_46:
    var_r3_5 = 0;
block_47:
    if ((s32) var_r3_5 != 1) {
        goto block_49;
    }
    __m2c_bw1 = (fn_801FA8E4((u32) ((u8 *)&lbl_80359578 + 0xC), (u32) &sp8, ((s32)0), ((s32)0)));
    var_r4_3 = (u32) (u64) fn_801F7320((u32) &sp8, (u32) ((u8 *)&lbl_802181E8 + 0x34), (*( f32 *)(void *)&__m2c_bw1), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
block_49:
    var_r23 = var_r27;
    var_r26_3 = 0;
    temp_r24 = strlen((s32) &sp134, (s32) var_r4_3);
loop_50:
    temp_ret_5 = strncmp(&sp134, var_r23 + 4, (s32) temp_r24);
    if (temp_ret_5 != 0) {
        goto block_52;
    }
    var_r26 = (void *) (*((u8 *)&lbl_80359578 + 0x144 + (var_r26_3 * 0x10)));
    goto block_54;
block_52:
    var_r26_3 += 1;
    var_r23 += 0x10;
    if (var_r26_3 < 0x20U) {
        goto loop_50;
    }
    var_r26 = NULL;
block_54:
    if (var_r26 != NULL) {
        goto block_66;
    }
    temp_ret_6 = strlen((s32) ((u8 *)&lbl_80359578 + 0x138), (s32) (u32) (u64) temp_ret_5);
    var_r4_4 = (u32) (u64) temp_ret_6;
    if ((s8) M2C_FIELD(&lbl_80359578, u8 *, 0x138) != 0) {
        goto block_57;
    }
    sp134 = 0;
    goto block_58;
block_57:
    var_r4_4 = (u32) memcpy(&sp134, (u8 *)&lbl_80359578 + 0x138, temp_ret_6 + 1);
block_58:
    var_r26_4 = 0;
    temp_r23_2 = strlen((s32) &sp134, (s32) var_r4_4);
loop_59:
    if (strncmp(&sp134, var_r27 + 4, (s32) temp_r23_2) != 0) {
        goto block_61;
    }
    var_r26 = (void *) (*((u8 *)&lbl_80359578 + 0x144 + (var_r26_4 * 0x10)));
    goto block_63;
block_61:
    var_r26_4 += 1;
    var_r27 += 0x10;
    if (var_r26_4 < 0x20U) {
        goto loop_59;
    }
    var_r26 = NULL;
block_63:
    if (var_r26 != NULL) {
        goto block_65;
    }
    var_r26 = NULL;
    goto block_66;
block_65:
    fn_801FA8E4((u32) &sp8, arg0, ((s32)0), ((s32)0));
block_66:
    if (&sp134 != NULL) {
        goto block_69;
    }
    if (((M2C_UNK (*)(s32, void *, M2C_UNK)) M2C_FIELD(&lbl_80359578, M2C_UNK (**)(s32, void *, M2C_UNK), 0)) == NULL) {
        goto block_69;
    }
    M2C_FIELD(&lbl_80359578, M2C_UNK (**)(s32, void *, M2C_UNK), 0)(M2C_FIELD(&lbl_80359578, s32 *, 4), (u8 *)&lbl_802181E8 + 0x84C, 0);
block_69:
    if (var_r26 != NULL) {
        goto block_72;
    }
    if (((M2C_UNK (*)(s32, void *, M2C_UNK)) M2C_FIELD(&lbl_80359578, M2C_UNK (**)(s32, void *, M2C_UNK), 0)) == NULL) {
        goto block_72;
    }
    M2C_FIELD(&lbl_80359578, M2C_UNK (**)(s32, void *, M2C_UNK), 0)(M2C_FIELD(&lbl_80359578, s32 *, 4), (u8 *)&lbl_802181E8 + 0x874, 0);
block_72:
    temp_r12 = M2C_FIELD(var_r26, u32 (**)(u8 *), 8);
    if (temp_r12 == NULL) {
        goto block_74;
    }
    return temp_r12(&sp8);
block_74:
    if (((M2C_UNK (*)(s32, void *, M2C_UNK)) M2C_FIELD(&lbl_80359578, M2C_UNK (**)(s32, void *, M2C_UNK), 0)) == NULL) {
        goto block_76;
    }
    M2C_FIELD(&lbl_80359578, M2C_UNK (**)(s32, void *, M2C_UNK), 0)(M2C_FIELD(&lbl_80359578, s32 *, 4), (u8 *)&lbl_802181E8 + 0x898, 0);
block_76:
    return 0U;
}
