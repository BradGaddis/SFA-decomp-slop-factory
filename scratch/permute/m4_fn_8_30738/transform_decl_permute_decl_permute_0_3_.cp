#include "types.h"




#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_801F75F0(M2C_UNK, M2C_UNK);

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
    virtual f32 v12(void ***, s32);
    virtual void v13();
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
    virtual void v41();
    virtual f32 v42(void *, void *, M2C_UNK, void *);
};

extern "C" M2C_UNK fn_8_3B174(void *, void *, M2C_UNK);           /* extern */
extern "C" f32 fn_8_7634(void *, M2C_UNK);                     /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern "C" void *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern u8 lbl_8_bss_24[];
extern "C" void *lbl_8_bss_28;
extern "C" void *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

extern "C" void fn_8_30738(void *arg0, u8 *arg1, s32 arg2, s32 arg3) {
    s32 *sp18;
    void **sp14;
    void *sp8;
    void **spC;
    s32 *sp10;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    s32 *temp_r4_3;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    u32 temp_r7;
    u32 temp_r7_2;
    u32 temp_r7_3;
    u32 temp_r7_4;
    void **temp_r4;
    void **temp_r4_4;
    void **temp_r4_6;
    void **temp_r4_8;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    void *temp_r4_2;
    void *temp_r4_5;
    void *temp_r4_7;
    void *temp_r4_9;
    s32 phi_r6;
    f32 phi_f1;
    s32 phi_r6_2;
    s32 phi_r6_3;
    s32 phi_r6_4;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    temp_f1 = ((CUnit *)(arg1))->v12(&spC,arg3);
    sp18 = sp10;
    sp14 = spC;
    phi_f1 = temp_f1;
    if (sp10 != NULL) {
        *sp10 += 1;
    }
    if (sp10 != NULL) {
        temp_r0 = *sp10 - 1;
        *sp10 = temp_r0;
        if (temp_r0 == 0) {
            if (sp10 != NULL) {
                temp_r3 = (unsigned char *) (sp10 - 0x10);
                if ((s32) temp_r3 & 0xF) {
                    __m2c_bw1 = (fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1));
                    phi_f1 = (*( f32 *)(void *)&__m2c_bw1);
                } else if ((s32) M2C_FIELD(temp_r3, s32 *, 0xC) != 0) {
                    __m2c_bw2 = (fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1));
                    phi_f1 = (*( f32 *)(void *)&__m2c_bw2);
                } else if (((unsigned int) (u32) sp10 < (u32) lbl_8_bss_10) || ((unsigned int) (u32) sp10 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    __m2c_bw3 = (fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1));
                    phi_f1 = (*( f32 *)(void *)&__m2c_bw3);
                } else {
                    temp_r4 = M2C_FIELD(temp_r3, void ***, 4);
                    if (temp_r4 != NULL) {
                        *temp_r4 = M2C_FIELD(temp_r3, void **, 0);
                    }
                    temp_r4_2 = M2C_FIELD(temp_r3, void **, 0);
                    if (temp_r4_2 != NULL) {
                        M2C_FIELD(temp_r4_2, void ***, 4) = (void **) M2C_FIELD(temp_r3, void ***, 4);
                    }
                    if ((void *) lbl_8_bss_2C == temp_r3) {
                        lbl_8_bss_2C = M2C_FIELD(temp_r3, void **, 0);
                    }
                    temp_r7 = M2C_FIELD(temp_r3, u32 *, 8);
                    phi_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7 >= (u32) lbl_8_bss_34) {
                        phi_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((void *) lbl_8_bss_18 == (void *) (temp_r3 + phi_r6)) {
                        lbl_8_bss_18 = temp_r3;
                        lbl_8_bss_1C += phi_r6;
                    } else if (temp_r7 >= (u32) lbl_8_bss_34) {
                        if ((void *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3;
                        }
                        M2C_FIELD(temp_r3, void ***, 4) = (void **) (NULL);
                        M2C_FIELD(temp_r3, void **, 0) = (void *) lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3;
                    } else {
                        M2C_FIELD(temp_r3, void **, 0) = (void *) M2C_FIELD(lbl_8_bss_24 + (temp_r7 * 4), M2C_UNK *, 0);
                        *(lbl_8_bss_24 + (M2C_FIELD((u32) temp_r3, u32 *, 8) * 4)) = (unsigned char) (temp_r3);
                    }
                }
            }
            if (spC != NULL) {
                phi_f1 = M2C_FIELD(*spC, f32 (**)(M2C_UNK), 8)(1);
            }
        }
        sp10 = (s32 *) 0;
        spC = (void **) 0;
    }
    if (sp14 != NULL) {
        M2C_FIELD(arg0, void ***, 0) = sp14;
        M2C_FIELD(arg0, s32 **, 4) = sp18;
        temp_r4_3 = M2C_FIELD(arg0, s32 **, 4);
        if (temp_r4_3 != NULL) {
            *temp_r4_3 += 1;
        }
        if (sp18 != NULL) {
            temp_r0_2 = *sp18 - 1;
            *sp18 = temp_r0_2;
            if (temp_r0_2 == 0) {
                if (sp18 != NULL) {
                    temp_r3_2 = (unsigned char *) (sp18 - 0x10);
                    if ((s32) temp_r3_2 & 0xF) {
                        fn_801F75F0((u32) &lbl_8_rodata_304, phi_f1);
                    } else if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xC) != 0) {
                        fn_801F75F0((u32) &lbl_8_rodata_330, phi_f1);
                    } else if (((unsigned int) (u32) sp18 < (u32) (unsigned int) lbl_8_bss_10) || ((u32) sp18 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        fn_801F75F0((u32) &lbl_8_rodata_364, phi_f1);
                    } else {
                        temp_r4_4 = M2C_FIELD(temp_r3_2, void ***, 4);
                        if (temp_r4_4 != NULL) {
                            *temp_r4_4 = M2C_FIELD(temp_r3_2, void **, 0);
                        }
                        temp_r4_5 = M2C_FIELD(temp_r3_2, void **, 0);
                        if (temp_r4_5 != NULL) {
                            M2C_FIELD(temp_r4_5, void ***, 4) = (void **) M2C_FIELD(temp_r3_2, void ***, 4);
                        }
                        if ((void *) lbl_8_bss_2C == temp_r3_2) {
                            lbl_8_bss_2C = M2C_FIELD(temp_r3_2, void **, 0);
                        }
                        temp_r7_2 = M2C_FIELD(temp_r3_2, u32 *, 8);
                        phi_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
                        if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                            phi_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
                        }
                        if ((void *) lbl_8_bss_18 == (void *) (temp_r3_2 + phi_r6_2)) {
                            lbl_8_bss_18 = temp_r3_2;
                            lbl_8_bss_1C += phi_r6_2;
                        } else if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                            if ((void *) lbl_8_bss_28 != NULL) {
                                M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3_2;
                            }
                            M2C_FIELD(temp_r3_2, void ***, 4) = (void **) (NULL);
                            M2C_FIELD(temp_r3_2, void **, 0) = (void *) lbl_8_bss_28;
                            lbl_8_bss_28 = temp_r3_2;
                        } else {
                            M2C_FIELD(temp_r3_2, void **, 0) = (void *) M2C_FIELD(lbl_8_bss_24 + (temp_r7_2 * 4), M2C_UNK *, 0);
                            *(lbl_8_bss_24 + (M2C_FIELD((u32) temp_r3_2, u32 *, 8) * 4)) = (unsigned char) (temp_r3_2);
                        }
                    }
                }
                if (sp14 != NULL) {
                    M2C_FIELD(*sp14, M2C_UNK (**)(M2C_UNK), 8)(1);
                }
            }
            sp18 = (s32 *) 0;
            sp14 = (void **) 0;
        }
    } else {
        fn_8_3B174((void *)(&sp8),(void *)((void *)(M2C_UNK)(arg1 + 0x18)),arg3);
        if ((sp8 != (void *) (arg1 + 0x1C)) && ((s32) M2C_FIELD(M2C_FIELD(sp8, void **, 0x1C), s32 *, 4) != 2)) {
            M2C_FIELD(arg1, s32 *, 0x2C) = arg2;
            M2C_FIELD(arg1, s32 *, 0x30) = 0;
            temp_f1_2 = ((CUnit *)(arg1))->v42(arg0,arg1,0,M2C_FIELD(sp8, void **, 0x1C));
            if (sp18 != NULL) {
                temp_r0_3 = *sp18 - 1;
                *sp18 = temp_r0_3;
                if (temp_r0_3 == 0) {
                    if (sp18 != NULL) {
                        temp_r3_3 = (unsigned char *) (sp18 - 0x10);
                        if ((s32) temp_r3_3 & 0xF) {
                            fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1_2);
                        } else if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0xC) != 0) {
                            fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1_2);
                        } else if (((unsigned int) (u32) sp18 < (u32) (unsigned int) lbl_8_bss_10) || ((u32) sp18 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                            fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1_2);
                        } else {
                            temp_r4_6 = M2C_FIELD(temp_r3_3, void ***, 4);
                            if (temp_r4_6 != NULL) {
                                *temp_r4_6 = M2C_FIELD(temp_r3_3, void **, 0);
                            }
                            temp_r4_7 = M2C_FIELD(temp_r3_3, void **, 0);
                            if (temp_r4_7 != NULL) {
                                M2C_FIELD(temp_r4_7, void ***, 4) = (void **) M2C_FIELD(temp_r3_3, void ***, 4);
                            }
                            if ((void *) lbl_8_bss_2C == temp_r3_3) {
                                lbl_8_bss_2C = M2C_FIELD(temp_r3_3, void **, 0);
                            }
                            temp_r7_3 = M2C_FIELD(temp_r3_3, u32 *, 8);
                            phi_r6_3 = (1 << (temp_r7_3 + (lbl_8_bss_30 + 1))) + 0x10;
                            if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                                phi_r6_3 = ((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10;
                            }
                            if ((void *) lbl_8_bss_18 == (void *) (temp_r3_3 + phi_r6_3)) {
                                lbl_8_bss_18 = temp_r3_3;
                                lbl_8_bss_1C += phi_r6_3;
                            } else if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                                if ((void *) lbl_8_bss_28 != NULL) {
                                    M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3_3;
                                }
                                M2C_FIELD(temp_r3_3, void ***, 4) = (void **) (NULL);
                                M2C_FIELD(temp_r3_3, void **, 0) = (void *) lbl_8_bss_28;
                                lbl_8_bss_28 = temp_r3_3;
                            } else {
                                M2C_FIELD(temp_r3_3, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7_3 * 4));
                                *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_3, u32 *, 8) * 4)) = (unsigned char) (temp_r3_3);
                            }
                        }
                    }
                    if (sp14 != NULL) {
                        M2C_FIELD(*sp14, M2C_UNK (**)(M2C_UNK), 8)(1);
                    }
                }
                sp18 = (s32 *) 0;
                sp14 = (void **) 0;
            }
        } else {
            temp_f1_3 = fn_8_7634((void *)((void *)(M2C_UNK)(arg0)),0);
            if (sp18 != NULL) {
                temp_r0_4 = *sp18 - 1;
                *sp18 = temp_r0_4;
                if (temp_r0_4 == 0) {
                    if (sp18 != NULL) {
                        temp_r3_4 = (unsigned char *) (sp18 - 0x10);
                        if ((s32) temp_r3_4 & 0xF) {
                            fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1_3);
                        } else if ((s32) M2C_FIELD(temp_r3_4, s32 *, 0xC) != 0) {
                            fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1_3);
                        } else if (((unsigned int) (u32) sp18 < (u32) (unsigned int) lbl_8_bss_10) || ((u32) sp18 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                            fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1_3);
                        } else {
                            temp_r4_8 = M2C_FIELD(temp_r3_4, void ***, 4);
                            if (temp_r4_8 != NULL) {
                                *temp_r4_8 = M2C_FIELD(temp_r3_4, void **, 0);
                            }
                            temp_r4_9 = M2C_FIELD(temp_r3_4, void **, 0);
                            if (temp_r4_9 != NULL) {
                                M2C_FIELD(temp_r4_9, void ***, 4) = (void **) M2C_FIELD(temp_r3_4, void ***, 4);
                            }
                            if ((void *) lbl_8_bss_2C == temp_r3_4) {
                                lbl_8_bss_2C = M2C_FIELD(temp_r3_4, void **, 0);
                            }
                            temp_r7_4 = M2C_FIELD(temp_r3_4, u32 *, 8);
                            phi_r6_4 = (1 << (temp_r7_4 + (lbl_8_bss_30 + 1))) + 0x10;
                            if (temp_r7_4 >= (u32) lbl_8_bss_34) {
                                phi_r6_4 = ((temp_r7_4 + 0xF) & 0xFFFFFFF0) + 0x10;
                            }
                            if ((void *) lbl_8_bss_18 == (void *) (temp_r3_4 + phi_r6_4)) {
                                lbl_8_bss_18 = temp_r3_4;
                                lbl_8_bss_1C += phi_r6_4;
                            } else if (temp_r7_4 >= (u32) lbl_8_bss_34) {
                                if ((void *) lbl_8_bss_28 != NULL) {
                                    M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3_4;
                                }
                                M2C_FIELD(temp_r3_4, void ***, 4) = (void **) (NULL);
                                M2C_FIELD(temp_r3_4, void **, 0) = (void *) lbl_8_bss_28;
                                lbl_8_bss_28 = temp_r3_4;
                            } else {
                                M2C_FIELD(temp_r3_4, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7_4 * 4));
                                *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_4, u32 *, 8) * 4)) = (unsigned char) (temp_r3_4);
                            }
                        }
                    }
                    if (sp14 != NULL) {
                        M2C_FIELD(*sp14, M2C_UNK (**)(M2C_UNK), 8)(1);
                    }
                }
                sp18 = (s32 *) 0;
                sp14 = (void **) 0;
            }
        }
    }
}
