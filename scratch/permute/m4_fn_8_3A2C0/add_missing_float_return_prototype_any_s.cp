#include "types.h"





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

M2C_UNK fn_8_3A7D0(s32 *);                          /* extern */
f32 fn_8_4CC84(void *, void *, M2C_UNK, M2C_UNK, u32 *); /* extern */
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

extern "C" void *fn_8_3A2C0(u8 *arg0, u32 *arg1) {
    M2C_UNK *sp38;
    void **sp34;
    s32 sp24;
    M2C_UNK *sp20;
    void **sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    u32 sp8;
    M2C_UNK **temp_r4;
    M2C_UNK **temp_r4_3;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r0_2;
    M2C_UNK *temp_r3;
    M2C_UNK *temp_r3_2;
    M2C_UNK *temp_r4_2;
    M2C_UNK *temp_r4_4;
    M2C_UNK var_r28;
    M2C_UNK var_r29;
    f32 temp_ret;
    f32 var_f1;
    s32 var_r6;
    s32 var_r6_2;
    u32 temp_r7;
    u32 temp_r7_2;
    void *var_r31;
    u8 *var_r4;
    void *var_r5;

    u32 sp30;
    u32 sp2C;
    u32 sp28;
    var_r29 = 1;
    var_r31 = arg0 + 4;
    var_r28 = 1;
    var_r5 = M2C_FIELD(arg0, void **, 4);
    var_r4 = (unsigned char *) (NULL);
loop_4:
    if (var_r5 != NULL) {
        var_r31 = var_r5;
        if ((u32) *arg1 < (u32) M2C_FIELD(var_r5, u32 *, 0xC)) {
            var_r5 = M2C_FIELD(var_r5, void **, 0);
            var_r29 = 1;
        } else {
            var_r4 = (unsigned char *) (var_r5);
            var_r5 = M2C_FIELD(var_r5, void **, 4);
  var_r28 = 0;
             var_r29 = 0;
        }
        goto loop_4;
    }
    if ((var_r4 == NULL) || ((u32) M2C_FIELD(var_r4, u32 *, 0xC) < (u32) *arg1)) {
        fn_8_3A7D0(&sp24);
        sp8 = *arg1;
        spC = sp24;
        sp10 = sp28;
        sp14 = sp2C;
        sp18 = sp30;
        sp1C = sp34;
        sp20 = sp38;
        if (sp38 != NULL) {
            *sp38 += 1;
        }
        /* add `extern f32 fn_8_4CC84(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_ret = fn_8_4CC84(arg0,(void *)(var_r31),var_r29,var_r28,(u32 *)(&sp8));
        var_f1 = temp_ret;
        if ((&spC != NULL) && ((&spC + 0x10) != NULL) && (sp20 != NULL)) {
            temp_r0 = (int *) (*sp20 - 1);
            *sp20 = (int) temp_r0;
            if (temp_r0 == NULL) {
                if (sp20 != NULL) {
                    temp_r3 = sp20 - 0x10;
                    if ((s32) temp_r3 & 0xF) {
                        var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                    } else if ((s32) M2C_FIELD(temp_r3, s32 *, 0xC) != 0) {
                        var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                    } else if (((unsigned int) sp20 < (u32) lbl_8_bss_10) || ((unsigned int) sp20 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                    } else {
                        temp_r4 = M2C_FIELD(temp_r3, M2C_UNK ***, 4);
                        if (temp_r4 != NULL) {
                            *temp_r4 = M2C_FIELD(temp_r3, M2C_UNK **, 0);
                        }
                        temp_r4_2 = M2C_FIELD(temp_r3, M2C_UNK **, 0);
                        if (temp_r4_2 != NULL) {
                            M2C_FIELD(temp_r4_2, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3, M2C_UNK ***, 4);
                        }
                        if ((M2C_UNK *) lbl_8_bss_2C == temp_r3) {
                            lbl_8_bss_2C = M2C_FIELD(temp_r3, M2C_UNK **, 0);
                        }
                        temp_r7 = M2C_FIELD(temp_r3, u32 *, 8);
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
                            M2C_FIELD(temp_r3, M2C_UNK ***, 4) = (int **) (NULL);
                            M2C_FIELD(temp_r3, M2C_UNK **, 0) = lbl_8_bss_28;
                            lbl_8_bss_28 = temp_r3;
                        } else {
                            M2C_FIELD(temp_r3, M2C_UNK **, 0) = (int *) (M2C_FIELD(lbl_8_bss_24 + (temp_r7 * 4), M2C_UNK *, 0));
                            M2C_FIELD(lbl_8_bss_24 + (M2C_FIELD(temp_r3, u32 *, 8) * 4), M2C_UNK *, 0) = (int) (temp_r3);
                        }
                    }
                }
                if (sp1C != NULL) {
                    var_f1 = ((CUnit *)(sp1C))->v0(1);
                }
            }
            sp20 = (int *) (NULL);
            sp1C = (void **) (NULL);
        }
        if ((&sp34 != NULL) && (sp38 != NULL)) {
            temp_r0_2 = (int *) (*sp38 - 1);
            *sp38 = (int) temp_r0_2;
            if (temp_r0_2 == NULL) {
                if (sp38 != NULL) {
                    temp_r3_2 = sp38 - 0x10;
                    if ((s32) temp_r3_2 & 0xF) {
                        fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    } else if ((s32) ((CObj *)(temp_r3_2))->f0C != 0) {
                        fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    } else if (((unsigned int) sp38 < (u32) lbl_8_bss_10) || ((unsigned int) sp38 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    } else {
                        temp_r4_3 = (int **) (((CObj *)(temp_r3_2))->f04);
                        if (temp_r4_3 != NULL) {
                            *temp_r4_3 = (int *) (((CObj *)(temp_r3_2))->f00);
                        }
                        temp_r4_4 = (int *) (((CObj *)(temp_r3_2))->f00);
                        if (temp_r4_4 != NULL) {
                            M2C_FIELD(temp_r4_4, M2C_UNK ***, 4) = (M2C_UNK **) ((CObj *)(temp_r3_2))->f04;
                        }
                        if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_2) {
                            lbl_8_bss_2C = (int *) (((CObj *)(temp_r3_2))->f00);
                        }
                        temp_r7_2 = ((CObj *)(temp_r3_2))->f08;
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
                            ((CObj *)(temp_r3_2))->f04 = (int **) (NULL);
                            ((CObj *)(temp_r3_2))->f00 = lbl_8_bss_28;
                            lbl_8_bss_28 = temp_r3_2;
                        } else {
                            ((CObj *)(temp_r3_2))->f00 = (int *) (*(lbl_8_bss_24 + (temp_r7_2 * 4)));
                            *(lbl_8_bss_24 + (((CObj *)(temp_r3_2))->f08 * 4)) = (unsigned char) (temp_r3_2);
                        }
                    }
                }
                if (sp34 != NULL) {
                    ((CUnit *)(sp34))->v0(1);
                }
            }
            sp38 = (int *) (NULL);
            sp34 = (void **) (NULL);
        }
        return (void *) (M2C_BITWISE(s32, temp_ret) + 0xC);
    }
    return var_r4 + 0xC;
}
