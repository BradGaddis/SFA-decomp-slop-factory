#include "types.h"




extern "C" M2C_UNK sp10(void);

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
    virtual f32 v13(s32, void ***);
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual M2C_UNK v41(void *);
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
    u32 f1C;
    u32 f20;
    u32 f24;
    u32 f28;
} CObj;

extern "C" M2C_UNK fn_8_3B7DC(); /* extern */
extern "C" M2C_UNK fn_8_3C03C(void *, M2C_UNK, void *, M2C_UNK); /* extern */
extern "C" M2C_UNK fn_8_3C618();                 /* extern */
extern "C" f32 fn_8_4131C();    /* extern */
void *fn_8_4AB4(M2C_UNK);                           /* extern */
extern "C" M2C_UNK fn_8_7634();                /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern "C" M2C_UNK *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern s32 lbl_8_bss_24;
extern "C" lbl_8_bss_28 * M2C_UNK;
extern "C" M2C_UNK *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1124;
__declspec(section ".data") extern M2C_UNK lbl_8_data_11E4;
__declspec(section ".data") extern M2C_UNK lbl_8_data_128C;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1334;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1A6C;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

extern "C" void fn_8_16BE0(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, void *arg4) {
    s32 sp50;
    s32 sp4C;
    s32 sp48;
    void *sp44;
    M2C_UNK *sp40;
    void **sp3C;
    M2C_UNK *sp38;
    void **sp34;
    M2C_UNK *sp30;
    void **sp2C;
    M2C_UNK *sp28;
    void **sp24;
    s32 sp20;
    s32 sp1C;
    M2C_UNK sp18;
    M2C_UNK **temp_r4_2;
    M2C_UNK **temp_r4_4;
    M2C_UNK **temp_r4_6;
    M2C_UNK **temp_r4_8;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r0_2;
    M2C_UNK *temp_r0_3;
    M2C_UNK *temp_r0_4;
    M2C_UNK *temp_r3_4;
    M2C_UNK *temp_r3_5;
    M2C_UNK *temp_r3_6;
    M2C_UNK *temp_r3_8;
    M2C_UNK *temp_r4_3;
    M2C_UNK *temp_r4_5;
    M2C_UNK *temp_r4_7;
    M2C_UNK *temp_r4_9;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    s32 temp_r4;
    s32 var_r26;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r6_3;
    s32 var_r6_4;
    u32 temp_r7_2;
    u32 temp_r7_3;
    u32 temp_r7_4;
    u32 temp_r7_5;
    u8 temp_r5_2;
    u8 temp_r7;
    void **temp_r3_7;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    void *temp_r5;
    u8 *var_r28;

    var_r28 = (unsigned char *) (arg4);
    temp_r3 = (unsigned char *) (fn_8_4AB4(0x2C));
    if (temp_r3 != NULL) {
        ((CObj *)(temp_r3))->f00 = &lbl_8_data_1334;
        ((CObj *)(temp_r3))->f00 = &lbl_8_data_128C;
        ((CObj *)(temp_r3))->f04 = 0;
        temp_r5 = temp_r3 + 0xC;
        ((CObj *)(temp_r3))->f00 = &lbl_8_data_11E4;
        ((CObj *)(temp_r3))->f08 = 0;
        ((CObj *)(temp_r3))->f0C = 0;
        ((CObj *)(temp_r3))->f10 = (unsigned char) (sp10);
        ((CObj *)(temp_r3))->f14 = temp_r5;
        ((CObj *)(temp_r3))->f00 = &lbl_8_data_1A6C;
        ((CObj *)(temp_r3))->f18 = arg0;
        ((CObj *)(temp_r3))->f1C = arg1;
        ((CObj *)(temp_r3))->f20 = 0;
        ((CObj *)(temp_r3))->f24 = 0U;
        ((CObj *)(temp_r3))->f28 = 0;
        fn_8_3C03C(temp_r3 + 0x20, arg3, temp_r5, sp10, &lbl_8_data_11E4, 0);
        var_r26 = 0;
loop_3:
        if (var_r26 < arg3) {
            temp_r5_2 = M2C_FIELD(var_r28, u8 *, 2);
            temp_r4 = (M2C_FIELD(var_r28, u8 *, 0) & ~0xFF00) | ((M2C_FIELD(var_r28, u8 *, 1) << 8) & 0xFF00);
            temp_r7 = M2C_FIELD(var_r28, u8 *, 3);
            var_r28 += 4;
            sp20 = (((temp_r4 & ~0xFF0000) | ((temp_r5_2 << 0x10) & 0xFF0000)) & ~0xFF000000) | (temp_r7 << 0x18);
            fn_8_3B7DC(temp_r3 + 0x20, ((CObj *)(temp_r3))->f28 + (((CObj *)(temp_r3))->f24 * 4), 1, &sp20, temp_r7);
            var_r26 += 1;
            goto loop_3;
        }
    }
    temp_r3_2 = fn_8_4AB4(0x38);
    if (temp_r3_2 != NULL) {
        M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = &lbl_8_data_1334;
        M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = &lbl_8_data_128C;
        M2C_FIELD(temp_r3_2, s32 *, 4) = 0;
        M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = &lbl_8_data_11E4;
        M2C_FIELD(temp_r3_2, s32 *, 8) = 0;
        M2C_FIELD(temp_r3_2, s32 *, 0xC) = 0;
        M2C_FIELD(temp_r3_2, u8 *, 0x10) = spC;
        M2C_FIELD(temp_r3_2, void **, 0x14) = (void *) (temp_r3_2 + 0xC);
        M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = &lbl_8_data_1124;
        M2C_FIELD(temp_r3_2, s32 *, 0x18) = 0;
        M2C_FIELD(temp_r3_2, s32 *, 0x1C) = 0;
        M2C_FIELD(temp_r3_2, u8 *, 0x20) = sp14;
        M2C_FIELD(temp_r3_2, void **, 0x24) = (void *) (temp_r3_2 + 0x1C);
    }
    ((CUnit *)(temp_r3_2))->v41(arg0);
    temp_r3_3 = fn_8_4AB4(0x2C);
    if (temp_r3_3 != NULL) {
        M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = &lbl_8_data_1334;
        M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = &lbl_8_data_128C;
        M2C_FIELD(temp_r3_3, s32 *, 4) = 0;
        M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = &lbl_8_data_11E4;
        M2C_FIELD(temp_r3_3, s32 *, 8) = 0;
        M2C_FIELD(temp_r3_3, s32 *, 0xC) = 0;
        M2C_FIELD(temp_r3_3, u8 *, 0x10) = sp8;
        M2C_FIELD(temp_r3_3, void **, 0x14) = (void *) (temp_r3_3 + 0xC);
        M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = &lbl_8_data_1A6C;
        M2C_FIELD(temp_r3_3, void **, 0x18) = (void *) ((CObj *)(temp_r3))->f18;
        M2C_FIELD(temp_r3_3, s32 *, 0x1C) = (s32) ((CObj *)(temp_r3))->f1C;
        M2C_FIELD(temp_r3_3, s32 *, 0x20) = 0;
        M2C_FIELD(temp_r3_3, s32 *, 0x24) = 0;
        M2C_FIELD(temp_r3_3, s32 *, 0x28) = 0;
        if ((u32) ((CObj *)(temp_r3))->f24 != 0) {
            fn_8_3C618(temp_r3_3 + 0x20, temp_r3 + 0x20);
        }
    }
    fn_8_7634(&sp3C, temp_r3_3);
    temp_f1 = ((CUnit *)(temp_r3_2))->v13(arg0 + 0x84,&sp3C);
    if (sp40 != NULL) {
        temp_r0 = *sp40 - 1;
        *sp40 = temp_r0;
        if (temp_r0 == NULL) {
            if (sp40 != NULL) {
                temp_r3_4 = sp40 - 0x10;
                if ((s32) temp_r3_4 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((s32) M2C_FIELD(temp_r3_4, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((sp40 < (u32) lbl_8_bss_10) || (sp40 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else {
                    temp_r4_2 = M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
                    if (temp_r4_2 != NULL) {
                        *temp_r4_2 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
                    }
                    temp_r4_3 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
                    if (temp_r4_3 != NULL) {
                        M2C_FIELD(temp_r4_3, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
                    }
                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_4) {
                        lbl_8_bss_2C = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
                    }
                    temp_r7_2 = M2C_FIELD(temp_r3_4, u32 *, 8);
                    var_r6 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                        var_r6 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_4 + var_r6)) {
                        lbl_8_bss_18 = temp_r3_4;
                        lbl_8_bss_1C += var_r6;
                    } else if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                        if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_4;
                        }
                        M2C_FIELD(temp_r3_4, M2C_UNK ***, 4) = NULL;
                        M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_4;
                    } else {
                        M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_2 * 4));
                        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_4, u32 *, 8) * 4)) = temp_r3_4;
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
    fn_8_7634(&sp34, temp_r3_2);
    temp_f1_2 = ((CUnit *)(temp_r3))->v13(arg0 + 0x74,&sp34);
    if (sp38 != NULL) {
        temp_r0_2 = *sp38 - 1;
        *sp38 = temp_r0_2;
        if (temp_r0_2 == NULL) {
            if (sp38 != NULL) {
                temp_r3_5 = sp38 - 0x10;
                if ((s32) temp_r3_5 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((s32) M2C_FIELD(temp_r3_5, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((sp38 < (u32) lbl_8_bss_10) || (sp38 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else {
                    temp_r4_4 = M2C_FIELD(temp_r3_5, M2C_UNK ***, 4);
                    if (temp_r4_4 != NULL) {
                        *temp_r4_4 = M2C_FIELD(temp_r3_5, M2C_UNK **, 0);
                    }
                    temp_r4_5 = M2C_FIELD(temp_r3_5, M2C_UNK **, 0);
                    if (temp_r4_5 != NULL) {
                        M2C_FIELD(temp_r4_5, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_5, M2C_UNK ***, 4);
                    }
                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_5) {
                        lbl_8_bss_2C = M2C_FIELD(temp_r3_5, M2C_UNK **, 0);
                    }
                    temp_r7_3 = M2C_FIELD(temp_r3_5, u32 *, 8);
                    var_r6_2 = (1 << (temp_r7_3 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                        var_r6_2 = ((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_5 + var_r6_2)) {
                        lbl_8_bss_18 = temp_r3_5;
                        lbl_8_bss_1C += var_r6_2;
                    } else if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                        if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_5;
                        }
                        M2C_FIELD(temp_r3_5, M2C_UNK ***, 4) = NULL;
                        M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_5;
                    } else {
                        M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_3 * 4));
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
    if (arg2 == -1) {
        fn_8_7634(&sp2C, temp_r3);
        sp1C = arg0 + 0x138;
        temp_f1_3 = fn_8_4131C(&sp18, arg0 + 0x134, &sp1C, &sp2C);
        if (sp30 != NULL) {
            temp_r0_3 = *sp30 - 1;
            *sp30 = temp_r0_3;
            if (temp_r0_3 == NULL) {
                if (sp30 != NULL) {
                    temp_r3_6 = sp30 - 0x10;
                    if ((s32) temp_r3_6 & 0xF) {
                        fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else if ((s32) M2C_FIELD(temp_r3_6, s32 *, 0xC) != 0) {
                        fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else if ((sp30 < (u32) lbl_8_bss_10) || (sp30 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else {
                        temp_r4_6 = M2C_FIELD(temp_r3_6, M2C_UNK ***, 4);
                        if (temp_r4_6 != NULL) {
                            *temp_r4_6 = M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
                        }
                        temp_r4_7 = M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
                        if (temp_r4_7 != NULL) {
                            M2C_FIELD(temp_r4_7, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_6, M2C_UNK ***, 4);
                        }
                        if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_6) {
                            lbl_8_bss_2C = M2C_FIELD(temp_r3_6, M2C_UNK **, 0);
                        }
                        temp_r7_4 = M2C_FIELD(temp_r3_6, u32 *, 8);
                        var_r6_3 = (1 << (temp_r7_4 + (lbl_8_bss_30 + 1))) + 0x10;
                        if (temp_r7_4 >= (u32) lbl_8_bss_34) {
                            var_r6_3 = ((temp_r7_4 + 0xF) & 0xFFFFFFF0) + 0x10;
                        }
                        if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_6 + var_r6_3)) {
                            lbl_8_bss_18 = temp_r3_6;
                            lbl_8_bss_1C += var_r6_3;
                        } else if (temp_r7_4 >= (u32) lbl_8_bss_34) {
                            if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                                M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_6;
                            }
                            M2C_FIELD(temp_r3_6, M2C_UNK ***, 4) = NULL;
                            M2C_FIELD(temp_r3_6, M2C_UNK **, 0) = lbl_8_bss_28;
                            lbl_8_bss_28 = temp_r3_6;
                        } else {
                            M2C_FIELD(temp_r3_6, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_4 * 4));
                            *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_6, u32 *, 8) * 4)) = temp_r3_6;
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
    } else {
        fn_8_7634(&sp24, temp_r3);
        sp44 = arg0;
        sp48 = arg2;
        sp4C = 0;
        sp50 = 0;
        temp_r3_7 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x148), void ***, 8);
        temp_f1_4 = M2C_FIELD(*temp_r3_7, f32 (**)(void **, void **, void ***), 0x3C)(temp_r3_7, &sp44, &sp24);
        if (sp28 != NULL) {
            temp_r0_4 = *sp28 - 1;
            *sp28 = temp_r0_4;
            if (temp_r0_4 == NULL) {
                if (sp28 != NULL) {
                    temp_r3_8 = sp28 - 0x10;
                    if ((s32) temp_r3_8 & 0xF) {
                        fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1_4, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else if ((s32) M2C_FIELD(temp_r3_8, s32 *, 0xC) != 0) {
                        fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1_4, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else if ((sp28 < (u32) lbl_8_bss_10) || (sp28 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1_4, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else {
                        temp_r4_8 = M2C_FIELD(temp_r3_8, M2C_UNK ***, 4);
                        if (temp_r4_8 != NULL) {
                            *temp_r4_8 = M2C_FIELD(temp_r3_8, M2C_UNK **, 0);
                        }
                        temp_r4_9 = M2C_FIELD(temp_r3_8, M2C_UNK **, 0);
                        if (temp_r4_9 != NULL) {
                            M2C_FIELD(temp_r4_9, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_8, M2C_UNK ***, 4);
                        }
                        if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_8) {
                            lbl_8_bss_2C = M2C_FIELD(temp_r3_8, M2C_UNK **, 0);
                        }
                        temp_r7_5 = M2C_FIELD(temp_r3_8, u32 *, 8);
                        var_r6_4 = (1 << (temp_r7_5 + (lbl_8_bss_30 + 1))) + 0x10;
                        if (temp_r7_5 >= (u32) lbl_8_bss_34) {
                            var_r6_4 = ((temp_r7_5 + 0xF) & 0xFFFFFFF0) + 0x10;
                        }
                        if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_8 + var_r6_4)) {
                            lbl_8_bss_18 = temp_r3_8;
                            lbl_8_bss_1C += var_r6_4;
                        } else if (temp_r7_5 >= (u32) lbl_8_bss_34) {
                            if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                                M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_8;
                            }
                            M2C_FIELD(temp_r3_8, M2C_UNK ***, 4) = NULL;
                            M2C_FIELD(temp_r3_8, M2C_UNK **, 0) = lbl_8_bss_28;
                            lbl_8_bss_28 = temp_r3_8;
                        } else {
                            M2C_FIELD(temp_r3_8, M2C_UNK **, 0) = *(lbl_8_bss_24 + (temp_r7_5 * 4));
                            *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_8, u32 *, 8) * 4)) = temp_r3_8;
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
    }
}
