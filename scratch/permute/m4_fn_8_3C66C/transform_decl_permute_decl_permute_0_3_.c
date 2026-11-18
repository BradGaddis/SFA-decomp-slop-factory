#include "types.h"
extern u32 lbl_8_bss_10;
extern u32 lbl_8_bss_14;
extern u8 *lbl_8_bss_18;
extern u8 *lbl_8_bss_1C;
extern u32 lbl_8_bss_20;
extern u8 *lbl_8_bss_24;
extern u8 *lbl_8_bss_28;
extern u8 *lbl_8_bss_2C;
extern u32 lbl_8_bss_30;
extern u32 lbl_8_bss_34;
extern u8 lbl_8_rodata_284[27];
extern u8 lbl_8_rodata_2A0[45];
extern u32 lbl_8_rodata_2D0[13];
extern u8 lbl_8_rodata_304[41];
extern u8 lbl_8_rodata_330[49];
extern f64 lbl_8_rodata_364[7];
extern u16 lbl_8_rodata_B70[15];

extern f32 memcpy();                    /* extern */
extern M2C_UNK __files;

void fn_8_3C66C(u8 *arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    M2C_UNK *var_r3;
    s32 temp_r3;
    f32 temp_f1;
    s32 temp_r7;
    s32 temp_r7_2;
    s32 var_r3_2;
    s32 var_r5;
    s32 var_r6;
    s32 var_r6_3;
    s32 var_r7_2;
    u32 *var_r4;
    u32 temp_r0;
    u32 temp_r11;
    u32 temp_r6;
    u32 temp_r7_3;
    u32 temp_r7_4;
    u32 var_ctr;
    u32 *var_r7;
    u32 var_r8;
    u32 var_r8_2;
    u8 **temp_r4;
    u8 **temp_r4_3;
    u8 *temp_r30;
    u8 *temp_r3_2;
    u8 *temp_r4_2;
    u8 *temp_r4_4;
    u8 *var_r6_2;

    if (arg1 <= (u32) M2C_FIELD(arg0, u32 *, 0)) {
        goto block_71;
    }
    var_r8 = lbl_8_bss_30;
    var_r6 = 0;
    var_r7 = (unsigned int *)(lbl_8_bss_24);
    var_ctr = lbl_8_bss_34;
    if ((u32) lbl_8_bss_34 <= 0U) {
        goto block_6;
    }
loop_2:
    var_r3 = (int *)(*var_r7);
    var_r5 = 0;
    goto loop_4;
block_3:
    var_r3 = (int *)(*var_r3);
    var_r5 += 1;
loop_4:
    if (var_r3 != 0) {
        goto block_3;
    }
    var_r7 += 4;
    temp_r3 = 1 << (var_r8 + 1);
    var_r8 += 1;
    var_r6 += (temp_r3 + 0x10) * var_r5;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_2;
    }
block_6:
    if (arg1 <= (u32) (var_r6 + lbl_8_bss_1C)) {
        goto block_8;
    }
    fn_801F7510((u32) (&__files + 0xA0), (u32) lbl_8_rodata_B70, farg0, farg1, farg2, farg3, farg4, farg5, farg6, farg7);
    abort();
block_8:
    temp_r30 = M2C_FIELD(arg0, u8 **, 8);
    if (arg1 != 0U) {
        goto block_10;
    }
    fn_801F75F0((u32) lbl_8_rodata_284);
    var_r6_2 = 0;
    goto block_46;
block_10:
    temp_r0 = (u32) (arg1 - 1) >> lbl_8_bss_30;
    if (temp_r0 != 0) {
        goto block_12;
    }
    var_r3_2 = 0;
    goto block_14;
block_12:
    var_r3_2 = 0x1F - CLZ(temp_r0);
    if (var_r3_2 < (s32) lbl_8_bss_34) {
        goto block_14;
    }
    var_r3_2 = -1;
block_14:
    if (var_r3_2 == -1) {
        goto block_20;
    }
    temp_r7 = var_r3_2 * 4;
    var_r4 = (unsigned int *)(*(s32 *)(lbl_8_bss_24 + temp_r7));
    if (var_r4 == 0) {
        goto block_20;
    }
    if ((u32)(var_r4) < (u32) lbl_8_bss_10) {
        goto block_18;
    }
    if ((u32)(var_r4) < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_19;
    }
block_18:
    fn_801F75F0((u32) lbl_8_rodata_2A0);
    var_r6_2 = 0;
    goto block_46;
block_19:
    *(lbl_8_bss_24 + temp_r7) = *var_r4;
    goto block_40;
block_20:
    var_r4 = (unsigned int *)(lbl_8_bss_18);
    var_r7_2 = 1 << (lbl_8_bss_30 + (var_r3_2 + 1));
    if (var_r3_2 != -1) {
        goto block_22;
    }
    var_r7_2 = (arg1 + 0xF) & 0xFFFFFFF0;
block_22:
    temp_r11 = var_r7_2 + 0x10;
    if (temp_r11 <= (u32) lbl_8_bss_1C) {
        goto block_38;
    }
    var_r8_2 = (unsigned int)(lbl_8_bss_28);
    goto loop_35;
block_24:
    temp_r7_2 = M2C_FIELD(var_r8_2, s32 *, 8);
    temp_r6 = (((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10) - temp_r11;
    if (temp_r6 != 0U) {
        goto block_32;
    }
    temp_r4 = M2C_FIELD(var_r8_2, u8 ***, 4);
    if (temp_r4 == 0) {
        goto block_27;
    }
    *temp_r4 = M2C_FIELD(var_r8_2, u8 **, 0);
block_27:
    temp_r4_2 = M2C_FIELD(var_r8_2, u8 **, 0);
    if (temp_r4_2 == 0) {
        goto block_29;
    }
    M2C_FIELD(temp_r4_2, u8 ***, 4) = (u8 **) M2C_FIELD(var_r8_2, u8 ***, 4);
block_29:
    if ((u32) lbl_8_bss_28 != var_r8_2) {
        goto block_31;
    }
    lbl_8_bss_28 = (unsigned char *)(M2C_FIELD(var_r8_2, u8 **, 0));
block_31:
    var_r4 = (unsigned int *)(var_r8_2);
    goto block_36;
block_32:
    if (temp_r6 <= 0x10U) {
        goto block_34;
    }
    var_r4 = (unsigned int *)(var_r8_2 + temp_r6);
    M2C_FIELD(var_r8_2, s32 *, 8) = (s32) (temp_r7_2 - temp_r11);
    goto block_36;
block_34:
    var_r8_2 = (u32) M2C_FIELD(var_r8_2, u8 **, 0);
loop_35:
    if (var_r8_2 != 0) {
        goto block_24;
    }
block_36:
    if (var_r8_2 != 0) {
        goto block_40;
    }
    fn_801F75F0((u32) lbl_8_rodata_2D0);
    var_r6_2 = 0;
    goto block_46;
block_38:
    temp_r7_3 = (unsigned int)(lbl_8_bss_1C - temp_r11);
    lbl_8_bss_1C = (unsigned char *)(temp_r7_3);
    lbl_8_bss_18 += temp_r11;
    if (temp_r7_3 >= (u32) lbl_8_bss_20) {
        goto block_40;
    }
    lbl_8_bss_20 = temp_r7_3;
block_40:
    if (var_r3_2 != -1) {
        goto block_42;
    }
    M2C_FIELD(var_r4, u32 *, 8) = arg1;
    goto block_43;
block_42:
    M2C_FIELD(var_r4, u32 *, 8) = (u32) var_r3_2;
block_43:
    M2C_FIELD(var_r4, s32 *, 4) = 0;
    if ((u32) lbl_8_bss_2C == 0) {
        goto block_45;
    }
    M2C_FIELD(lbl_8_bss_2C, s32 **, 4) = (int *)(var_r4);
block_45:
    var_r6_2 = (unsigned char *)(var_r4 + 0x10);
    M2C_FIELD(var_r4, u32 *, 0) = (unsigned int)(lbl_8_bss_2C);
    lbl_8_bss_2C = (unsigned char *)(var_r4);
    M2C_FIELD(var_r4, s32 *, 0xC) = 0;
block_46:
    M2C_FIELD(arg0, u8 **, 8) = var_r6_2;
    if (temp_r30 == 0) {
        goto block_70;
    }
    temp_f1 = memcpy(M2C_FIELD(arg0, u8 **, 8), temp_r30, M2C_FIELD(arg0, s32 *, 4));
    if (temp_r30 == 0) {
        goto block_70;
    }
    temp_r3_2 = temp_r30 - 0x10;
    if (!((s32) temp_r3_2 & 0xF)) {
        goto block_50;
    }
    fn_801F75F0((u32) lbl_8_rodata_304, temp_f1);
    goto block_70;
block_50:
    if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xC) == 0) {
        goto block_52;
    }
    fn_801F75F0((u32) lbl_8_rodata_330, temp_f1);
    goto block_70;
block_52:
    if ((u32)(temp_r30) < (u32) lbl_8_bss_10) {
        goto block_54;
    }
    if ((u32)(temp_r30) < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_55;
    }
block_54:
    fn_801F75F0((u32) lbl_8_rodata_364, temp_f1);
    goto block_70;
block_55:
    temp_r4_3 = M2C_FIELD(temp_r3_2, u8 ***, 4);
    if (temp_r4_3 == 0) {
        goto block_57;
    }
    *temp_r4_3 = M2C_FIELD(temp_r3_2, u8 **, 0);
block_57:
    temp_r4_4 = M2C_FIELD(temp_r3_2, u8 **, 0);
    if (temp_r4_4 == 0) {
        goto block_59;
    }
    M2C_FIELD(temp_r4_4, u8 ***, 4) = (u8 **) M2C_FIELD(temp_r3_2, u8 ***, 4);
block_59:
    if ((u32) lbl_8_bss_2C != (u32)((unsigned char *)(temp_r3_2))) {
        goto block_61;
    }
    lbl_8_bss_2C = (unsigned char *)(M2C_FIELD(temp_r3_2, u8 **, 0));
block_61:
    temp_r7_4 = M2C_FIELD(temp_r3_2, u32 *, 8);
    var_r6_3 = (1 << (temp_r7_4 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_4 < (u32) lbl_8_bss_34) {
        goto block_63;
    }
    var_r6_3 = ((temp_r7_4 + 0xF) & 0xFFFFFFF0) + 0x10;
block_63:
    if ((u32) lbl_8_bss_18 != (u32) (temp_r3_2 + var_r6_3)) {
        goto block_65;
    }
    lbl_8_bss_18 = (unsigned char *)(temp_r3_2);
    lbl_8_bss_1C += var_r6_3;
    goto block_70;
block_65:
    if (temp_r7_4 < (u32) lbl_8_bss_34) {
        goto block_69;
    }
    if ((u32) lbl_8_bss_28 == 0) {
        goto block_68;
    }
    M2C_FIELD(lbl_8_bss_28, u8 **, 4) = temp_r3_2;
block_68:
    M2C_FIELD(temp_r3_2, u8 ***, 4) = 0;
    M2C_FIELD(temp_r3_2, u8 **, 0) = (u8 *) lbl_8_bss_28;
    lbl_8_bss_28 = (unsigned char *)(temp_r3_2);
    goto block_70;
block_69:
    M2C_FIELD(temp_r3_2, u8 **, 0) = (u8 *) *(lbl_8_bss_24 + (temp_r7_4 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_2, u32 *, 8) * 4)) = (unsigned char)(temp_r3_2);
block_70:
    M2C_FIELD(arg0, u32 *, 0) = arg1;
block_71:
    return;
}
