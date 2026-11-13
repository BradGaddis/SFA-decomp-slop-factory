#include "types.h"


















#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef struct {
    u8 pad_00[0x114];
    void * f114;
    void * f118;
} CObj;

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef struct {
    void * f00;
    void * f04;
    u32 f08;
    u32 f0C;
} CObj;

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef struct {
    void * f00;
    void * f04;
    u32 f08;
    u32 f0C;
} CObj;

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef struct {
    void * f00;
    void * f04;
    u32 f08;
    u32 f0C;
} CObj;

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef struct {
    void * f00;
    void * f04;
    u32 f08;
    u32 f0C;
} CObj;

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef struct {
    void * f00;
    void * f04;
    u32 f08;
    u32 f0C;
} CObj;

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef struct {
    void * f00;
    void * f04;
    u32 f08;
    u32 f0C;
} CObj;

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_801F75F0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

class CUnit {
public:
    virtual f32 v0(M2C_UNK);
};
typedef struct {
    u8 pad_00[0xFC];
    void * fFC;
    void * f100;
    u8 pad_104[0x8];
    void * f10C;
    void * f110;
} CObj;

extern "C" M2C_UNK fn_8_2A9F4();                         /* extern */
extern "C" f32 fn_8_7634();                   /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern "C" M2C_UNK *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern s32 lbl_8_bss_24;
extern "C" lbl_8_bss_28 * M2C_UNK;
extern "C" M2C_UNK *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

extern "C" void fn_8_29D20(u8 *arg0) {
    M2C_UNK *sp1C;
    void **sp18;
    M2C_UNK *sp14;
    void **sp10;
    M2C_UNK *spC;
    void **sp8;
    M2C_UNK **temp_r4_11;
    M2C_UNK **temp_r4_14;
    M2C_UNK **temp_r4_17;
    M2C_UNK **temp_r4_2;
    M2C_UNK **temp_r4_5;
    M2C_UNK **temp_r4_8;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r0_2;
    M2C_UNK *temp_r0_3;
    M2C_UNK *temp_r0_4;
    M2C_UNK *temp_r0_5;
    M2C_UNK *temp_r0_6;
    M2C_UNK *temp_r3;
    M2C_UNK *temp_r3_3;
    M2C_UNK *temp_r3_4;
    M2C_UNK *temp_r3_6;
    M2C_UNK *temp_r3_7;
    M2C_UNK *temp_r3_9;
    M2C_UNK *temp_r4;
    M2C_UNK *temp_r4_10;
    M2C_UNK *temp_r4_12;
    M2C_UNK *temp_r4_13;
    M2C_UNK *temp_r4_15;
    M2C_UNK *temp_r4_16;
    M2C_UNK *temp_r4_18;
    M2C_UNK *temp_r4_3;
    M2C_UNK *temp_r4_4;
    M2C_UNK *temp_r4_6;
    M2C_UNK *temp_r4_7;
    M2C_UNK *temp_r4_9;
    M2C_UNK *temp_r5;
    M2C_UNK *temp_r5_2;
    M2C_UNK *temp_r5_3;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    s32 var_r30;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r6_3;
    s32 var_r6_4;
    s32 var_r6_5;
    s32 var_r6_6;
    u32 temp_r7;
    u32 temp_r7_2;
    u32 temp_r7_3;
    u32 temp_r7_4;
    u32 temp_r7_5;
    u32 temp_r7_6;
    void **temp_r3_2;
    void **temp_r3_5;
    void **temp_r3_8;
    var_r31 * u8;

    var_f1 = fn_8_7634(&sp18, 0);
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw1;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw2;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw3;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_304, var_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw4;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_330, var_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw5;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_364, var_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw6;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_304, var_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw7;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_330, var_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw8;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_364, var_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw9;
    if ((u32) (arg0 + 0xFC) != &sp18) {
        temp_r4 = ((CObj *)(arg0))->f100;
        if (temp_r4 != NULL) {
            temp_r0 = *temp_r4 - 1;
            *temp_r4 = temp_r0;
            if (temp_r0 == NULL) {
                temp_r5 = ((CObj *)(arg0))->f100;
                if (temp_r5 != NULL) {
                    temp_r3 = temp_r5 - 0x10;
                    if ((s32) temp_r3 & 0xF) {
                        __m2c_bw1 = (fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                        var_f1 = (*( f32 *)(void *)&__m2c_bw1);
                    } else if ((s32) ((CObj *)(temp_r3))->f0C != 0) {
                        __m2c_bw2 = (fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                        var_f1 = (*( f32 *)(void *)&__m2c_bw2);
                    } else if ((temp_r5 < (u32) lbl_8_bss_10) || (temp_r5 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        __m2c_bw3 = (fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                        var_f1 = (*( f32 *)(void *)&__m2c_bw3);
                    } else {
                        temp_r4_2 = ((CObj *)(temp_r3))->f04;
                        if (temp_r4_2 != NULL) {
                            *temp_r4_2 = ((CObj *)(temp_r3))->f00;
                        }
                        temp_r4_3 = ((CObj *)(temp_r3))->f00;
                        if (temp_r4_3 != NULL) {
                            M2C_FIELD(temp_r4_3, M2C_UNK ***, 4) = (M2C_UNK **) ((CObj *)(temp_r3))->f04;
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
                            lbl_8_bss_18 = temp_r3;
                            lbl_8_bss_1C += var_r6;
                        } else if (temp_r7 >= (u32) lbl_8_bss_34) {
                            if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                                M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3;
                            }
                            ((CObj *)(temp_r3))->f04 = (void *) 0;
                            ((CObj *)(temp_r3))->f00 = lbl_8_bss_28;
                            lbl_8_bss_28 = temp_r3;
                        } else {
                            ((CObj *)(temp_r3))->f00 = *(lbl_8_bss_24 + (temp_r7 * 4));
                            *(lbl_8_bss_24 + (((CObj *)(temp_r3))->f08 * 4)) = temp_r3;
                        }
                    }
                }
                temp_r3_2 = ((CObj *)(arg0))->fFC;
                if (temp_r3_2 != NULL) {
                    var_f1 = ((CUnit *)(temp_r3_2))->v0(1);
                }
            }
            ((CObj *)(arg0))->f100 = (void *) 0;
            ((CObj *)(arg0))->fFC = (void *) 0;
        }
        ((CObj *)(arg0))->fFC = sp18;
        ((CObj *)(arg0))->f100 = sp1C;
        temp_r4_4 = ((CObj *)(arg0))->f100;
        if (temp_r4_4 != NULL) {
            *temp_r4_4 += 1;
        }
    }
    if (sp1C != NULL) {
        temp_r0_2 = *sp1C - 1;
        *sp1C = temp_r0_2;
        if (temp_r0_2 == NULL) {
            if (sp1C != NULL) {
                temp_r3_3 = sp1C - 0x10;
                if ((s32) temp_r3_3 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((s32) ((CObj *)(temp_r3_3))->f0C != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((sp1C < (u32) lbl_8_bss_10) || (sp1C >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else {
                    temp_r4_5 = ((CObj *)(temp_r3_3))->f04;
                    if (temp_r4_5 != NULL) {
                        *temp_r4_5 = ((CObj *)(temp_r3_3))->f00;
                    }
                    temp_r4_6 = ((CObj *)(temp_r3_3))->f00;
                    if (temp_r4_6 != NULL) {
                        M2C_FIELD(temp_r4_6, M2C_UNK ***, 4) = (M2C_UNK **) ((CObj *)(temp_r3_3))->f04;
                    }
                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_3) {
                        lbl_8_bss_2C = ((CObj *)(temp_r3_3))->f00;
                    }
                    temp_r7_2 = ((CObj *)(temp_r3_3))->f08;
                    var_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                        var_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_3 + var_r6_2)) {
                        lbl_8_bss_18 = temp_r3_3;
                        lbl_8_bss_1C += var_r6_2;
                    } else if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                        if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_3;
                        }
                        ((CObj *)(temp_r3_3))->f04 = (void *) 0;
                        ((CObj *)(temp_r3_3))->f00 = lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_3;
                    } else {
                        ((CObj *)(temp_r3_3))->f00 = *(lbl_8_bss_24 + (temp_r7_2 * 4));
                        *(lbl_8_bss_24 + (((CObj *)(temp_r3_3))->f08 * 4)) = temp_r3_3;
                    }
                }
            }
            if (sp18 != NULL) {
                ((CUnit *)(sp18))->v0(1);
            }
        }
        sp1C = (M2C_UNK *) 0;
        sp18 = (void **) 0;
    }
    fn_8_2A9F4(arg0 + 0x134);
    var_r31 = arg0;
    var_r30 = 0;
    do {
        var_f1_2 = fn_8_7634(&sp10, 0);
        if ((void *) (var_r31 + 0x114) != &sp10) {
            temp_r4_7 = ((CObj *)(var_r31))->f118;
            if (temp_r4_7 != NULL) {
                temp_r0_3 = *temp_r4_7 - 1;
                *temp_r4_7 = temp_r0_3;
                if (temp_r0_3 == NULL) {
                    temp_r5_2 = ((CObj *)(var_r31))->f118;
                    if (temp_r5_2 != NULL) {
                        temp_r3_4 = temp_r5_2 - 0x10;
                        if ((s32) temp_r3_4 & 0xF) {
                            __m2c_bw4 = (fn_801F75F0((u32) &lbl_8_rodata_304, var_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                            var_f1_2 = (*( f32 *)(void *)&__m2c_bw4);
                        } else if ((s32) ((CObj *)(temp_r3_4))->f0C != 0) {
                            __m2c_bw5 = (fn_801F75F0((u32) &lbl_8_rodata_330, var_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                            var_f1_2 = (*( f32 *)(void *)&__m2c_bw5);
                        } else if ((temp_r5_2 < (u32) lbl_8_bss_10) || (temp_r5_2 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                            __m2c_bw6 = (fn_801F75F0((u32) &lbl_8_rodata_364, var_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                            var_f1_2 = (*( f32 *)(void *)&__m2c_bw6);
                        } else {
                            temp_r4_8 = ((CObj *)(temp_r3_4))->f04;
                            if (temp_r4_8 != NULL) {
                                *temp_r4_8 = ((CObj *)(temp_r3_4))->f00;
                            }
                            temp_r4_9 = ((CObj *)(temp_r3_4))->f00;
                            if (temp_r4_9 != NULL) {
                                M2C_FIELD(temp_r4_9, M2C_UNK ***, 4) = (M2C_UNK **) ((CObj *)(temp_r3_4))->f04;
                            }
                            if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_4) {
                                lbl_8_bss_2C = ((CObj *)(temp_r3_4))->f00;
                            }
                            temp_r7_3 = ((CObj *)(temp_r3_4))->f08;
                            var_r6_3 = (1 << (temp_r7_3 + (lbl_8_bss_30 + 1))) + 0x10;
                            if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                                var_r6_3 = ((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10;
                            }
                            if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_4 + var_r6_3)) {
                                lbl_8_bss_18 = temp_r3_4;
                                lbl_8_bss_1C += var_r6_3;
                            } else if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                                if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                                    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_4;
                                }
                                ((CObj *)(temp_r3_4))->f04 = (void *) 0;
                                ((CObj *)(temp_r3_4))->f00 = lbl_8_bss_28;
                                lbl_8_bss_28 = temp_r3_4;
                            } else {
                                ((CObj *)(temp_r3_4))->f00 = *(lbl_8_bss_24 + (temp_r7_3 * 4));
                                *(lbl_8_bss_24 + (((CObj *)(temp_r3_4))->f08 * 4)) = temp_r3_4;
                            }
                        }
                    }
                    temp_r3_5 = ((CObj *)(var_r31))->f114;
                    if (temp_r3_5 != NULL) {
                        var_f1_2 = ((CUnit *)(temp_r3_5))->v0(1);
                    }
                }
                ((CObj *)(var_r31))->f118 = (void *) 0;
                ((CObj *)(var_r31))->f114 = (void *) 0;
            }
            ((CObj *)(var_r31))->f114 = sp10;
            ((CObj *)(var_r31))->f118 = sp14;
            temp_r4_10 = ((CObj *)(var_r31))->f118;
            if (temp_r4_10 != NULL) {
                *temp_r4_10 += 1;
            }
        }
        if (sp14 != NULL) {
            temp_r0_4 = *sp14 - 1;
            *sp14 = temp_r0_4;
            if (temp_r0_4 == NULL) {
                if (sp14 != NULL) {
                    temp_r3_6 = sp14 - 0x10;
                    if ((s32) temp_r3_6 & 0xF) {
                        fn_801F75F0((u32) &lbl_8_rodata_304, var_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else if ((s32) ((CObj *)(temp_r3_6))->f0C != 0) {
                        fn_801F75F0((u32) &lbl_8_rodata_330, var_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else if ((sp14 < (u32) lbl_8_bss_10) || (sp14 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        fn_801F75F0((u32) &lbl_8_rodata_364, var_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else {
                        temp_r4_11 = ((CObj *)(temp_r3_6))->f04;
                        if (temp_r4_11 != NULL) {
                            *temp_r4_11 = ((CObj *)(temp_r3_6))->f00;
                        }
                        temp_r4_12 = ((CObj *)(temp_r3_6))->f00;
                        if (temp_r4_12 != NULL) {
                            M2C_FIELD(temp_r4_12, M2C_UNK ***, 4) = (M2C_UNK **) ((CObj *)(temp_r3_6))->f04;
                        }
                        if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_6) {
                            lbl_8_bss_2C = ((CObj *)(temp_r3_6))->f00;
                        }
                        temp_r7_4 = ((CObj *)(temp_r3_6))->f08;
                        var_r6_4 = (1 << (temp_r7_4 + (lbl_8_bss_30 + 1))) + 0x10;
                        if (temp_r7_4 >= (u32) lbl_8_bss_34) {
                            var_r6_4 = ((temp_r7_4 + 0xF) & 0xFFFFFFF0) + 0x10;
                        }
                        if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_6 + var_r6_4)) {
                            lbl_8_bss_18 = temp_r3_6;
                            lbl_8_bss_1C += var_r6_4;
                        } else if (temp_r7_4 >= (u32) lbl_8_bss_34) {
                            if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                                M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_6;
                            }
                            ((CObj *)(temp_r3_6))->f04 = (void *) 0;
                            ((CObj *)(temp_r3_6))->f00 = lbl_8_bss_28;
                            lbl_8_bss_28 = temp_r3_6;
                        } else {
                            ((CObj *)(temp_r3_6))->f00 = *(lbl_8_bss_24 + (temp_r7_4 * 4));
                            *(lbl_8_bss_24 + (((CObj *)(temp_r3_6))->f08 * 4)) = temp_r3_6;
                        }
                    }
                }
                if (sp10 != NULL) {
                    ((CUnit *)(sp10))->v0(1);
                }
            }
            sp14 = (M2C_UNK *) 0;
            sp10 = (void **) 0;
        }
        var_r30 += 1;
        var_r31 += 8;
    } while (var_r30 < 4);
    fn_8_2A9F4(arg0 + 0x144);
    var_f1_3 = fn_8_7634(&sp8, 0);
    if ((void *) (arg0 + 0x10C) != &sp8) {
        temp_r4_13 = ((CObj *)(arg0))->f110;
        if (temp_r4_13 != NULL) {
            temp_r0_5 = *temp_r4_13 - 1;
            *temp_r4_13 = temp_r0_5;
            if (temp_r0_5 == NULL) {
                temp_r5_3 = ((CObj *)(arg0))->f110;
                if (temp_r5_3 != NULL) {
                    temp_r3_7 = temp_r5_3 - 0x10;
                    if ((s32) temp_r3_7 & 0xF) {
                        __m2c_bw7 = (fn_801F75F0((u32) &lbl_8_rodata_304, var_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                        var_f1_3 = (*( f32 *)(void *)&__m2c_bw7);
                    } else if ((s32) ((CObj *)(temp_r3_7))->f0C != 0) {
                        __m2c_bw8 = (fn_801F75F0((u32) &lbl_8_rodata_330, var_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                        var_f1_3 = (*( f32 *)(void *)&__m2c_bw8);
                    } else if ((temp_r5_3 < (u32) lbl_8_bss_10) || (temp_r5_3 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        __m2c_bw9 = (fn_801F75F0((u32) &lbl_8_rodata_364, var_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                        var_f1_3 = (*( f32 *)(void *)&__m2c_bw9);
                    } else {
                        temp_r4_14 = ((CObj *)(temp_r3_7))->f04;
                        if (temp_r4_14 != NULL) {
                            *temp_r4_14 = ((CObj *)(temp_r3_7))->f00;
                        }
                        temp_r4_15 = ((CObj *)(temp_r3_7))->f00;
                        if (temp_r4_15 != NULL) {
                            M2C_FIELD(temp_r4_15, M2C_UNK ***, 4) = (M2C_UNK **) ((CObj *)(temp_r3_7))->f04;
                        }
                        if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_7) {
                            lbl_8_bss_2C = ((CObj *)(temp_r3_7))->f00;
                        }
                        temp_r7_5 = ((CObj *)(temp_r3_7))->f08;
                        var_r6_5 = (1 << (temp_r7_5 + (lbl_8_bss_30 + 1))) + 0x10;
                        if (temp_r7_5 >= (u32) lbl_8_bss_34) {
                            var_r6_5 = ((temp_r7_5 + 0xF) & 0xFFFFFFF0) + 0x10;
                        }
                        if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_7 + var_r6_5)) {
                            lbl_8_bss_18 = temp_r3_7;
                            lbl_8_bss_1C += var_r6_5;
                        } else if (temp_r7_5 >= (u32) lbl_8_bss_34) {
                            if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                                M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_7;
                            }
                            ((CObj *)(temp_r3_7))->f04 = (void *) 0;
                            ((CObj *)(temp_r3_7))->f00 = lbl_8_bss_28;
                            lbl_8_bss_28 = temp_r3_7;
                        } else {
                            ((CObj *)(temp_r3_7))->f00 = *(lbl_8_bss_24 + (temp_r7_5 * 4));
                            *(lbl_8_bss_24 + (((CObj *)(temp_r3_7))->f08 * 4)) = temp_r3_7;
                        }
                    }
                }
                temp_r3_8 = ((CObj *)(arg0))->f10C;
                if (temp_r3_8 != NULL) {
                    var_f1_3 = ((CUnit *)(temp_r3_8))->v0(1);
                }
            }
            ((CObj *)(arg0))->f110 = (void *) 0;
            ((CObj *)(arg0))->f10C = (void *) 0;
        }
        ((CObj *)(arg0))->f10C = sp8;
        ((CObj *)(arg0))->f110 = spC;
        temp_r4_16 = ((CObj *)(arg0))->f110;
        if (temp_r4_16 != NULL) {
            *temp_r4_16 += 1;
        }
    }
    if (spC != NULL) {
        temp_r0_6 = *spC - 1;
        *spC = temp_r0_6;
        if (temp_r0_6 == NULL) {
            if (spC != NULL) {
                temp_r3_9 = spC - 0x10;
                if ((s32) temp_r3_9 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, var_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((s32) ((CObj *)(temp_r3_9))->f0C != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, var_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((spC < (u32) lbl_8_bss_10) || (spC >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364, var_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else {
                    temp_r4_17 = ((CObj *)(temp_r3_9))->f04;
                    if (temp_r4_17 != NULL) {
                        *temp_r4_17 = ((CObj *)(temp_r3_9))->f00;
                    }
                    temp_r4_18 = ((CObj *)(temp_r3_9))->f00;
                    if (temp_r4_18 != NULL) {
                        M2C_FIELD(temp_r4_18, M2C_UNK ***, 4) = (M2C_UNK **) ((CObj *)(temp_r3_9))->f04;
                    }
                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_9) {
                        lbl_8_bss_2C = ((CObj *)(temp_r3_9))->f00;
                    }
                    temp_r7_6 = ((CObj *)(temp_r3_9))->f08;
                    var_r6_6 = (1 << (temp_r7_6 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_6 >= (u32) lbl_8_bss_34) {
                        var_r6_6 = ((temp_r7_6 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_9 + var_r6_6)) {
                        lbl_8_bss_18 = temp_r3_9;
                        lbl_8_bss_1C += var_r6_6;
                    } else if (temp_r7_6 >= (u32) lbl_8_bss_34) {
                        if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_9;
                        }
                        ((CObj *)(temp_r3_9))->f04 = (void *) 0;
                        ((CObj *)(temp_r3_9))->f00 = lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_9;
                    } else {
                        ((CObj *)(temp_r3_9))->f00 = *(lbl_8_bss_24 + (temp_r7_6 * 4));
                        *(lbl_8_bss_24 + (((CObj *)(temp_r3_9))->f08 * 4)) = temp_r3_9;
                    }
                }
            }
            if (sp8 != NULL) {
                ((CUnit *)(sp8))->v0(1);
            }
        }
        spC = (M2C_UNK *) 0;
        sp8 = (void **) 0;
    }
}
