#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_801F75F0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

typedef struct {
    void * f00;
    void * f04;
    u32 f08;
    u32 f0C;
} CObj;

extern "C" M2C_UNK fn_8_39790(void *, void *, void *);     /* extern */
extern "C" f32 fn_8_4131C(); /* extern */
void *fn_8_4AB4(M2C_UNK);                           /* extern */
extern "C" M2C_UNK fn_8_7634();                /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern "C" M2C_UNK *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern s32 lbl_8_bss_24;
extern "C" M2C_UNK *lbl_8_bss_28;
extern "C" M2C_UNK *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_data_128C;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1334;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1BD8;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

extern "C" void fn_8_23324(u8 *arg0) {
    M2C_UNK sp48;
    M2C_UNK *sp44;
    void **sp40;
    M2C_UNK *sp3C;
    void **sp38;
    M2C_UNK *sp34;
    void **sp30;
    M2C_UNK *sp2C;
    void **sp28;
    M2C_UNK *sp24;
    void **sp20;
    void *sp1C;
    M2C_UNK sp18;
    void *sp14;
    M2C_UNK sp10;
    s32 spC;
    M2C_UNK sp8;
    M2C_UNK **temp_r4_11;
    M2C_UNK **temp_r4_3;
    M2C_UNK **temp_r4_5;
    M2C_UNK **temp_r4_7;
    M2C_UNK **temp_r4_9;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r0_2;
    M2C_UNK *temp_r0_3;
    M2C_UNK *temp_r0_4;
    M2C_UNK *temp_r0_5;
    M2C_UNK *temp_r3_3;
    M2C_UNK *temp_r3_5;
    temp_r3_6 * M2C_UNK;
    M2C_UNK *temp_r3_7;
    M2C_UNK *temp_r3_8;
    M2C_UNK *temp_r4;
    M2C_UNK *temp_r4_10;
    M2C_UNK *temp_r4_12;
    M2C_UNK *temp_r4_2;
    M2C_UNK *temp_r4_4;
    M2C_UNK *temp_r4_6;
    M2C_UNK *temp_r4_8;
    f32 temp_f1;
    f32 var_f1;
    s32 var_r6;
    s32 var_r6_3;
    s32 var_r6_4;
    s32 var_r6_5;
    s32 var_r6_6;
    s8 var_r29;
    u32 temp_r7;
    u32 temp_r7_2;
    u32 temp_r7_3;
    u32 temp_r7_4;
    u32 temp_r7_5;
    void ***var_r6_2;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_4;

    temp_r3 = M2C_FIELD(arg0, void **, 0x138);
    temp_r4 = M2C_FIELD(temp_r3, M2C_UNK **, 0xC);
    sp44 = temp_r4;
    sp40 = M2C_FIELD(temp_r3, void ***, 8);
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw1;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw2;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw3;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw4;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw5;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw6;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw7;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw8;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw9;
    if (temp_r4 == NULL) {
        goto block_2;
    }
    *temp_r4 += 1;
block_2:
    sp1C = M2C_FIELD(arg0, void **, 0x138);
    fn_8_39790(&sp18, (void *)(M2C_UNK)(arg0 + 0x134) , &sp1C);
    temp_r3_2 = M2C_FIELD(arg0, void **, 0x138);
    temp_r4_2 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0xC);
    sp3C = temp_r4_2;
    sp38 = M2C_FIELD(temp_r3_2, void ***, 8);
    if (temp_r4_2 == NULL) {
        goto block_4;
    }
    *temp_r4_2 += 1;
block_4:
    sp14 = M2C_FIELD(arg0, void **, 0x138);
    fn_8_39790(&sp10, (void *)(M2C_UNK)(arg0 + 0x134) , &sp14);
    M2C_FIELD(*sp40, M2C_UNK (**)(M2C_UNK *, void **, void *), 0x54)(&sp48, sp40, arg0);
    temp_f1 = M2C_FIELD(*sp38, f32 (**)(void ***, void **, M2C_UNK *), 0x38)(&sp28, sp38, &sp48);
    sp34 = sp2C;
    sp30 = sp28;
    if (sp2C == NULL) {
        goto block_6;
    }
    *sp2C += 1;
block_6:
    if (sp2C == NULL) {
        goto block_34;
    }
    temp_r0 = (int *) (*sp2C - 1);
    *sp2C = (int) (temp_r0);
    if (temp_r0 != NULL) {
        goto block_33;
    }
    if (sp2C == NULL) {
        goto block_31;
    }
    temp_r3_3 = sp2C - 0x10;
    if (!((s32) temp_r3_3 & 0xF)) {
        goto block_11;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_31;
block_11:
    if ((s32) ((CObj *)(temp_r3_3))->f0C == 0) {
        goto block_13;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_31;
block_13:
    if (sp2C < (u32) lbl_8_bss_10) {
        goto block_15;
    }
    if (sp2C < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_16;
    }
block_15:
    fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_31;
block_16:
    temp_r4_3 = ((CObj *)(temp_r3_3))->f04;
    if (temp_r4_3 == NULL) {
        goto block_18;
    }
    *temp_r4_3 = ((CObj *)(temp_r3_3))->f00;
block_18:
    temp_r4_4 = ((CObj *)(temp_r3_3))->f00;
    if (temp_r4_4 == NULL) {
        goto block_20;
    }
    M2C_FIELD(temp_r4_4, M2C_UNK ***, 4) = (M2C_UNK **) ((CObj *)(temp_r3_3))->f04;
block_20:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_3) {
        goto block_22;
    }
    lbl_8_bss_2C = ((CObj *)(temp_r3_3))->f00;
block_22:
    temp_r7 = ((CObj *)(temp_r3_3))->f08;
    var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_24;
    }
    var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
block_24:
    if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3_3 + var_r6)) {
        goto block_26;
    }
    lbl_8_bss_18 = temp_r3_3;
    lbl_8_bss_1C += var_r6;
    goto block_31;
block_26:
    if (temp_r7 < (u32) lbl_8_bss_34) {
        goto block_30;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_29;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_3;
block_29:
    ((CObj *)(temp_r3_3))->f04 = (void *) 0;
    ((CObj *)(temp_r3_3))->f00 = lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3_3;
    goto block_31;
block_30:
    ((CObj *)(temp_r3_3))->f00 = *(lbl_8_bss_24 + (temp_r7 * 4));
    *(lbl_8_bss_24 + (((CObj *)(temp_r3_3))->f08 * 4)) = temp_r3_3;
block_31:
    if (sp28 == NULL) {
        goto block_33;
    }
    M2C_FIELD(*sp28, M2C_UNK (**)(M2C_UNK), 8)(1);
block_33:
    sp2C = (M2C_UNK *) 0;
    sp28 = (void **) 0;
block_34:
    var_r29 = 0;
    if (sp30 == NULL) {
        goto block_36;
    }
    var_r6_2 = &sp30;
    goto block_39;
block_36:
    temp_r3_4 = fn_8_4AB4(8);
    if (temp_r3_4 == NULL) {
        goto block_38;
    }
    M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = &lbl_8_data_1334;
    M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = &lbl_8_data_128C;
    M2C_FIELD(temp_r3_4, s32 *, 4) = 0;
    M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = &lbl_8_data_1BD8;
block_38:
    fn_8_7634(&sp20, temp_r3_4);
    var_r29 = 1;
    var_r6_2 = &sp20;
block_39:
    spC = arg0 + 0x138;
    var_f1 = fn_8_4131C(&sp8, arg0 + 0x134, &spC, var_r6_2);
    if (var_r29 == 0) {
        goto block_68;
    }
    if (sp24 == NULL) {
        goto block_68;
    }
    temp_r0_2 = *sp24 - 1;
    *sp24 = temp_r0_2;
    if (temp_r0_2 != NULL) {
        goto block_67;
    }
    if (sp24 == NULL) {
        goto block_65;
    }
    temp_r3_5 = sp24 - 0x10;
    if (!((s32) temp_r3_5 & 0xF)) {
        goto block_45;
    }
    __m2c_bw1 = (fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw1);
    goto block_65;
block_45:
    if ((s32) M2C_FIELD(temp_r3_5, s32 *, 0xC) == 0) {
        goto block_47;
    }
    __m2c_bw2 = (fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw2);
    goto block_65;
block_47:
    if (sp24 < (u32) lbl_8_bss_10) {
        goto block_49;
    }
    if (sp24 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_50;
    }
block_49:
    __m2c_bw3 = (fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw3);
    goto block_65;
block_50:
    temp_r4_5 = M2C_FIELD(temp_r3_5, M2C_UNK ***, 4);
    if (temp_r4_5 == NULL) {
        goto block_52;
    }
    *temp_r4_5 = M2C_FIELD(temp_r3_5, M2C_UNK **, 0);
block_52:
    temp_r4_6 = M2C_FIELD(temp_r3_5, M2C_UNK **, 0);
    if (temp_r4_6 == NULL) {
        goto block_54;
    }
    M2C_FIELD(temp_r4_6, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_5, M2C_UNK ***, 4);
block_54:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_5) {
        goto block_56;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_5, M2C_UNK **, 0);
block_56:
    temp_r7_2 = M2C_FIELD(temp_r3_5, u32 *, 8);
    var_r6_3 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_58;
    }
    var_r6_3 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
block_58:
    if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3_5 + var_r6_3)) {
        goto block_60;
    }
    lbl_8_bss_18 = temp_r3_5;
    lbl_8_bss_1C += var_r6_3;
    goto block_65;
block_60:
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_64;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_63;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_5;
block_63:
    M2C_FIELD(temp_r3_5, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3_5;
    goto block_65;
block_64:
    M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_2 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_5, u32 *, 8) * 4)) = temp_r3_5;
block_65:
    if (sp20 == NULL) {
        goto block_67;
    }
    var_f1 = M2C_FIELD(*sp20, f32 (**)(M2C_UNK), 8)(1);
block_67:
    sp24 = (M2C_UNK *) 0;
    sp20 = (void **) 0;
block_68:
    if (sp34 == NULL) {
        goto block_96;
    }
    temp_r0_3 = *sp34 - 1;
    *sp34 = temp_r0_3;
    if (temp_r0_3 != NULL) {
        goto block_95;
    }
    if (sp34 == NULL) {
        goto block_93;
    }
    temp_r3_6 = sp34 - 0x10;
    if (!((s32) temp_r3_6 & 0xF)) {
        goto block_73;
    }
    __m2c_bw4 = (fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw4);
    goto block_93;
block_73:
    if ((s32) M2C_FIELD(temp_r3_6, s32 *, 0xC) == 0) {
        goto block_75;
    }
    __m2c_bw5 = (fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw5);
    goto block_93;
block_75:
    if (sp34 < (u32) lbl_8_bss_10) {
        goto block_77;
    }
    if (sp34 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_78;
    }
block_77:
    __m2c_bw6 = (fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw6);
    goto block_93;
block_78:
    temp_r4_7 = M2C_FIELD(temp_r3_6, M2C_UNK ***, 4);
    if (temp_r4_7 == NULL) {
        goto block_80;
    }
    *temp_r4_7 = M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
block_80:
    temp_r4_8 = M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
    if (temp_r4_8 == NULL) {
        goto block_82;
    }
    M2C_FIELD(temp_r4_8, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_6, M2C_UNK ***, 4);
block_82:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_6) {
        goto block_84;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
block_84:
    temp_r7_3 = M2C_FIELD(temp_r3_6, u32 *, 8);
    var_r6_4 = (1 << (temp_r7_3 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_3 < (u32) lbl_8_bss_34) {
        goto block_86;
    }
    var_r6_4 = ((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10;
block_86:
    if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3_6 + var_r6_4)) {
        goto block_88;
    }
    lbl_8_bss_18 = temp_r3_6;
    lbl_8_bss_1C += var_r6_4;
    goto block_93;
block_88:
    if (temp_r7_3 < (u32) lbl_8_bss_34) {
        goto block_92;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_91;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_6;
block_91:
    M2C_FIELD(temp_r3_6, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_6, M2C_UNK **, 0) = lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3_6;
    goto block_93;
block_92:
    M2C_FIELD(temp_r3_6, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_3 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_6, u32 *, 8) * 4)) = temp_r3_6;
block_93:
    if (sp30 == NULL) {
        goto block_95;
    }
    var_f1 = M2C_FIELD(*sp30, f32 (**)(M2C_UNK), 8)(1);
block_95:
    sp34 = (M2C_UNK *) 0;
    sp30 = (void **) 0;
block_96:
    if (sp3C == NULL) {
        goto block_124;
    }
    temp_r0_4 = *sp3C - 1;
    *sp3C = temp_r0_4;
    if (temp_r0_4 != NULL) {
        goto block_123;
    }
    if (sp3C == NULL) {
        goto block_121;
    }
    temp_r3_7 = sp3C - 0x10;
    if (!((s32) temp_r3_7 & 0xF)) {
        goto block_101;
    }
    __m2c_bw7 = (fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw7);
    goto block_121;
block_101:
    if ((s32) M2C_FIELD(temp_r3_7, s32 *, 0xC) == 0) {
        goto block_103;
    }
    __m2c_bw8 = (fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw8);
    goto block_121;
block_103:
    if (sp3C < (u32) lbl_8_bss_10) {
        goto block_105;
    }
    if (sp3C < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_106;
    }
block_105:
    __m2c_bw9 = (fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw9);
    goto block_121;
block_106:
    temp_r4_9 = M2C_FIELD(temp_r3_7, M2C_UNK ***, 4);
    if (temp_r4_9 == NULL) {
        goto block_108;
    }
    *temp_r4_9 = M2C_FIELD(temp_r3_7, M2C_UNK **, 0);
block_108:
    temp_r4_10 = M2C_FIELD(temp_r3_7, M2C_UNK **, 0);
    if (temp_r4_10 == NULL) {
        goto block_110;
    }
    M2C_FIELD(temp_r4_10, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_7, M2C_UNK ***, 4);
block_110:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_7) {
        goto block_112;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_7, M2C_UNK **, 0);
block_112:
    temp_r7_4 = M2C_FIELD(temp_r3_7, u32 *, 8);
    var_r6_5 = (1 << (temp_r7_4 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_4 < (u32) lbl_8_bss_34) {
        goto block_114;
    }
    var_r6_5 = ((temp_r7_4 + 0xF) & 0xFFFFFFF0) + 0x10;
block_114:
    if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3_7 + var_r6_5)) {
        goto block_116;
    }
    lbl_8_bss_18 = temp_r3_7;
    lbl_8_bss_1C += var_r6_5;
    goto block_121;
block_116:
    if (temp_r7_4 < (u32) lbl_8_bss_34) {
        goto block_120;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_119;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_7;
block_119:
    M2C_FIELD(temp_r3_7, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_7, M2C_UNK **, 0) = lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3_7;
    goto block_121;
block_120:
    M2C_FIELD(temp_r3_7, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_4 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_7, u32 *, 8) * 4)) = temp_r3_7;
block_121:
    if (sp38 == NULL) {
        goto block_123;
    }
    var_f1 = M2C_FIELD(*sp38, f32 (**)(M2C_UNK), 8)(1);
block_123:
    sp3C = (M2C_UNK *) 0;
    sp38 = (void **) 0;
block_124:
    if (sp44 == NULL) {
        goto block_152;
    }
    temp_r0_5 = *sp44 - 1;
    *sp44 = temp_r0_5;
    if (temp_r0_5 != NULL) {
        goto block_151;
    }
    if (sp44 == NULL) {
        goto block_149;
    }
    temp_r3_8 = sp44 - 0x10;
    if (!((s32) temp_r3_8 & 0xF)) {
        goto block_129;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_149;
block_129:
    if ((s32) M2C_FIELD(temp_r3_8, s32 *, 0xC) == 0) {
        goto block_131;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_149;
block_131:
    if (sp44 < (u32) lbl_8_bss_10) {
        goto block_133;
    }
    if (sp44 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_134;
    }
block_133:
    fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    goto block_149;
block_134:
    temp_r4_11 = M2C_FIELD(temp_r3_8, M2C_UNK ***, 4);
    if (temp_r4_11 == NULL) {
        goto block_136;
    }
    *temp_r4_11 = M2C_FIELD(temp_r3_8, M2C_UNK **, 0);
block_136:
    temp_r4_12 = M2C_FIELD(temp_r3_8, M2C_UNK **, 0);
    if (temp_r4_12 == NULL) {
        goto block_138;
    }
    M2C_FIELD(temp_r4_12, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_8, M2C_UNK ***, 4);
block_138:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_8) {
        goto block_140;
    }
    lbl_8_bss_2C = M2C_FIELD(temp_r3_8, M2C_UNK **, 0);
block_140:
    temp_r7_5 = M2C_FIELD(temp_r3_8, u32 *, 8);
    var_r6_6 = (1 << (temp_r7_5 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_5 < (u32) lbl_8_bss_34) {
        goto block_142;
    }
    var_r6_6 = ((temp_r7_5 + 0xF) & 0xFFFFFFF0) + 0x10;
block_142:
    if ((M2C_UNK *) lbl_8_bss_18 != (void *) (temp_r3_8 + var_r6_6)) {
        goto block_144;
    }
    lbl_8_bss_18 = temp_r3_8;
    lbl_8_bss_1C += var_r6_6;
    goto block_149;
block_144:
    if (temp_r7_5 < (u32) lbl_8_bss_34) {
        goto block_148;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_147;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_8;
block_147:
    M2C_FIELD(temp_r3_8, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_8, M2C_UNK **, 0) = lbl_8_bss_28;
    lbl_8_bss_28 = temp_r3_8;
    goto block_149;
block_148:
    M2C_FIELD(temp_r3_8, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_5 * 4));
    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_8, u32 *, 8) * 4)) = temp_r3_8;
block_149:
    if (sp40 == NULL) {
        goto block_151;
    }
    M2C_FIELD(*sp40, M2C_UNK (**)(M2C_UNK), 8)(1);
block_151:
    sp44 = (M2C_UNK *) 0;
    sp40 = (void **) 0;
block_152:
    return;
}
