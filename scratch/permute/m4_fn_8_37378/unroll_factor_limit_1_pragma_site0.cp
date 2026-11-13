#pragma ppc_unroll_factor_limit 1
#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_801F75F0(M2C_UNK, M2C_UNK, void *, void *, void *, void *, void *, void *, void *);

class CUnit {
public:
    virtual M2C_UNK v0(M2C_UNK);
};

f32 fn_8_4131C(M2C_UNK *, s32, s32 *, void ***);    /* extern */
void *fn_8_4AB4(M2C_UNK);                           /* extern */
M2C_UNK fn_8_7634(void ***, void *);                /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern M2C_UNK *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern u8 lbl_8_bss_24[];
extern M2C_UNK *lbl_8_bss_28;
extern M2C_UNK *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_data_128C;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1334;
__declspec(section ".data") extern M2C_UNK lbl_8_data_183C;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1E2C;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

extern "C" void fn_8_37378(void *arg0, s32 arg1) {
    M2C_UNK *sp24;
    void **sp20;
    M2C_UNK *sp1C;
    void **sp18;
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
    u32 temp_r7;
    u32 temp_r7_2;
    u32 var_r28;
    void *temp_r3;
    void *temp_r3_3;

    temp_r3 = fn_8_4AB4(8);
    if (temp_r3 != NULL) {
        M2C_FIELD(temp_r3, M2C_UNK **, 0) = &lbl_8_data_1334;
        M2C_FIELD(temp_r3, M2C_UNK **, 0) = &lbl_8_data_128C;
        M2C_FIELD(temp_r3, s32 *, 4) = 0;
        M2C_FIELD(temp_r3, M2C_UNK **, 0) = &lbl_8_data_183C;
    }
    fn_8_7634(&sp20, temp_r3);
    sp14 = arg1 + 4;
    temp_f1 = fn_8_4131C(&sp10, arg1, &sp14, &sp20);
    if (sp24 != NULL) {
        temp_r0 = (int *) (*sp24 - 1);
        *sp24 = (int) (temp_r0);
        if (temp_r0 == NULL) {
            if (sp24 != NULL) {
                temp_r3_2 = sp24 - 0x10;
                if ((s32) temp_r3_2 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if (((unsigned int) sp24 < (u32) lbl_8_bss_10) || ((unsigned int) sp24 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else {
                    temp_r4 = M2C_FIELD(temp_r3_2, M2C_UNK ***, 4);
                    if (temp_r4 != NULL) {
                        *temp_r4 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
                    }
                    temp_r4_2 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
                    if (temp_r4_2 != NULL) {
                        M2C_FIELD(temp_r4_2, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_2, M2C_UNK ***, 4);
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
                        M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = (int *) (M2C_FIELD(lbl_8_bss_24 + (temp_r7 * 4), M2C_UNK *, 0));
                        *((u8 *) (lbl_8_bss_24) + (M2C_FIELD(temp_r3_2, u32 *, 8) * 4)) = (unsigned char) (temp_r3_2);
                    }
                }
            }
            if (sp20 != NULL) {
                ((CUnit *)(sp20))->v0(1);
            }
        }
        sp24 = (int *) (NULL);
        sp20 = (void **) (NULL);
    }
    var_r28 = 0U;
loop_62:
    if (var_r28 < (u32) M2C_FIELD(arg0, u32 *, 0x1C)) {
        temp_r3_3 = fn_8_4AB4(0xC);
        if (temp_r3_3 != NULL) {
            M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = &lbl_8_data_1334;
            M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = &lbl_8_data_128C;
            M2C_FIELD(temp_r3_3, s32 *, 4) = 0;
            M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = &lbl_8_data_1E2C;
            M2C_FIELD(temp_r3_3, u32 *, 8) = var_r28;
        }
        fn_8_7634(&sp18, temp_r3_3);
        spC = arg1 + 4;
        temp_f1_2 = fn_8_4131C(&sp8, arg1, &spC, &sp18);
        if (sp1C != NULL) {
            temp_r0_2 = (int *) (*sp1C - 1);
            *sp1C = (int) (temp_r0_2);
            if (temp_r0_2 == NULL) {
                if (sp1C != NULL) {
                    temp_r3_4 = sp1C - 0x10;
                    if ((s32) temp_r3_4 & 0xF) {
                        fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else if ((s32) M2C_FIELD(temp_r3_4, s32 *, 0xC) != 0) {
                        fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else if (((unsigned int) sp1C < (u32) lbl_8_bss_10) || ((unsigned int) sp1C >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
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
                            M2C_FIELD(temp_r3_4, M2C_UNK ***, 4) = (int **) (NULL);
                            M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = lbl_8_bss_28;
                            lbl_8_bss_28 = temp_r3_4;
                        } else {
                            M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = (int *) (*((u8 *) (lbl_8_bss_24) + (temp_r7_2 * 4)));
                            *((u8 *) (lbl_8_bss_24) + (M2C_FIELD(temp_r3_4, u32 *, 8) * 4)) = (unsigned char) (temp_r3_4);
                        }
                    }
                }
                if (sp18 != NULL) {
                    ((CUnit *)(sp18))->v0(1);
                }
            }
            sp1C = (int *) (NULL);
            sp18 = (void **) (NULL);
        }
        var_r28 += 1;
        goto loop_62;
    }
}
