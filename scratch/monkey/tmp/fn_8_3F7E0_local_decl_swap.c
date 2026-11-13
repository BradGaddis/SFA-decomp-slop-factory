#include "types.h"



















#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef struct {
    void * f00;
    void * f04;
    u32 f08;
} CObj;

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef struct {
    void * f00;
    u32 f04;
} CObj;

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef struct {
    void * f00;
    u32 f04;
} CObj;

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef struct {
    void * f00;
    u32 f04;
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

extern "C" M2C_UNK abort(void);

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_801F7510(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801F75F0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

class CUnit {
public:
    virtual M2C_UNK v0(M2C_UNK);
};
typedef struct {
    u32 f00;
    u32 f04;
    void * f08;
} CObj;

extern "C" f32 fn_8_49C7C();                              /* extern */
extern "C" M2C_UNK __files;
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern "C" M2C_UNK *lbl_8_bss_18;
__declspec(section ".data") extern u32 lbl_8_bss_1C;
__declspec(section ".data") extern u32 lbl_8_bss_20;
extern "C" M2C_UNK **lbl_8_bss_24;
extern "C" M2C_UNK *lbl_8_bss_28;
extern "C" M2C_UNK *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_284;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_2A0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_2D0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_B50;

extern "C" void fn_8_3F7E0(void *arg0, u8 *arg1, u32 arg2, void *arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    M2C_UNK *sp10;
    u32 spC;
    u32 sp8;
    M2C_UNK **temp_r4_10;
    M2C_UNK **temp_r4_13;
    M2C_UNK **temp_r4_15;
    M2C_UNK **temp_r4_6;
    M2C_UNK **var_r7;
    M2C_UNK *temp_r3_11;
    M2C_UNK *temp_r3_3;
    M2C_UNK *temp_r3_5;
    M2C_UNK *temp_r3_9;
    M2C_UNK *temp_r4_11;
    M2C_UNK *temp_r4_14;
    M2C_UNK *temp_r4_16;
    M2C_UNK *temp_r4_7;
    M2C_UNK *var_r3;
    M2C_UNK *var_r3_3;
    M2C_UNK *var_r4;
    M2C_UNK *var_r4_2;
    M2C_UNK *var_r6_5;
    M2C_UNK *var_r8_3;
    f32 temp_f1;
    s32 *temp_r4_12;
    s32 *temp_r4_2;
    s32 *temp_r4_3;
    s32 *temp_r4_4;
    s32 *temp_r4_5;
    s32 *temp_r4_8;
    s32 *temp_r4_9;
    s32 *temp_r5_3;
    s32 *temp_r5_4;
    s32 *temp_r6_4;
    s32 *temp_r7_4;
    s32 *temp_r7_5;
    u32 temp_r3_8;
    s32 temp_cr0_gt;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r5_2;
    s32 temp_r5_5;
    s32 temp_r6;
    s32 temp_r7_3;
    s32 var_ctr_2;
    s32 var_r3_2;
    s32 var_r5;
    s32 var_r6;
    s32 var_r6_3;
    s32 var_r6_4;
    s32 var_r6_6;
    s32 var_r7_3;
    s32 var_r8;
    u32 temp_r0_3;
    u32 temp_r0_4;
    u32 temp_r26;
    u32 temp_r3_10;
    u32 temp_r3_7;
    s32 temp_cr0_eq;
    u32 temp_r4;
    u32 temp_r5;
    u32 temp_r6_2;
    u32 temp_r6_3;
    u32 temp_r7;
    u32 temp_r7_2;
    u32 temp_r7_6;
    u32 temp_r8;
    u32 var_ctr;
    u32 var_ctr_3;
    u32 var_ctr_4;
    u32 var_ctr_5;
    u32 var_ctr_6;
    u32 var_ctr_7;
    u32 var_r0;
    u32 var_r27_2;
    u32 var_r30;
    void **temp_r3_4;
    void **temp_r3_6;
    u8 *var_r27;
    u8 *var_r28;
    u8 *var_r28_2;
    u8 *var_r31;
    u8 *var_r5_2;
    u8 *var_r6_2;
    u8 *var_r7_2;
    u8 *var_r8_2;

    var_r30 = arg2;
    var_r31 = (unsigned char *) (arg3);
    if (var_r30 != 0) {
        var_r8 = lbl_8_bss_30;
        var_r6 = 0;
        var_r7 = lbl_8_bss_24;
        var_ctr = lbl_8_bss_34;
        if ((u32) lbl_8_bss_34 > 0U) {
            do {
                var_r3 = *var_r7;
                var_r5 = 0;
loop_4:
                if (var_r3 != NULL) {
                    var_r3 = (int *) (*var_r3);
                    var_r5 += 1;
                    goto loop_4;
                }
                var_r7 += 4;
                temp_r3 = 1 << (var_r8 + 1);
                var_r8 += 1;
                var_r6 += (temp_r3 + 0x10) * var_r5;
                var_ctr -= 1;
            } while (var_ctr != 0U);
        }
        temp_r26 = var_r6 + lbl_8_bss_1C;
        if ((var_r30 > temp_r26) || ((u32) ((CObj *)(arg0))->f04 > (u32) (temp_r26 - var_r30))) {
            fn_801F7510((u32) (&__files + 0xA0), (u32) &lbl_8_rodata_B50, (M2C_UNK)((M2C_UNK)(farg0)) , (M2C_UNK)((M2C_UNK)(farg1)) , (M2C_UNK)((M2C_UNK)(farg2)) , (M2C_UNK)((M2C_UNK)(farg3)) , (M2C_UNK)((M2C_UNK)(farg4)) , (M2C_UNK)((M2C_UNK)(farg5)) , (M2C_UNK)((M2C_UNK)(farg6)) , (M2C_UNK)((M2C_UNK)(farg7)) );
            abort();
        }
        temp_r5 = ((CObj *)(arg0))->f04;
        temp_r4 = temp_r5 + var_r30;
        if (temp_r4 <= (u32) ((CObj *)(arg0))->f00) {
            var_r27 = ((CObj *)(arg0))->f08 + (temp_r5 * 8);
            temp_r6 = (s32) (var_r27 - arg1) / 8;
            temp_cr0_gt = var_r30 > (u32) temp_r6;
            if (temp_cr0_gt != 0) {
                var_r5_2 = var_r27;
                var_ctr_2 = var_r30 - temp_r6;
                if (temp_cr0_gt != 0) {
                    do {
                        if (var_r5_2 != NULL) {
                            M2C_FIELD(var_r5_2, M2C_UNK **, 0) = (M2C_UNK *) M2C_FIELD(var_r31, M2C_UNK **, 0);
                            M2C_FIELD(var_r5_2, s32 **, 4) = (s32 *) M2C_FIELD(var_r31, s32 **, 4);
                            temp_r4_2 = M2C_FIELD(var_r5_2, s32 **, 4);
                            if (temp_r4_2 != NULL) {
                                *temp_r4_2 += 1;
                            }
                        }
                        var_r5_2 += 8;
                        var_r30 -= 1;
                        ((CObj *)(arg0))->f04 = (u32) (((CObj *)(arg0))->f04 + 1);
                        var_ctr_2 -= 1;
                    } while (var_ctr_2 != 0);
                }
                var_r6_2 = arg1;
                var_ctr_3 = (u32) ((var_r27 + 7) - arg1) >> 3U;
                if (arg1 < var_r27) {
                    do {
                        if (var_r5_2 != NULL) {
                            M2C_FIELD(var_r5_2, s32 *, 0) = (s32) M2C_FIELD(var_r6_2, s32 *, 0);
                            M2C_FIELD(var_r5_2, s32 **, 4) = (s32 *) M2C_FIELD(var_r6_2, s32 **, 4);
                            temp_r4_3 = M2C_FIELD(var_r5_2, s32 **, 4);
                            if (temp_r4_3 != NULL) {
                                *temp_r4_3 += 1;
                            }
                        }
                        var_r6_2 += 8;
                        var_r5_2 += 8;
                        ((CObj *)(arg0))->f04 = (u32) (((CObj *)(arg0))->f04 + 1);
                        var_ctr_3 -= 1;
                    } while (var_ctr_3 != 0);
                }
            } else {
                temp_r5_2 = var_r30 * 8;
                var_r7_2 = var_r27 - temp_r5_2;
                var_r8_2 = var_r27;
                var_ctr_4 = (u32) ((var_r27 + 7) - var_r7_2) >> 3U;
                if (var_r7_2 < var_r27) {
                    do {
                        if (var_r8_2 != NULL) {
                            M2C_FIELD(var_r8_2, s32 *, 0) = (s32) M2C_FIELD(var_r7_2, s32 *, 0);
                            M2C_FIELD(var_r8_2, s32 **, 4) = (s32 *) M2C_FIELD(var_r7_2, s32 **, 4);
                            temp_r4_4 = M2C_FIELD(var_r8_2, s32 **, 4);
                            if (temp_r4_4 != NULL) {
                                *temp_r4_4 += 1;
                            }
                        }
                        var_r7_2 += 8;
                        var_r8_2 += 8;
                        ((CObj *)(arg0))->f04 = (u32) (((CObj *)(arg0))->f04 + 1);
                        var_ctr_4 -= 1;
                    } while (var_ctr_4 != 0);
                }
                temp_r3_2 = (temp_r6 - var_r30) * 8;
                if (((u32) (var_r27 - temp_r3_2) <= var_r31) && (var_r31 < var_r27)) {
                    var_r31 += temp_r5_2;
                }
                var_r28 = arg1 + temp_r3_2;
loop_62:
                if (var_r28 > arg1) {
                    var_r28 -= 8;
                    var_r27 -= 8;
                    if (var_r27 != var_r28) {
                        temp_r4_5 = ((CObj *)(var_r27))->f04;
                        if (temp_r4_5 != NULL) {
                            temp_r0 = *temp_r4_5 - 1;
                            *temp_r4_5 = temp_r0;
                            if (temp_r0 == 0) {
                                temp_r5_3 = ((CObj *)(var_r27))->f04;
                                if (temp_r5_3 != NULL) {
                                    temp_r3_3 = temp_r5_3 - 0x10;
                                    if ((s32) temp_r3_3 & 0xF) {
                                        fn_801F75F0((u32) &lbl_8_rodata_304, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                                    } else if ((s32) ((CObj *)(temp_r3_3))->f0C != 0) {
                                        fn_801F75F0((u32) &lbl_8_rodata_330, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                                    } else if ((temp_r5_3 < (u32) lbl_8_bss_10) || (temp_r5_3 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                                        fn_801F75F0((u32) &lbl_8_rodata_364, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                                    } else {
                                        temp_r4_6 = ((CObj *)(temp_r3_3))->f04;
                                        if (temp_r4_6 != NULL) {
                                            *temp_r4_6 = ((CObj *)(temp_r3_3))->f00;
                                        }
                                        temp_r4_7 = ((CObj *)(temp_r3_3))->f00;
                                        if (temp_r4_7 != NULL) {
                                            M2C_FIELD(temp_r4_7, M2C_UNK ***, 4) = (M2C_UNK **) ((CObj *)(temp_r3_3))->f04;
                                        }
                                        if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_3) {
                                            lbl_8_bss_2C = ((CObj *)(temp_r3_3))->f00;
                                        }
                                        temp_r7 = ((CObj *)(temp_r3_3))->f08;
                                        var_r6_3 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
                                        if (temp_r7 >= (u32) lbl_8_bss_34) {
                                            var_r6_3 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
                                        }
                                        if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_3 + var_r6_3)) {
                                            lbl_8_bss_18 = temp_r3_3;
                                            lbl_8_bss_1C += var_r6_3;
                                        } else if (temp_r7 >= (u32) lbl_8_bss_34) {
                                            if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                                                M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_3;
                                            }
                                            ((CObj *)(temp_r3_3))->f04 = (void *) 0;
                                            ((CObj *)(temp_r3_3))->f00 = lbl_8_bss_28;
                                            lbl_8_bss_28 = temp_r3_3;
                                        } else {
                                            ((CObj *)(temp_r3_3))->f00 = (M2C_UNK *) lbl_8_bss_24[temp_r7];
                                            lbl_8_bss_24[((CObj *)(temp_r3_3))->f08] = (M2C_UNK *) temp_r3_3;
                                        }
                                    }
                                }
                                temp_r3_4 = ((CObj *)(var_r27))->f00;
                                if (temp_r3_4 != NULL) {
                                    ((CUnit *)(temp_r3_4))->v0(1);
                                }
                            }
                            ((CObj *)(var_r27))->f04 = (void *) 0;
                            ((CObj *)(var_r27))->f00 = (void *) 0;
                        }
                        ((CObj *)(var_r27))->f00 = (void **) M2C_FIELD(var_r28, void ***, 0);
                        ((CObj *)(var_r27))->f04 = (s32 *) M2C_FIELD(var_r28, s32 **, 4);
                        temp_r4_8 = ((CObj *)(var_r27))->f04;
                        if (temp_r4_8 != NULL) {
                            *temp_r4_8 += 1;
                        }
                    }
                    goto loop_62;
                }
            }
            var_r28_2 = arg1;
loop_96:
            if (var_r30 != 0) {
                if (var_r28_2 != var_r31) {
                    temp_r4_9 = ((CObj *)(var_r28_2))->f04;
                    if (temp_r4_9 != NULL) {
                        temp_r0_2 = *temp_r4_9 - 1;
                        *temp_r4_9 = temp_r0_2;
                        if (temp_r0_2 == 0) {
                            temp_r5_4 = ((CObj *)(var_r28_2))->f04;
                            if (temp_r5_4 != NULL) {
                                temp_r3_5 = temp_r5_4 - 0x10;
                                if ((s32) temp_r3_5 & 0xF) {
                                    fn_801F75F0((u32) &lbl_8_rodata_304, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                                } else if ((s32) ((CObj *)(temp_r3_5))->f0C != 0) {
                                    fn_801F75F0((u32) &lbl_8_rodata_330, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                                } else if ((temp_r5_4 < (u32) lbl_8_bss_10) || (temp_r5_4 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                                    fn_801F75F0((u32) &lbl_8_rodata_364, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                                } else {
                                    temp_r4_10 = ((CObj *)(temp_r3_5))->f04;
                                    if (temp_r4_10 != NULL) {
                                        *temp_r4_10 = ((CObj *)(temp_r3_5))->f00;
                                    }
                                    temp_r4_11 = ((CObj *)(temp_r3_5))->f00;
                                    if (temp_r4_11 != NULL) {
                                        M2C_FIELD(temp_r4_11, M2C_UNK ***, 4) = (M2C_UNK **) ((CObj *)(temp_r3_5))->f04;
                                    }
                                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_5) {
                                        lbl_8_bss_2C = ((CObj *)(temp_r3_5))->f00;
                                    }
                                    temp_r7_2 = ((CObj *)(temp_r3_5))->f08;
                                    var_r6_4 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
                                    if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                                        var_r6_4 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
                                    }
                                    if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_5 + var_r6_4)) {
                                        lbl_8_bss_18 = temp_r3_5;
                                        lbl_8_bss_1C += var_r6_4;
                                    } else if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                                        if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                                            M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_5;
                                        }
                                        ((CObj *)(temp_r3_5))->f04 = (void *) 0;
                                        ((CObj *)(temp_r3_5))->f00 = lbl_8_bss_28;
                                        lbl_8_bss_28 = temp_r3_5;
                                    } else {
                                        ((CObj *)(temp_r3_5))->f00 = (M2C_UNK *) lbl_8_bss_24[temp_r7_2];
                                        lbl_8_bss_24[((CObj *)(temp_r3_5))->f08] = (M2C_UNK *) temp_r3_5;
                                    }
                                }
                            }
                            temp_r3_6 = ((CObj *)(var_r28_2))->f00;
                            if (temp_r3_6 != NULL) {
                                ((CUnit *)(temp_r3_6))->v0(1);
                            }
                        }
                        ((CObj *)(var_r28_2))->f04 = (void *) 0;
                        ((CObj *)(var_r28_2))->f00 = (void *) 0;
                    }
                    ((CObj *)(var_r28_2))->f00 = (void **) M2C_FIELD(var_r31, void ***, 0);
                    ((CObj *)(var_r28_2))->f04 = (s32 *) M2C_FIELD(var_r31, s32 **, 4);
                    temp_r4_12 = ((CObj *)(var_r28_2))->f04;
                    if (temp_r4_12 != NULL) {
                        *temp_r4_12 += 1;
                    }
                }
                var_r28_2 += 8;
                var_r30 -= 1;
                goto loop_96;
            }
            return;
        }
        var_r0 = 1;
        sp8 = 0;
        spC = 0;
        sp10 = (M2C_UNK *) 0;
        temp_r3_7 = ((CObj *)(arg0))->f00;
        if (temp_r3_7 != 0) {
            var_r0 = temp_r3_7;
        }
        var_r27_2 = var_r0;
loop_104:
        if (temp_r4 > var_r27_2) {
            if (var_r27_2 < (u32) (temp_r26 >> 1U)) {
                var_r27_2 *= 2;
            } else {
                var_r27_2 = temp_r26;
            }
            goto loop_104;
        }
        temp_r5_5 = var_r27_2 * 8;
        if (temp_r5_5 == 0) {
            fn_801F75F0((u32) &lbl_8_rodata_284, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            var_r6_5 = (M2C_UNK *) 0;
        } else {
            temp_r0_3 = (u32) (temp_r5_5 - 1) >> lbl_8_bss_30;
            if (temp_r0_3 == 0) {
                var_r3_2 = 0;
            } else {
                var_r3_2 = 0x1F - CLZ(temp_r0_3);
                if (var_r3_2 >= (s32) lbl_8_bss_34) {
                    var_r3_2 = -1;
                }
            }
            if ((var_r3_2 != -1) && (var_r4 = lbl_8_bss_24[var_r3_2], ((var_r4 == NULL) == 0))) {
                if ((var_r4 < (u32) lbl_8_bss_10) || (var_r4 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_2A0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    var_r6_5 = (M2C_UNK *) 0;
                } else {
                    lbl_8_bss_24[var_r3_2] = *var_r4;
                    goto block_137;
                }
            } else {
                var_r4 = (M2C_UNK *) lbl_8_bss_18;
                var_r7_3 = 1 << (lbl_8_bss_30 + (var_r3_2 + 1));
                if (var_r3_2 == -1) {
                    var_r7_3 = (temp_r5_5 + 0xF) & 0xFFFFFFF0;
                }
                temp_r0_4 = var_r7_3 + 0x10;
                if (temp_r0_4 > (u32) lbl_8_bss_1C) {
                    var_r8_3 = lbl_8_bss_28;
loop_132:
                    if (var_r8_3 != NULL) {
                        temp_r7_3 = ((CObj *)(var_r8_3))->f08;
                        temp_r6_2 = (((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10) - temp_r0_4;
                        if (temp_r6_2 == 0U) {
                            temp_r4_13 = ((CObj *)(var_r8_3))->f04;
                            if (temp_r4_13 != NULL) {
                                *temp_r4_13 = ((CObj *)(var_r8_3))->f00;
                            }
                            temp_r4_14 = ((CObj *)(var_r8_3))->f00;
                            if (temp_r4_14 != NULL) {
                                M2C_FIELD(temp_r4_14, M2C_UNK ***, 4) = (M2C_UNK **) ((CObj *)(var_r8_3))->f04;
                            }
                            if ((M2C_UNK *) lbl_8_bss_28 == var_r8_3) {
                                lbl_8_bss_28 = ((CObj *)(var_r8_3))->f00;
                            }
                            var_r4 = (M2C_UNK *) var_r8_3;
                        } else if (temp_r6_2 > 0x10U) {
                            var_r4 = var_r8_3 + temp_r6_2;
                            ((CObj *)(var_r8_3))->f08 = (s32) (temp_r7_3 - temp_r0_4);
                        } else {
                            var_r8_3 = ((CObj *)(var_r8_3))->f00;
                            goto loop_132;
                        }
                    }
                    if (var_r8_3 == NULL) {
                        fn_801F75F0((u32) &lbl_8_rodata_2D0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                        var_r6_5 = (M2C_UNK *) 0;
                    } else {
                        goto block_137;
                    }
                } else {
                    temp_r8 = lbl_8_bss_1C - temp_r0_4;
                    lbl_8_bss_1C = temp_r8;
                    lbl_8_bss_18 += temp_r0_4;
                    if (temp_r8 < (u32) lbl_8_bss_20) {
                        lbl_8_bss_20 = temp_r8;
                    }
block_137:
                    if (var_r3_2 == -1) {
                        M2C_FIELD(var_r4, s32 *, 8) = temp_r5_5;
                    } else {
                        M2C_FIELD(var_r4, s32 *, 8) = var_r3_2;
                    }
                    M2C_FIELD(var_r4, s32 *, 4) = 0;
                    if ((M2C_UNK *) lbl_8_bss_2C != NULL) {
                        M2C_FIELD(lbl_8_bss_2C, M2C_UNK **, 4) = var_r4;
                    }
                    var_r6_5 = var_r4 + 0x10;
                    M2C_FIELD(var_r4, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_2C;
                    lbl_8_bss_2C = (M2C_UNK *) var_r4;
                    M2C_FIELD(var_r4, s32 *, 0xC) = 0;
                }
            }
        }
        sp10 = var_r6_5;
        var_r3_3 = var_r6_5;
        sp8 = var_r27_2;
        var_r4_2 = ((CObj *)(arg0))->f08;
        temp_r6_3 = var_r4_2 + (((CObj *)(arg0))->f04 * 8);
        var_ctr_5 = (u32) ((arg1 + 7) - var_r4_2) >> 3U;
        if (var_r4_2 < arg1) {
            do {
                if (var_r3_3 != NULL) {
                    ((CObj *)(var_r3_3))->f00 = M2C_FIELD(var_r4_2, M2C_UNK **, 0);
                    ((CObj *)(var_r3_3))->f04 = (s32 *) M2C_FIELD(var_r4_2, s32 **, 4);
                    temp_r7_4 = ((CObj *)(var_r3_3))->f04;
                    if (temp_r7_4 != NULL) {
                        *temp_r7_4 += 1;
                    }
                }
                var_r4_2 += 8;
                var_r3_3 += 8;
                spC += 1;
                var_ctr_5 -= 1;
            } while (var_ctr_5 != 0);
        }
        var_ctr_6 = var_r30;
        if (var_r30 != 0) {
            do {
                if (var_r3_3 != NULL) {
                    ((CObj *)(var_r3_3))->f00 = M2C_FIELD(var_r31, M2C_UNK **, 0);
                    ((CObj *)(var_r3_3))->f04 = (s32 *) M2C_FIELD(var_r31, s32 **, 4);
                    temp_r7_5 = ((CObj *)(var_r3_3))->f04;
                    if (temp_r7_5 != NULL) {
                        *temp_r7_5 += 1;
                    }
                }
                var_r3_3 += 8;
                spC += 1;
                var_ctr_6 -= 1;
            } while (var_ctr_6 != 0);
        }
        var_ctr_7 = (u32) ((temp_r6_3 + 7) - var_r4_2) >> 3U;
        if (var_r4_2 < temp_r6_3) {
            do {
                if (var_r3_3 != NULL) {
                    ((CObj *)(var_r3_3))->f00 = M2C_FIELD(var_r4_2, M2C_UNK **, 0);
                    ((CObj *)(var_r3_3))->f04 = (s32 *) M2C_FIELD(var_r4_2, s32 **, 4);
                    temp_r6_4 = ((CObj *)(var_r3_3))->f04;
                    if (temp_r6_4 != NULL) {
                        *temp_r6_4 += 1;
                    }
                }
                var_r4_2 += 8;
                var_r3_3 += 8;
                spC += 1;
                var_ctr_7 -= 1;
            } while (var_ctr_7 != 0);
        }
        if (&sp8 != arg0) {
            temp_r3_8 = sp8;
            sp8 = ((CObj *)(arg0))->f00;
            ((CObj *)(arg0))->f00 = temp_r3_8;
            temp_r3_9 = sp10;
            sp10 = ((CObj *)(arg0))->f08;
            ((CObj *)(arg0))->f08 = temp_r3_9;
            temp_r3_10 = spC;
            spC = ((CObj *)(arg0))->f04;
            ((CObj *)(arg0))->f04 = temp_r3_10;
        }
        temp_f1 = fn_8_49C7C(&sp8);
        temp_cr0_eq = sp10 == NULL;
        if ((temp_cr0_eq == 0) && (temp_cr0_eq == 0)) {
            temp_r3_11 = sp10 - 0x10;
            if ((s32) temp_r3_11 & 0xF) {
                fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                return;
            }
            if ((s32) ((CObj *)(temp_r3_11))->f0C != 0) {
                fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                return;
            }
            if ((sp10 < (u32) lbl_8_bss_10) || (sp10 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                return;
            }
            temp_r4_15 = ((CObj *)(temp_r3_11))->f04;
            if (temp_r4_15 != NULL) {
                *temp_r4_15 = ((CObj *)(temp_r3_11))->f00;
            }
            temp_r4_16 = ((CObj *)(temp_r3_11))->f00;
            if (temp_r4_16 != NULL) {
                M2C_FIELD(temp_r4_16, M2C_UNK ***, 4) = (M2C_UNK **) ((CObj *)(temp_r3_11))->f04;
            }
            if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_11) {
                lbl_8_bss_2C = (M2C_UNK *) ((CObj *)(temp_r3_11))->f00;
            }
            temp_r7_6 = ((CObj *)(temp_r3_11))->f08;
            var_r6_6 = (1 << (temp_r7_6 + (lbl_8_bss_30 + 1))) + 0x10;
            if (temp_r7_6 >= (u32) lbl_8_bss_34) {
                var_r6_6 = ((temp_r7_6 + 0xF) & 0xFFFFFFF0) + 0x10;
            }
            if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_11 + var_r6_6)) {
                lbl_8_bss_18 = (M2C_UNK *) temp_r3_11;
                lbl_8_bss_1C += var_r6_6;
                return;
            }
            if (temp_r7_6 >= (u32) lbl_8_bss_34) {
                if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = (M2C_UNK *) temp_r3_11;
                }
                ((CObj *)(temp_r3_11))->f04 = (void *) 0;
                ((CObj *)(temp_r3_11))->f00 = (M2C_UNK *) lbl_8_bss_28;
                lbl_8_bss_28 = (M2C_UNK *) temp_r3_11;
                return;
            }
            ((CObj *)(temp_r3_11))->f00 = lbl_8_bss_24[temp_r7_6];
            lbl_8_bss_24[((CObj *)(temp_r3_11))->f08] = temp_r3_11;
        }
    }
}
