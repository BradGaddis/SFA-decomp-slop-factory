#include "types.h"

__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern void *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern u8 lbl_8_bss_24[];
extern void *lbl_8_bss_28;
extern void *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

    extern M2C_UNK __m2c_bw3;
    extern M2C_UNK __m2c_bw2;
    extern M2C_UNK __m2c_bw1;
    extern M2C_UNK __m2c_bw5;
    extern M2C_UNK __m2c_bw4;
    extern M2C_UNK __m2c_bw6;
void *fn_8_4C01C(void *arg0, u8 *arg1, u8 *arg2, f32 farg0) {
    f32 var_f1;
    s32 *temp_r4;
    s32 *temp_r4_4;
    s32 *temp_r4_5;
    s32 *temp_r5;
    s32 *temp_r5_2;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r25;
    s32 var_r6;
    s32 var_r6_2;
    u32 temp_r31;
    u32 temp_r7;
    u32 temp_r7_2;
    void **temp_r3_2;
    void **temp_r3_4;
    void **temp_r4_2;
    void **temp_r4_6;
    u8 *temp_r3;
    u8 *temp_r3_3;
    void *temp_r4_3;
    void *temp_r4_7;
    u8 *var_r25;
    u8 *var_r26;
    u8 *var_r27;

    var_f1 = farg0;
    if (arg1 != arg2) {
        goto block_2;
    }
    return arg1;
block_2:
    temp_r31 = M2C_FIELD(arg0, s32 *, 8) + (M2C_FIELD(arg0, s32 *, 4) * 8);
    temp_r25 = (s32) (temp_r31 - (u32) arg2) / 8;
    if (temp_r25 == 0) {
        goto block_37;
    }
    var_r26 = arg1;
    var_r27 = arg2;
    goto loop_36;
block_4:
    if (var_r26 == var_r27) {
        goto block_35;
    }
    temp_r4 = M2C_FIELD(var_r26, s32 **, 4);
    if (temp_r4 == NULL) {
        goto block_33;
    }
    temp_r0 = *temp_r4 - 1;
    *temp_r4 = temp_r0;
    if (temp_r0 != 0) {
        goto block_32;
    }
    temp_r5 = M2C_FIELD(var_r26, s32 **, 4);
    if (temp_r5 == NULL) {
        goto block_30;
    }
    temp_r3 = (unsigned char *) (temp_r5 - 0x10);
    if (!((s32) temp_r3 & 0xF)) {
        goto block_10;
    }
    __m2c_bw1 = (fn_801F75F0((u32) &lbl_8_rodata_304, var_f1));
    var_f1 = (*( f32 *)(void *)&__m2c_bw1);
    goto block_30;
block_10:
    if ((s32) M2C_FIELD(temp_r3, s32 *, 0xC) == 0) {
        goto block_12;
    }
    __m2c_bw2 = (fn_801F75F0((u32) &lbl_8_rodata_330, var_f1));
    var_f1 = (*( f32 *)(void *)&__m2c_bw2);
    goto block_30;
block_12:
    if ((u32) temp_r5 < (u32) (unsigned int) lbl_8_bss_10) {
        goto block_14;
    }
    if ((u32) temp_r5 < (u32) (lbl_8_bss_10 + (unsigned int) lbl_8_bss_14)) {
        goto block_15;
    }
block_14:
    __m2c_bw3 = (fn_801F75F0((u32) &lbl_8_rodata_364, var_f1));
    var_f1 = (*( f32 *)(void *)&__m2c_bw3);
    goto block_30;
block_15:
    temp_r4_2 = M2C_FIELD(temp_r3, void ***, 4);
    if (temp_r4_2 == NULL) {
        goto block_17;
    }
    *temp_r4_2 = M2C_FIELD(temp_r3, void **, 0);
block_17:
    temp_r4_3 = M2C_FIELD(temp_r3, void **, 0);
    if (temp_r4_3 == NULL) {
        goto block_19;
    }
    M2C_FIELD(temp_r4_3, void ***, 4) = (void **) M2C_FIELD(temp_r3, void ***, 4);
block_19:
    if ((void *) lbl_8_bss_2C != temp_r3) {
        goto block_21;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3, void **, 0);
block_21:
    temp_r7 = M2C_FIELD(temp_r3, u32 *, 8);
    var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_23;
    }
    var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
block_23:
    if ((void *) lbl_8_bss_18 != (void *) (temp_r3 + var_r6)) {
        goto block_25;
    }
    lbl_8_bss_18 = temp_r3;
    lbl_8_bss_1C += var_r6;
    goto block_30;
block_25:
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_29;
    }
    if ((void *) lbl_8_bss_28 == NULL) {
        goto block_28;
    }
    M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3;
block_28:
    M2C_FIELD(temp_r3, void ***, 4) = NULL;
    M2C_FIELD(temp_r3, void **, 0) = (void *) lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3;
    goto block_30;
block_29:
    M2C_FIELD(temp_r3, void **, 0) = (void *) M2C_FIELD(lbl_8_bss_24 + (temp_r7 * 4), M2C_UNK *, 0);
    *(lbl_8_bss_24 + (M2C_FIELD((u32) temp_r3, u32 *, 8) * 4)) = (unsigned char) (temp_r3);
block_30:
    temp_r3_2 = M2C_FIELD(var_r26, void ***, 0);
    if (temp_r3_2 == NULL) {
        goto block_32;
    }
    var_f1 = M2C_FIELD(*temp_r3_2, f32 (**)(M2C_UNK), 8)(1);
block_32:
    M2C_FIELD(var_r26, s32 **, 4) = NULL;
    M2C_FIELD(var_r26, void ***, 0) = NULL;
block_33:
    M2C_FIELD(var_r26, void ***, 0) = (void **) M2C_FIELD(var_r27, void ***, 0);
    M2C_FIELD(var_r26, s32 **, 4) = (s32 *) M2C_FIELD(var_r27, s32 **, 4);
    temp_r4_4 = M2C_FIELD(var_r26, s32 **, 4);
    if (temp_r4_4 == NULL) {
        goto block_35;
    }
    *temp_r4_4 += 1;
block_35:
    var_r27 += 8;
    var_r26 += 8;
loop_36:
    if ((u32) var_r27 < (unsigned int) temp_r31) {
        goto block_4;
    }
block_37:
    var_r25 = arg1 + (temp_r25 * 8);
    goto loop_68;
block_38:
    if (var_r25 == NULL) {
        goto block_67;
    }
    temp_r4_5 = M2C_FIELD(var_r25, s32 **, 4);
    if (temp_r4_5 == NULL) {
        goto block_67;
    }
    temp_r0_2 = *temp_r4_5 - 1;
    *temp_r4_5 = temp_r0_2;
    if (temp_r0_2 != 0) {
        goto block_66;
    }
    temp_r5_2 = M2C_FIELD(var_r25, s32 **, 4);
    if (temp_r5_2 == NULL) {
        goto block_64;
    }
    temp_r3_3 = (unsigned char *) (temp_r5_2 - 0x10);
    if (!((s32) temp_r3_3 & 0xF)) {
        goto block_44;
    }
    __m2c_bw4 = (fn_801F75F0((u32) &lbl_8_rodata_304, var_f1));
    var_f1 = (*( f32 *)(void *)&__m2c_bw4);
    goto block_64;
block_44:
    if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0xC) == 0) {
        goto block_46;
    }
    __m2c_bw5 = (fn_801F75F0((u32) &lbl_8_rodata_330, var_f1));
    var_f1 = (*( f32 *)(void *)&__m2c_bw5);
    goto block_64;
block_46:
    if ((u32) temp_r5_2 < (u32) (unsigned int) lbl_8_bss_10) {
        goto block_48;
    }
    if ((u32) temp_r5_2 < (u32) (lbl_8_bss_10 + (unsigned int) lbl_8_bss_14)) {
        goto block_49;
    }
block_48:
    __m2c_bw6 = (fn_801F75F0((u32) &lbl_8_rodata_364, var_f1));
    var_f1 = (*( f32 *)(void *)&__m2c_bw6);
    goto block_64;
block_49:
    temp_r4_6 = M2C_FIELD(temp_r3_3, void ***, 4);
    if (temp_r4_6 == NULL) {
        goto block_51;
    }
    *temp_r4_6 = M2C_FIELD(temp_r3_3, void **, 0);
block_51:
    temp_r4_7 = M2C_FIELD(temp_r3_3, void **, 0);
    if (temp_r4_7 == NULL) {
        goto block_53;
    }
    M2C_FIELD(temp_r4_7, void ***, 4) = (void **) M2C_FIELD(temp_r3_3, void ***, 4);
block_53:
    if ((void *) lbl_8_bss_2C != temp_r3_3) {
        goto block_55;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_3, void **, 0);
block_55:
    temp_r7_2 = M2C_FIELD(temp_r3_3, u32 *, 8);
    var_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_57;
    }
    var_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
block_57:
    if ((void *) lbl_8_bss_18 != (void *) (temp_r3_3 + var_r6_2)) {
        goto block_59;
    }
    lbl_8_bss_18 = temp_r3_3;
    lbl_8_bss_1C += var_r6_2;
    goto block_64;
block_59:
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_63;
    }
    if ((void *) lbl_8_bss_28 == NULL) {
        goto block_62;
    }
    M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3_3;
block_62:
    M2C_FIELD(temp_r3_3, void ***, 4) = NULL;
    M2C_FIELD(temp_r3_3, void **, 0) = (void *) lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3_3;
    goto block_64;
block_63:
    M2C_FIELD(temp_r3_3, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7_2 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_3, u32 *, 8) * 4)) = (unsigned char) (temp_r3_3);
block_64:
    temp_r3_4 = M2C_FIELD(var_r25, void ***, 0);
    if (temp_r3_4 == NULL) {
        goto block_66;
    }
    var_f1 = M2C_FIELD(*temp_r3_4, f32 (**)(M2C_UNK), 8)(1);
block_66:
    M2C_FIELD(var_r25, s32 **, 4) = NULL;
    M2C_FIELD(var_r25, void ***, 0) = NULL;
block_67:
    var_r25 += 8;
loop_68:
    if ((u32) var_r25 < (unsigned int) temp_r31) {
        goto block_38;
    }
    M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) - ((s32) (arg2 - arg1) / 8));
    return arg1;
}
