#include "types.h"

extern f32 lbl_803861AC;
extern const f32 lbl_803861BC;
extern void *lbl_803861D8;
extern u32 lbl_803861DC;
extern void *lbl_803861E0;
extern M2C_UNK *lbl_803861E4;
extern f32 lbl_803894B8;

u32 fn_800D7FA8(u32 arg0) {
    M2C_UNK *temp_r4;
    M2C_UNK *temp_r4_2;
    M2C_UNK *temp_r5;
    M2C_UNK *temp_r5_2;
    M2C_UNK *temp_r5_3;
    M2C_UNK *temp_r5_4;
    M2C_UNK *temp_r5_5;
    M2C_UNK *temp_r5_6;
    M2C_UNK *temp_r5_7;
    M2C_UNK *temp_r5_8;
    M2C_UNK *var_r4_10;
    M2C_UNK *var_r4_12;
    M2C_UNK *var_r4_2;
    M2C_UNK *var_r4_4;
    M2C_UNK *var_r4_6;
    M2C_UNK *var_r4_8;
    f32 temp_f0;
    s32 temp_r30;
    s32 var_r4;
    u32 var_r4_11;
    u32 var_r4_13;
    u32 var_r4_3;
    u32 var_r4_5;
    u32 var_r4_7;
    u32 var_r4_9;
    u8 temp_r6_2;
    u8 temp_r6_3;
    u8 temp_r6_4;
    u8 temp_r6_5;
    u8 temp_r6_6;
    u8 temp_r6_7;
    u8 var_r29;
    void *temp_r3;
    u8 *temp_r6;
    void *var_r0;
    void *var_r0_2;
    void *var_r3;
    void *var_r3_2;
    void *var_r3_3;

    var_r4 = 0x64;
    if ((u8) M2C_FIELD(arg0, u8 *, 0x45) != 0) {
        goto block_2;
    }
    var_r4 = 0x32;
block_2:
    temp_r30 = var_r4 / (s32) M2C_FIELD(arg0, u8 *, 0x36);
    if (!(M2C_FIELD(arg0, s32 *, 0x1C) & 0x10000)) {
        goto block_8;
    }
    var_r29 = 0;
    if (lbl_803894B8 == M2C_FIELD(arg0, f32 *, 0x18)) {
        goto block_6;
    }
    if (fn_800D38E4(M2C_FIELD(arg0, void **, 4)) != 0U) {
        goto block_6;
    }
    var_r29 = 1;
block_6:
    if (var_r29 == 0) {
        goto block_8;
    }
    temp_r6 = M2C_FIELD(arg0, void **, 4);
    fn_800D85B8(arg0, arg0 + 0x14, (u32) (temp_r6 + 0x6C), (u32) (temp_r6 + 0xF8));
block_8:
    M2C_FIELD(arg0, s16 *, 0x20) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0x30) = (M2C_UNK *) (arg0 + 0x2C);
    M2C_FIELD(arg0, volatile u8 *, 0x34) = 0U;
    lbl_803861D8 = M2C_FIELD(arg0, void **, 4);
    lbl_803861DC = arg0;
    lbl_803861E0 = M2C_FIELD(arg0, void **, 0x10);
    goto loop_21;
block_9:
    goto loop_16;
block_10:
    if (!(M2C_FIELD(temp_r5, u8 *, 5) & (1 << temp_r6_2))) {
        goto block_15;
    }
    var_r4_2 = M2C_FIELD(temp_r5, M2C_UNK **, 0);
    var_r0 = temp_r5 + ((M2C_FIELD(arg0, u8 *, 0x35) * temp_r6_2) + 8);
    if (var_r4_2 == NULL) {
        goto block_13;
    }
    goto block_14;
block_13:
    var_r4_2 = NULL;
block_14:
    lbl_803861E4 = var_r4_2;
    goto block_23;
block_15:
    M2C_FIELD(arg0, volatile u8 *, 0x34) = (u8) (M2C_FIELD(arg0, volatile u8 *, 0x34) + 1);
loop_16:
    temp_r6_2 = M2C_FIELD(arg0, volatile u8 *, 0x34);
    if (temp_r6_2 < (u8) M2C_FIELD(temp_r5, u8 *, 4)) {
        goto block_10;
    }
    var_r4_3 = 0U;
    goto loop_19;
block_18:
    var_r4_3 += 1;
    M2C_FIELD(arg0, M2C_UNK **, 0x30) = (M2C_UNK *) *M2C_FIELD(arg0, M2C_UNK **, 0x30);
loop_19:
    if (var_r4_3 < (u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), u8 *, 0x76)) {
        goto block_18;
    }
    M2C_FIELD(arg0, volatile u8 *, 0x34) = 0U;
loop_21:
    temp_r5 = (M2C_UNK *) (*M2C_FIELD(arg0, M2C_UNK **, 0x30));
    if (temp_r5 != NULL) {
        goto block_9;
    }
    var_r0 = NULL;
block_23:
    var_r3 = var_r0;
    goto loop_106;
block_24:
    if ((s32) *M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 **, 0x40) >= temp_r30) {
        goto block_58;
    }
    if (M2C_FIELD(var_r3, u8 *, 4) & 8) {
        goto block_58;
    }
    goto loop_39;
block_27:
    goto loop_34;
block_28:
    if (!(M2C_FIELD(temp_r5_2, u8 *, 5) & (1 << temp_r6_3))) {
        goto block_33;
    }
    var_r4_4 = M2C_FIELD(temp_r5_2, M2C_UNK **, 0);
    var_r3_2 = temp_r5_2 + ((M2C_FIELD(arg0, u8 *, 0x35) * temp_r6_3) + 8);
    if (var_r4_4 == NULL) {
        goto block_31;
    }
    goto block_32;
block_31:
    var_r4_4 = NULL;
block_32:
    lbl_803861E4 = var_r4_4;
    goto block_41;
block_33:
    M2C_FIELD(arg0, volatile u8 *, 0x34) = (u8) (M2C_FIELD(arg0, volatile u8 *, 0x34) + 1);
loop_34:
    temp_r6_3 = M2C_FIELD(arg0, volatile u8 *, 0x34);
    if (temp_r6_3 < (u8) M2C_FIELD(temp_r5_2, u8 *, 4)) {
        goto block_28;
    }
    var_r4_5 = 0U;
    goto loop_37;
block_36:
    var_r4_5 += 1;
    M2C_FIELD(arg0, M2C_UNK **, 0x30) = (M2C_UNK *) *M2C_FIELD(arg0, M2C_UNK **, 0x30);
loop_37:
    if (var_r4_5 < (u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), u8 *, 0x76)) {
        goto block_36;
    }
    M2C_FIELD(arg0, volatile u8 *, 0x34) = 0U;
loop_39:
    temp_r5_2 = (M2C_UNK *) (*M2C_FIELD(arg0, M2C_UNK **, 0x30));
    if (temp_r5_2 != NULL) {
        goto block_27;
    }
    var_r3_2 = NULL;
block_41:
    fn_800E1948(var_r3_2);
    temp_r4 = (M2C_UNK *) (*M2C_FIELD(arg0, M2C_UNK **, 0x30));
    M2C_FIELD(temp_r4, u8 *, 5) = (u8) (M2C_FIELD(temp_r4, u8 *, 5) & ~(1 << M2C_FIELD(arg0, volatile u8 *, 0x34)));
    temp_r5_3 = M2C_FIELD(arg0, M2C_UNK **, 0x30);
    if ((u8) M2C_FIELD(*temp_r5_3, u8 *, 5) != 0) {
        goto loop_55;
    }
    fn_800D7268((u32) M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 **, 0x40), arg0 + 0x28, (u32) temp_r5_3, (u32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), u8 *, 0x76), ((s32)0), ((s32)0));
    M2C_FIELD(arg0, volatile u8 *, 0x34) = 0U;
    goto loop_55;
block_43:
    goto loop_50;
block_44:
    if (!(M2C_FIELD(temp_r5_4, u8 *, 5) & (1 << temp_r6_4))) {
        goto block_49;
    }
    var_r4_6 = M2C_FIELD(temp_r5_4, M2C_UNK **, 0);
    var_r0_2 = temp_r5_4 + ((M2C_FIELD(arg0, u8 *, 0x35) * temp_r6_4) + 8);
    if (var_r4_6 == NULL) {
        goto block_47;
    }
    goto block_48;
block_47:
    var_r4_6 = NULL;
block_48:
    lbl_803861E4 = var_r4_6;
    goto block_57;
block_49:
    M2C_FIELD(arg0, volatile u8 *, 0x34) = (u8) (M2C_FIELD(arg0, volatile u8 *, 0x34) + 1);
loop_50:
    temp_r6_4 = M2C_FIELD(arg0, volatile u8 *, 0x34);
    if (temp_r6_4 < (u8) M2C_FIELD(temp_r5_4, u8 *, 4)) {
        goto block_44;
    }
    var_r4_7 = 0U;
    goto loop_53;
block_52:
    var_r4_7 += 1;
    M2C_FIELD(arg0, M2C_UNK **, 0x30) = (M2C_UNK *) *M2C_FIELD(arg0, M2C_UNK **, 0x30);
loop_53:
    if (var_r4_7 < (u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), u8 *, 0x76)) {
        goto block_52;
    }
    M2C_FIELD(arg0, volatile u8 *, 0x34) = 0U;
loop_55:
    temp_r5_4 = (M2C_UNK *) (*M2C_FIELD(arg0, M2C_UNK **, 0x30));
    if (temp_r5_4 != NULL) {
        goto block_43;
    }
    var_r0_2 = NULL;
block_57:
    var_r3 = var_r0_2;
    goto loop_106;
block_58:
    if (fn_800E1714((u32) var_r3, ((s32)0)) == 0) {
        goto loop_88;
    }
    M2C_FIELD(arg0, volatile u8 *, 0x34) = (u8) (M2C_FIELD(arg0, volatile u8 *, 0x34) + 1);
    goto loop_72;
block_60:
    goto loop_67;
block_61:
    if (!(M2C_FIELD(temp_r5_5, u8 *, 5) & (1 << temp_r6_5))) {
        goto block_66;
    }
    var_r4_8 = M2C_FIELD(temp_r5_5, M2C_UNK **, 0);
    var_r3 = temp_r5_5 + ((M2C_FIELD(arg0, u8 *, 0x35) * temp_r6_5) + 8);
    if (var_r4_8 == NULL) {
        goto block_64;
    }
    goto block_65;
block_64:
    var_r4_8 = NULL;
block_65:
    lbl_803861E4 = var_r4_8;
    goto block_74;
block_66:
    M2C_FIELD(arg0, volatile u8 *, 0x34) = (u8) (M2C_FIELD(arg0, volatile u8 *, 0x34) + 1);
loop_67:
    temp_r6_5 = M2C_FIELD(arg0, volatile u8 *, 0x34);
    if (temp_r6_5 < (u8) M2C_FIELD(temp_r5_5, u8 *, 4)) {
        goto block_61;
    }
    var_r4_9 = 0U;
    goto loop_70;
block_69:
    var_r4_9 += 1;
    M2C_FIELD(arg0, M2C_UNK **, 0x30) = (M2C_UNK *) *M2C_FIELD(arg0, M2C_UNK **, 0x30);
loop_70:
    if (var_r4_9 < (u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), u8 *, 0x76)) {
        goto block_69;
    }
    M2C_FIELD(arg0, volatile u8 *, 0x34) = 0U;
loop_72:
    temp_r5_5 = (M2C_UNK *) (*M2C_FIELD(arg0, M2C_UNK **, 0x30));
    if (temp_r5_5 != NULL) {
        goto block_60;
    }
    var_r3 = NULL;
block_74:
    M2C_FIELD(arg0, s16 *, 0x20) = (s16) (M2C_FIELD(arg0, s16 *, 0x20) + 1);
    goto loop_106;
block_76:
    goto loop_83;
block_77:
    if (!(M2C_FIELD(temp_r5_6, u8 *, 5) & (1 << temp_r6_6))) {
        goto block_82;
    }
    var_r4_10 = M2C_FIELD(temp_r5_6, M2C_UNK **, 0);
    var_r3_3 = temp_r5_6 + ((M2C_FIELD(arg0, u8 *, 0x35) * temp_r6_6) + 8);
    if (var_r4_10 == NULL) {
        goto block_80;
    }
    goto block_81;
block_80:
    var_r4_10 = NULL;
block_81:
    lbl_803861E4 = var_r4_10;
    goto block_90;
block_82:
    M2C_FIELD(arg0, volatile u8 *, 0x34) = (u8) (M2C_FIELD(arg0, volatile u8 *, 0x34) + 1);
loop_83:
    temp_r6_6 = M2C_FIELD(arg0, volatile u8 *, 0x34);
    if (temp_r6_6 < (u8) M2C_FIELD(temp_r5_6, u8 *, 4)) {
        goto block_77;
    }
    var_r4_11 = 0U;
    goto loop_86;
block_85:
    var_r4_11 += 1;
    M2C_FIELD(arg0, M2C_UNK **, 0x30) = (M2C_UNK *) *M2C_FIELD(arg0, M2C_UNK **, 0x30);
loop_86:
    if (var_r4_11 < (u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), u8 *, 0x76)) {
        goto block_85;
    }
    M2C_FIELD(arg0, volatile u8 *, 0x34) = 0U;
loop_88:
    temp_r5_6 = (M2C_UNK *) (*M2C_FIELD(arg0, M2C_UNK **, 0x30));
    if (temp_r5_6 != NULL) {
        goto block_76;
    }
    var_r3_3 = NULL;
block_90:
    fn_800E1948(var_r3_3);
    temp_r4_2 = (M2C_UNK *) (*M2C_FIELD(arg0, M2C_UNK **, 0x30));
    M2C_FIELD(temp_r4_2, u8 *, 5) = (u8) (M2C_FIELD(temp_r4_2, u8 *, 5) & ~(1 << M2C_FIELD(arg0, volatile u8 *, 0x34)));
    temp_r5_7 = M2C_FIELD(arg0, M2C_UNK **, 0x30);
    if ((u8) M2C_FIELD(*temp_r5_7, u8 *, 5) != 0) {
        goto loop_104;
    }
    fn_800D7268((u32) M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 **, 0x40), arg0 + 0x28, (u32) temp_r5_7, (u32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), u8 *, 0x76), ((s32)0), ((s32)0));
    M2C_FIELD(arg0, volatile u8 *, 0x34) = 0U;
    goto loop_104;
block_92:
    goto loop_99;
block_93:
    if (!(M2C_FIELD(temp_r5_8, u8 *, 5) & (1 << temp_r6_7))) {
        goto block_98;
    }
    var_r4_12 = M2C_FIELD(temp_r5_8, M2C_UNK **, 0);
    var_r3 = temp_r5_8 + ((M2C_FIELD(arg0, u8 *, 0x35) * temp_r6_7) + 8);
    if (var_r4_12 == NULL) {
        goto block_96;
    }
    goto block_97;
block_96:
    var_r4_12 = NULL;
block_97:
    lbl_803861E4 = var_r4_12;
    goto loop_106;
block_98:
    M2C_FIELD(arg0, volatile u8 *, 0x34) = (u8) (M2C_FIELD(arg0, volatile u8 *, 0x34) + 1);
loop_99:
    temp_r6_7 = M2C_FIELD(arg0, volatile u8 *, 0x34);
    if (temp_r6_7 < (u8) M2C_FIELD(temp_r5_8, u8 *, 4)) {
        goto block_93;
    }
    var_r4_13 = 0U;
    goto loop_102;
block_101:
    var_r4_13 += 1;
    M2C_FIELD(arg0, M2C_UNK **, 0x30) = (M2C_UNK *) *M2C_FIELD(arg0, M2C_UNK **, 0x30);
loop_102:
    if (var_r4_13 < (u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), u8 *, 0x76)) {
        goto block_101;
    }
    M2C_FIELD(arg0, volatile u8 *, 0x34) = 0U;
loop_104:
    temp_r5_8 = (M2C_UNK *) (*M2C_FIELD(arg0, M2C_UNK **, 0x30));
    if (temp_r5_8 != NULL) {
        goto block_92;
    }
    var_r3 = NULL;
loop_106:
    if (var_r3 != NULL) {
        goto block_24;
    }
    temp_r3 = M2C_FIELD(arg0, void **, 4);
    temp_f0 = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), u8 *, 0xEE) * M2C_FIELD(temp_r3, f32 *, 0xE8);
    if (!(lbl_803861AC < temp_f0)) {
        goto block_109;
    }
    lbl_803861AC = temp_f0;
block_109:
    return (u32) temp_r3;
}
