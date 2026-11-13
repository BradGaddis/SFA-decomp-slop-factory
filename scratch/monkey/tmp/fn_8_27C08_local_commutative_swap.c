#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_801EF850(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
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
    virtual f32 v13(void *, void ***);
};
typedef struct {
    void * f00;
    u32 f04;
    u32 f08;
    u32 f0C;
    u8 f10;
    u8 pad_11[0x3];
    void * f14;
    void * f18;
    u8 f1C;
    u8 pad_1D[0x3];
    u32 f20;
    u32 f24;
    u32 f28;
} CObj;

extern "C" M2C_UNK fn_8_28ACC(); /* extern */
void *fn_8_3A2C0(void *, void **);                  /* extern */
void *fn_8_3B2C8(void *, void **, s32, void *);     /* extern */
extern "C" M2C_UNK fn_8_3C5B8();             /* extern */
extern "C" M2C_UNK fn_8_42E60(); /* extern */
void *fn_8_4AB4(M2C_UNK);                           /* extern */
extern "C" M2C_UNK fn_8_4E02C();                               /* extern */
void *fn_8_4E0C8(u32, s32);                         /* extern */
extern "C" M2C_UNK fn_8_7634();                /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern "C" M2C_UNK *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern s32 lbl_8_bss_24;
extern "C" M2C_UNK *lbl_8_bss_28;
extern "C" M2C_UNK *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_data_11E4;
__declspec(section ".data") extern M2C_UNK lbl_8_data_128C;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1334;
__declspec(section ".data") extern M2C_UNK lbl_8_data_13A4;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1778;
__declspec(section ".data") extern M2C_UNK lbl_8_data_FF0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

extern "C" void fn_8_27C08(u8 *arg0, u32 arg1, void *arg2, s32 arg3) {
    sp68 * M2C_UNK;
    void **sp64;
    s32 sp54;
    s32 sp50;
    s32 sp4C;
    s32 sp48;
    s32 sp44;
    M2C_UNK *sp40;
    void **sp3C;
    M2C_UNK *sp38;
    void **sp34;
    M2C_UNK *sp30;
    void **sp2C;
    sp28 * M2C_UNK;
    void **sp24;
    void *sp20;
    void *sp1C;
    s32 sp18;
    void *sp14;
    M2C_UNK sp10;
    M2C_UNK spC;
    M2C_UNK **temp_r4_10;
    M2C_UNK **temp_r4_12;
    M2C_UNK **temp_r4_14;
    M2C_UNK **temp_r4_2;
    M2C_UNK **temp_r4_5;
    M2C_UNK **temp_r4_8;
    M2C_UNK *temp_r0_2;
    M2C_UNK *temp_r0_3;
    M2C_UNK *temp_r0_4;
    M2C_UNK *temp_r0_5;
    M2C_UNK *temp_r0_6;
    M2C_UNK *temp_r0_7;
    M2C_UNK *temp_r3_10;
    M2C_UNK *temp_r3_11;
    M2C_UNK *temp_r3_12;
    M2C_UNK *temp_r3_5;
    M2C_UNK *temp_r3_7;
    M2C_UNK *temp_r3_9;
    M2C_UNK *temp_r4;
    M2C_UNK *temp_r4_11;
    M2C_UNK *temp_r4_13;
    M2C_UNK *temp_r4_15;
    M2C_UNK *temp_r4_3;
    M2C_UNK *temp_r4_4;
    M2C_UNK *temp_r4_6;
    M2C_UNK *temp_r4_7;
    M2C_UNK *temp_r4_9;
    M2C_UNK *temp_r5;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 var_f1;
    s32 temp_r5_2;
    s32 temp_r6;
    s32 temp_r7_3;
    s32 temp_r8;
    s32 var_r31;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r6_3;
    s32 var_r6_4;
    s32 var_r6_5;
    s32 var_r6_6;
    u32 temp_r7_2;
    u32 temp_r7_4;
    u32 temp_r7_5;
    u32 temp_r7_6;
    u32 temp_r7_7;
    u32 temp_r7_8;
    u32 var_r3;
    void **temp_r3;
    void **temp_r3_8;
    void *temp_r0;
    void *temp_r3_2;
    void *temp_r3_3;
    u8 *temp_r3_4;
    u8 *temp_r3_6;
    void *temp_r7;
    void *temp_ret;
    void *temp_ret_2;
    u8 *var_r30;

    var_r31 = arg3;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw1;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw2;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw3;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw4;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw5;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw6;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw7;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw8;
    __typeof__(fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */))) __m2c_bw9;
    if (var_r31 >= 0x4000) {
        var_r31 -= 0x4000;
    }
    if (arg1 != 0U) {
        temp_r3 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x148), void ***, 8);
        temp_r3_2 = fn_8_4E0C8(arg1, M2C_FIELD(*temp_r3, s32 (**)(void **), 0x28)(temp_r3));
        sp20 = temp_r3_2;
        var_r30 = (u8 *) 0;
        temp_r0 = M2C_FIELD(temp_r3_2, void **, 0x14);
        sp1C = temp_r0;
        if (temp_r0 != NULL) {
            temp_r3_3 = (void *) (fn_801EF850(M2C_FIELD(fn_8_3A2C0(arg0 + 0x150,(void **)(&sp1C)), u32 *, 0x14), 0U, (u32) &lbl_8_data_13A4, (u32) &lbl_8_data_FF0, 0U));
            var_r30 = (unsigned char *) (temp_r3_3);
            if ((u32) var_r31 < (u32) M2C_FIELD(temp_r3_3, u32 *, 0x24)) {
                var_r3 = *(M2C_FIELD(var_r30, s32 *, 0x28) + (var_r31 * 4));
            } else {
                var_r3 = 0U;
            }
            if (var_r3 != 0U) {
                fn_8_4E02C();
            }
        }
        temp_r3_4 = fn_8_4AB4(0x3C);
        if (temp_r3_4 != NULL) {
            ((CObj *)(temp_r3_4))->f00 = &lbl_8_data_1334;
            ((CObj *)(temp_r3_4))->f00 = &lbl_8_data_128C;
            ((CObj *)(temp_r3_4))->f04 = 0;
            temp_r7 = temp_r3_4 + 0xC;
            ((CObj *)(temp_r3_4))->f00 = &lbl_8_data_11E4;
            ((CObj *)(temp_r3_4))->f08 = 0;
            ((CObj *)(temp_r3_4))->f0C = 0;
            ((CObj *)(temp_r3_4))->f10 = sp8;
            ((CObj *)(temp_r3_4))->f14 = temp_r7;
            ((CObj *)(temp_r3_4))->f00 = &lbl_8_data_1778;
            ((CObj *)(temp_r3_4))->f18 = sp20;
            ((CObj *)(temp_r3_4))->f1C = 1;
            ((CObj *)(temp_r3_4))->f20 = 0;
            ((CObj *)(temp_r3_4))->f24 = 0;
            ((CObj *)(temp_r3_4))->f28 = 0;
            fn_8_42E60(temp_r3_4 + 0x2C, &spC, &sp10, &lbl_8_data_1778, temp_r7, sp8, 0, sp20);
        }
        fn_8_7634(&sp3C, temp_r3_4);
        M2C_FIELD(sp20, void ***, 0x110) = sp3C;
        sp34 = M2C_FIELD(arg0, void ***, 0x16C);
        temp_r4 = M2C_FIELD(arg0, M2C_UNK **, 0x170);
        sp38 = temp_r4;
        if (temp_r4 != NULL) {
            *temp_r4 += 1;
        }
        temp_f1 = M2C_FIELD(*sp3C, f32 (**)(void **, void *, void ***), 0x3C)(sp3C, arg0 + 0x94, &sp34);
        if (sp38 != NULL) {
            temp_r0_2 = *sp38 - 1;
            *sp38 = temp_r0_2;
            if (temp_r0_2 == NULL) {
                if (sp38 != NULL) {
                    temp_r3_5 = sp38 - 0x10;
                    if ((s32) temp_r3_5 & 0xF) {
                        fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else if ((s32) M2C_FIELD(temp_r3_5, s32 *, 0xC) != 0) {
                        fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else if ((sp38 < (u32) lbl_8_bss_10) || (sp38 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else {
                        temp_r4_2 = M2C_FIELD(temp_r3_5, M2C_UNK ***, 4);
                        if (temp_r4_2 != NULL) {
                            *temp_r4_2 = M2C_FIELD(temp_r3_5, M2C_UNK **, 0);
                        }
                        temp_r4_3 = M2C_FIELD(temp_r3_5, M2C_UNK **, 0);
                        if (temp_r4_3 != NULL) {
                            M2C_FIELD(temp_r4_3, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_5, M2C_UNK ***, 4);
                        }
                        if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_5) {
                            lbl_8_bss_2C = M2C_FIELD(temp_r3_5, M2C_UNK **, 0);
                        }
                        temp_r7_2 = M2C_FIELD(temp_r3_5, u32 *, 8);
                        var_r6 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
                        if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                            var_r6 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
                        }
                        if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_5 + var_r6)) {
                            lbl_8_bss_18 = temp_r3_5;
                            lbl_8_bss_1C += var_r6;
                        } else if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                            if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                                M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_5;
                            }
                            M2C_FIELD(temp_r3_5, M2C_UNK ***, 4) = NULL;
                            M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = lbl_8_bss_28;
                            lbl_8_bss_28 = temp_r3_5;
                        } else {
                            M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_2 * 4));
                            *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_5, u32 *, 8) * 4)) = temp_r3_5;
                        }
                    }
                }
                if (sp34 != NULL) {
                    M2C_FIELD(*sp34, M2C_UNK (**)(M2C_UNK), 8)(1);
                }
            }
            sp38 = (M2C_UNK *) 0;
            sp34 = (void **) 0;
        }
        sp30 = sp40;
        sp2C = sp3C;
        if (sp40 != NULL) {
            *sp40 += 1;
        }
        temp_r8 = M2C_FIELD(arg2, s32 *, 0);
        temp_r7_3 = M2C_FIELD(arg2, s32 *, 4);
        temp_r6 = M2C_FIELD(arg2, s32 *, 8);
        sp44 = temp_r8;
        sp48 = temp_r7_3;
        sp4C = temp_r6;
        sp50 = M2C_FIELD(arg2, s32 *, 0xC);
        fn_8_28ACC(&sp54, &sp44, &sp2C, temp_r6, temp_r7_3, temp_r8);
        temp_ret = fn_8_3A2C0(arg0 + 0x150,(void **)(&sp20));
        var_f1 = (*( f32 *)(void *)&(temp_ret));
        temp_r3_6 = temp_ret;
        M2C_FIELD(temp_r3_6, s32 *, 4) = sp54;
        M2C_FIELD(temp_r3_6, s32 *, 8) = sp58;
        M2C_FIELD(temp_r3_6, s32 *, 0xC) = sp5C;
        M2C_FIELD(temp_r3_6, s32 *, 0x10) = sp60;
        if ((u32) (temp_r3_6 + 0x14) != &sp64) {
            temp_r4_4 = M2C_FIELD(temp_r3_6, M2C_UNK **, 0x18);
            if (temp_r4_4 != NULL) {
                temp_r0_3 = *temp_r4_4 - 1;
                *temp_r4_4 = temp_r0_3;
                if (temp_r0_3 == NULL) {
                    temp_r5 = M2C_FIELD(temp_r3_6, M2C_UNK **, 0x18);
                    if (temp_r5 != NULL) {
                        temp_r3_7 = temp_r5 - 0x10;
                        if ((s32) temp_r3_7 & 0xF) {
                            __m2c_bw1 = (fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                            var_f1 = (*( f32 *)(void *)&__m2c_bw1);
                        } else if ((s32) M2C_FIELD(temp_r3_7, s32 *, 0xC) != 0) {
                            __m2c_bw2 = (fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                            var_f1 = (*( f32 *)(void *)&__m2c_bw2);
                        } else if ((temp_r5 < (u32) lbl_8_bss_10) || (temp_r5 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                            __m2c_bw3 = (fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                            var_f1 = (*( f32 *)(void *)&__m2c_bw3);
                        } else {
                            temp_r4_5 = M2C_FIELD(temp_r3_7, M2C_UNK ***, 4);
                            if (temp_r4_5 != NULL) {
                                *temp_r4_5 = M2C_FIELD(temp_r3_7, M2C_UNK **, 0);
                            }
                            temp_r4_6 = M2C_FIELD(temp_r3_7, M2C_UNK **, 0);
                            if (temp_r4_6 != NULL) {
                                M2C_FIELD(temp_r4_6, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_7, M2C_UNK ***, 4);
                            }
                            if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_7) {
                                lbl_8_bss_2C = M2C_FIELD(temp_r3_7, M2C_UNK **, 0);
                            }
                            temp_r7_4 = M2C_FIELD(temp_r3_7, u32 *, 8);
                            var_r6_2 = (1 << (temp_r7_4 + (lbl_8_bss_30 + 1))) + 0x10;
                            if (temp_r7_4 >= (u32) lbl_8_bss_34) {
                                var_r6_2 = ((temp_r7_4 + 0xF) & 0xFFFFFFF0) + 0x10;
                            }
                            if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_7 + var_r6_2)) {
                                lbl_8_bss_18 = temp_r3_7;
                                lbl_8_bss_1C += var_r6_2;
                            } else if (temp_r7_4 >= (u32) lbl_8_bss_34) {
                                if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                                    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_7;
                                }
                                M2C_FIELD(temp_r3_7, M2C_UNK ***, 4) = NULL;
                                M2C_FIELD(temp_r3_7, M2C_UNK **, 0) = lbl_8_bss_28;
                                lbl_8_bss_28 = temp_r3_7;
                            } else {
                                M2C_FIELD(temp_r3_7, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_4 * 4));
                                *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_7, u32 *, 8) * 4)) = temp_r3_7;
                            }
                        }
                    }
                    temp_r3_8 = M2C_FIELD(temp_r3_6, void ***, 0x14);
                    if (temp_r3_8 != NULL) {
                        var_f1 = M2C_FIELD(*temp_r3_8, f32 (**)(M2C_UNK), 8)(1);
                    }
                }
                M2C_FIELD(temp_r3_6, M2C_UNK **, 0x18) = NULL;
                M2C_FIELD(temp_r3_6, void ***, 0x14) = NULL;
            }
            M2C_FIELD(temp_r3_6, void ***, 0x14) = sp64;
            M2C_FIELD(temp_r3_6, M2C_UNK **, 0x18) = sp68;
            temp_r4_7 = M2C_FIELD(temp_r3_6, M2C_UNK **, 0x18);
            if (temp_r4_7 != NULL) {
                *temp_r4_7 += 1;
            }
        }
        if ((&sp64 != NULL) && (sp68 != NULL)) {
            temp_r0_4 = *sp68 - 1;
            *sp68 = temp_r0_4;
            if (temp_r0_4 == NULL) {
                if (sp68 != NULL) {
                    temp_r3_9 = sp68 - 0x10;
                    if ((s32) temp_r3_9 & 0xF) {
                        __m2c_bw4 = (fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                        var_f1 = (*( f32 *)(void *)&__m2c_bw4);
                    } else if ((s32) M2C_FIELD(temp_r3_9, s32 *, 0xC) != 0) {
                        __m2c_bw5 = (fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                        var_f1 = (*( f32 *)(void *)&__m2c_bw5);
                    } else if ((sp68 < (u32) lbl_8_bss_10) || (sp68 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        __m2c_bw6 = (fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                        var_f1 = (*( f32 *)(void *)&__m2c_bw6);
                    } else {
                        temp_r4_8 = M2C_FIELD(temp_r3_9, M2C_UNK ***, 4);
                        if (temp_r4_8 != NULL) {
                            *temp_r4_8 = M2C_FIELD(temp_r3_9, M2C_UNK **, 0);
                        }
                        temp_r4_9 = M2C_FIELD(temp_r3_9, M2C_UNK **, 0);
                        if (temp_r4_9 != NULL) {
                            M2C_FIELD(temp_r4_9, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_9, M2C_UNK ***, 4);
                        }
                        if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_9) {
                            lbl_8_bss_2C = M2C_FIELD(temp_r3_9, M2C_UNK **, 0);
                        }
                        temp_r7_5 = M2C_FIELD(temp_r3_9, u32 *, 8);
                        var_r6_3 = (1 << (temp_r7_5 + (lbl_8_bss_30 + 1))) + 0x10;
                        if (temp_r7_5 >= (u32) lbl_8_bss_34) {
                            var_r6_3 = ((temp_r7_5 + 0xF) & 0xFFFFFFF0) + 0x10;
                        }
                        if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_9 + var_r6_3)) {
                            lbl_8_bss_18 = temp_r3_9;
                            lbl_8_bss_1C += var_r6_3;
                        } else if (temp_r7_5 >= (u32) lbl_8_bss_34) {
                            if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                                M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_9;
                            }
                            M2C_FIELD(temp_r3_9, M2C_UNK ***, 4) = NULL;
                            M2C_FIELD(temp_r3_9, M2C_UNK **, 0) = lbl_8_bss_28;
                            lbl_8_bss_28 = temp_r3_9;
                        } else {
                            M2C_FIELD(temp_r3_9, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_5 * 4));
                            *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_9, u32 *, 8) * 4)) = temp_r3_9;
                        }
                    }
                }
                if (sp64 != NULL) {
                    var_f1 = M2C_FIELD(*sp64, f32 (**)(M2C_UNK), 8)(1);
                }
            }
            sp68 = (M2C_UNK *) 0;
            sp64 = (void **) 0;
        }
        if (sp30 != NULL) {
            temp_r0_5 = *sp30 - 1;
            *sp30 = temp_r0_5;
            if (temp_r0_5 == NULL) {
                if (sp30 != NULL) {
                    temp_r3_10 = sp30 - 0x10;
                    if ((s32) temp_r3_10 & 0xF) {
                        __m2c_bw7 = (fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                        var_f1 = (*( f32 *)(void *)&__m2c_bw7);
                    } else if ((s32) M2C_FIELD(temp_r3_10, s32 *, 0xC) != 0) {
                        __m2c_bw8 = (fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                        var_f1 = (*( f32 *)(void *)&__m2c_bw8);
                    } else if ((sp30 < (u32) lbl_8_bss_10) || (sp30 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        __m2c_bw9 = (fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                        var_f1 = (*( f32 *)(void *)&__m2c_bw9);
                    } else {
                        temp_r4_10 = M2C_FIELD(temp_r3_10, M2C_UNK ***, 4);
                        if (temp_r4_10 != NULL) {
                            *temp_r4_10 = M2C_FIELD(temp_r3_10, M2C_UNK **, 0);
                        }
                        temp_r4_11 = M2C_FIELD(temp_r3_10, M2C_UNK **, 0);
                        if (temp_r4_11 != NULL) {
                            M2C_FIELD(temp_r4_11, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_10, M2C_UNK ***, 4);
                        }
                        if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_10) {
                            lbl_8_bss_2C = M2C_FIELD(temp_r3_10, M2C_UNK **, 0);
                        }
                        temp_r7_6 = M2C_FIELD(temp_r3_10, u32 *, 8);
                        var_r6_4 = (1 << (temp_r7_6 + (lbl_8_bss_30 + 1))) + 0x10;
                        if (temp_r7_6 >= (u32) lbl_8_bss_34) {
                            var_r6_4 = ((temp_r7_6 + 0xF) & 0xFFFFFFF0) + 0x10;
                        }
                        if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_10 + var_r6_4)) {
                            lbl_8_bss_18 = temp_r3_10;
                            lbl_8_bss_1C += var_r6_4;
                        } else if (temp_r7_6 >= (u32) lbl_8_bss_34) {
                            if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                                M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_10;
                            }
                            M2C_FIELD(temp_r3_10, M2C_UNK ***, 4) = NULL;
                            M2C_FIELD(temp_r3_10, M2C_UNK **, 0) = lbl_8_bss_28;
                            lbl_8_bss_28 = temp_r3_10;
                        } else {
                            M2C_FIELD(temp_r3_10, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_6 * 4));
                            *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_10, u32 *, 8) * 4)) = temp_r3_10;
                        }
                    }
                }
                if (sp2C != NULL) {
                    var_f1 = M2C_FIELD(*sp2C, f32 (**)(M2C_UNK), 8)(1);
                }
            }
            sp30 = (M2C_UNK *) 0;
            sp2C = (void **) 0;
        }
        if (sp1C != NULL) {
            sp28 = sp40;
            sp24 = sp3C;
            if (sp40 != NULL) {
                *sp40 += 1;
            }
            temp_f1_2 = ((CUnit *)(var_r30))->v13(arg2,&sp24);
            if (sp28 != NULL) {
                temp_r0_6 = *sp28 - 1;
                *sp28 = temp_r0_6;
                if (temp_r0_6 == NULL) {
                    if (sp28 != NULL) {
                        temp_r3_11 = sp28 - 0x10;
                        if ((s32) temp_r3_11 & 0xF) {
                            fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                        } else if ((s32) M2C_FIELD(temp_r3_11, s32 *, 0xC) != 0) {
                            fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                        } else if ((sp28 < (u32) lbl_8_bss_10) || (sp28 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                            fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                        } else {
                            temp_r4_12 = M2C_FIELD(temp_r3_11, M2C_UNK ***, 4);
                            if (temp_r4_12 != NULL) {
                                *temp_r4_12 = M2C_FIELD(temp_r3_11, M2C_UNK **, 0);
                            }
                            temp_r4_13 = M2C_FIELD(temp_r3_11, M2C_UNK **, 0);
                            if (temp_r4_13 != NULL) {
                                M2C_FIELD(temp_r4_13, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_11, M2C_UNK ***, 4);
                            }
                            if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_11) {
                                lbl_8_bss_2C = M2C_FIELD(temp_r3_11, M2C_UNK **, 0);
                            }
                            temp_r7_7 = M2C_FIELD(temp_r3_11, u32 *, 8);
                            var_r6_5 = (1 << (temp_r7_7 + (lbl_8_bss_30 + 1))) + 0x10;
                            if (temp_r7_7 >= (u32) lbl_8_bss_34) {
                                var_r6_5 = ((temp_r7_7 + 0xF) & 0xFFFFFFF0) + 0x10;
                            }
                            if ((M2C_UNK *) lbl_8_bss_18 == (void *) (var_r6_5 + temp_r3_11)) {
                                lbl_8_bss_18 = temp_r3_11;
                                lbl_8_bss_1C += var_r6_5;
                            } else if (temp_r7_7 >= (u32) lbl_8_bss_34) {
                                if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                                    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_11;
                                }
                                M2C_FIELD(temp_r3_11, M2C_UNK ***, 4) = NULL;
                                M2C_FIELD(temp_r3_11, M2C_UNK **, 0) = lbl_8_bss_28;
                                lbl_8_bss_28 = temp_r3_11;
                            } else {
                                M2C_FIELD(temp_r3_11, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_7 * 4));
                                *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_11, u32 *, 8) * 4)) = temp_r3_11;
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
            sp14 = sp20;
            if ((u32) var_r31 >= (u32) M2C_FIELD(var_r30, u32 *, 0x24)) {
                sp18 = 0;
                fn_8_3C5B8(var_r30 + 0x20, var_r31 + 1, &sp18);
            }
            temp_r5_2 = M2C_FIELD(var_r30, s32 *, 0x28);
            *(temp_r5_2 + (var_r31 * 4)) = sp14;
            temp_ret_2 = fn_8_3B2C8(var_r30 + 0x2C,(void **)(&sp14),temp_r5_2,(void *)(sp14));
            var_f1 = (*( f32 *)(void *)&(temp_ret_2));
            M2C_FIELD(temp_ret_2, s32 *, 4) = var_r31;
        }
        if (sp40 != NULL) {
            temp_r0_7 = *sp40 - 1;
            *sp40 = temp_r0_7;
            if (temp_r0_7 == NULL) {
                if (sp40 != NULL) {
                    temp_r3_12 = sp40 - 0x10;
                    if ((s32) temp_r3_12 & 0xF) {
                        fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else if ((s32) M2C_FIELD(temp_r3_12, s32 *, 0xC) != 0) {
                        fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else if ((sp40 < (u32) lbl_8_bss_10) || (sp40 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else {
                        temp_r4_14 = M2C_FIELD(temp_r3_12, M2C_UNK ***, 4);
                        if (temp_r4_14 != NULL) {
                            *temp_r4_14 = M2C_FIELD(temp_r3_12, M2C_UNK **, 0);
                        }
                        temp_r4_15 = M2C_FIELD(temp_r3_12, M2C_UNK **, 0);
                        if (temp_r4_15 != NULL) {
                            M2C_FIELD(temp_r4_15, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_12, M2C_UNK ***, 4);
                        }
                        if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_12) {
                            lbl_8_bss_2C = M2C_FIELD(temp_r3_12, M2C_UNK **, 0);
                        }
                        temp_r7_8 = M2C_FIELD(temp_r3_12, u32 *, 8);
                        var_r6_6 = (1 << (temp_r7_8 + (lbl_8_bss_30 + 1))) + 0x10;
                        if (temp_r7_8 >= (u32) lbl_8_bss_34) {
                            var_r6_6 = ((temp_r7_8 + 0xF) & 0xFFFFFFF0) + 0x10;
                        }
                        if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_12 + var_r6_6)) {
                            lbl_8_bss_18 = temp_r3_12;
                            lbl_8_bss_1C += var_r6_6;
                        } else if (temp_r7_8 >= (u32) lbl_8_bss_34) {
                            if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                                M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_12;
                            }
                            M2C_FIELD(temp_r3_12, M2C_UNK ***, 4) = NULL;
                            M2C_FIELD(temp_r3_12, M2C_UNK **, 0) = lbl_8_bss_28;
                            lbl_8_bss_28 = temp_r3_12;
                        } else {
                            M2C_FIELD(temp_r3_12, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_8 * 4));
                            *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_12, u32 *, 8) * 4)) = temp_r3_12;
                        }
                    }
                }
                if (sp3C != NULL) {
                    M2C_FIELD(*sp3C, M2C_UNK (**)(M2C_UNK), 8)(1);
                }
            }
            sp40 = (M2C_UNK *) 0;
            sp3C = (void **) 0;
        }
    }
}
