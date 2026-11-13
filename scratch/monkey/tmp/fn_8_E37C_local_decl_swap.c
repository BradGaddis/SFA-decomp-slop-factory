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
extern "C" f32 fn_8_39BB0();                 /* extern */
extern "C" M2C_UNK fn_8_3B3DC(void *, void *, M2C_UNK, M2C_UNK); /* extern */
extern "C" M2C_UNK fn_8_3B768(); /* extern */
extern "C" f32 fn_8_4131C(); /* extern */
fn_8_4AB4 * void(M2C_UNK, u32);                      /* extern */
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
__declspec(section ".data") extern M2C_UNK lbl_8_data_1D68;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

extern "C" void fn_8_E37C(u8 *arg0) {
    M2C_UNK sp54;
    M2C_UNK sp48;
    M2C_UNK *sp44;
    void **sp40;
    M2C_UNK *sp3C;
    void **sp38;
    M2C_UNK *sp34;
    void **sp30;
    M2C_UNK *sp2C;
    void **sp28;
    void *sp24;
    M2C_UNK sp20;
    M2C_UNK sp18;
    void *sp1C;
    void *sp14;
    M2C_UNK sp10;
    s32 spC;
    M2C_UNK sp8;
    M2C_UNK **temp_r4_10;
    M2C_UNK **temp_r4_4;
    M2C_UNK **temp_r4_6;
    M2C_UNK **temp_r4_8;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r0_2;
    M2C_UNK *temp_r0_3;
    M2C_UNK *temp_r0_4;
    temp_r3_6 * M2C_UNK;
    M2C_UNK *temp_r3_7;
    M2C_UNK *temp_r3_8;
    M2C_UNK *temp_r3_9;
    M2C_UNK *temp_r4;
    M2C_UNK *temp_r4_11;
    M2C_UNK *temp_r4_2;
    M2C_UNK *temp_r4_3;
    M2C_UNK *temp_r4_5;
    M2C_UNK *temp_r4_7;
    M2C_UNK *temp_r4_9;
    f32 var_f1;
    s32 temp_r3_4;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r6_3;
    s32 var_r6_4;
    s8 var_r28;
    s8 var_r29;
    u32 temp_r7;
    u32 temp_r7_2;
    u32 temp_r7_3;
    u32 temp_r7_4;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;
    u8 *temp_r3_5;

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
    if (temp_r4 != NULL) {
        *temp_r4 += 1;
    }
    sp24 = M2C_FIELD(arg0, void **, 0x138);
    fn_8_39790(&sp20, (void *)(M2C_UNK)(arg0 + 0x134) , &sp24);
    temp_r3_2 = M2C_FIELD(arg0, void **, 0x138);
    temp_r4_2 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0xC);
    sp3C = temp_r4_2;
    sp38 = M2C_FIELD(temp_r3_2, void ***, 8);
    if (temp_r4_2 != NULL) {
        *temp_r4_2 += 1;
    }
    sp1C = M2C_FIELD(arg0, void **, 0x138);
    fn_8_39790(&sp18, (void *)(M2C_UNK)(arg0 + 0x134) , &sp1C);
    temp_r3_3 = M2C_FIELD(arg0, void **, 0x138);
    temp_r4_3 = M2C_FIELD(temp_r3_3, M2C_UNK **, 0xC);
    sp34 = temp_r4_3;
    sp30 = M2C_FIELD(temp_r3_3, void ***, 8);
    if (temp_r4_3 != NULL) {
        *temp_r4_3 += 1;
    }
    sp14 = M2C_FIELD(arg0, void **, 0x138);
    fn_8_39790(&sp10, (void *)(M2C_UNK)(arg0 + 0x134) , &sp14);
    temp_r3_4 = M2C_FIELD(*sp38, s32 (**)(void **), 0x60)(sp38);
    var_r29 = 0;
    var_r28 = 0;
    temp_r3_5 = (unsigned char *) (fn_8_4AB4(0x28, CLZ(temp_r3_4)));
    if (temp_r3_5 != NULL) {
        M2C_FIELD(*sp30, M2C_UNK (**)(M2C_UNK *, void **), 0x58)(&sp54, sp30);
        var_r29 = 1;
        fn_8_3B3DC(&sp48, &sp54, (temp_r3_4 - 1) & ~-((temp_r3_4 == 0) & 1), (M2C_UNK)(M2C_FIELD(*sp40, s32 (**)(void **), 0x60)(sp40)) );
        M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = &lbl_8_data_1334;
        M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = &lbl_8_data_128C;
        M2C_FIELD(temp_r3_5, s32 *, 4) = 0;
        var_r28 = 1;
        M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = &lbl_8_data_1D68;
        M2C_FIELD(temp_r3_5, s8 *, 8) = 1;
        M2C_FIELD(temp_r3_5, s32 *, 0xC) = 0;
        M2C_FIELD(temp_r3_5, s32 *, 0x10) = -1;
        M2C_FIELD(temp_r3_5, s32 *, 0x14) = 0;
        M2C_FIELD(temp_r3_5, s32 *, 0x18) = 0;
        fn_8_3B768(temp_r3_5 + 0x1C, &sp48, 1, &lbl_8_data_1D68, 0);
    }
    fn_8_7634(&sp28, temp_r3_5);
    spC = arg0 + 0x138;
    var_f1 = fn_8_4131C(&sp8, arg0 + 0x134, &spC, &sp28);
    if (sp2C != NULL) {
        temp_r0 = *sp2C - 1;
        *sp2C = temp_r0;
        if (temp_r0 == NULL) {
            if (sp2C != NULL) {
                temp_r3_6 = sp2C - 0x10;
                if ((s32) temp_r3_6 & 0xF) {
                    __m2c_bw1 = (fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                    var_f1 = (*( f32 *)(void *)&__m2c_bw1);
                } else if ((s32) ((CObj *)(temp_r3_6))->f0C != 0) {
                    __m2c_bw2 = (fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                    var_f1 = (*( f32 *)(void *)&__m2c_bw2);
                } else if ((sp2C < (u32) lbl_8_bss_10) || (sp2C >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    __m2c_bw3 = (fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                    var_f1 = (*( f32 *)(void *)&__m2c_bw3);
                } else {
                    temp_r4_4 = ((CObj *)(temp_r3_6))->f04;
                    if (temp_r4_4 != NULL) {
                        *temp_r4_4 = ((CObj *)(temp_r3_6))->f00;
                    }
                    temp_r4_5 = ((CObj *)(temp_r3_6))->f00;
                    if (temp_r4_5 != NULL) {
                        M2C_FIELD(temp_r4_5, M2C_UNK ***, 4) = (M2C_UNK **) ((CObj *)(temp_r3_6))->f04;
                    }
                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_6) {
                        lbl_8_bss_2C = ((CObj *)(temp_r3_6))->f00;
                    }
                    temp_r7 = ((CObj *)(temp_r3_6))->f08;
                    var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7 >= (u32) lbl_8_bss_34) {
                        var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_6 + var_r6)) {
                        lbl_8_bss_18 = temp_r3_6;
                        lbl_8_bss_1C += var_r6;
                    } else if (temp_r7 >= (u32) lbl_8_bss_34) {
                        if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_6;
                        }
                        ((CObj *)(temp_r3_6))->f04 = (void *) 0;
                        ((CObj *)(temp_r3_6))->f00 = lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_6;
                    } else {
                        ((CObj *)(temp_r3_6))->f00 = *(lbl_8_bss_24 + (temp_r7 * 4));
                        *(lbl_8_bss_24 + (((CObj *)(temp_r3_6))->f08 * 4)) = temp_r3_6;
                    }
                }
            }
            if (sp28 != NULL) {
                var_f1 = M2C_FIELD(*sp28, f32 (**)(M2C_UNK), 8)(1);
            }
        }
        sp2C = (M2C_UNK *) 0;
        sp28 = (void **) 0;
    }
    if (var_r28 != 0) {
        var_f1 = fn_8_39BB0(&sp48, -1);
    }
    if (var_r29 != 0) {
        var_f1 = fn_8_39BB0(&sp54, -1);
    }
    if (sp34 != NULL) {
        temp_r0_2 = *sp34 - 1;
        *sp34 = temp_r0_2;
        if (temp_r0_2 == NULL) {
            if (sp34 != NULL) {
                temp_r3_7 = sp34 - 0x10;
                if ((s32) temp_r3_7 & 0xF) {
                    __m2c_bw4 = (fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                    var_f1 = (*( f32 *)(void *)&__m2c_bw4);
                } else if ((s32) M2C_FIELD(temp_r3_7, s32 *, 0xC) != 0) {
                    __m2c_bw5 = (fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                    var_f1 = (*( f32 *)(void *)&__m2c_bw5);
                } else if ((sp34 < (u32) lbl_8_bss_10) || (sp34 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    __m2c_bw6 = (fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                    var_f1 = (*( f32 *)(void *)&__m2c_bw6);
                } else {
                    temp_r4_6 = M2C_FIELD(temp_r3_7, M2C_UNK ***, 4);
                    if (temp_r4_6 != NULL) {
                        *temp_r4_6 = M2C_FIELD(temp_r3_7, M2C_UNK **, 0);
                    }
                    temp_r4_7 = M2C_FIELD(temp_r3_7, M2C_UNK **, 0);
                    if (temp_r4_7 != NULL) {
                        M2C_FIELD(temp_r4_7, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_7, M2C_UNK ***, 4);
                    }
                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_7) {
                        lbl_8_bss_2C = M2C_FIELD(temp_r3_7, M2C_UNK **, 0);
                    }
                    temp_r7_2 = M2C_FIELD(temp_r3_7, u32 *, 8);
                    var_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                        var_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_7 + var_r6_2)) {
                        lbl_8_bss_18 = temp_r3_7;
                        lbl_8_bss_1C += var_r6_2;
                    } else if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                        if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_7;
                        }
                        M2C_FIELD(temp_r3_7, M2C_UNK ***, 4) = NULL;
                        M2C_FIELD(temp_r3_7, M2C_UNK **, 0) = lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_7;
                    } else {
                        M2C_FIELD(temp_r3_7, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_2 * 4));
                        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_7, u32 *, 8) * 4)) = temp_r3_7;
                    }
                }
            }
            if (sp30 != NULL) {
                var_f1 = M2C_FIELD(*sp30, f32 (**)(M2C_UNK), 8)(1);
            }
        }
        sp34 = (M2C_UNK *) 0;
        sp30 = (void **) 0;
    }
    if (sp3C != NULL) {
        temp_r0_3 = *sp3C - 1;
        *sp3C = temp_r0_3;
        if (temp_r0_3 == NULL) {
            if (sp3C != NULL) {
                temp_r3_8 = sp3C - 0x10;
                if ((s32) temp_r3_8 & 0xF) {
                    __m2c_bw7 = (fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                    var_f1 = (*( f32 *)(void *)&__m2c_bw7);
                } else if ((s32) M2C_FIELD(temp_r3_8, s32 *, 0xC) != 0) {
                    __m2c_bw8 = (fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                    var_f1 = (*( f32 *)(void *)&__m2c_bw8);
                } else if ((sp3C < (u32) lbl_8_bss_10) || (sp3C >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    __m2c_bw9 = (fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                    var_f1 = (*( f32 *)(void *)&__m2c_bw9);
                } else {
                    temp_r4_8 = M2C_FIELD(temp_r3_8, M2C_UNK ***, 4);
                    if (temp_r4_8 != NULL) {
                        *temp_r4_8 = M2C_FIELD(temp_r3_8, M2C_UNK **, 0);
                    }
                    temp_r4_9 = M2C_FIELD(temp_r3_8, M2C_UNK **, 0);
                    if (temp_r4_9 != NULL) {
                        M2C_FIELD(temp_r4_9, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_8, M2C_UNK ***, 4);
                    }
                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_8) {
                        lbl_8_bss_2C = M2C_FIELD(temp_r3_8, M2C_UNK **, 0);
                    }
                    temp_r7_3 = M2C_FIELD(temp_r3_8, u32 *, 8);
                    var_r6_3 = (1 << (temp_r7_3 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                        var_r6_3 = ((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_8 + var_r6_3)) {
                        lbl_8_bss_18 = temp_r3_8;
                        lbl_8_bss_1C += var_r6_3;
                    } else if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                        if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_8;
                        }
                        M2C_FIELD(temp_r3_8, M2C_UNK ***, 4) = NULL;
                        M2C_FIELD(temp_r3_8, M2C_UNK **, 0) = lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_8;
                    } else {
                        M2C_FIELD(temp_r3_8, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_3 * 4));
                        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_8, u32 *, 8) * 4)) = temp_r3_8;
                    }
                }
            }
            if (sp38 != NULL) {
                var_f1 = M2C_FIELD(*sp38, f32 (**)(M2C_UNK), 8)(1);
            }
        }
        sp3C = (M2C_UNK *) 0;
        sp38 = (void **) 0;
    }
    if (sp44 != NULL) {
        temp_r0_4 = *sp44 - 1;
        *sp44 = temp_r0_4;
        if (temp_r0_4 == NULL) {
            if (sp44 != NULL) {
                temp_r3_9 = sp44 - 0x10;
                if ((s32) temp_r3_9 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((s32) M2C_FIELD(temp_r3_9, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((sp44 < (u32) lbl_8_bss_10) || (sp44 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else {
                    temp_r4_10 = M2C_FIELD(temp_r3_9, M2C_UNK ***, 4);
                    if (temp_r4_10 != NULL) {
                        *temp_r4_10 = M2C_FIELD(temp_r3_9, M2C_UNK **, 0);
                    }
                    temp_r4_11 = M2C_FIELD(temp_r3_9, M2C_UNK **, 0);
                    if (temp_r4_11 != NULL) {
                        M2C_FIELD(temp_r4_11, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_9, M2C_UNK ***, 4);
                    }
                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_9) {
                        lbl_8_bss_2C = M2C_FIELD(temp_r3_9, M2C_UNK **, 0);
                    }
                    temp_r7_4 = M2C_FIELD(temp_r3_9, u32 *, 8);
                    var_r6_4 = (1 << (temp_r7_4 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_4 >= (u32) lbl_8_bss_34) {
                        var_r6_4 = ((temp_r7_4 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_9 + var_r6_4)) {
                        lbl_8_bss_18 = temp_r3_9;
                        lbl_8_bss_1C += var_r6_4;
                    } else if (temp_r7_4 >= (u32) lbl_8_bss_34) {
                        if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_9;
                        }
                        M2C_FIELD(temp_r3_9, M2C_UNK ***, 4) = NULL;
                        M2C_FIELD(temp_r3_9, M2C_UNK **, 0) = lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_9;
                    } else {
                        M2C_FIELD(temp_r3_9, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_4 * 4));
                        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_9, u32 *, 8) * 4)) = temp_r3_9;
                    }
                }
            }
            if (sp40 != NULL) {
                M2C_FIELD(*sp40, M2C_UNK (**)(M2C_UNK), 8)(1);
            }
        }
        sp44 = (M2C_UNK *) 0;
        sp40 = (void **) 0;
    }
}
