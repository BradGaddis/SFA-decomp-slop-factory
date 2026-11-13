#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_801F7510(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801F75F0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

typedef struct {
    void * f00;
    void * f04;
    u32 f08;
    u32 f0C;
} CObj;

extern "C" s32 fn_8_2B64();                        /* extern */
extern "C" f32 fn_8_2DCDC(void *);                           /* extern */
extern "C" f32 fn_8_37880();                /* extern */
extern "C" M2C_UNK fn_8_3B7D8(); /* extern */
extern "C" M2C_UNK fn_8_4AFDC(); /* extern */
extern "C" f32 fn_8_7634();                     /* extern */
extern "C" M2C_UNK __files;
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern "C" M2C_UNK *lbl_8_bss_18;
extern "C" M2C_UNK *lbl_8_bss_1C;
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
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_AB1;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_B2C;

extern "C" void fn_8_45C88(void *arg0, void *arg1, void *arg2) {
    s32 sp54;
    s32 sp50;
    s32 sp4C;
    s32 sp48;
    s8 sp44;
    s32 sp40;
    M2C_UNK *sp3C;
    s32 sp34;
    M2C_UNK *sp30;
    M2C_UNK *sp2C;
    void **sp28;
    M2C_UNK *sp24;
    void **sp20;
    M2C_UNK sp1C;
    u8 sp14;
    M2C_UNK sp10;
    u8 sp8;
    M2C_UNK **temp_r27;
    M2C_UNK **temp_r4;
    M2C_UNK **temp_r4_11;
    M2C_UNK **temp_r4_4;
    M2C_UNK **temp_r4_6;
    M2C_UNK **temp_r4_9;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r0_2;
    M2C_UNK *temp_r0_3;
    temp_r0_4 * M2C_UNK;
    M2C_UNK *temp_r3;
    M2C_UNK *temp_r3_2;
    M2C_UNK *temp_r3_6;
    M2C_UNK *temp_r3_7;
    M2C_UNK *temp_r4_10;
    M2C_UNK *temp_r4_12;
    M2C_UNK *temp_r4_2;
    M2C_UNK *temp_r4_3;
    M2C_UNK *temp_r4_5;
    M2C_UNK *temp_r4_7;
    M2C_UNK *temp_r4_8;
    M2C_UNK *var_r28;
    M2C_UNK *var_r3;
    M2C_UNK *var_r4;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_ret_4;
    f32 var_f1;
    f32 var_f1_2;
    s32 temp_cr0_eq;
    s32 temp_r3_3;
    s32 temp_ret_5;
    s32 var_r5;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r6_3;
    s32 var_r6_4;
    s32 var_r6_5;
    s32 var_r6_6;
    s32 var_r7;
    s32 var_r8;
    u32 temp_r29;
    u32 temp_r29_2;
    u32 temp_r3_4;
    u32 temp_r7;
    u32 temp_r7_2;
    u32 temp_r7_3;
    u32 temp_r7_4;
    u32 temp_r7_5;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_6;
    u32 var_ctr;
    void *temp_r3_5;

    var_f1 = fn_8_2DCDC(&sp20);
    sp2C = sp24;
    sp28 = sp20;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_304, var_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw1;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_330, var_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw2;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_364, var_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw3;
    if (sp24 != NULL) {
        *sp24 += 1;
    }
    var_r4 = sp24;
    if (var_r4 != NULL) {
        temp_r0 = (int *) (*var_r4 - 1);
        *var_r4 = (int) (temp_r0);
        if (temp_r0 == NULL) {
            if (sp24 != NULL) {
                temp_r3 = sp24 - 0x10;
                if ((s32) temp_r3 & 0xF) {
                    temp_ret = fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    var_f1 = (*( f32 *)(void *)&(temp_ret));
                    var_r4 = (M2C_UNK *) (u32) (u64) temp_ret;
                } else if ((s32) ((CObj *)(temp_r3))->f0C != 0) {
                    temp_ret_2 = fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    var_f1 = (*( f32 *)(void *)&(temp_ret_2));
                    var_r4 = (M2C_UNK *) (u32) (u64) temp_ret_2;
                } else if ((sp24 < (u32) lbl_8_bss_10) || (sp24 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    temp_ret_3 = fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    var_f1 = (*( f32 *)(void *)&(temp_ret_3));
                    var_r4 = (M2C_UNK *) (u32) (u64) temp_ret_3;
                } else {
                    temp_r4 = ((CObj *)(temp_r3))->f04;
                    if (temp_r4 != NULL) {
                        *temp_r4 = ((CObj *)(temp_r3))->f00;
                    }
                    temp_r4_2 = ((CObj *)(temp_r3))->f00;
                    if (temp_r4_2 != NULL) {
                        M2C_FIELD(temp_r4_2, M2C_UNK ***, 4) = (M2C_UNK **) ((CObj *)(temp_r3))->f04;
                    }
                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3) {
                        lbl_8_bss_2C = ((CObj *)(temp_r3))->f00;
                    }
                    temp_r7 = ((CObj *)(temp_r3))->f08;
                    var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7 >= (u32) lbl_8_bss_34) {
                        var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3 + var_r6)) {
                        var_r4 = &lbl_8_bss_1C;
                        lbl_8_bss_18 = temp_r3;
                        lbl_8_bss_1C += var_r6;
                    } else if (temp_r7 >= (u32) lbl_8_bss_34) {
                        if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3;
                        }
                        ((CObj *)(temp_r3))->f04 = (void *) 0;
                        var_r4 = &lbl_8_bss_28;
                        ((CObj *)(temp_r3))->f00 = lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3;
                    } else {
                        ((CObj *)(temp_r3))->f00 = *(lbl_8_bss_24 + (temp_r7 * 4));
                        var_r4 = (M2C_UNK *) lbl_8_bss_24;
                        var_r4[((CObj *)(temp_r3))->f08] = temp_r3;
                    }
                }
            }
            if (sp20 != NULL) {
                temp_ret_4 = M2C_FIELD(*sp20, f32 (**)(M2C_UNK), 8)(1);
                var_f1 = temp_ret_4;
                var_r4 = (M2C_UNK *) (u32) (*( u64 *)(void *)&(temp_ret_4));
            }
        }
        sp24 = (M2C_UNK *) 0;
        sp20 = (void **) 0;
    }
    if (sp28 != NULL) {
        M2C_FIELD(arg0, void ***, 0) = sp28;
        M2C_FIELD(arg0, M2C_UNK **, 4) = sp2C;
        temp_r4_3 = M2C_FIELD(arg0, M2C_UNK **, 4);
        if (temp_r4_3 != NULL) {
            *temp_r4_3 += 1;
        }
        if (sp2C != NULL) {
            temp_r0_2 = *sp2C - 1;
            *sp2C = temp_r0_2;
            if (temp_r0_2 == NULL) {
                if (sp2C != NULL) {
                    temp_r3_2 = sp2C - 0x10;
                    if ((s32) temp_r3_2 & 0xF) {
                        fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xC) != 0) {
                        fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else if ((sp2C < (u32) lbl_8_bss_10) || (sp2C >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else {
                        temp_r4_4 = M2C_FIELD(temp_r3_2, M2C_UNK ***, 4);
                        if (temp_r4_4 != NULL) {
                            *temp_r4_4 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
                        }
                        temp_r4_5 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
                        if (temp_r4_5 != NULL) {
                            M2C_FIELD(temp_r4_5, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_2, M2C_UNK ***, 4);
                        }
                        if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_2) {
                            lbl_8_bss_2C = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
                        }
                        temp_r7_2 = M2C_FIELD(temp_r3_2, u32 *, 8);
                        var_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
                        if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                            var_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
                        }
                        if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_2 + var_r6_2)) {
                            lbl_8_bss_18 = temp_r3_2;
                            lbl_8_bss_1C += var_r6_2;
                        } else if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                            if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                                M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_2;
                            }
                            M2C_FIELD(temp_r3_2, M2C_UNK ***, 4) = NULL;
                            M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = lbl_8_bss_28;
                            lbl_8_bss_28 = temp_r3_2;
                        } else {
                            M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_2 * 4));
                            *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_2, u32 *, 8) * 4)) = temp_r3_2;
                        }
                    }
                }
                if (sp28 != NULL) {
                    M2C_FIELD(*sp28, M2C_UNK (**)(M2C_UNK), 8)(1);
                }
            }
            sp2C = (M2C_UNK *) 0;
            sp28 = (void **) 0;
        }
    } else {
        if ((s32) M2C_FIELD(arg2, s32 *, 4) == -1) {
            var_r28 = M2C_FIELD(M2C_FIELD(arg2, void **, 0xC), M2C_UNK **, 8);
            if (var_r28 == NULL) {
                var_r28 = &lbl_8_rodata_AB1;
            }
        } else {
            temp_ret_5 = fn_8_2B64(M2C_FIELD(M2C_FIELD(arg2, void **, 0), s32 *, 4), 7);
            var_r4 = (M2C_UNK *) (u32) (u64) temp_ret_5;
            var_r28 = temp_ret_5;
        }
        sp34 = 0;
        temp_ret_6 = strlen((s32) var_r28, (s32) var_r4);
        temp_f1 = (*( f32 *)(void *)&(temp_ret_6));
        var_r7 = lbl_8_bss_24;
        temp_r29 = temp_ret_6;
        var_r6_3 = 0;
        var_r8 = lbl_8_bss_30;
        var_ctr = lbl_8_bss_34;
        if ((u32) lbl_8_bss_34 > 0U) {
            do {
                var_r3 = *var_r7;
                var_r5 = 0;
loop_68:
                if (var_r3 != NULL) {
                    var_r3 = *var_r3;
                    var_r5 += 1;
                    goto loop_68;
                }
                var_r7 += 4;
                temp_r3_3 = 1 << (var_r8 + 1);
                var_r8 += 1;
                var_r6_3 += (temp_r3_3 + 0x10) * var_r5;
                var_ctr -= 1;
            } while (var_ctr != 0U);
        }
        if (temp_r29 > (void *) (var_r6_3 + (lbl_8_bss_1C - 1))) {
            fn_801F7510((u32) (&__files + 0xA0), (u32) &lbl_8_rodata_B2C, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            abort();
        }
        sp14 = sp18;
        fn_8_4AFDC(&sp30, (s32) var_r28, var_r28 + temp_r29, &sp1C, &sp14);
        sp3C = &lbl_8_data_1334;
        temp_r27 = &sp3C + 0x1C;
        sp3C = &lbl_8_data_128C;
        sp40 = 0;
        sp3C = &lbl_8_data_1D68;
        sp44 = 1;
        sp48 = 0;
        sp4C = -1;
        sp50 = 0;
        sp54 = 0;
        M2C_FIELD(temp_r27, s32 *, 4) = sp34;
        fn_8_3B7D8(&sp10, temp_r27, -1, 1, &lbl_8_data_1D68, 0);
        sp8 = spC;
        fn_8_4AFDC(temp_r27, sp38, sp38 + sp30, &sp10, &sp8);
        temp_r29_2 = M2C_FIELD(sp3C, u32 (**)(M2C_UNK **), 0x60)(&sp3C);
        var_f1_2 = fn_8_37880(&sp3C, -1);
        temp_cr0_eq = (u32) sp38 == 0U;
        if ((temp_cr0_eq == 0) && (temp_cr0_eq == 0)) {
            temp_r3_4 = sp38 - 0x10;
            if (temp_r3_4 & 0xF) {
                __m2c_bw1 = (fn_801F75F0((u32) &lbl_8_rodata_304, var_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                var_f1_2 = (*( f32 *)(void *)&__m2c_bw1);
            } else if ((s32) M2C_FIELD(temp_r3_4, s32 *, 0xC) != 0) {
                __m2c_bw2 = (fn_801F75F0((u32) &lbl_8_rodata_330, var_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                var_f1_2 = (*( f32 *)(void *)&__m2c_bw2);
            } else if (((u32) sp38 < (u32) lbl_8_bss_10) || ((u32) sp38 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                __m2c_bw3 = (fn_801F75F0((u32) &lbl_8_rodata_364, var_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                var_f1_2 = (*( f32 *)(void *)&__m2c_bw3);
            } else {
                temp_r4_6 = M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
                if (temp_r4_6 != NULL) {
                    *temp_r4_6 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
                }
                temp_r4_7 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
                if (temp_r4_7 != NULL) {
                    M2C_FIELD(temp_r4_7, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
                }
                if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_4) {
                    lbl_8_bss_2C = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
                }
                temp_r7_3 = M2C_FIELD(temp_r3_4, u32 *, 8);
                var_r6_4 = (1 << (temp_r7_3 + (lbl_8_bss_30 + 1))) + 0x10;
                if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                    var_r6_4 = ((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10;
                }
                if ((M2C_UNK *) lbl_8_bss_18 == (u32) (temp_r3_4 + var_r6_4)) {
                    lbl_8_bss_18 = (M2C_UNK *) temp_r3_4;
                    lbl_8_bss_1C += var_r6_4;
                } else if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                    if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                        M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = (M2C_UNK *) temp_r3_4;
                    }
                    M2C_FIELD(temp_r3_4, M2C_UNK ***, 4) = NULL;
                    M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_28;
                    lbl_8_bss_28 = (M2C_UNK *) temp_r3_4;
                } else {
                    M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = (M2C_UNK *) *(lbl_8_bss_24 + (temp_r7_3 * 4));
                    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_4, u32 *, 8) * 4)) = temp_r3_4;
                }
            }
        }
        if (temp_r29_2 < (u32) M2C_FIELD(arg1, u32 *, 0x1C)) {
            temp_r3_5 = M2C_FIELD(arg1, s32 *, 0x20) + (temp_r29_2 * 8);
            M2C_FIELD(arg0, void ***, 0) = (void **) M2C_FIELD(temp_r3_5, void ***, 0);
            M2C_FIELD(arg0, M2C_UNK **, 4) = (M2C_UNK *) M2C_FIELD(temp_r3_5, M2C_UNK **, 4);
            temp_r4_8 = M2C_FIELD(arg0, M2C_UNK **, 4);
            if (temp_r4_8 != NULL) {
                *temp_r4_8 += 1;
            }
            if (sp2C != NULL) {
                temp_r0_3 = *sp2C - 1;
                *sp2C = temp_r0_3;
                if (temp_r0_3 == NULL) {
                    if (sp2C != NULL) {
                        temp_r3_6 = sp2C - 0x10;
                        if ((s32) temp_r3_6 & 0xF) {
                            fn_801F75F0((u32) &lbl_8_rodata_304, var_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                        } else if ((s32) M2C_FIELD(temp_r3_6, s32 *, 0xC) != 0) {
                            fn_801F75F0((u32) &lbl_8_rodata_330, var_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                        } else if ((sp2C < (u32) lbl_8_bss_10) || (sp2C >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                            fn_801F75F0((u32) &lbl_8_rodata_364, var_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                        } else {
                            temp_r4_9 = M2C_FIELD(temp_r3_6, M2C_UNK ***, 4);
                            if (temp_r4_9 != NULL) {
                                *temp_r4_9 = M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
                            }
                            temp_r4_10 = M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
                            if (temp_r4_10 != NULL) {
                                M2C_FIELD(temp_r4_10, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_6, M2C_UNK ***, 4);
                            }
                            if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_6) {
                                lbl_8_bss_2C = M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
                            }
                            temp_r7_4 = M2C_FIELD(temp_r3_6, u32 *, 8);
                            var_r6_5 = (1 << (temp_r7_4 + (lbl_8_bss_30 + 1))) + 0x10;
                            if (temp_r7_4 >= (u32) lbl_8_bss_34) {
                                var_r6_5 = ((temp_r7_4 + 0xF) & 0xFFFFFFF0) + 0x10;
                            }
                            if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_6 + var_r6_5)) {
                                lbl_8_bss_18 = temp_r3_6;
                                lbl_8_bss_1C += var_r6_5;
                            } else if (temp_r7_4 >= (u32) lbl_8_bss_34) {
                                if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                                    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_6;
                                }
                                M2C_FIELD(temp_r3_6, M2C_UNK ***, 4) = NULL;
                                M2C_FIELD(temp_r3_6, M2C_UNK **, 0) = lbl_8_bss_28;
                                lbl_8_bss_28 = temp_r3_6;
                            } else {
                                M2C_FIELD(temp_r3_6, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_4 * 4));
                                *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_6, u32 *, 8) * 4)) = temp_r3_6;
                            }
                        }
                    }
                    if (sp28 != NULL) {
                        M2C_FIELD(*sp28, M2C_UNK (**)(M2C_UNK), 8)(1);
                    }
                }
                sp2C = (M2C_UNK *) 0;
                sp28 = (void **) 0;
            }
        } else {
            temp_f1_2 = fn_8_7634(arg0, 0);
            if (sp2C != NULL) {
                temp_r0_4 = *sp2C - 1;
                *sp2C = temp_r0_4;
                if (temp_r0_4 == NULL) {
                    if (sp2C != NULL) {
                        temp_r3_7 = sp2C - 0x10;
                        if ((s32) temp_r3_7 & 0xF) {
                            fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                        } else if ((s32) M2C_FIELD(temp_r3_7, s32 *, 0xC) != 0) {
                            fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                        } else if ((sp2C < (u32) lbl_8_bss_10) || (sp2C >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                            fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                        } else {
                            temp_r4_11 = M2C_FIELD(temp_r3_7, M2C_UNK ***, 4);
                            if (temp_r4_11 != NULL) {
                                *temp_r4_11 = M2C_FIELD(temp_r3_7, M2C_UNK **, 0);
                            }
                            temp_r4_12 = M2C_FIELD(temp_r3_7, M2C_UNK **, 0);
                            if (temp_r4_12 != NULL) {
                                M2C_FIELD(temp_r4_12, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_7, M2C_UNK ***, 4);
                            }
                            if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_7) {
                                lbl_8_bss_2C = M2C_FIELD(temp_r3_7, M2C_UNK **, 0);
                            }
                            temp_r7_5 = M2C_FIELD(temp_r3_7, u32 *, 8);
                            var_r6_6 = (1 << (temp_r7_5 + (lbl_8_bss_30 + 1))) + 0x10;
                            if (temp_r7_5 >= (u32) lbl_8_bss_34) {
                                var_r6_6 = ((temp_r7_5 + 0xF) & 0xFFFFFFF0) + 0x10;
                            }
                            if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_7 + var_r6_6)) {
                                lbl_8_bss_18 = temp_r3_7;
                                lbl_8_bss_1C += var_r6_6;
                            } else if (temp_r7_5 >= (u32) lbl_8_bss_34) {
                                if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                                    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_7;
                                }
                                M2C_FIELD(temp_r3_7, M2C_UNK ***, 4) = NULL;
                                M2C_FIELD(temp_r3_7, M2C_UNK **, 0) = lbl_8_bss_28;
                                lbl_8_bss_28 = temp_r3_7;
                            } else {
                                M2C_FIELD(temp_r3_7, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_5 * 4));
                                *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_7, u32 *, 8) * 4)) = temp_r3_7;
                            }
                        }
                    }
                    if (sp28 != NULL) {
                        M2C_FIELD(*sp28, M2C_UNK (**)(M2C_UNK), 8)(1);
                    }
                }
                sp2C = (M2C_UNK *) 0;
                sp28 = (void **) 0;
            }
        }
    }
}
