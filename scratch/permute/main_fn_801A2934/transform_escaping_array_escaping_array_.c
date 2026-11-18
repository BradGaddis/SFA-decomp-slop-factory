#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80217310;
__declspec(section ".data") extern u32 lbl_802971BC;
__declspec(section ".data") extern s32 lbl_8034AEB0;
__declspec(section ".data") extern M2C_UNK lbl_80350B18;

u32 fn_801A2934(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2) {
    s32 spCArr[2];2 spCArr[1];
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;
    s32 temp_r25;
    s32 temp_r26;
    s32 temp_r26_2;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_7;
    s32 temp_r4;
    u32 temp_r3_6;
    s32 var_r25;
    s32 var_r29;
    u32 temp_r3_4;
    s32 temp_r5_3;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    void **temp_r3_3;
    void **temp_r3_5;
    void *temp_r5;
    void *temp_r5_2;

    if (arg0 == 0) {
        goto block_3;
    }
    if (arg1 == 0) {
        goto block_3;
    }
    if (arg2 != 0) {
        goto block_4;
    }
block_3:
    return fn_8019EA08((u32) ((u8 *)&lbl_80217310 + 0x634));
block_4:
    if ((s32) M2C_FIELD(&lbl_80350B18, s32 *, 0) != 0) {
        goto block_17;
    }
    temp_r0 = M2C_FIELD(arg0, u8 *, 1);
    if ((s8) temp_r0 == 3) {
        goto block_7;
    }
    if ((s8) temp_r0 != 4) {
        goto block_13;
    }
block_7:
    fn_80198180(M2C_FIELD(arg0, void **, 4));
    M2C_FIELD(arg2, M2C_UNK *, 0) = (s32) ((s32)0);
    temp_r26 = fn_801981FC(M2C_FIELD(arg0, void **, 4));
    if (arg0 != 0) {
        goto block_9;
    }
    fn_8019EA08((u32) ((u8 *)&lbl_80217310 + 0x350));
    var_r29 = -1;
    goto block_12;
block_9:
    temp_r3_3 = M2C_FIELD(arg0, void ***, 0x18);
    if (temp_r3_3 == NULL) {
        goto block_11;
    }
    temp_r5 = *temp_r3_3;
    temp_r3_4 = M2C_FIELD(temp_r5, u32 (**)(M2C_UNK, void *), 0x24)(1, temp_r5);
    var_r29 = (s32) ((temp_r3_4 >> 0x1FU) + temp_r3_4) >> 1;
    goto block_12;
block_11:
    var_r29 = 0;
block_12:
    fn_801A55CC(M2C_FIELD(arg0, s32 *, 0xC));
    M2C_FIELD(arg1, M2C_UNK *, 0) = (s32) (M2C_FIELD(arg0, u8 ***, 0xA4) + (temp_r26 - (((s32)0) + var_r29)));
    goto block_16;
block_13:
    if ((s8) temp_r0 != 5) {
        goto block_15;
    }
    fn_801980F0(M2C_FIELD(arg0, void **, 4));
    M2C_FIELD(arg1, M2C_UNK *, 0) = (s32) ((s32)0);
    fn_80198180(M2C_FIELD(arg0, void **, 4));
    M2C_FIELD(arg2, M2C_UNK *, 0) = (s32) ((s32)0);
    fn_80198138(M2C_FIELD(arg0, void **, 4));
    M2C_FIELD(arg1, u8 ***, 0) = (s32) (M2C_FIELD(arg1, M2C_UNK *, 0) * (0x10 / (s32) ((s32)0)));
    M2C_FIELD(arg1, u8 ***, 0) = (unsigned char **) ((s32) (M2C_FIELD(arg1, M2C_UNK *, 0) + M2C_FIELD(arg0, u8 ***, 0xA4)));
    goto block_16;
block_15:
    M2C_FIELD(arg1, M2C_UNK *, 0) = 0;
    M2C_FIELD(arg2, M2C_UNK *, 0) = 1;
block_16:
    temp_r3 = M2C_FIELD(arg1, M2C_UNK *, 0);
    M2C_FIELD(arg1, M2C_UNK *, 0) = (s32) (temp_r3 + M2C_FIELD(arg0, s32 *, 0x88));
    return (u32) temp_r3;
block_17:
    M2C_FIELD(&lbl_80350B18, f32 *, 0x44) = (f32) M2C_FIELD(&lbl_80217310, f32 *, 0x294);
    temp_r0_2 = M2C_FIELD(arg0, u8 *, 1);
    if ((s8) temp_r0_2 == 3) {
        goto block_19;
    }
    if ((s8) temp_r0_2 != 4) {
        goto block_38;
    }
block_19:
    if ((s8) M2C_FIELD(arg0, u8 *, 0x72) != 0) {
        goto block_21;
    }
    M2C_FIELD(arg1, M2C_UNK *, 0) = (s32) (M2C_FIELD(arg0, u8 ***, 0x9C) + ((lbl_8034AEB0 - M2C_FIELD(arg0, s32 *, 0xA0)) * 0x64));
    goto block_22;
block_21:
    M2C_FIELD(arg1, M2C_UNK *, 0) = (s32) M2C_FIELD(arg0, u8 ***, 0x9C);
block_22:
    temp_r0_3 = M2C_FIELD(arg0, u8 *, 1);
    if ((s8) temp_r0_3 == 3) {
        goto block_24;
    }
    if ((s8) temp_r0_3 != 4) {
        goto block_30;
    }
block_24:
    fn_80198180(M2C_FIELD(arg0, void **, 4));
    spCArr[1] = ((s32)0);
    temp_r26_2 = fn_801981FC(M2C_FIELD(arg0, void **, 4));
    if (arg0 != 0) {
        goto block_26;
    }
    fn_8019EA08((u32) ((u8 *)&lbl_80217310 + 0x350));
    var_r25 = -1;
    goto block_29;
block_26:
    temp_r3_5 = M2C_FIELD(arg0, void ***, 0x18);
    if (temp_r3_5 == NULL) {
        goto block_28;
    }
  temp_r3_6 = M2C_FIELD(temp_r5_2, u32 (**)(M2C_UNK, void *), 0x24)(1, temp_r5_2);
     temp_r5_2 = *temp_r3_5;
    var_r25 = (s32) ((temp_r3_6 >> 0x1FU) + temp_r3_6) >> 1;
    goto block_29;
block_28:
    var_r25 = 0;
block_29:
    fn_801A55CC(M2C_FIELD(arg0, s32 *, 0xC));
    spCArr[0] = M2C_FIELD(arg0, s32 *, 0xA4) + (temp_r26_2 - (((s32)0) + var_r25));
    goto block_33;
block_30:
    if ((s8) temp_r0_3 != 5) {
        goto block_32;
    }
    fn_801980F0(M2C_FIELD(arg0, void **, 4));
    spCArr[0] = ((s32)0);
    fn_80198180(M2C_FIELD(arg0, void **, 4));
    spCArr[1] = ((s32)0);
    fn_80198138(M2C_FIELD(arg0, void **, 4));
  spCArr[0] = temp_r3_7;
     temp_r3_7 = spCArr[0] * (0x10 / (s32) ((s32)0));
    spCArr[0] = temp_r3_7 + M2C_FIELD(arg0, s32 *, 0xA4);
    goto block_33;
block_32:
    spCArr[0] = 0;
    spCArr[1] = 1;
block_33:
    temp_r4 = spCArr[0] + M2C_FIELD(arg0, s32 *, 0x88);
    spCArr[0] = temp_r4;
    temp_f3 = (f32) temp_r4 / (f32) spCArr[1];
    temp_f2 = (f32) M2C_FIELD(arg1, M2C_UNK *, 0);
    temp_f1 = M2C_FIELD(&lbl_80217310, f32 *, 0x65C) * (temp_f3 - (temp_f2 / (f32) M2C_FIELD(&lbl_80350B18, s32 *, 0x48)));
    M2C_FIELD(&lbl_80350B18, f32 *, 0x44) = temp_f1;
    if (temp_f1 > M2C_FIELD(&lbl_80217310, f32 *, 0x660)) {
        goto block_35;
    }
    if (!(temp_f1 < M2C_FIELD(&lbl_80217310, f32 *, 0x664))) {
        goto block_41;
    }
block_35:
    if ((u32) lbl_802971BC != 1U) {
        goto block_37;
    }
    temp_r25 = M2C_FIELD(&lbl_80350B18, s32 *, 0);
    M2C_FIELD(&lbl_80350B18, s32 *, 0) = 0;
    fn_801A2934(arg0, (u32) &spCArr[0], (u32) &spCArr[1], temp_f1, temp_f2, temp_f3);
    M2C_FIELD(&lbl_80350B18, s32 *, 0) = temp_r25;
    M2C_FIELD(&lbl_80350B18, s32 *, 0x18) = (s32) (M2C_FIELD(&lbl_80350B18, s32 *, 0x18) + 1);
block_37:
    M2C_FIELD(arg0, s32 *, 0x9C) = fn_801EFB1C((f32) M2C_FIELD(&lbl_80350B18, s32 *, 0x48) * ((f32) spCArr[0] / (f32) spCArr[1]), (f32) M2C_FIELD(&lbl_80217310, f64 *, 0x90));
    M2C_FIELD(arg0, s32 *, 0xA0) = (s32) lbl_8034AEB0;
    goto block_41;
block_38:
    if ((s8) temp_r0_2 != 5) {
        goto block_40;
    }
    fn_801980F0(M2C_FIELD(arg0, void **, 4));
    spCArr[0] = ((s32)0);
    fn_80198180(M2C_FIELD(arg0, void **, 4));
    spCArr[1] = ((s32)0);
    fn_80198138(M2C_FIELD(arg0, void **, 4));
    temp_r5_3 = spCArr[0] * (0x10 / (s32) ((s32)0));
    spCArr[0] = temp_r5_3;
    M2C_FIELD(arg1, M2C_UNK *, 0) = (s32) ((f32)(u32) M2C_FIELD(&lbl_80350B18, u8 ***, 0x48) * ((f32) temp_r5_3 / (f32) spCArr[1]));
    M2C_FIELD(arg1, u8 ***, 0) = (unsigned char **) ((s32) (M2C_FIELD(arg0, u8 ***, 0x9C) + M2C_FIELD(arg1, M2C_UNK *, 0) + 1));
    goto block_41;
block_40:
    M2C_FIELD(arg1, M2C_UNK *, 0) = 0;
block_41:
    temp_r3_2 = M2C_FIELD(arg1, M2C_UNK *, 0);
    M2C_FIELD(arg1, M2C_UNK *, 0) = (s32) (temp_r3_2 + M2C_FIELD(arg0, s32 *, 0x88));
    M2C_FIELD(arg2, M2C_UNK *, 0) = (s32) M2C_FIELD(&lbl_80350B18, u8 ***, 0x48);
    return (u32) temp_r3_2;
}
