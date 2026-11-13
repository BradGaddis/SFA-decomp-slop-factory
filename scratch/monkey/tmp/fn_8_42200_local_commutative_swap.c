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

f32 fn_8_4C4E4(M2C_UNK *, s32);                     /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern "C" M2C_UNK *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern u8 lbl_8_bss_24[];
extern "C" M2C_UNK *lbl_8_bss_28;
extern "C" M2C_UNK *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

extern "C" void fn_8_42200(void *arg0, M2C_UNK **arg1) {
    M2C_UNK **temp_r4_2;
    M2C_UNK **temp_r4_4;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r3;
    M2C_UNK *temp_r3_3;
    M2C_UNK *temp_r3_4;
    temp_r3_6 * M2C_UNK;
    M2C_UNK *temp_r4_3;
    M2C_UNK *temp_r4_5;
    M2C_UNK *temp_r5;
    M2C_UNK *var_r3;
    f32 var_f1;
    s32 *temp_r4;
    s32 *temp_r5_2;
    s32 temp_r0_2;
    s32 temp_r3_2;
    s32 var_r6;
    s32 var_r6_2;
    u32 temp_r7;
    u32 temp_r7_2;
    void **temp_r3_5;

    temp_r3 = *arg1;
    if (temp_r3 == (M2C_UNK *) M2C_FIELD(arg0, M2C_UNK **, 0xC)) {
        var_r3 = M2C_FIELD(temp_r3, M2C_UNK **, 4);
        if (var_r3 != NULL) {
loop_4:
            temp_r0 = (int *) (*var_r3);
            if (temp_r0 != NULL) {
                var_r3 = temp_r0;
                goto loop_4;
            }
            *arg1 = var_r3;
        } else {
loop_8:
            temp_r5 = *arg1;
            temp_r3_2 = M2C_FIELD(temp_r5, s32 *, 8) & 0xFFFFFFFE;
            if ((u32) temp_r5 != (u32) M2C_FIELD(temp_r3_2, M2C_UNK *, 0)) {
                *arg1 = (M2C_UNK *) temp_r3_2;
                goto loop_8;
            }
            *arg1 = (M2C_UNK *) temp_r3_2;
        }
        M2C_FIELD(arg0, M2C_UNK **, 0xC) = (M2C_UNK *) *arg1;
    }
    var_f1 = fn_8_4C4E4(temp_r3, M2C_FIELD(arg0, s32 *, 4));
    if ((temp_r3 + 0xC) != NULL) {
        temp_r3_3 = temp_r3 + 0x10;
        if ((temp_r3_3 != NULL) && ((temp_r3_3 + 0x10) != NULL)) {
            temp_r4 = M2C_FIELD(temp_r3, s32 **, 0x24);
            if (temp_r4 != NULL) {
                temp_r0_2 = *temp_r4 - 1;
                *temp_r4 = temp_r0_2;
                if (temp_r0_2 == 0) {
                    temp_r5_2 = M2C_FIELD(temp_r3, s32 **, 0x24);
                    if (temp_r5_2 != NULL) {
                        temp_r3_4 = temp_r5_2 - 0x10;
                        if ((s32) temp_r3_4 & 0xF) {
                            var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                        } else if ((s32) ((CObj *)(temp_r3_4))->f0C != 0) {
                            var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                        } else if (((unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) temp_r5_2 < (u32) (unsigned int) lbl_8_bss_10) || (temp_r5_2 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                            var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                        } else {
                            temp_r4_2 = ((CObj *)(temp_r3_4))->f04;
                            if (temp_r4_2 != NULL) {
                                *temp_r4_2 = ((CObj *)(temp_r3_4))->f00;
                            }
                            temp_r4_3 = ((CObj *)(temp_r3_4))->f00;
                            if (temp_r4_3 != NULL) {
                                M2C_FIELD(temp_r4_3, M2C_UNK ***, 4) = (M2C_UNK **) ((CObj *)(temp_r3_4))->f04;
                            }
                            if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_4) {
                                lbl_8_bss_2C = ((CObj *)(temp_r3_4))->f00;
                            }
                            temp_r7 = ((CObj *)(temp_r3_4))->f08;
                            var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
                            if (temp_r7 >= (u32) lbl_8_bss_34) {
                                var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
                            }
                            if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_4 + var_r6)) {
                                lbl_8_bss_18 = temp_r3_4;
                                lbl_8_bss_1C += var_r6;
                            } else if (temp_r7 >= (u32) lbl_8_bss_34) {
                                if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                                    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_4;
                                }
                                ((CObj *)(temp_r3_4))->f04 = (void *) 0;
                                ((CObj *)(temp_r3_4))->f00 = lbl_8_bss_28;
                                lbl_8_bss_28 = temp_r3_4;
                            } else {
                                ((CObj *)(temp_r3_4))->f00 = (int *) (M2C_FIELD(lbl_8_bss_24 + (temp_r7 * 4), M2C_UNK *, 0));
                                *((u8 *) (lbl_8_bss_24) + (((CObj *)(temp_r3_4))->f08 * 4)) = (unsigned char) (temp_r3_4);
                            }
                        }
                    }
                    temp_r3_5 = M2C_FIELD(temp_r3, void ***, 0x20);
                    if (temp_r3_5 != NULL) {
                        var_f1 = M2C_FIELD(*temp_r3_5, f32 (**)(M2C_UNK), 8)(1);
                    }
                }
                M2C_FIELD(temp_r3, s32 **, 0x24) = NULL;
                M2C_FIELD(temp_r3, void ***, 0x20) = NULL;
            }
        }
    }
    if (temp_r3 != NULL) {
        temp_r3_6 = temp_r3 - 0x10;
        if ((s32) temp_r3_6 & 0xF) {
            fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        } else if ((s32) M2C_FIELD(temp_r3_6, s32 *, 0xC) != 0) {
            fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        } else if (((unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) temp_r3 < (u32) (unsigned int) lbl_8_bss_10) || (temp_r3 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
            fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        } else {
            temp_r4_4 = M2C_FIELD(temp_r3_6, M2C_UNK ***, 4);
            if (temp_r4_4 != NULL) {
                *temp_r4_4 = M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
            }
            temp_r4_5 = M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
            if (temp_r4_5 != NULL) {
                M2C_FIELD(temp_r4_5, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_6, M2C_UNK ***, 4);
            }
            if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_6) {
                lbl_8_bss_2C = M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
            }
            temp_r7_2 = M2C_FIELD(temp_r3_6, u32 *, 8);
            var_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
            if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                var_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
            }
            if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_6 + var_r6_2)) {
                lbl_8_bss_18 = temp_r3_6;
                lbl_8_bss_1C += var_r6_2;
            } else if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_6;
                }
                M2C_FIELD(temp_r3_6, M2C_UNK ***, 4) = NULL;
                M2C_FIELD(temp_r3_6, M2C_UNK **, 0) = lbl_8_bss_28;
                lbl_8_bss_28 = temp_r3_6;
            } else {
                M2C_FIELD(temp_r3_6, M2C_UNK **, 0) = (int *) (*((u8 *) (lbl_8_bss_24) + (temp_r7_2 * 4)));
                *((u8 *) (lbl_8_bss_24) + (M2C_FIELD(temp_r3_6, u32 *, 8) * 4)) = (unsigned char) (temp_r3_6);
            }
        }
    }
    M2C_FIELD(arg0, s32 *, 0) = (s32) (M2C_FIELD(arg0, s32 *, 0) - 1);
}
