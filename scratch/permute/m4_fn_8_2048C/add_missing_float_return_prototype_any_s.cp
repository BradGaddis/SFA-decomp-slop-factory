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

M2C_UNK __ptmf_scall(void **, void **);             /* extern */
M2C_UNK fn_8_39790(M2C_UNK *, void *, void **);     /* extern */
f32 fn_8_4131C(M2C_UNK *, void *, s32 *, void ***); /* extern */
M2C_UNK fn_8_7634(void ***, s32);                   /* extern */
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

extern "C" void fn_8_2048C(u8 *arg0, s32 arg1) {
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
    s32 spC;
    M2C_UNK sp8;
    M2C_UNK **temp_r4_3;
    M2C_UNK **temp_r4_5;
    M2C_UNK **temp_r4_7;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r0_2;
    M2C_UNK *temp_r0_3;
    M2C_UNK *temp_r3_3;
    M2C_UNK *temp_r3_4;
    M2C_UNK *temp_r3_5;
    M2C_UNK *temp_r4;
    M2C_UNK *temp_r4_2;
    M2C_UNK *temp_r4_4;
    M2C_UNK *temp_r4_6;
    M2C_UNK *temp_r4_8;
    f32 var_f1;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r6_3;
    u32 temp_r7;
    u32 temp_r7_2;
    u32 temp_r7_3;
    void *temp_r3_2;
    void *temp_r3;

    temp_r3 = M2C_FIELD(arg0, void **, 0x138);
    temp_r4 = M2C_FIELD(temp_r3, M2C_UNK **, 0xC);
    sp34 = temp_r4;
    sp30 = M2C_FIELD(temp_r3, void ***, 8);
    if (temp_r4 != NULL) {
        *temp_r4 += 1;
    }
    sp1C = M2C_FIELD(arg0, void **, 0x138);
    fn_8_39790((M2C_UNK *)(&sp18),arg0 + 0x134,(void **)(&sp1C));
    temp_r3_2 = M2C_FIELD(arg0, void **, 0x138);
    temp_r4_2 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0xC);
    sp2C = temp_r4_2;
    sp28 = M2C_FIELD(temp_r3_2, void ***, 8);
    if (temp_r4_2 != NULL) {
        *temp_r4_2 += 1;
    }
    sp14 = M2C_FIELD(arg0, void **, 0x138);
    fn_8_39790((M2C_UNK *)(&sp10),arg0 + 0x134,(void **)(&sp14));
    fn_8_7634((void ***)(&sp20),M2C_FIELD(*sp28, s32 (**)(void **), 0x24)(sp28));
    __ptmf_scall(sp20, sp30);
    spC = (int) (arg0 + 0x138);
    /* add `extern f32 fn_8_4131C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_f1 = fn_8_4131C((M2C_UNK *)(&sp8),arg0 + 0x134,(s32 *)(&spC),(void ***)(&sp20));
    if (sp24 != NULL) {
        temp_r0 = (int *) (*sp24 - 1);
        *sp24 = (int) (temp_r0);
        if (temp_r0 == NULL) {
            if (sp24 != NULL) {
                temp_r3_3 = sp24 - 0x10;
                if ((s32) temp_r3_3 & 0xF) {
                    var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                } else if ((s32) ((CObj *)(temp_r3_3))->f0C != 0) {
                    var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                } else if (((unsigned int) sp24 < (u32) lbl_8_bss_10) || ((unsigned int) sp24 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                } else {
                    temp_r4_3 = (int **) (((CObj *)(temp_r3_3))->f04);
                    if (temp_r4_3 != NULL) {
                        *temp_r4_3 = (int *) (((CObj *)(temp_r3_3))->f00);
                    }
                    temp_r4_4 = (int *) (((CObj *)(temp_r3_3))->f00);
                    if (temp_r4_4 != NULL) {
                        M2C_FIELD(temp_r4_4, M2C_UNK ***, 4) = (M2C_UNK **) ((CObj *)(temp_r3_3))->f04;
                    }
                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_3) {
                        lbl_8_bss_2C = (int *) (((CObj *)(temp_r3_3))->f00);
                    }
                    temp_r7 = ((CObj *)(temp_r3_3))->f08;
                    var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7 >= (u32) lbl_8_bss_34) {
                        var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_3 + var_r6)) {
                        lbl_8_bss_18 = temp_r3_3;
                        lbl_8_bss_1C += var_r6;
                    } else if (temp_r7 >= (u32) lbl_8_bss_34) {
                        if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_3;
                        }
                        ((CObj *)(temp_r3_3))->f04 = (void *) 0;
                        ((CObj *)(temp_r3_3))->f00 = lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_3;
                    } else {
                        ((CObj *)(temp_r3_3))->f00 = (int *) (M2C_FIELD(lbl_8_bss_24 + (temp_r7 * 4), M2C_UNK *, 0));
                        *((u8 *) (lbl_8_bss_24) + (((CObj *)(temp_r3_3))->f08 * 4)) = (unsigned char) (temp_r3_3);
                    }
                }
            }
            if (sp20 != NULL) {
                var_f1 = M2C_FIELD(*sp20, f32 (**)(M2C_UNK), 8)(1);
            }
        }
        sp24 = (M2C_UNK *) 0;
        sp20 = (void **) 0;
    }
    if (sp2C != NULL) {
        temp_r0_2 = (int *) (*sp2C - 1);
        *sp2C = (int) (temp_r0_2);
        if (temp_r0_2 == NULL) {
            if (sp2C != NULL) {
                temp_r3_4 = sp2C - 0x10;
                if ((s32) temp_r3_4 & 0xF) {
                    var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                } else if ((s32) M2C_FIELD(temp_r3_4, s32 *, 0xC) != 0) {
                    var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                } else if (((unsigned int) sp2C < (u32) lbl_8_bss_10) || ((unsigned int) sp2C >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                } else {
                    temp_r4_5 = M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
                    if (temp_r4_5 != NULL) {
                        *temp_r4_5 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
                    }
                    temp_r4_6 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
                    if (temp_r4_6 != NULL) {
                        M2C_FIELD(temp_r4_6, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
                    }
                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_4) {
                        lbl_8_bss_2C = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
                    }
                    temp_r7_2 = M2C_FIELD(temp_r3_4, u32 *, 8);
                    var_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                        var_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_4 + var_r6_2)) {
                        lbl_8_bss_18 = temp_r3_4;
                        lbl_8_bss_1C += var_r6_2;
                    } else if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                        if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_4;
                        }
                        M2C_FIELD(temp_r3_4, M2C_UNK ***, 4) = (int **) (NULL);
                        M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_4;
                    } else {
                        M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = (int *) (*((u8 *) (lbl_8_bss_24) + (temp_r7_2 * 4)));
                        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_4, u32 *, 8) * 4)) = (unsigned char) (temp_r3_4);
                    }
                }
            }
            if (sp28 != NULL) {
                var_f1 = M2C_FIELD(*sp28, f32 (**)(M2C_UNK), 8)(1);
            }
        }
        sp2C = (M2C_UNK *) 0;
        sp28 = (void **) 0;
    }
    if (sp34 != NULL) {
        temp_r0_3 = (int *) (*sp34 - 1);
        *sp34 = (int) (temp_r0_3);
        if (temp_r0_3 == NULL) {
            if (sp34 != NULL) {
                temp_r3_5 = sp34 - 0x10;
                if ((s32) temp_r3_5 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((s32) M2C_FIELD(temp_r3_5, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if (((unsigned int) sp34 < (u32) lbl_8_bss_10) || ((unsigned int) sp34 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else {
                    temp_r4_7 = M2C_FIELD(temp_r3_5, M2C_UNK ***, 4);
                    if (temp_r4_7 != NULL) {
                        *temp_r4_7 = M2C_FIELD(temp_r3_5, M2C_UNK **, 0);
                    }
                    temp_r4_8 = M2C_FIELD(temp_r3_5, M2C_UNK **, 0);
                    if (temp_r4_8 != NULL) {
                        M2C_FIELD(temp_r4_8, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_5, M2C_UNK ***, 4);
                    }
                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_5) {
                        lbl_8_bss_2C = M2C_FIELD(temp_r3_5, M2C_UNK **, 0);
                    }
                    temp_r7_3 = M2C_FIELD(temp_r3_5, u32 *, 8);
                    var_r6_3 = (1 << (temp_r7_3 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                        var_r6_3 = ((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((M2C_UNK *) lbl_8_bss_18 == (void *) (var_r6_3 + temp_r3_5)) {
                        lbl_8_bss_18 = temp_r3_5;
                        lbl_8_bss_1C += var_r6_3;
                    } else if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                        if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_5;
                        }
                        M2C_FIELD(temp_r3_5, M2C_UNK ***, 4) = (int **) (NULL);
                        M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_5;
                    } else {
                        M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = (int *) (*(lbl_8_bss_24 + (temp_r7_3 * 4)));
                        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_5, u32 *, 8) * 4)) = (unsigned char) (temp_r3_5);
                    }
                }
            }
            if (sp30 != NULL) {
                M2C_FIELD(*sp30, M2C_UNK (**)(M2C_UNK), 8)(1);
            }
        }
        sp34 = (M2C_UNK *) 0;
        sp30 = (void **) 0;
    }
}
