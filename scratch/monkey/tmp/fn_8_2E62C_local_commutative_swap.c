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

M2C_UNK fn_8_271E0(M2C_UNK *, s32);                 /* extern */
M2C_UNK fn_8_39BB0(M2C_UNK *, M2C_UNK);             /* extern */
M2C_UNK fn_8_3B768(void *, M2C_UNK *, M2C_UNK, M2C_UNK *, M2C_UNK); /* extern */
f32 fn_8_4131C(M2C_UNK *, s32, s32 *, void ***);    /* extern */
M2C_UNK fn_8_42020(u32 *);                          /* extern */
void *fn_8_4AB4(M2C_UNK);                           /* extern */
M2C_UNK fn_8_7634(void ***, void *);                /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern "C" M2C_UNK *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern u8 lbl_8_bss_24[];
extern "C" M2C_UNK *lbl_8_bss_28;
extern "C" M2C_UNK *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_data_128C;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1334;
__declspec(section ".data") extern M2C_UNK lbl_8_data_183C;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1D68;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

extern "C" void fn_8_2E62C(u8 *arg0, s32 arg1) {
    M2C_UNK sp2C;
    M2C_UNK *sp28;
    void **sp24;
    M2C_UNK *sp20;
    void **sp1C;
    u32 sp18;
    s32 sp14;
    M2C_UNK sp10;
    s32 spC;
    M2C_UNK sp8;
    M2C_UNK **temp_r4;
    M2C_UNK **temp_r4_3;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r0_2;
    M2C_UNK *temp_r3_2;
    M2C_UNK *temp_r3_4;
    M2C_UNK *temp_r4_2;
    M2C_UNK *temp_r4_4;
    f32 temp_f1;
    f32 temp_f1_2;
    s32 var_r6;
    s32 var_r6_2;
    s8 var_r28;
    u32 temp_r7;
    u32 temp_r7_2;
    void *temp_r3;
    u8 *temp_r3_3;

    temp_r3 = fn_8_4AB4(8);
    if (temp_r3 != NULL) {
        M2C_FIELD(temp_r3, M2C_UNK **, 0) = &lbl_8_data_1334;
        M2C_FIELD(temp_r3, M2C_UNK **, 0) = &lbl_8_data_128C;
        M2C_FIELD(temp_r3, s32 *, 4) = 0;
        M2C_FIELD(temp_r3, M2C_UNK **, 0) = &lbl_8_data_183C;
    }
    fn_8_7634((void ***)(&sp24),(void *)(temp_r3));
    sp14 = arg1 + 4;
    temp_f1 = fn_8_4131C((M2C_UNK *)(&sp10),arg1,(s32 *)(&sp14),(void ***)(&sp24));
    if (sp28 != NULL) {
        temp_r0 = (int *) (*sp28 - 1);
        *sp28 = (int) (temp_r0);
        if (temp_r0 == NULL) {
            if (sp28 != NULL) {
                temp_r3_2 = sp28 - 0x10;
                if ((s32) temp_r3_2 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((s32) ((CObj *)(temp_r3_2))->f0C != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if (((unsigned int) sp28 < (u32) lbl_8_bss_10) || ((unsigned int) sp28 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else {
                    temp_r4 = (int **) (((CObj *)(temp_r3_2))->f04);
                    if (temp_r4 != NULL) {
                        *temp_r4 = (int *) (((CObj *)(temp_r3_2))->f00);
                    }
                    temp_r4_2 = (int *) (((CObj *)(temp_r3_2))->f00);
                    if (temp_r4_2 != NULL) {
                        M2C_FIELD(temp_r4_2, M2C_UNK ***, 4) = (M2C_UNK **) ((CObj *)(temp_r3_2))->f04;
                    }
                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_2) {
                        lbl_8_bss_2C = (int *) (((CObj *)(temp_r3_2))->f00);
                    }
                    temp_r7 = ((CObj *)(temp_r3_2))->f08;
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
                        ((CObj *)(temp_r3_2))->f04 = (void *) 0;
                        ((CObj *)(temp_r3_2))->f00 = lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_2;
                    } else {
                        ((CObj *)(temp_r3_2))->f00 = (int *) (M2C_FIELD(lbl_8_bss_24 + (temp_r7 * 4), M2C_UNK *, 0));
                        *((u8 *) (lbl_8_bss_24) + (((CObj *)(temp_r3_2))->f08 * 4)) = (unsigned char) (temp_r3_2);
                    }
                }
            }
            if (sp24 != NULL) {
                M2C_FIELD(*sp24, M2C_UNK (**)(M2C_UNK), 8)(1);
            }
        }
        sp28 = (M2C_UNK *) 0;
        sp24 = (void **) 0;
    }
    sp18 = M2C_FIELD(arg0, u32 *, 0x14);
loop_64:
    if (sp18 != (void *) (arg0 + 0xC)) {
        var_r28 = 0;
        temp_r3_3 = fn_8_4AB4(0x28);
        if (temp_r3_3 != NULL) {
            fn_8_271E0(&sp2C, sp18 + 0xC);
            M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = &lbl_8_data_1334;
            M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = &lbl_8_data_128C;
            M2C_FIELD(temp_r3_3, s32 *, 4) = 0;
            var_r28 = 1;
            M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = &lbl_8_data_1D68;
            M2C_FIELD(temp_r3_3, s8 *, 8) = 1;
            M2C_FIELD(temp_r3_3, s32 *, 0xC) = 0;
            M2C_FIELD(temp_r3_3, s32 *, 0x10) = -1;
            M2C_FIELD(temp_r3_3, s32 *, 0x14) = 0;
            M2C_FIELD(temp_r3_3, s32 *, 0x18) = 0;
            fn_8_3B768(temp_r3_3 + 0x1C,(M2C_UNK *)(&sp2C),1,(M2C_UNK *)(&lbl_8_data_1D68),0);
        }
        fn_8_7634((void ***)(&sp1C),(void *)(temp_r3_3));
        spC = 4 + arg1;
        temp_f1_2 = fn_8_4131C((M2C_UNK *)(&sp8),arg1,(s32 *)(&spC),(void ***)(&sp1C));
        if (sp20 != NULL) {
            temp_r0_2 = (int *) (*sp20 - 1);
            *sp20 = (int) (temp_r0_2);
            if (temp_r0_2 == NULL) {
                if (sp20 != NULL) {
                    temp_r3_4 = sp20 - 0x10;
                    if ((s32) temp_r3_4 & 0xF) {
                        fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else if ((s32) M2C_FIELD(temp_r3_4, s32 *, 0xC) != 0) {
                        fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else if (((unsigned int) sp20 < (u32) lbl_8_bss_10) || ((unsigned int) sp20 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else {
                        temp_r4_3 = M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
                        if (temp_r4_3 != NULL) {
                            *temp_r4_3 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
                        }
                        temp_r4_4 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
                        if (temp_r4_4 != NULL) {
                            M2C_FIELD(temp_r4_4, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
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
                            M2C_FIELD(temp_r3_4, M2C_UNK ***, 4) = NULL;
                            M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = lbl_8_bss_28;
                            lbl_8_bss_28 = temp_r3_4;
                        } else {
                            M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = (int *) (*((u8 *) (lbl_8_bss_24) + (temp_r7_2 * 4)));
                            *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_4, u32 *, 8) * 4)) = (unsigned char) (temp_r3_4);
                        }
                    }
                }
                if (sp1C != NULL) {
                    M2C_FIELD(*sp1C, M2C_UNK (**)(M2C_UNK), 8)(1);
                }
            }
            sp20 = (M2C_UNK *) 0;
            sp1C = (void **) 0;
        }
        if (var_r28 != 0) {
            fn_8_39BB0((M2C_UNK *)(&sp2C),-1);
        }
        fn_8_42020((u32 *)(&sp18));
        goto loop_64;
    }
}
