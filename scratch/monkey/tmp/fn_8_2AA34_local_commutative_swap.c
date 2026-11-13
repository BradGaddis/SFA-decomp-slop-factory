#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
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
    virtual f32 v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual M2C_UNK v20(M2C_UNK);
};
typedef struct {
    u8 pad_00[0xFC];
    void * fFC;
    void * f100;
    u8 pad_104[0x8];
    void * f10C;
    u32 f110;
    u8 pad_114[0x28];
    u32 f13C;
    u32 f140;
    u8 pad_144[0x4];
    void * f148;
} CObj;

void *fn_8_4AB4(M2C_UNK);                           /* extern */
f32 fn_8_7634(void ***, void *);                    /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern "C" M2C_UNK *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern u8 lbl_8_bss_24[];
extern "C" M2C_UNK *lbl_8_bss_28;
extern "C" M2C_UNK *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_data_11E4;
__declspec(section ".data") extern M2C_UNK lbl_8_data_128C;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1334;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

extern "C" void fn_8_2AA34(u8 *arg0) {
    M2C_UNK *sp10;
    void **spC;
    M2C_UNK **temp_r4_2;
    M2C_UNK **temp_r4_6;
    M2C_UNK **temp_r4_9;
    M2C_UNK *temp_r0_2;
    M2C_UNK *temp_r0_3;
    M2C_UNK *temp_r3_2;
    M2C_UNK *temp_r3_5;
    M2C_UNK *temp_r3_7;
    M2C_UNK *temp_r4_10;
    M2C_UNK *temp_r4_3;
    M2C_UNK *temp_r4_5;
    M2C_UNK *temp_r4_7;
    M2C_UNK *temp_r4_8;
    M2C_UNK *temp_r5_2;
    f32 temp_f1;
    f32 var_f1;
    s32 *temp_r4;
    s32 *temp_r4_4;
    s32 *temp_r5;
    s32 temp_r0;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r6_3;
    u32 temp_r7;
    u32 temp_r7_2;
    u32 temp_r7_3;
    void **temp_r3_3;
    void **temp_r3_6;
    void *temp_r30;
    u8 *temp_r3;
    u8 *temp_r3_4;

    u32 sp8;
    temp_f1 = ((CUnit *)(arg0))->v9();
    temp_r3 = (unsigned char *) (((CObj *)(arg0))->f148);
    temp_r30 = temp_r3 + 8;
    if ((void *) (arg0 + 0x10C) != temp_r30) {
        temp_r4 = (int *) (((CObj *)(arg0))->f110);
        if (temp_r4 != NULL) {
            temp_r0 = *temp_r4 - 1;
            *temp_r4 = temp_r0;
            if (temp_r0 == 0) {
                temp_r5 = (int *) (((CObj *)(arg0))->f110);
                if (temp_r5 != NULL) {
                    temp_r3_2 = temp_r5 - 0x10;
                    if ((s32) temp_r3_2 & 0xF) {
                        fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xC) != 0) {
                        fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else if (((unsigned int) temp_r5 < (u32) lbl_8_bss_10) || ((unsigned int) temp_r5 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else {
                        temp_r4_2 = M2C_FIELD(temp_r3_2, M2C_UNK ***, 4);
                        if (temp_r4_2 != NULL) {
                            *temp_r4_2 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
                        }
                        temp_r4_3 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
                        if (temp_r4_3 != NULL) {
                            M2C_FIELD(temp_r4_3, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_2, M2C_UNK ***, 4);
                        }
                        if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_2) {
                            lbl_8_bss_2C = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
                        }
                        temp_r7 = M2C_FIELD(temp_r3_2, u32 *, 8);
                        var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
                        if (temp_r7 >= (u32) lbl_8_bss_34) {
                            var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
                        }
                        if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_2 + var_r6)) {
                            lbl_8_bss_18 = temp_r3_2;
                            lbl_8_bss_1C += var_r6;
                        } else if (temp_r7 >= (u32) lbl_8_bss_34) {
                            if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                                M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_2;
                            }
                            M2C_FIELD(temp_r3_2, M2C_UNK ***, 4) = (int **) (NULL);
                            M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = lbl_8_bss_28;
                            lbl_8_bss_28 = temp_r3_2;
                        } else {
                            M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = (int *) (M2C_FIELD(lbl_8_bss_24 + (4 * temp_r7), M2C_UNK *, 0));
                            *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_2, u32 *, 8) * 4)) = (unsigned char) (temp_r3_2);
                        }
                    }
                }
                temp_r3_3 = (void **) (((CObj *)(arg0))->f10C);
                if (temp_r3_3 != NULL) {
                    M2C_FIELD(*temp_r3_3, M2C_UNK (**)(M2C_UNK), 8)(1);
                }
            }
            ((CObj *)(arg0))->f110 = (unsigned int) (NULL);
            ((CObj *)(arg0))->f10C = (void *) 0;
        }
        ((CObj *)(arg0))->f10C = (void **) M2C_FIELD(temp_r3, void ***, 8);
        ((CObj *)(arg0))->f110 = (unsigned int) ((s32 *) M2C_FIELD(temp_r30, s32 **, 4));
        temp_r4_4 = (int *) (((CObj *)(arg0))->f110);
        if (temp_r4_4 != NULL) {
            *temp_r4_4 += 1;
        }
    }
    ((CUnit *)(arg0))->v20(-1);
    ((CObj *)(arg0))->f140 = (s32) ((CObj *)(arg0))->f13C;
    temp_r3_4 = (unsigned char *) (fn_8_4AB4(0x18));
    if (temp_r3_4 != NULL) {
        M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = &lbl_8_data_1334;
        M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = &lbl_8_data_128C;
        M2C_FIELD(temp_r3_4, s32 *, 4) = 0;
        M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = &lbl_8_data_11E4;
        M2C_FIELD(temp_r3_4, s32 *, 8) = 0;
        M2C_FIELD(temp_r3_4, s32 *, 0xC) = 0;
        M2C_FIELD(temp_r3_4, u8 *, 0x10) = sp8;
        M2C_FIELD(temp_r3_4, void **, 0x14) = (void *) (temp_r3_4 + 0xC);
    }
    var_f1 = fn_8_7634((void ***)(&spC),(void *)(temp_r3_4));
    if ((void *) (arg0 + 0xFC) != &spC) {
        temp_r4_5 = (int *) (((CObj *)(arg0))->f100);
        if (temp_r4_5 != (int *) NULL) {
            temp_r0_2 = (int *) ((int) (*temp_r4_5 - 1));
            *temp_r4_5 = (int) (temp_r0_2);
            if (temp_r0_2 == NULL) {
                temp_r5_2 = (int *) (((CObj *)(arg0))->f100);
                if (temp_r5_2 != NULL) {
                    temp_r3_5 = temp_r5_2 - 0x10;
                    if ((s32) temp_r3_5 & 0xF) {
                        var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                    } else if ((s32) M2C_FIELD(temp_r3_5, s32 *, 0xC) != 0) {
                        var_f1 = (unsigned int) (M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))));
                    } else if ((unsigned int) ((unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) temp_r5_2 < (u32) (unsigned int) lbl_8_bss_10) || (temp_r5_2 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                    } else {
                        temp_r4_6 = M2C_FIELD(temp_r3_5, M2C_UNK ***, 4);
                        if (temp_r4_6 != NULL) {
                            *temp_r4_6 = M2C_FIELD(temp_r3_5, M2C_UNK **, 0);
                        }
                        temp_r4_7 = M2C_FIELD(temp_r3_5, M2C_UNK **, 0);
                        if (temp_r4_7 != NULL) {
                            M2C_FIELD(temp_r4_7, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_5, M2C_UNK ***, 4);
                        }
                        if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_5) {
                            lbl_8_bss_2C = M2C_FIELD(temp_r3_5, M2C_UNK **, 0);
                        }
                        temp_r7_2 = M2C_FIELD(temp_r3_5, u32 *, 8);
                        var_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
                        if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                            var_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
                        }
                        if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_5 + var_r6_2)) {
                            lbl_8_bss_18 = temp_r3_5;
                            lbl_8_bss_1C += var_r6_2;
                        } else if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                            if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                                M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_5;
                            }
                            M2C_FIELD(temp_r3_5, M2C_UNK ***, 4) = NULL;
                            M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = lbl_8_bss_28;
                            lbl_8_bss_28 = temp_r3_5;
                        } else {
                            M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = (int *) (*((u8 *) (lbl_8_bss_24) + (temp_r7_2 * 4)));
                            *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_5, u32 *, 8) * 4)) = (unsigned char) (temp_r3_5);
                        }
                    }
                }
                temp_r3_6 = ((CObj *)(arg0))->fFC;
                if (temp_r3_6 != NULL) {
                    var_f1 = M2C_FIELD(*temp_r3_6, f32 (**)(M2C_UNK), 8)(1);
                }
            }
            ((CObj *)(arg0))->f100 = (void *) 0;
            ((CObj *)(arg0))->fFC = (void *) 0;
        }
        ((CObj *)(arg0))->fFC = spC;
        ((CObj *)(arg0))->f100 = sp10;
        temp_r4_8 = ((CObj *)(arg0))->f100;
        if (temp_r4_8 != NULL) {
            *temp_r4_8 += 1;
        }
    }
    if (sp10 != (int *) NULL) {
        temp_r0_3 = (int *) (*sp10 - 1);
        *sp10 = (int) (temp_r0_3);
        if (temp_r0_3 == NULL) {
            if (sp10 != NULL) {
                temp_r3_7 = sp10 - 0x10;
                if ((s32) temp_r3_7 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((s32) M2C_FIELD(temp_r3_7, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if (((unsigned int) sp10 < (u32) lbl_8_bss_10) || ((unsigned int) sp10 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else {
                    temp_r4_9 = M2C_FIELD(temp_r3_7, M2C_UNK ***, 4);
                    if (temp_r4_9 != NULL) {
                        *temp_r4_9 = M2C_FIELD(temp_r3_7, M2C_UNK **, 0);
                    }
                    temp_r4_10 = M2C_FIELD(temp_r3_7, M2C_UNK **, 0);
                    if (temp_r4_10 != NULL) {
                        M2C_FIELD(temp_r4_10, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_7, M2C_UNK ***, 4);
                    }
                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_7) {
                        lbl_8_bss_2C = M2C_FIELD(temp_r3_7, M2C_UNK **, 0);
                    }
                    temp_r7_3 = M2C_FIELD(temp_r3_7, u32 *, 8);
                    var_r6_3 = (1 << (temp_r7_3 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                        var_r6_3 = ((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_7 + var_r6_3)) {
                        lbl_8_bss_18 = temp_r3_7;
                        lbl_8_bss_1C += var_r6_3;
                    } else if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                        if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_7;
                        }
                        M2C_FIELD(temp_r3_7, M2C_UNK ***, 4) = NULL;
                        M2C_FIELD(temp_r3_7, M2C_UNK **, 0) = lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_7;
                    } else {
                        M2C_FIELD(temp_r3_7, M2C_UNK **, 0) = (int *) (*(lbl_8_bss_24 + (temp_r7_3 * 4)));
                        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_7, u32 *, 8) * 4)) = (unsigned char) (temp_r3_7);
                    }
                }
            }
            if (spC != NULL) {
                M2C_FIELD(*spC, M2C_UNK (**)(M2C_UNK), 8)(1);
            }
        }
        sp10 = (M2C_UNK *) 0;
        spC = (void **) 0;
    }
}
