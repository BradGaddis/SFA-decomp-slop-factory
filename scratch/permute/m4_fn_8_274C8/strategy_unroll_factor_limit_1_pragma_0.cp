#pragma ppc_unroll_factor_limit 1
#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_801F75F0(M2C_UNK, M2C_UNK, void *, void *, void *, void *, void *, void *, void *);

class CUnit {
public:
    virtual f32 v0(M2C_UNK);
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual s32 v8(void **);
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual M2C_UNK v19(s32 *, void **, void *);
    virtual void v20();
    virtual void v21();
    virtual s32 v22(void **, s32, s32, s32);
};

f32 fn_8_27C08(void *, s32, s32 *, s32);            /* extern */
M2C_UNK fn_8_39790(M2C_UNK *, void *, void **);     /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern M2C_UNK *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern u8 lbl_8_bss_24[];
extern M2C_UNK *lbl_8_bss_28;
extern M2C_UNK *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

extern "C" void fn_8_274C8(u8 * __restrict arg0) {
    u8 *self = arg0;
    s32 sp54;
    s32 sp50;
    s32 sp4C;
    s32 sp48;
    s32 sp38;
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
    void *spC;
    M2C_UNK sp8;
    M2C_UNK **temp_r4_4;
    M2C_UNK **temp_r4_6;
    M2C_UNK **temp_r4_8;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r0_2;
    M2C_UNK *temp_r0_3;
    M2C_UNK *temp_r3_4;
    M2C_UNK *temp_r3_5;
    M2C_UNK *temp_r3_6;
    M2C_UNK *temp_r4;
    M2C_UNK *temp_r4_2;
    M2C_UNK *temp_r4_3;
    M2C_UNK *temp_r4_5;
    M2C_UNK *temp_r4_7;
    M2C_UNK *temp_r4_9;
    f32 var_f1;
    s32 temp_r30;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r6_3;
    u32 temp_r7;
    u32 temp_r7_2;
    u32 temp_r7_3;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;

    u32 sp3C;
    u32 sp40;
    u32 sp44;
    temp_r3 = M2C_FIELD(self, void **, 0x138);
    temp_r4 = M2C_FIELD(temp_r3, M2C_UNK **, 0xC);
    sp34 = temp_r4;
    sp30 = M2C_FIELD(temp_r3, void ***, 8);
    if (temp_r4 != NULL) {
        temp_r4[0] += 1;
    }
    sp1C = M2C_FIELD(self, void **, 0x138);
    fn_8_39790(&sp18, self + 0x134, &sp1C);
    temp_r3_2 = M2C_FIELD(self, void **, 0x138);
    temp_r4_2 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0xC);
    sp2C = temp_r4_2;
    sp28 = M2C_FIELD(temp_r3_2, void ***, 8);
    if (temp_r4_2 != NULL) {
        *temp_r4_2 += 1;
    }
    sp14 = M2C_FIELD(self, void **, 0x138);
    fn_8_39790(&sp10, self + 0x134, &sp14);
    temp_r3_3 = M2C_FIELD(self, void **, 0x138);
    temp_r4_3 = M2C_FIELD(temp_r3_3, M2C_UNK **, 0xC);
    sp24 = temp_r4_3;
    sp20 = M2C_FIELD(temp_r3_3, void ***, 8);
    if (temp_r4_3 != NULL) {
        *temp_r4_3 += 1;
    }
    spC = M2C_FIELD(self, void **, 0x138);
    fn_8_39790(&sp8, self + 0x134, &spC);
    ((CUnit *)(sp28))->v19(&sp38, sp28, self);
    sp48 = sp38;
    sp4C = sp3C;
    sp50 = sp40;
    sp54 = sp44;
    temp_r30 = (int) ((int *) (((CUnit *)(sp30))->v22(sp30, sp40, sp3C, sp38)));
    var_f1 = (int) (fn_8_27C08(self, ((CUnit *)(sp20))->v8(sp20), &sp48, temp_r30));
    if (sp24 != NULL) {
        temp_r0 = (int *) (*sp24 - 1);
        *sp24 = (int) (temp_r0);
        if (temp_r0 == NULL) {
            if (sp24 != NULL) {
                temp_r3_4 = sp24 - 0x10;
                if ((s32) temp_r3_4 & ~0xFFFFFFF0) {
                    var_f1 = (unsigned int) (M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))));
                } else if ((s32) M2C_FIELD(temp_r3_4, s32 *, 0xC) != 0) {
                    var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                } else if (((unsigned int) sp24 < (u32) lbl_8_bss_10) || ((unsigned int) sp24 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                } else {
                    temp_r4_4 = M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
                    if (temp_r4_4 != NULL) {
                        *temp_r4_4 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
                    }
                    temp_r4_5 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
                    if (temp_r4_5 != NULL) {
                        M2C_FIELD(temp_r4_5, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
                    }
                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_4) {
                        lbl_8_bss_2C = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
                    }
                    temp_r7 = M2C_FIELD(temp_r3_4, u32 *, 8);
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
                        M2C_FIELD(temp_r3_4, M2C_UNK ***, 4) = (int **) (NULL);
                        M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_4;
                    } else {
                        M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = (int *) (M2C_FIELD(lbl_8_bss_24 + (temp_r7 * 4), M2C_UNK *, 0));
                        *((u8 *) (lbl_8_bss_24) + (M2C_FIELD(temp_r3_4, u32 *, 8) * 4)) = (unsigned char) (temp_r3_4);
                    }
                }
            }
            if (sp20 != NULL) {
                var_f1 = ((CUnit *)(sp20))->v0(1);
            }
        }
        sp24 = (int *) (NULL);
        sp20 = (void **) ((int *) (NULL));
    }
    if (sp2C != NULL) {
        temp_r0_2 = (int *) (*sp2C - 1);
        *sp2C = (int) (temp_r0_2);
        if (temp_r0_2 == NULL) {
            if (sp2C != NULL) {
                temp_r3_5 = sp2C - 0x10;
                if ((s32) temp_r3_5 & 0xF) {
                    var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                } else if ((s32) M2C_FIELD(temp_r3_5, s32 *, 0xC) != 0) {
                    var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                } else if (((unsigned int) sp2C < (u32) lbl_8_bss_10) || ((unsigned int) sp2C >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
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
                        M2C_FIELD(temp_r3_5, M2C_UNK ***, 4) = (int **) (NULL);
                        M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_5;
                    } else {
                        M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = (int *) (*(lbl_8_bss_24 + (temp_r7_2 * 4)));
                        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_5, u32 *, 8) * 4)) = (unsigned char) (temp_r3_5);
                    }
                }
            }
            if (sp28 != NULL) {
                var_f1 = ((CUnit *)(sp28))->v0(1);
            }
        }
        sp2C = (int *) (NULL);
        sp28 = (void **) (NULL);
    }
    if (sp34 != NULL) {
        temp_r0_3 = (int *) (*sp34 - 1);
        *sp34 = (int) (temp_r0_3);
        if (temp_r0_3 == NULL) {
            if (sp34 != NULL) {
                temp_r3_6 = sp34 - 0x10;
                if ((s32) temp_r3_6 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((s32) M2C_FIELD(temp_r3_6, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if (((unsigned int) sp34 < (u32) lbl_8_bss_10) || ((unsigned int) sp34 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else {
                    temp_r4_8 = M2C_FIELD(temp_r3_6, M2C_UNK ***, 4);
                    if (temp_r4_8 != NULL) {
                        *temp_r4_8 = M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
                    }
                    temp_r4_9 = M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
                    if (temp_r4_9 != NULL) {
                        M2C_FIELD(temp_r4_9, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_6, M2C_UNK ***, 4);
                    }
                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_6) {
                        lbl_8_bss_2C = M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
                    }
                    temp_r7_3 = M2C_FIELD(temp_r3_6, u32 *, 8);
                    var_r6_3 = (1 << (temp_r7_3 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                        var_r6_3 = ((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_6 + var_r6_3)) {
                        lbl_8_bss_18 = temp_r3_6;
                        lbl_8_bss_1C += var_r6_3;
                    } else if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                        if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_6;
                        }
                        M2C_FIELD(temp_r3_6, M2C_UNK ***, 4) = (int **) (NULL);
                        M2C_FIELD(temp_r3_6, M2C_UNK **, 0) = lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_6;
                    } else {
                        M2C_FIELD(temp_r3_6, M2C_UNK **, 0) = (int *) (*(lbl_8_bss_24 + (temp_r7_3 * 4)));
                        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_6, u32 *, 8) * 4)) = (unsigned char) (temp_r3_6);
                    }
                }
            }
            if (sp30 != NULL) {
                ((CUnit *)(sp30))->v0(1);
            }
        }
        sp34 = (int *) (NULL);
        sp30 = (void **) (NULL);
    }
}
