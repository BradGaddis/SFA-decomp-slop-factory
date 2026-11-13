#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_801EF828(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801F75F0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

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
    virtual void v20();
    virtual void v21();
    virtual s32 v22(void **);
};

M2C_UNK fn_801EF828(s32 *, s32);                    /* extern */
M2C_UNK fn_8_39790(M2C_UNK *, void *, void **);     /* extern */
M2C_UNK fn_8_39BB0(s32 *, M2C_UNK);                 /* extern */
M2C_UNK fn_8_3B768(void *, s32 *, M2C_UNK, M2C_UNK *, M2C_UNK); /* extern */
f32 fn_8_4131C(M2C_UNK *, void *, s32 *, void ***); /* extern */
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
__declspec(section ".data") extern M2C_UNK lbl_8_data_1D68;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

extern "C" void fn_8_1AEA0(u8 *arg0, s32 arg1) {
    s32 sp3C;
    s32 sp38;
    s32 sp34;
    s32 sp30;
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
    M2C_UNK **temp_r4_2;
    M2C_UNK **temp_r4_4;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r0_2;
    M2C_UNK *temp_r3_3;
    M2C_UNK *temp_r3_4;
    M2C_UNK *temp_r4;
    M2C_UNK *temp_r4_3;
    M2C_UNK *temp_r4_5;
    f32 var_f1;
    s32 *var_r4;
    s32 temp_r31;
    s32 var_r26_2;
    s32 var_r6;
    s32 var_r6_2;
    s8 var_r26;
    s8 var_r27;
    u32 temp_r7;
    u32 temp_r7_2;
    u8 *temp_r3_2;
    void *temp_r3;

    temp_r3 = M2C_FIELD(arg0, void **, 0x138);
    temp_r4 = M2C_FIELD(temp_r3, M2C_UNK **, 0xC);
    sp2C = temp_r4;
    sp28 = M2C_FIELD(temp_r3, void ***, 8);
    if (temp_r4 != NULL) {
        *temp_r4 += 1;
    }
    sp1C = M2C_FIELD(arg0, void **, 0x138);
    fn_8_39790(&sp18, arg0 + 0x134, &sp1C);
    temp_r31 = ((CUnit *)(sp28))->v22(sp28);
    var_r27 = 0;
    var_r26 = 0;
    temp_r3_2 = (unsigned char *) (fn_8_4AB4(0x28));
    if (temp_r3_2 != NULL) {
        if (temp_r31 > 0) {
            fn_801EF828(&sp3C, M2C_FIELD(M2C_FIELD(arg0, void **, 0x138), s32 *, 8));
            var_r4 = &sp3C;
            var_r27 = 1;
        } else {
            var_r4 = &sp30;
            sp34 = 0;
            var_r26 = 1;
            sp30 = 0;
            sp38 = 0;
            sp34 = 0;
        }
        M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = &lbl_8_data_1334;
        M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = &lbl_8_data_128C;
        M2C_FIELD(temp_r3_2, s32 *, 4) = 0;
        M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = &lbl_8_data_1D68;
        M2C_FIELD(temp_r3_2, s8 *, 8) = 1;
        M2C_FIELD(temp_r3_2, s32 *, 0xC) = 0;
        M2C_FIELD(temp_r3_2, s32 *, 0x10) = -1;
        M2C_FIELD(temp_r3_2, s32 *, 0x14) = 0;
        M2C_FIELD(temp_r3_2, s32 *, 0x18) = 0;
        fn_8_3B768(temp_r3_2 + 0x1C, var_r4, 1, &lbl_8_data_1D68, 0);
    }
    if (var_r26 != 0) {
        fn_8_39BB0(&sp30, -1);
    }
    if (var_r27 != 0) {
        fn_8_39BB0(&sp3C, -1);
    }
    var_r26_2 = 0;
loop_13:
    if ((var_r26_2 < temp_r31) != 0) {
        sp14 = M2C_FIELD(arg0, void **, 0x138);
        fn_8_39790(&sp10, arg0 + 0x134, &sp14);
        var_r26_2 += 1;
        goto loop_13;
    }
    fn_8_7634(&sp20, temp_r3_2);
    spC = (int) (arg0 + 0x138);
    /* add `extern f32 fn_8_4131C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_f1 = fn_8_4131C(&sp8, arg0 + 0x134, &spC, &sp20);
    if (sp24 != NULL) {
        temp_r0 = (int *) (*sp24 - 1);
        *sp24 = (int) (temp_r0);
        if (temp_r0 == NULL) {
            if (sp24 != NULL) {
                temp_r3_3 = sp24 - 0x10;
                if ((s32) temp_r3_3 & 0xF) {
                    var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                } else if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0xC) != 0) {
                    var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                } else if (((unsigned int) sp24 < (u32) lbl_8_bss_10) || ((unsigned int) sp24 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                } else {
                    temp_r4_2 = M2C_FIELD(temp_r3_3, M2C_UNK ***, 4);
                    if (temp_r4_2 != NULL) {
                        *temp_r4_2 = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
                    }
                    temp_r4_3 = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
                    if (temp_r4_3 != NULL) {
                        M2C_FIELD(temp_r4_3, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_3, M2C_UNK ***, 4);
                    }
                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_3) {
                        lbl_8_bss_2C = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
                    }
                    temp_r7 = M2C_FIELD(temp_r3_3, u32 *, 8);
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
                        M2C_FIELD(temp_r3_3, M2C_UNK ***, 4) = (int **) (NULL);
                        M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_3;
                    } else {
                        M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = (int *) (M2C_FIELD(lbl_8_bss_24 + (temp_r7 * 4), M2C_UNK *, 0));
                        *((u8 *) (lbl_8_bss_24) + (M2C_FIELD(temp_r3_3, u32 *, 8) * 4)) = (unsigned char) (temp_r3_3);
                    }
                }
            }
            if (sp20 != NULL) {
                var_f1 = ((CUnit *)(sp20))->v0(1);
            }
        }
        sp24 = (int *) (NULL);
        sp20 = (void **) (NULL);
    }
    if (sp2C != NULL) {
        temp_r0_2 = (int *) (*sp2C - 1);
        *sp2C = (int) (temp_r0_2);
        if (temp_r0_2 == NULL) {
            if (sp2C != NULL) {
                temp_r3_4 = sp2C - 0x10;
                if ((s32) temp_r3_4 & ~0xFFFFFFF0) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((s32) M2C_FIELD(temp_r3_4, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if (((unsigned int) sp2C < (u32) lbl_8_bss_10) || ((unsigned int) sp2C >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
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
                ((CUnit *)(sp28))->v0(1);
            }
        }
        sp2C = (int *) (NULL);
        sp28 = (void **) (NULL);
    }
}
