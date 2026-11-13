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
    virtual void v19();
    virtual f32 v20(u32 *);
};
typedef struct {
    void * f00;
    void * f04;
    u32 f08;
    s32 var_r31;
} CObj;

M2C_UNK fn_8_271E0(u32 *, void *);                  /* extern */
s32 fn_8_4A34C(u32 *, M2C_UNK, u32);                /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
__declspec(section ".data") extern u32 lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern u8 lbl_8_bss_24[];
extern "C" void *lbl_8_bss_28;
extern "C" void *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

extern "C" s32 fn_8_43A10(u8 *arg0, void **arg1) {
    u32 sp20;
    u32 sp14;
    u32 sp8;
    f32 var_f1;
    f32 var_f1_2;
    s32 temp_cr0_eq;
    s32 temp_cr0_eq_2;
    s32 temp_cr0_eq_3;
    s32 temp_ret;
    s32 temp_ret_2;
    u32 f0C;
    s32 var_r31_2;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r6_3;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r7;
    u32 temp_r7_2;
    u32 temp_r7_3;
    void **temp_r4;
    void **temp_r4_3;
    void **temp_r4_5;
    void *temp_r4_2;
    void *temp_r4_4;
    void *temp_r4_6;

    u32 sp28;
    u32 sp10;
    u32 sp1C;
    if ((u8) M2C_FIELD(arg0, u8 *, 8) != 0) {
        var_f1 = ((CUnit *)(arg1))->v20(&sp20);
        var_r31_2 = 0;
        if ((u32) M2C_FIELD(arg0, u32 *, 0x1C) == sp20) {
            temp_ret = (unsigned int *) ((unsigned int *) ((unsigned int *) ((unsigned int *) ((unsigned int *) ((unsigned int *) ((unsigned int *) ((unsigned int *) ((unsigned int *) ((unsigned int *) ((unsigned int *) ((unsigned int *) ((unsigned int *) ((unsigned int *) (fn_8_4A34C(arg0 + 0x1C, 0, sp28)))))))))))))));
            var_f1 = M2C_BITWISE(f32, temp_ret);
            if (temp_ret == 0) {
                var_r31_2 = 1;
            }
        }
        temp_cr0_eq = sp28 == 0U;
        if ((temp_cr0_eq == 0) && (temp_cr0_eq == 0)) {
            temp_r3 = sp28 - 0x10;
            if (temp_r3 & 0xF) {
                fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            } else if ((s32) ((CObj *)(temp_r3))->f0C != 0) {
                fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            } else if ((sp28 < (u32) lbl_8_bss_10) || (sp28 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            } else {
                temp_r4 = ((CObj *)(temp_r3))->f04;
                if (temp_r4 != NULL) {
                    *temp_r4 = ((CObj *)(temp_r3))->f00;
                }
                temp_r4_2 = ((CObj *)(temp_r3))->f00;
                if (temp_r4_2 != NULL) {
                    M2C_FIELD((u32) temp_r4_2, void ***, 4) = (void **) ((CObj *)(temp_r3))->f04;
                }
                if ((void *) (u32) lbl_8_bss_2C == temp_r3) {
                    lbl_8_bss_2C = ((CObj *)(temp_r3))->f00;
                }
                temp_r7 = ((CObj *)(temp_r3))->f08;
                var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
                if (temp_r7 >= (u32) lbl_8_bss_34) {
                    var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
                }
                if ((u32) lbl_8_bss_18 == (u32) (temp_r3 + var_r6)) {
                    lbl_8_bss_18 = temp_r3;
                    lbl_8_bss_1C += var_r6;
                } else if (temp_r7 >= (u32) lbl_8_bss_34) {
                    if ((void *) lbl_8_bss_28 != NULL) {
                        M2C_FIELD(lbl_8_bss_28, u32 *, 4) = temp_r3;
                    }
                    ((CObj *)(temp_r3))->f04 = (void *) 0;
                    ((CObj *)(temp_r3))->f00 = (void *) lbl_8_bss_28;
                    lbl_8_bss_28 = (void *) temp_r3;
                } else {
                    ((CObj *)(temp_r3))->f00 = (void *) M2C_FIELD(lbl_8_bss_24 + (temp_r7 * 4), M2C_UNK *, 0);
                    *(lbl_8_bss_24 + (((CObj *)(temp_r3))->f08 * 4)) = temp_r3;
                }
            }
        }
        return var_r31_2;
    }
    fn_8_271E0(&sp14, arg0 + 0xC);
    var_f1_2 = M2C_FIELD(*arg1, f32 (**)(u32 *, void **), 0x58)(&sp8, arg1);
    var_r31 = 0;
    if (sp14 == sp8) {
        temp_ret_2 = fn_8_4A34C((u32 *)(&sp14),0,sp10);
        var_f1_2 = M2C_BITWISE(f32, temp_ret_2);
        if (temp_ret_2 == 0) {
            var_r31 = 1;
        }
    }
    temp_cr0_eq_2 = sp10 == 0U;
    if ((temp_cr0_eq_2 == 0) && (temp_cr0_eq_2 == 0)) {
        temp_r3_2 = sp10 - 0x10;
        if (temp_r3_2 & 0xF) {
            var_f1_2 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_304, var_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
        } else if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xC) != 0) {
            var_f1_2 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_330, var_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
        } else if ((sp10 < (u32) lbl_8_bss_10) || (sp10 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
            var_f1_2 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_364, var_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
        } else {
            temp_r4_3 = M2C_FIELD(temp_r3_2, void ***, 4);
            if (temp_r4_3 != NULL) {
                *temp_r4_3 = M2C_FIELD(temp_r3_2, void **, 0);
            }
            temp_r4_4 = M2C_FIELD(temp_r3_2, void **, 0);
            if (temp_r4_4 != NULL) {
                M2C_FIELD(temp_r4_4, void ***, 4) = (void **) M2C_FIELD(temp_r3_2, void ***, 4);
            }
            if ((void *) (u32) lbl_8_bss_2C == temp_r3_2) {
                lbl_8_bss_2C = M2C_FIELD(temp_r3_2, void **, 0);
            }
            temp_r7_2 = M2C_FIELD(temp_r3_2, u32 *, 8);
            var_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
            if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                var_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
            }
            if ((u32) lbl_8_bss_18 == (u32) (temp_r3_2 + var_r6_2)) {
                lbl_8_bss_18 = temp_r3_2;
                lbl_8_bss_1C += var_r6_2;
            } else if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                if ((void *) lbl_8_bss_28 != NULL) {
                    M2C_FIELD(lbl_8_bss_28, u32 *, 4) = temp_r3_2;
                }
                M2C_FIELD(temp_r3_2, void ***, 4) = NULL;
                M2C_FIELD(temp_r3_2, void **, 0) = (void *) lbl_8_bss_28;
                lbl_8_bss_28 = (void *) temp_r3_2;
            } else {
                M2C_FIELD(temp_r3_2, void **, 0) = (void *) *((u8 *) (lbl_8_bss_24) + (temp_r7_2 * 4));
                *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_2, u32 *, 8) * 4)) = temp_r3_2;
            }
        }
    }
    temp_cr0_eq_3 = sp1C == 0U;
    if ((temp_cr0_eq_3 == 0) && (temp_cr0_eq_3 == 0)) {
        temp_r3_3 = sp1C - 0x10;
        if (temp_r3_3 & 0xF) {
            fn_801F75F0((u32) &lbl_8_rodata_304, var_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        } else if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0xC) != 0) {
            fn_801F75F0((u32) &lbl_8_rodata_330, var_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        } else if ((sp1C < (u32) lbl_8_bss_10) || (sp1C >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
            fn_801F75F0((u32) &lbl_8_rodata_364, var_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
        } else {
            temp_r4_5 = M2C_FIELD(temp_r3_3, void ***, 4);
            if (temp_r4_5 != NULL) {
                *temp_r4_5 = M2C_FIELD(temp_r3_3, void **, 0);
            }
            temp_r4_6 = M2C_FIELD(temp_r3_3, void **, 0);
            if (temp_r4_6 != NULL) {
                M2C_FIELD(temp_r4_6, void ***, 4) = (void **) M2C_FIELD(temp_r3_3, void ***, 4);
            }
            if ((void *) (u32) lbl_8_bss_2C == temp_r3_3) {
                lbl_8_bss_2C = M2C_FIELD(temp_r3_3, void **, 0);
            }
            temp_r7_3 = M2C_FIELD(temp_r3_3, u32 *, 8);
            var_r6_3 = (1 << (temp_r7_3 + (lbl_8_bss_30 + 1))) + 0x10;
            if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                var_r6_3 = ((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10;
            }
            if ((u32) lbl_8_bss_18 == (u32) (temp_r3_3 + var_r6_3)) {
                lbl_8_bss_18 = temp_r3_3;
                lbl_8_bss_1C += var_r6_3;
            } else if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                if ((void *) lbl_8_bss_28 != NULL) {
                    M2C_FIELD(lbl_8_bss_28, u32 *, 4) = temp_r3_3;
                }
                M2C_FIELD(temp_r3_3, void ***, 4) = NULL;
                M2C_FIELD(temp_r3_3, void **, 0) = (void *) lbl_8_bss_28;
                lbl_8_bss_28 = (void *) temp_r3_3;
            } else {
                M2C_FIELD(temp_r3_3, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7_3 * 4));
                *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_3, u32 *, 8) * 4)) = temp_r3_3;
            }
        }
    }
    return var_r31;
}
