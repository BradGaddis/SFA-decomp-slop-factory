#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_801EF850(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801F75F0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

typedef struct {
    void * f00;
    void * f04;
    u32 f08;
    u32 f0C;
} CObj;

f32 fn_8_261C(s32, s32, s32);                       /* extern */
s32 fn_8_2BB0(s32, M2C_UNK, M2C_UNK *);             /* extern */
M2C_UNK fn_8_39BB0(M2C_UNK *, M2C_UNK, s32, s32);   /* extern */
M2C_UNK fn_8_3B644(M2C_UNK *, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK fn_8_4131C(M2C_UNK *, void *, void **, void *); /* extern */
M2C_UNK fn_8_420C0(s32 *, void *, M2C_UNK *);       /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern "C" M2C_UNK *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern u8 lbl_8_bss_24[];
extern "C" M2C_UNK *lbl_8_bss_28;
extern "C" lbl_8_bss_2C * M2C_UNK;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1464;
__declspec(section ".data") extern M2C_UNK lbl_8_data_FF0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_618;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_624;

extern "C" void fn_8_C880(u8 *arg0, s32 arg1, u8 arg2) {
    s32 sp4C;
    void *sp48;
    s32 sp44;
    u8 *sp40;
    M2C_UNK sp34;
    M2C_UNK *sp30;
    void **sp2C;
    M2C_UNK *sp28;
    void **sp24;
    s32 sp1C;
    u8 sp18;
    s32 sp14;
    void *sp10;
    M2C_UNK spC;
    M2C_UNK sp8;
    M2C_UNK **temp_r4_2;
    M2C_UNK **temp_r4_4;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r0_2;
    M2C_UNK *temp_r3_2;
    M2C_UNK *temp_r3_6;
    M2C_UNK *temp_r4_3;
    M2C_UNK *temp_r4_5;
    M2C_UNK *var_r4;
    M2C_UNK *var_r5;
    f32 temp_f1;
    f32 var_f1;
    s32 temp_r3;
    s32 temp_r3_5;
    s32 temp_r6;
    s32 var_r6;
    s32 var_r6_2;
    u32 temp_r3_3;
    u32 temp_r7;
    u32 temp_r7_2;
    u32 temp_ret;
    void **temp_r3_4;
    void **temp_r4;
    void *temp_r24;
    u8 *var_r31;

    u32 sp20;
    var_r5 = &lbl_8_rodata_624;
    var_r31 = (unsigned char *) (M2C_FIELD(arg0, void **, 0x168));
    sp40 = arg0;
    sp48 = (void *) 0;
    sp4C = 0;
    if (arg2 != 0) {
        var_r5 = &lbl_8_rodata_618;
    }
    temp_r3 = fn_8_2BB0(M2C_FIELD(arg0, s32 *, 4),7,(M2C_UNK *)(var_r5));
    sp44 = temp_r3;
    if (temp_r3 == -1) {
        var_r4 = &lbl_8_rodata_624;
        if (arg2 != 0) {
            var_r4 = &lbl_8_rodata_618;
        }
        fn_8_3B644((M2C_UNK *)(&sp34),(M2C_UNK *)(var_r4),(M2C_UNK *)(&sp8));
        temp_r24 = sp40 + 8;
        fn_8_420C0((s32 *)(&sp1C),(void *)(temp_r24),(M2C_UNK *)(&sp34));
        temp_r6 = sp1C + 0xC;
        sp14 = sp1C;
        sp18 = sp20;
        sp48 = temp_r24;
        sp4C = temp_r6;
        fn_8_39BB0((M2C_UNK *)(&sp34),-1,sp1C,temp_r6);
    }
loop_70:
    if ((u32) var_r31 != (u32) (arg0 + 0x164)) {
        temp_r4 = (void **) (M2C_FIELD(var_r31, void ***, 8));
        temp_f1 = (void **) ((void **) ((void **) ((void **) ((void **) ((void **) ((void **) ((void **) ((void **) ((void **) ((void **) ((void **) ((void **) ((void **) ((void **) ((void **) ((void **) ((void **) ((void **) ((void **) ((void **) ((void **) ((void **) ((void **) ((void **) ((void **) ((void **) ((void **) ((void **) ((void **) ((void **) ((void **) ((void **) ((void **) ((void **) ((void **) ((void **) ((void **) (M2C_FIELD(*temp_r4, f32 (**)(void ***, void **, void **), 0x38)(&sp24, temp_r4, &sp40)))))))))))))))))))))))))))))))))))))));
        sp30 = sp28;
        sp2C = sp24;
        if (sp28 != NULL) {
            *sp28 += 1;
        }
        if (sp28 != (int *) NULL) {
            temp_r0 = (int *) ((int) (*sp28 - 1));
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
                        temp_r4_2 = ((CObj *)(temp_r3_2))->f04;
                        if (temp_r4_2 != NULL) {
                            *temp_r4_2 = ((CObj *)(temp_r3_2))->f00;
                        }
                        temp_r4_3 = ((CObj *)(temp_r3_2))->f00;
                        if (temp_r4_3 != NULL) {
                            M2C_FIELD(temp_r4_3, M2C_UNK ***, 4) = (M2C_UNK **) ((CObj *)(temp_r3_2))->f04;
                        }
                        if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_2) {
                            lbl_8_bss_2C = ((CObj *)(temp_r3_2))->f00;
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
                            ((CObj *)(temp_r3_2))->f00 = (int *) (M2C_FIELD(lbl_8_bss_24 + (4 * temp_r7), M2C_UNK *, 0));
                            *(lbl_8_bss_24 + (((CObj *)(temp_r3_2))->f08 * 4)) = (unsigned char) (temp_r3_2);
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
        temp_ret = fn_801EF850((u32) sp2C, 0U, (u32) &lbl_8_data_1464, (u32) &lbl_8_data_FF0, 0U);
        var_f1 = M2C_BITWISE(f32, temp_ret);
        temp_r3_3 = temp_ret;
        if (temp_r3_3 != 0) {
            temp_r3_4 = M2C_FIELD(var_r31, void ***, 8);
            temp_r3_5 = M2C_FIELD(*temp_r3_4, s32 (**)(void **), 0x28)(temp_r3_4);
            if (temp_r3_5 != 0) {
                var_f1 = fn_8_261C(arg1, M2C_FIELD(temp_r3_3, s32 *, 0x1C), temp_r3_5);
            } else {
                sp10 = arg0 + 0x148;
                fn_8_4131C((M2C_UNK *)(&spC),arg0 + 0x144,(void **)(&sp10),var_r31 + 8);
                var_f1 = fn_8_261C(arg1, M2C_FIELD(temp_r3_3, s32 *, 0x1C), 0);
            }
        }
        if (sp30 != (int *) NULL) {
            temp_r0_2 = (int *) ((int) (*sp30 - 1));
            *sp30 = (int) (temp_r0_2);
            if (temp_r0_2 == NULL) {
                if (sp30 != NULL) {
                    temp_r3_6 = sp30 - 0x10;
                    if ((s32) temp_r3_6 & 0xF) {
                        fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else if ((s32) M2C_FIELD(temp_r3_6, s32 *, 0xC) != 0) {
                        fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else if (((unsigned int) sp30 < (u32) lbl_8_bss_10) || ((unsigned int) sp30 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else {
                        temp_r4_4 = M2C_FIELD(temp_r3_6, M2C_UNK ***, 4);
                        if (temp_r4_4 != NULL) {
                            *temp_r4_4 = M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
                        }
                        temp_r4_5 = M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
                        if (temp_r4_5 != NULL) {
                            M2C_FIELD(temp_r4_5, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_6, M2C_UNK ***, 4);
                        }
                        if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_6) {
                            lbl_8_bss_2C = M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
                        }
                        temp_r7_2 = M2C_FIELD(temp_r3_6, u32 *, 8);
                        var_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
                        if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                            var_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
                        }
                        if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_6 + var_r6_2)) {
                            lbl_8_bss_18 = temp_r3_6;
                            lbl_8_bss_1C += var_r6_2;
                        } else if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                            if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                                M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_6;
                            }
                            M2C_FIELD(temp_r3_6, M2C_UNK ***, 4) = NULL;
                            M2C_FIELD(temp_r3_6, M2C_UNK **, 0) = lbl_8_bss_28;
                            lbl_8_bss_28 = temp_r3_6;
                        } else {
                            M2C_FIELD(temp_r3_6, M2C_UNK **, 0) = (int *) (*(lbl_8_bss_24 + (temp_r7_2 * 4)));
                            *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_6, u32 *, 8) * 4)) = (unsigned char) (temp_r3_6);
                        }
                    }
                }
                if (sp2C != NULL) {
                    M2C_FIELD(*sp2C, M2C_UNK (**)(M2C_UNK), 8)(1);
                }
            }
            sp30 = (M2C_UNK *) 0;
            sp2C = (void **) 0;
        }
        var_r31 = M2C_FIELD(var_r31, void **, 4);
        goto loop_70;
    }
}
