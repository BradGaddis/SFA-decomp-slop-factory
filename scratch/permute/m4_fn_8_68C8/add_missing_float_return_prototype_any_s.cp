#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_801F75F0(M2C_UNK, M2C_UNK, f32, f32, f32, f32, f32, f32, f32);

M2C_UNK fn_8_2F98(M2C_UNK *, s32);                  /* extern */
M2C_UNK *fn_8_3178(M2C_UNK *, M2C_UNK *, s32, M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK *, M2C_UNK); /* extern */
s32 fn_8_74D8();                                    /* extern */
s32 fn_8_7900(M2C_UNK);                             /* extern */
f32 fn_8_8C0C(M2C_UNK *, M2C_UNK *);                /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern "C" M2C_UNK *lbl_8_bss_18;
__declspec(section ".data") extern u32 lbl_8_bss_1C;
__declspec(section ".data") extern u32 lbl_8_bss_20;
__declspec(section ".data") extern u8 lbl_8_bss_24[];
extern "C" M2C_UNK *lbl_8_bss_28;
extern "C" M2C_UNK *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern s32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_data_AFC;
__declspec(section ".data") extern M2C_UNK lbl_8_data_B30;
__declspec(section ".data") extern M2C_UNK lbl_8_data_B5C;
__declspec(section ".data") extern M2C_UNK lbl_8_data_B88;
__declspec(section ".data") extern M2C_UNK lbl_8_data_BA0;
__declspec(section ".data") extern M2C_UNK lbl_8_data_BB8;
__declspec(section ".data") extern M2C_UNK lbl_8_data_BDC;
__declspec(section ".data") extern M2C_UNK lbl_8_data_FA8;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_2A0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_2D0;

    extern M2C_UNK __m2c_bw2;
    extern M2C_UNK __m2c_bw1;
    extern M2C_UNK __m2c_bw4;
    extern M2C_UNK __m2c_bw3;
    extern M2C_UNK __m2c_bw7;
    extern M2C_UNK __m2c_bw6;
    extern M2C_UNK __m2c_bw5;
    extern M2C_UNK __m2c_bw8;
extern "C" M2C_UNK *fn_8_68C8(s32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    s32 sp8;
    M2C_UNK **temp_r4;
    M2C_UNK **temp_r4_3;
    M2C_UNK **temp_r4_5;
    M2C_UNK **temp_r4_7;
    M2C_UNK **temp_r4_9;
    M2C_UNK *temp_r4_10;
    M2C_UNK *temp_r4_2;
    M2C_UNK *temp_r4_4;
    M2C_UNK *temp_r4_6;
    M2C_UNK *temp_r4_8;
    M2C_UNK *var_r26;
    M2C_UNK *var_r26_2;
    M2C_UNK *var_r27;
    M2C_UNK *var_r30;
    M2C_UNK *var_r31;
    M2C_UNK *var_r4;
    M2C_UNK *var_r4_2;
    M2C_UNK *var_r4_3;
    M2C_UNK *var_r4_4;
    M2C_UNK *var_r4_5;
    M2C_UNK *var_r7;
    M2C_UNK *var_r7_2;
    M2C_UNK *var_r7_3;
    M2C_UNK *var_r7_4;
    M2C_UNK *var_r7_5;
    f32 var_f1;
    s32 temp_r6;
    s32 temp_r6_10;
    s32 temp_r6_11;
    s32 temp_r6_12;
    s32 temp_r6_13;
    s32 temp_r6_2;
    s32 temp_r6_4;
    s32 temp_r6_5;
    s32 temp_r6_7;
    s32 temp_r6_8;
    s32 var_r3;
    s32 var_r3_2;
    s32 var_r3_3;
    s32 var_r3_4;
    s32 var_r3_5;
    s32 var_r4_6;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r6_3;
    s32 var_r6_4;
    s32 var_r6_5;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r0_4;
    u32 temp_r0_5;
    u32 temp_r0_6;
    u32 temp_r0_7;
    u32 temp_r10;
    u32 temp_r10_2;
    u32 temp_r10_3;
    u32 temp_r5;
    u32 temp_r5_2;
    u32 temp_r5_3;
    u32 temp_r5_4;
    u32 temp_r5_5;
    u32 temp_r6_3;
    u32 temp_r6_6;
    u32 temp_r6_9;
    u32 temp_r7;
    u32 temp_r7_2;

    var_f1 = farg0;
    temp_r0 = 0x4BU >> lbl_8_bss_30;
    if (temp_r0 != 0) {
        goto block_2;
    }
    var_r3 = 0;
    goto block_4;
block_2:
    var_r3 = 0x1F - CLZ(temp_r0);
    if (var_r3 < (s32) lbl_8_bss_34) {
        goto block_4;
    }
    var_r3 = -1;
block_4:
    if (var_r3 == -1) {
        goto block_10;
    }
    temp_r6 = var_r3 * 4;
    var_r4 = (int *) (M2C_FIELD(lbl_8_bss_24 + temp_r6, M2C_UNK *, 0));
    if (var_r4 == NULL) {
        goto block_10;
    }
    if ((u32) var_r4 < (u32) (unsigned int) lbl_8_bss_10) {
        goto block_8;
    }
    if ((u32) var_r4 < (u32) (lbl_8_bss_10 + (unsigned int) lbl_8_bss_14)) {
        goto block_9;
    }
block_8:
    __m2c_bw1 = (fn_801F75F0((u32) &lbl_8_rodata_2A0, var_f1, farg1, farg2, farg3, farg4, farg5, farg6, farg7));
    var_f1 = (*( f32 *)(void *)&__m2c_bw1);
    var_r26_2 = (M2C_UNK *) 0;
    goto block_36;
block_9:
    *(lbl_8_bss_24 + temp_r6) = M2C_FIELD(var_r4, M2C_UNK *, 0);
    goto block_30;
block_10:
    var_r6 = 0x50;
    var_r4 = lbl_8_bss_18;
    if (var_r3 == -1) {
        goto block_12;
    }
    var_r6 = 1 << (lbl_8_bss_30 + (var_r3 + 1));
block_12:
    temp_r10 = var_r6 + 0x10;
    if (temp_r10 <= (u32) lbl_8_bss_1C) {
        goto block_28;
    }
    var_r7 = lbl_8_bss_28;
    goto loop_25;
block_14:
  temp_r5 = (((temp_r6_2 + 0xF) & 0xFFFFFFF0) + 0x10) - temp_r10;
     temp_r6_2 = M2C_FIELD(var_r7, s32 *, 8);
    if (temp_r5 != 0U) {
        goto block_22;
    }
    temp_r4 = M2C_FIELD(var_r7, M2C_UNK ***, 4);
    if (temp_r4 == NULL) {
        goto block_17;
    }
    *temp_r4 = M2C_FIELD(var_r7, M2C_UNK **, 0);
block_17:
    temp_r4_2 = M2C_FIELD(var_r7, M2C_UNK **, 0);
    if (temp_r4_2 == NULL) {
        goto block_19;
    }
    M2C_FIELD(temp_r4_2, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(var_r7, M2C_UNK ***, 4);
block_19:
    if ((M2C_UNK *) lbl_8_bss_28 != var_r7) {
        goto block_21;
    }
    lbl_8_bss_28 = M2C_FIELD(var_r7, M2C_UNK **, 0);
block_21:
    var_r4 = var_r7;
    goto block_26;
block_22:
    if (temp_r5 <= 0x10U) {
        goto block_24;
    }
    var_r4 = var_r7 + temp_r5;
    M2C_FIELD(var_r7, s32 *, 8) = (s32) (temp_r6_2 - temp_r10);
    goto block_26;
block_24:
    var_r7 = M2C_FIELD(var_r7, M2C_UNK **, 0);
loop_25:
    if (var_r7 != NULL) {
        goto block_14;
    }
block_26:
    if (var_r7 != NULL) {
        goto block_30;
    }
    __m2c_bw2 = (fn_801F75F0((u32) &lbl_8_rodata_2D0, var_f1, farg1, farg2, farg3, farg4, farg5, farg6, farg7));
    var_f1 = (*( f32 *)(void *)&__m2c_bw2);
    var_r26_2 = (M2C_UNK *) 0;
    goto block_36;
block_28:
    temp_r6_3 = lbl_8_bss_1C - temp_r10;
    lbl_8_bss_1C = temp_r6_3;
    lbl_8_bss_18 += temp_r10;
    if (temp_r6_3 >= (u32) lbl_8_bss_20) {
        goto block_30;
    }
    lbl_8_bss_20 = temp_r6_3;
block_30:
    if (var_r3 != -1) {
        goto block_32;
    }
    M2C_FIELD(var_r4, s32 *, 8) = 0x4C;
    goto block_33;
block_32:
    M2C_FIELD(var_r4, s32 *, 8) = var_r3;
block_33:
    M2C_FIELD(var_r4, s32 *, 4) = 0;
    if ((M2C_UNK *) lbl_8_bss_2C == NULL) {
        goto block_35;
    }
    M2C_FIELD(lbl_8_bss_2C, M2C_UNK **, 4) = var_r4;
block_35:
    var_r26_2 = var_r4 + 0x10;
    M2C_FIELD(var_r4, M2C_UNK **, 0) = lbl_8_bss_2C;
    lbl_8_bss_2C = var_r4;
    M2C_FIELD(var_r4, s32 *, 0xC) = 0;
block_36:
    if (var_r26_2 == NULL) {
        goto block_38;
    }
    M2C_FIELD(var_r26_2, M2C_UNK **, 0) = (M2C_UNK *) &lbl_8_data_FA8;
    M2C_FIELD(var_r26_2, M2C_UNK **, 0) = (M2C_UNK *) &lbl_8_data_AFC;
    M2C_FIELD(var_r26_2, s32 *, 0xC) = 0;
    M2C_FIELD(var_r26_2, s32 *, 0x10) = 0;
    M2C_FIELD(var_r26_2, s32 *, 0x14) = 0;
    M2C_FIELD(var_r26_2, s32 *, 0x18) = 0;
    M2C_FIELD(var_r26_2, s32 *, 0x1C) = 0;
    M2C_FIELD(var_r26_2, s32 *, 0x20) = 0;
    var_f1 = fn_8_8C0C(var_r26_2 + 0x24,(M2C_UNK *)(&lbl_8_data_AFC));
block_38:
    temp_r0_2 = 0x17U >> lbl_8_bss_30;
    if (temp_r0_2 != 0) {
        goto block_40;
    }
    var_r3_2 = 0;
    goto block_42;
block_40:
    var_r3_2 = 0x1F - CLZ(temp_r0_2);
    if (var_r3_2 < (s32) lbl_8_bss_34) {
        goto block_42;
    }
    var_r3_2 = -1;
block_42:
    if (var_r3_2 == -1) {
        goto block_48;
    }
    temp_r6_4 = var_r3_2 * 4;
    var_r4_2 = (int *) (M2C_FIELD(lbl_8_bss_24 + temp_r6_4, M2C_UNK *, 0));
    if (var_r4_2 == NULL) {
        goto block_48;
    }
    if ((u32) var_r4_2 < (u32) (unsigned int) lbl_8_bss_10) {
        goto block_46;
    }
    if ((u32) var_r4_2 < (u32) (lbl_8_bss_10 + (unsigned int) lbl_8_bss_14)) {
        goto block_47;
    }
block_46:
    __m2c_bw3 = (fn_801F75F0((u32) &lbl_8_rodata_2A0, var_f1, (f32)(((s32)0)) , (f32)(((s32)0)) , (f32)(((s32)0)) , (f32)(((s32)0)) , (f32)(((s32)0)) , (f32)(((s32)0)) , (f32)(((s32)0)) ));
    var_f1 = (*( f32 *)(void *)&__m2c_bw3);
    var_r31 = (M2C_UNK *) 0;
    goto block_74;
block_47:
    *(lbl_8_bss_24 + temp_r6_4) = *var_r4_2;
    goto block_68;
block_48:
    var_r6_2 = 0x20;
    var_r4_2 = lbl_8_bss_18;
    if (var_r3_2 == -1) {
        goto block_50;
    }
    var_r6_2 = 1 << (lbl_8_bss_30 + (var_r3_2 + 1));
block_50:
    temp_r10_2 = var_r6_2 + 0x10;
    if (temp_r10_2 <= (u32) lbl_8_bss_1C) {
        goto block_66;
    }
    var_r7_2 = lbl_8_bss_28;
    goto loop_63;
block_52:
    temp_r6_5 = M2C_FIELD(var_r7_2, s32 *, 8);
    temp_r5_2 = (((temp_r6_5 + 0xF) & 0xFFFFFFF0) + 0x10) - temp_r10_2;
    if (temp_r5_2 != 0U) {
        goto block_60;
    }
    temp_r4_3 = M2C_FIELD(var_r7_2, M2C_UNK ***, 4);
    if (temp_r4_3 == NULL) {
        goto block_55;
    }
    *temp_r4_3 = M2C_FIELD(var_r7_2, M2C_UNK **, 0);
block_55:
    temp_r4_4 = M2C_FIELD(var_r7_2, M2C_UNK **, 0);
    if (temp_r4_4 == NULL) {
        goto block_57;
    }
    M2C_FIELD(temp_r4_4, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(var_r7_2, M2C_UNK ***, 4);
block_57:
    if ((M2C_UNK *) lbl_8_bss_28 != var_r7_2) {
        goto block_59;
    }
    lbl_8_bss_28 = M2C_FIELD(var_r7_2, M2C_UNK **, 0);
block_59:
    var_r4_2 = var_r7_2;
    goto block_64;
block_60:
    if (temp_r5_2 <= 0x10U) {
        goto block_62;
    }
    var_r4_2 = var_r7_2 + temp_r5_2;
    M2C_FIELD(var_r7_2, s32 *, 8) = (s32) (temp_r6_5 - temp_r10_2);
    goto block_64;
block_62:
    var_r7_2 = M2C_FIELD(var_r7_2, M2C_UNK **, 0);
loop_63:
    if (var_r7_2 != NULL) {
        goto block_52;
    }
block_64:
    if (var_r7_2 != NULL) {
        goto block_68;
    }
    __m2c_bw4 = (fn_801F75F0((u32) &lbl_8_rodata_2D0, var_f1, (f32)(((s32)0)) , (f32)(((s32)0)) , (f32)(((s32)0)) , (f32)(((s32)0)) , (f32)(((s32)0)) , (f32)(((s32)0)) , (f32)(((s32)0)) ));
    var_f1 = (*( f32 *)(void *)&__m2c_bw4);
    var_r31 = (M2C_UNK *) 0;
    goto block_74;
block_66:
    temp_r6_6 = lbl_8_bss_1C - temp_r10_2;
    lbl_8_bss_1C = temp_r6_6;
    lbl_8_bss_18 += temp_r10_2;
    if (temp_r6_6 >= (u32) lbl_8_bss_20) {
        goto block_68;
    }
    lbl_8_bss_20 = temp_r6_6;
block_68:
    if (var_r3_2 != -1) {
        goto block_70;
    }
    M2C_FIELD(var_r4_2, s32 *, 8) = 0x18;
    goto block_71;
block_70:
    M2C_FIELD(var_r4_2, s32 *, 8) = var_r3_2;
block_71:
    M2C_FIELD(var_r4_2, s32 *, 4) = 0;
    if ((M2C_UNK *) lbl_8_bss_2C == NULL) {
        goto block_73;
    }
    M2C_FIELD(lbl_8_bss_2C, M2C_UNK **, 4) = var_r4_2;
block_73:
    var_r31 = var_r4_2 + 0x10;
    M2C_FIELD(var_r4_2, M2C_UNK **, 0) = lbl_8_bss_2C;
    lbl_8_bss_2C = var_r4_2;
    M2C_FIELD(var_r4_2, s32 *, 0xC) = 0;
block_74:
    if (var_r31 == NULL) {
        goto block_76;
    }
    M2C_FIELD(var_r31, M2C_UNK **, 4) = &lbl_8_data_BB8;
    M2C_FIELD(var_r31, M2C_UNK **, 4) = &lbl_8_data_BDC;
    M2C_FIELD(var_r31, s32 *, 8) = 0;
    M2C_FIELD(var_r31, s32 *, 0xC) = 0;
    M2C_FIELD(var_r31, s32 *, 0x10) = 0;
    M2C_FIELD(var_r31, s32 *, 0x14) = 0;
block_76:
    temp_r0_3 = 0xFU >> lbl_8_bss_30;
    if (temp_r0_3 != 0) {
        goto block_78;
    }
    var_r3_3 = 0;
    goto block_80;
block_78:
    var_r3_3 = 0x1F - CLZ(temp_r0_3);
    if (var_r3_3 < (s32) lbl_8_bss_34) {
        goto block_80;
    }
    var_r3_3 = -1;
block_80:
    if (var_r3_3 == -1) {
        goto block_86;
    }
    temp_r6_7 = var_r3_3 * 4;
    var_r4_3 = (int *) (*(lbl_8_bss_24 + temp_r6_7));
    if (var_r4_3 == NULL) {
        goto block_86;
    }
    if ((u32) var_r4_3 < (u32) (unsigned int) lbl_8_bss_10) {
        goto block_84;
    }
    if ((u32) var_r4_3 < (u32) (lbl_8_bss_10 + (unsigned int) lbl_8_bss_14)) {
        goto block_85;
    }
block_84:
    __m2c_bw5 = (fn_801F75F0((u32) &lbl_8_rodata_2A0, var_f1, (f32)(((s32)0)) , (f32)(((s32)0)) , (f32)(((s32)0)) , (f32)(((s32)0)) , (f32)(((s32)0)) , (f32)(((s32)0)) , (f32)(((s32)0)) ));
    var_f1 = (*( f32 *)(void *)&__m2c_bw5);
    var_r30 = (M2C_UNK *) 0;
    goto block_112;
block_85:
    *(lbl_8_bss_24 + temp_r6_7) = *var_r4_3;
    goto block_106;
block_86:
    var_r6_3 = 0x10;
    var_r4_3 = lbl_8_bss_18;
    if (var_r3_3 == -1) {
        goto block_88;
    }
    var_r6_3 = 1 << (lbl_8_bss_30 + (var_r3_3 + 1));
block_88:
    temp_r10_3 = var_r6_3 + 0x10;
    if (temp_r10_3 <= (u32) lbl_8_bss_1C) {
        goto block_104;
    }
    var_r7_3 = lbl_8_bss_28;
    goto loop_101;
block_90:
    temp_r6_8 = M2C_FIELD(var_r7_3, s32 *, 8);
    temp_r5_3 = (((temp_r6_8 + 0xF) & 0xFFFFFFF0) + 0x10) - temp_r10_3;
    if (temp_r5_3 != 0U) {
        goto block_98;
    }
    temp_r4_5 = M2C_FIELD(var_r7_3, M2C_UNK ***, 4);
    if (temp_r4_5 == NULL) {
        goto block_93;
    }
    *temp_r4_5 = M2C_FIELD(var_r7_3, M2C_UNK **, 0);
block_93:
    temp_r4_6 = M2C_FIELD(var_r7_3, M2C_UNK **, 0);
    if (temp_r4_6 == NULL) {
        goto block_95;
    }
    M2C_FIELD(temp_r4_6, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(var_r7_3, M2C_UNK ***, 4);
block_95:
    if ((M2C_UNK *) lbl_8_bss_28 != var_r7_3) {
        goto block_97;
    }
    lbl_8_bss_28 = M2C_FIELD(var_r7_3, M2C_UNK **, 0);
block_97:
    var_r4_3 = var_r7_3;
    goto block_102;
block_98:
    if (temp_r5_3 <= 0x10U) {
        goto block_100;
    }
    var_r4_3 = var_r7_3 + temp_r5_3;
    M2C_FIELD(var_r7_3, s32 *, 8) = (s32) (temp_r6_8 - temp_r10_3);
    goto block_102;
block_100:
    var_r7_3 = M2C_FIELD(var_r7_3, M2C_UNK **, 0);
loop_101:
    if (var_r7_3 != NULL) {
        goto block_90;
    }
block_102:
    if (var_r7_3 != NULL) {
        goto block_106;
    }
    __m2c_bw6 = (fn_801F75F0((u32) &lbl_8_rodata_2D0, var_f1, (f32)(((s32)0)) , (f32)(((s32)0)) , (f32)(((s32)0)) , (f32)(((s32)0)) , (f32)(((s32)0)) , (f32)(((s32)0)) , (f32)(((s32)0)) ));
    var_f1 = (*( f32 *)(void *)&__m2c_bw6);
    var_r30 = (M2C_UNK *) 0;
    goto block_112;
block_104:
    temp_r6_9 = lbl_8_bss_1C - temp_r10_3;
    lbl_8_bss_1C = temp_r6_9;
    lbl_8_bss_18 += temp_r10_3;
    if (temp_r6_9 >= (u32) lbl_8_bss_20) {
        goto block_106;
    }
    lbl_8_bss_20 = temp_r6_9;
block_106:
    if (var_r3_3 != -1) {
        goto block_108;
    }
    M2C_FIELD(var_r4_3, s32 *, 8) = 0x10;
    goto block_109;
block_108:
    M2C_FIELD(var_r4_3, s32 *, 8) = var_r3_3;
block_109:
    M2C_FIELD(var_r4_3, s32 *, 4) = 0;
    if ((M2C_UNK *) lbl_8_bss_2C == NULL) {
        goto block_111;
    }
    M2C_FIELD(lbl_8_bss_2C, M2C_UNK **, 4) = var_r4_3;
block_111:
    var_r30 = var_r4_3 + 0x10;
    M2C_FIELD(var_r4_3, M2C_UNK **, 0) = lbl_8_bss_2C;
    lbl_8_bss_2C = var_r4_3;
    M2C_FIELD(var_r4_3, s32 *, 0xC) = 0;
block_112:
    if (var_r30 == NULL) {
        goto block_114;
    }
    M2C_FIELD(var_r30, M2C_UNK **, 4) = &lbl_8_data_B88;
    M2C_FIELD(var_r30, M2C_UNK **, 4) = &lbl_8_data_BA0;
    M2C_FIELD(var_r30, s32 *, 8) = 0;
    M2C_FIELD(var_r30, s32 *, 0xC) = 0;
block_114:
    temp_r0_4 = 0x23U >> lbl_8_bss_30;
    if (temp_r0_4 != 0) {
        goto block_116;
    }
    var_r3_4 = 0;
    goto block_118;
block_116:
    var_r3_4 = 0x1F - CLZ(temp_r0_4);
    if (var_r3_4 < (s32) lbl_8_bss_34) {
        goto block_118;
    }
    var_r3_4 = -1;
block_118:
    if (var_r3_4 == -1) {
        goto block_124;
    }
    temp_r6_10 = var_r3_4 * 4;
    var_r4_4 = (int *) (*(lbl_8_bss_24 + temp_r6_10));
    if (!var_r4_4) {
        goto block_124;
    }
    if ((u32) var_r4_4 < (u32) (unsigned int) lbl_8_bss_10) {
        goto block_122;
    }
    if ((u32) var_r4_4 < (u32) (lbl_8_bss_10 + (unsigned int) lbl_8_bss_14)) {
        goto block_123;
    }
block_122:
    __m2c_bw7 = (fn_801F75F0((u32) &lbl_8_rodata_2A0, var_f1, (f32)(((s32)0)) , (f32)(((s32)0)) , (f32)(((s32)0)) , (f32)(((s32)0)) , (f32)(((s32)0)) , (f32)(((s32)0)) , (f32)(((s32)0)) ));
    var_f1 = (*( f32 *)(void *)&__m2c_bw7);
    var_r27 = (M2C_UNK *) 0;
    goto block_150;
block_123:
    *(lbl_8_bss_24 + temp_r6_10) = *var_r4_4;
    goto block_144;
block_124:
    var_r6_4 = 0x30;
    var_r4_4 = lbl_8_bss_18;
    if (var_r3_4 == -1) {
        goto block_126;
    }
    var_r6_4 = 1 << (lbl_8_bss_30 + (var_r3_4 + 1));
block_126:
    temp_r0_5 = var_r6_4 + 0x10;
    if (temp_r0_5 <= (u32) lbl_8_bss_1C) {
        goto block_142;
    }
    var_r7_4 = lbl_8_bss_28;
    goto loop_139;
block_128:
    temp_r6_11 = M2C_FIELD(var_r7_4, s32 *, 8);
    temp_r5_4 = (((temp_r6_11 + 0xF) & 0xFFFFFFF0) + 0x10) - temp_r0_5;
    if (temp_r5_4 != 0U) {
        goto block_136;
    }
    temp_r4_7 = M2C_FIELD(var_r7_4, M2C_UNK ***, 4);
    if (temp_r4_7 == NULL) {
        goto block_131;
    }
    *temp_r4_7 = M2C_FIELD(var_r7_4, M2C_UNK **, 0);
block_131:
    temp_r4_8 = M2C_FIELD(var_r7_4, M2C_UNK **, 0);
    if (temp_r4_8 == NULL) {
        goto block_133;
    }
    M2C_FIELD(temp_r4_8, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(var_r7_4, M2C_UNK ***, 4);
block_133:
    if ((M2C_UNK *) lbl_8_bss_28 != var_r7_4) {
        goto block_135;
    }
    lbl_8_bss_28 = M2C_FIELD(var_r7_4, M2C_UNK **, 0);
block_135:
    var_r4_4 = var_r7_4;
    goto block_140;
block_136:
    if (temp_r5_4 <= 0x10U) {
        goto block_138;
    }
    var_r4_4 = var_r7_4 + temp_r5_4;
    M2C_FIELD(var_r7_4, s32 *, 8) = (s32) (temp_r6_11 - temp_r0_5);
    goto block_140;
block_138:
    var_r7_4 = M2C_FIELD(var_r7_4, M2C_UNK **, 0);
loop_139:
    if (var_r7_4 != NULL) {
        goto block_128;
    }
block_140:
    if (var_r7_4 != NULL) {
        goto block_144;
    }
    __m2c_bw8 = (fn_801F75F0((u32) &lbl_8_rodata_2D0, var_f1, (f32)(((s32)0)) , (f32)(((s32)0)) , (f32)(((s32)0)) , (f32)(((s32)0)) , (f32)(((s32)0)) , (f32)(((s32)0)) , (f32)(((s32)0)) ));
    var_f1 = (*( f32 *)(void *)&__m2c_bw8);
    var_r27 = (M2C_UNK *) 0;
    goto block_150;
block_142:
    temp_r7 = lbl_8_bss_1C - temp_r0_5;
    lbl_8_bss_1C = temp_r7;
    lbl_8_bss_18 += temp_r0_5;
    if (temp_r7 >= (u32) lbl_8_bss_20) {
        goto block_144;
    }
    lbl_8_bss_20 = temp_r7;
block_144:
    if (var_r3_4 != -1) {
        goto block_146;
    }
    M2C_FIELD(var_r4_4, s32 *, 8) = 0x24;
    goto block_147;
block_146:
    M2C_FIELD(var_r4_4, s32 *, 8) = var_r3_4;
block_147:
    M2C_FIELD(var_r4_4, s32 *, 4) = 0;
    if ((M2C_UNK *) !lbl_8_bss_2C) {
        goto block_149;
    }
    M2C_FIELD(lbl_8_bss_2C, M2C_UNK **, 4) = var_r4_4;
block_149:
    var_r27 = var_r4_4 + 0x10;
    M2C_FIELD(var_r4_4, M2C_UNK **, 0) = lbl_8_bss_2C;
    lbl_8_bss_2C = var_r4_4;
    M2C_FIELD(var_r4_4, s32 *, 0xC) = 0;
block_150:
    if (var_r27 == NULL) {
        goto block_152;
    }
    M2C_FIELD(var_r27, M2C_UNK **, 4) = &lbl_8_data_B30;
    M2C_FIELD(var_r27, M2C_UNK **, 4) = &lbl_8_data_B5C;
    M2C_FIELD(var_r27, s32 *, 8) = 0;
    M2C_FIELD(var_r27, s32 *, 0xC) = 0;
    M2C_FIELD(var_r27, s32 *, 0x10) = 0;
    M2C_FIELD(var_r27, s32 *, 0x14) = 0;
    M2C_FIELD(var_r27, s32 *, 0x18) = 0;
    M2C_FIELD(var_r27, s32 *, 0x1C) = 0;
    M2C_FIELD(var_r27, s32 *, 0x20) = 0;
block_152:
    temp_r0_6 = 0x137U >> lbl_8_bss_30;
    if (temp_r0_6 != 0) {
        goto block_154;
    }
    var_r3_5 = 0;
    goto block_156;
block_154:
    var_r3_5 = 0x1F - CLZ(temp_r0_6);
    if (var_r3_5 < (s32) lbl_8_bss_34) {
        goto block_156;
    }
    var_r3_5 = -1;
block_156:
    if (var_r3_5 == -1) {
        goto block_162;
    }
    temp_r6_12 = var_r3_5 * 4;
    var_r4_5 = (int *) (*(lbl_8_bss_24 + temp_r6_12));
    if (!var_r4_5) {
        goto block_162;
    }
    if ((u32) var_r4_5 < (u32) (unsigned int) lbl_8_bss_10) {
        goto block_160;
    }
    if ((u32) var_r4_5 < (u32) (lbl_8_bss_10 + (unsigned int) lbl_8_bss_14)) {
        goto block_161;
    }
block_160:
    fn_801F75F0((u32) &lbl_8_rodata_2A0, var_f1, (f32)(((s32)0)) , (f32)(((s32)0)) , (f32)(((s32)0)) , (f32)(((s32)0)) , (f32)(((s32)0)) , (f32)(((s32)0)) , (f32)(((s32)0)) );
    var_r26 = (M2C_UNK *) 0;
    goto block_188;
block_161:
    *(lbl_8_bss_24 + temp_r6_12) = *var_r4_5;
    goto block_182;
block_162:
    var_r6_5 = 0x140;
    var_r4_5 = lbl_8_bss_18;
    if (var_r3_5 == -1) {
        goto block_164;
    }
    var_r6_5 = 1 << (lbl_8_bss_30 + (var_r3_5 + 1));
block_164:
    temp_r0_7 = var_r6_5 + 0x10;
    if (temp_r0_7 <= (u32) lbl_8_bss_1C) {
        goto block_180;
    }
    var_r7_5 = lbl_8_bss_28;
    goto loop_177;
block_166:
    temp_r6_13 = M2C_FIELD(var_r7_5, s32 *, 8);
    temp_r5_5 = (((temp_r6_13 + 0xF) & 0xFFFFFFF0) + 0x10) - temp_r0_7;
    if (temp_r5_5 != 0U) {
        goto block_174;
    }
    temp_r4_9 = M2C_FIELD(var_r7_5, M2C_UNK ***, 4);
    if (temp_r4_9 == NULL) {
        goto block_169;
    }
    *temp_r4_9 = M2C_FIELD(var_r7_5, M2C_UNK **, 0);
block_169:
    temp_r4_10 = M2C_FIELD(var_r7_5, M2C_UNK **, 0);
    if (temp_r4_10 == NULL) {
        goto block_171;
    }
    M2C_FIELD(temp_r4_10, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(var_r7_5, M2C_UNK ***, 4);
block_171:
    if ((M2C_UNK *) lbl_8_bss_28 != var_r7_5) {
        goto block_173;
    }
    lbl_8_bss_28 = M2C_FIELD(var_r7_5, M2C_UNK **, 0);
block_173:
    var_r4_5 = var_r7_5;
    goto block_178;
block_174:
    if (temp_r5_5 <= 0x10U) {
        goto block_176;
    }
    var_r4_5 = var_r7_5 + temp_r5_5;
    M2C_FIELD(var_r7_5, s32 *, 8) = (s32) (temp_r6_13 - temp_r0_7);
    goto block_178;
block_176:
    var_r7_5 = M2C_FIELD(var_r7_5, M2C_UNK **, 0);
loop_177:
    if (var_r7_5 != NULL) {
        goto block_166;
    }
block_178:
    if (var_r7_5 != NULL) {
        goto block_182;
    }
    fn_801F75F0((u32) &lbl_8_rodata_2D0, var_f1, (f32)(((s32)0)) , (f32)(((s32)0)) , (f32)(((s32)0)) , (f32)(((s32)0)) , (f32)(((s32)0)) , (f32)(((s32)0)) , (f32)(((s32)0)) );
    var_r26 = (M2C_UNK *) 0;
    goto block_188;
block_180:
    temp_r7_2 = lbl_8_bss_1C - temp_r0_7;
    lbl_8_bss_1C = temp_r7_2;
    lbl_8_bss_18 += temp_r0_7;
    if (temp_r7_2 >= (u32) lbl_8_bss_20) {
        goto block_182;
    }
    lbl_8_bss_20 = temp_r7_2;
block_182:
    if (var_r3_5 != -1) {
        goto block_184;
    }
    M2C_FIELD(var_r4_5, s32 *, 8) = 0x138;
    goto block_185;
block_184:
    M2C_FIELD(var_r4_5, s32 *, 8) = var_r3_5;
block_185:
    M2C_FIELD(var_r4_5, s32 *, 4) = 0;
    if ((M2C_UNK *) lbl_8_bss_2C == NULL) {
        goto block_187;
    }
    M2C_FIELD(lbl_8_bss_2C, M2C_UNK **, 4) = var_r4_5;
block_187:
    var_r26 = var_r4_5 + 0x10;
    M2C_FIELD(var_r4_5, M2C_UNK **, 0) = lbl_8_bss_2C;
    lbl_8_bss_2C = var_r4_5;
    M2C_FIELD(var_r4_5, s32 *, 0xC) = 0;
block_188:
    if (var_r26 == NULL) {
        goto block_190;
    }
    sp8 = 0;
    /* add `extern f32 fn_8_3178(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r26 = fn_8_3178((M2C_UNK *)(var_r26),(M2C_UNK *)(var_r26_2),arg0,(M2C_UNK *)(var_r31),(M2C_UNK *)(var_r30),0,(M2C_UNK *)(var_r27),0x3C);
block_190:
    if (!(M2C_FIELD(M2C_FIELD(var_r26, void **, 0xC), s32 *, 0x28) & 1)) {
        goto block_194;
    }
    var_r4_6 = fn_8_7900(0x178);
    if (var_r4_6 == 0) {
        goto block_193;
    }
    var_r4_6 = fn_8_74D8();
block_193:
    fn_8_2F98(var_r26, var_r4_6);
block_194:
    return var_r26;
}
