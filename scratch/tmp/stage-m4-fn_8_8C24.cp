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

__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern "C" void *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern u8 lbl_8_bss_24[];
extern "C" void *lbl_8_bss_28;
extern "C" void *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

extern "C" void fn_8_8C24(void ***arg0, s32 *arg1, void ***arg2, void ***arg3, f32 farg0) {
    f32 var_f1;
    s32 *temp_r4_2;
    s32 *temp_r5_2;
    s32 temp_r0_2;
    s32 var_r6;
    s32 var_r6_2;
    u32 temp_r7;
    u32 temp_r7_2;
    void **temp_r0;
    void **temp_r3;
    void **temp_r3_2;
    void **temp_r3_4;
    void **temp_r4_3;
    void **temp_r4_5;
    void **temp_r4_6;
    void **temp_r5;
    void *temp_r27;
    u8 *temp_r3_3;
    u8 *temp_r3_5;
    void *temp_r4;
    void *temp_r4_4;
    void *temp_r4_7;

    var_f1 = farg0;
    temp_r5 = *arg2;
    temp_r3 = *arg3;
    if (temp_r5 == temp_r3) {
        *arg0 = temp_r3;
        return;
    }
    temp_r4 = *temp_r3;
    M2C_FIELD(*temp_r5, void ***, 4) = (void **) M2C_FIELD(temp_r4, void ***, 4);
    *M2C_FIELD(temp_r4, void ***, 4) = *temp_r5;
loop_56:
    temp_r3_2 = *arg2;
    temp_r0 = *arg3;
    if (temp_r3_2 != temp_r0) {
        temp_r27 = temp_r3_2 + 8;
        if (temp_r27 != NULL) {
            temp_r4_2 = M2C_FIELD(temp_r27, s32 **, 4);
            if (temp_r4_2 != NULL) {
                temp_r0_2 = *temp_r4_2 - 1;
                *temp_r4_2 = temp_r0_2;
                if (temp_r0_2 == 0) {
                    temp_r5_2 = M2C_FIELD(temp_r27, s32 **, 4);
                    if (temp_r5_2 != NULL) {
                        temp_r3_3 = (unsigned char *) (temp_r5_2 - 0x10);
                        if ((s32) temp_r3_3 & 0xF) {
                            var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                        } else if ((s32) ((CObj *)(temp_r3_3))->f0C != 0) {
                            var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                        } else if (((unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) temp_r5_2 < (u32) (unsigned int) lbl_8_bss_10) || (temp_r5_2 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                            var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                        } else {
                            temp_r4_3 = ((CObj *)(temp_r3_3))->f04;
                            if (temp_r4_3 != NULL) {
                                *temp_r4_3 = ((CObj *)(temp_r3_3))->f00;
                            }
                            temp_r4_4 = ((CObj *)(temp_r3_3))->f00;
                            if (temp_r4_4 != NULL) {
                                M2C_FIELD(temp_r4_4, void ***, 4) = (void **) ((CObj *)(temp_r3_3))->f04;
                            }
                            if ((void *) lbl_8_bss_2C == temp_r3_3) {
                                lbl_8_bss_2C = ((CObj *)(temp_r3_3))->f00;
                            }
                            temp_r7 = ((CObj *)(temp_r3_3))->f08;
                            var_r6 = (1 << (temp_r7 + (1 + lbl_8_bss_30))) + 0x10;
                            if (temp_r7 >= (u32) lbl_8_bss_34) {
                                var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
                            }
                            if ((void *) lbl_8_bss_18 == (void *) (temp_r3_3 + var_r6)) {
                                lbl_8_bss_18 = temp_r3_3;
                                lbl_8_bss_1C += var_r6;
                            } else if (temp_r7 >= (u32) lbl_8_bss_34) {
                                if ((void *) lbl_8_bss_28 != NULL) {
                                    M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3_3;
                                }
                                ((CObj *)(temp_r3_3))->f04 = (void *) 0;
                                ((CObj *)(temp_r3_3))->f00 = (void *) lbl_8_bss_28;
                                lbl_8_bss_28 = temp_r3_3;
                            } else {
                                ((CObj *)(temp_r3_3))->f00 = (void *) M2C_FIELD(lbl_8_bss_24 + (temp_r7 * 4), M2C_UNK *, 0);
                                *((u8 *) (lbl_8_bss_24) + (((CObj *)(temp_r3_3))->f08 * 4)) = (unsigned char) (temp_r3_3);
                            }
                        }
                    }
                    temp_r3_4 = M2C_FIELD(temp_r3_2, void ***, 8);
                    if (temp_r3_4 != NULL) {
                        var_f1 = M2C_FIELD(*temp_r3_4, f32 (**)(M2C_UNK), 8)(1);
                    }
                }
                M2C_FIELD(temp_r27, s32 **, 4) = NULL;
                M2C_FIELD(temp_r3_2, void ***, 8) = NULL;
            }
        }
        temp_r4_5 = *arg2;
        *arg2 = M2C_FIELD(temp_r4_5, void ***, 4);
        if (temp_r4_5 != NULL) {
            temp_r3_5 = (unsigned char *) (temp_r4_5 - 0x10);
            if ((s32) temp_r3_5 & 0xF) {
                var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
            } else if ((s32) M2C_FIELD(temp_r3_5, s32 *, 0xC) != 0) {
                var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
            } else if (((unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) temp_r4_5 < (u32) (unsigned int) lbl_8_bss_10) || (temp_r4_5 >= (u32) (lbl_8_bss_14 + lbl_8_bss_10))) {
                var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
            } else {
                temp_r4_6 = M2C_FIELD(temp_r3_5, void ***, 4);
                if (temp_r4_6 != NULL) {
                    *temp_r4_6 = M2C_FIELD(temp_r3_5, void **, 0);
                }
                temp_r4_7 = M2C_FIELD(temp_r3_5, void **, 0);
                if (temp_r4_7 != NULL) {
                    M2C_FIELD(temp_r4_7, void ***, 4) = (void **) M2C_FIELD(temp_r3_5, void ***, 4);
                }
                if ((void *) lbl_8_bss_2C == temp_r3_5) {
                    lbl_8_bss_2C = M2C_FIELD(temp_r3_5, void **, 0);
                }
                temp_r7_2 = M2C_FIELD(temp_r3_5, u32 *, 8);
                var_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
                if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                    var_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
                }
                if ((void *) lbl_8_bss_18 == (void *) (var_r6_2 + temp_r3_5)) {
                    lbl_8_bss_18 = temp_r3_5;
                    lbl_8_bss_1C += var_r6_2;
                } else if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                    if ((void *) lbl_8_bss_28 != NULL) {
                        M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3_5;
                    }
                    M2C_FIELD(temp_r3_5, void ***, 4) = NULL;
                    M2C_FIELD(temp_r3_5, void **, 0) = (void *) lbl_8_bss_28;
                    lbl_8_bss_28 = temp_r3_5;
                } else {
                    M2C_FIELD(temp_r3_5, void **, 0) = (void *) *((u8 *) (lbl_8_bss_24) + (temp_r7_2 * 4));
                    *((u8 *) (lbl_8_bss_24) + (M2C_FIELD(temp_r3_5, u32 *, 8) * 4)) = (unsigned char) (temp_r3_5);
                }
            }
        }
        *arg1 -= 1;
        goto loop_56;
    }
    *arg0 = temp_r0;
}
