#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_801EF850(void *, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801F75F0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

class CUnit {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual M2C_UNK v11(u32);
};
typedef struct {
    void * f00;
    void * f04;
    u32 f08;
    u32 f0C;
} CObj;

f32 fn_8_2DA58(void **, void *, void ***);          /* extern */
void *fn_8_3A884(void **, void *);                  /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern "C" M2C_UNK *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern u8 lbl_8_bss_24[];
extern "C" lbl_8_bss_28 * M2C_UNK;
extern "C" M2C_UNK *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1030;
__declspec(section ".data") extern M2C_UNK lbl_8_data_FF0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

extern "C" s32 fn_8_2F4A8(void **arg0, void *arg1, void *arg2) {
    M2C_UNK *spC;
    void **sp8;
    M2C_UNK **temp_r4;
    M2C_UNK **temp_r4_4;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r0_2;
    M2C_UNK *temp_r3;
    M2C_UNK *temp_r3_3;
    M2C_UNK *temp_r4_2;
    M2C_UNK *temp_r4_3;
    M2C_UNK *temp_r4_5;
    M2C_UNK *temp_r4_6;
    M2C_UNK *temp_r5;
    M2C_UNK *temp_r5_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_ret;
    s32 temp_r0_3;
    s32 temp_r4_7;
    s32 var_r6;
    s32 var_r6_2;
    u32 temp_r7;
    u32 temp_r7_2;
    u32 var_r4;
    u8 var_r0;
    void **temp_r3_4;
    void **temp_r3_5;
    void **temp_r3_7;
    void *temp_r28;
    u8 *temp_r3_2;
    void *temp_r3_6;
    void *temp_ret_2;

    temp_r5 = M2C_FIELD(arg2, M2C_UNK **, 4);
    spC = temp_r5;
    sp8 = M2C_FIELD(arg2, void ***, 0);
    if (temp_r5 != NULL) {
        *temp_r5 += 1;
    }
    temp_ret = fn_8_2DA58(arg0, arg1, &sp8);
    temp_f1 = temp_ret;
    if (spC != NULL) {
        temp_r0 = (int *) (*spC - 1);
        *spC = (int) (temp_r0);
        if (temp_r0 == NULL) {
            if (spC != NULL) {
                temp_r3 = spC - 0x10;
                if ((s32) temp_r3 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((s32) ((CObj *)(temp_r3))->f0C != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if (((unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) spC < (u32) (unsigned int) lbl_8_bss_10) || (spC >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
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
                        ((CObj *)(temp_r3))->f00 = (int *) (M2C_FIELD(lbl_8_bss_24 + (4 * temp_r7), M2C_UNK *, 0));
                        *((u8 *) (lbl_8_bss_24) + (((CObj *)(temp_r3))->f08 * 4)) = (unsigned char) (temp_r3);
                    }
                }
            }
            if (sp8 != NULL) {
                M2C_FIELD(*sp8, M2C_UNK (**)(M2C_UNK), 8)(1);
            }
        }
        spC = (M2C_UNK *) 0;
        sp8 = (void **) 0;
    }
    if (M2C_BITWISE(u8, temp_ret) != 0) {
        return 1;
    }
    temp_ret_2 = fn_8_3A884(arg0 + 8, arg1);
    temp_f1_2 = (float)(u32) (M2C_BITWISE(f32, temp_ret_2));
    temp_r3_2 = temp_ret_2;
    temp_r28 = temp_r3_2 + 0x10;
    if (temp_r28 != arg2) {
        temp_r4_3 = M2C_FIELD(temp_r28, M2C_UNK **, 4);
        if (temp_r4_3 != NULL) {
            temp_r0_2 = (int *) (*temp_r4_3 - 1);
            *temp_r4_3 = (int) (temp_r0_2);
            if (temp_r0_2 == NULL) {
                temp_r5_2 = M2C_FIELD(temp_r28, M2C_UNK **, 4);
                if (temp_r5_2 != NULL) {
                    temp_r3_3 = temp_r5_2 - 0x10;
                    if ((s32) temp_r3_3 & 0xF) {
                        fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0xC) != 0) {
                        fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else if ((unsigned int) ((unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) temp_r5_2 < (u32) (unsigned int) lbl_8_bss_10) || (temp_r5_2 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else {
                        temp_r4_4 = M2C_FIELD(temp_r3_3, M2C_UNK ***, 4);
                        if (temp_r4_4 != NULL) {
                            *temp_r4_4 = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
                        }
                        temp_r4_5 = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
                        if (temp_r4_5 != NULL) {
                            M2C_FIELD(temp_r4_5, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_3, M2C_UNK ***, 4);
                        }
                        if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_3) {
                            lbl_8_bss_2C = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
                        }
                        temp_r7_2 = M2C_FIELD(temp_r3_3, u32 *, 8);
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
                            M2C_FIELD(temp_r3_3, M2C_UNK ***, 4) = NULL;
                            M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = lbl_8_bss_28;
                            lbl_8_bss_28 = temp_r3_3;
                        } else {
                            M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = (int *) (*((u8 *) (lbl_8_bss_24) + (temp_r7_2 * 4)));
                            *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_3, u32 *, 8) * 4)) = (unsigned char) (temp_r3_3);
                        }
                    }
                }
                temp_r3_4 = M2C_FIELD(temp_r3_2, void ***, 0x10);
                if (temp_r3_4 != NULL) {
                    M2C_FIELD(*temp_r3_4, M2C_UNK (**)(M2C_UNK), 8)(1);
                }
            }
            M2C_FIELD(temp_r28, M2C_UNK **, 4) = NULL;
            M2C_FIELD(temp_r3_2, void ***, 0x10) = NULL;
        }
        M2C_FIELD(temp_r3_2, void ***, 0x10) = (void **) M2C_FIELD(arg2, void ***, 0);
        M2C_FIELD(temp_r28, M2C_UNK **, 4) = (M2C_UNK *) M2C_FIELD(arg2, M2C_UNK **, 4);
        temp_r4_6 = M2C_FIELD(temp_r28, M2C_UNK **, 4);
        if (temp_r4_6 != NULL) {
            *temp_r4_6 += 1;
        }
    }
    temp_r3_5 = M2C_FIELD(arg2, void ***, 0);
    temp_r3_6 = M2C_FIELD(*temp_r3_5, void *(**)(void **), 0x2C)(temp_r3_5);
    if (temp_r3_6 != NULL) {
        temp_r4_7 = M2C_FIELD(temp_r3_6, s32 *, 0x98);
        if ((temp_r4_7 != -1) && (temp_r0_3 = M2C_FIELD(arg1, s32 *, 4), ((temp_r0_3 == -1) == 0))) {
            var_r0 = temp_r4_7 == temp_r0_3;
        } else if ((temp_r4_7 != -1) && ((s32) M2C_FIELD(arg1, s32 *, 4) == -1)) {
            var_r0 = 0;
        } else if ((temp_r4_7 == -1) && ((s32) M2C_FIELD(arg1, s32 *, 4) != -1)) {
            var_r0 = 0;
        } else {
            var_r0 = M2C_FIELD(temp_r3_6, s32 *, 0xA0) == M2C_FIELD(arg1, s32 *, 0xC);
        }
        if (var_r0 != 0) {
            var_r4 = fn_801EF850((u32) M2C_FIELD(arg2, void ***, 0), 0U, (u32) &lbl_8_data_1030, (u32) &lbl_8_data_FF0, 0U);
            if (var_r4 == 0) {
                temp_r3_7 = M2C_FIELD(arg2, void ***, 0);
                var_r4 = M2C_FIELD(*temp_r3_7, u32 (**)(void **), 0x30)(temp_r3_7);
            }
            ((CUnit *)(arg0))->v11(var_r4);
        }
    }
    return 1;
}
