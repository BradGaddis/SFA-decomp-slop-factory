#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_801F75F0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

class CUnit {
public:
    virtual M2C_UNK v0(M2C_UNK);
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
    virtual f32 v42(void ***, void *, M2C_UNK, void *);
};
typedef struct {
    void * f00;
    void * f04;
    u32 f08;
    u32 f0C;
} CObj;

f32 fn_8_3B174(void **, s32);                       /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern M2C_UNK *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern u8 lbl_8_bss_24[];
extern M2C_UNK *lbl_8_bss_28;
extern M2C_UNK *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_65C;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_6C0;

extern "C" s32 fn_8_30444(u8 * __restrict arg0, s32 arg1, s32 arg3) {
    u8 *self = arg0;
    M2C_UNK *sp10;
    void **spC;
    void *sp8;
    M2C_UNK **temp_r4;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r3;
    M2C_UNK *temp_r4_2;
    f32 temp_f1;
    f32 temp_f1_2;
    s32 temp_r5;
    s32 temp_r6;
    u32 temp_r7;
    s32 var_r6;

    /* add `extern f32 fn_8_3B174(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_f1 = fn_8_3B174(&sp8, (int) self + (int) 0x18);
    if (((u32) sp8 != (u32) (self + 0x1C)) && ((s32) M2C_FIELD(M2C_FIELD(sp8, void **, 0x1C), s32 *, 4) == 1)) {
        M2C_FIELD(self, s32 *, 0x2C) = arg1;
        M2C_FIELD(self, s32 *, 0x30) = 1;
        M2C_FIELD(self, s32 *, 0x34) = arg3;
        temp_r6 = M2C_FIELD(self, s32 *, 0x30);
        temp_r5 = M2C_FIELD(M2C_FIELD(sp8, void **, 0x1C), s32 *, 8);
        if (temp_r5 < 0) {
            if (temp_r6 < (s32) -temp_r5) {
                fn_801F75F0((u32) &lbl_8_rodata_65C, temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            }
        } else if (temp_r5 != temp_r6) {
            fn_801F75F0((u32) &lbl_8_rodata_6C0, temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        }
        temp_f1_2 = ((CUnit *)(self))->v42(&spC, self, 1, M2C_FIELD(sp8, void **, 0x1C));
        if (sp10 != NULL) {
            temp_r0 = (int *) (*sp10 - 1);
            *sp10 = (int) temp_r0;
            if (temp_r0 == NULL) {
                if (sp10 != NULL) {
                    temp_r3 = sp10 - 0x10;
                    if ((s32) temp_r3 & 0xF) {
                        fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    } else if ((s32) ((CObj *)(temp_r3))->f0C != 0) {
                        fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    } else if (((unsigned int) sp10 < (u32) lbl_8_bss_10) || ((unsigned int) sp10 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    } else {
                        temp_r4 = (int **) (((CObj *)(temp_r3))->f04);
                        if (temp_r4 != NULL) {
                            *temp_r4 = (int *) (((CObj *)(temp_r3))->f00);
                        }
                        temp_r4_2 = (int *) (((CObj *)(temp_r3))->f00);
                        if (temp_r4_2 != NULL) {
                            M2C_FIELD(temp_r4_2, M2C_UNK ***, 4) = (M2C_UNK **) ((CObj *)(temp_r3))->f04;
                        }
                        if ((M2C_UNK *) lbl_8_bss_2C == temp_r3) {
                            lbl_8_bss_2C = (int *) (((CObj *)(temp_r3))->f00);
                        }
                        temp_r7 = ((CObj *)(temp_r3))->f08;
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
                            ((CObj *)(temp_r3))->f04 = NULL;
                            ((CObj *)(temp_r3))->f00 = lbl_8_bss_28;
                            lbl_8_bss_28 = temp_r3;
                        } else {
                            ((CObj *)(temp_r3))->f00 = (int *) (M2C_FIELD(lbl_8_bss_24 + (temp_r7 * 4), M2C_UNK *, 0));
                            M2C_FIELD(lbl_8_bss_24 + (M2C_FIELD(temp_r3, u32 *, 8) * 4), M2C_UNK *, 0) = (int) (temp_r3);
                        }
                    }
                }
                if (spC != NULL) {
                    ((CUnit *)(spC))->v0(1);
                }
            }
            sp10 = (int *) (NULL);
            spC = (void **) (NULL);
        }
        return 1;
    }
    return 0;
}
