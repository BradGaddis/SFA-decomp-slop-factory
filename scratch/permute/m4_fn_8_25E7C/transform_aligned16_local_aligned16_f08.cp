#include "types.h"





#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_801F75F0(M2C_UNK, f32, f32, f32, f32, f32, f32, f32, f32);

class CUnit {
public:
    virtual M2C_UNK v0(M2C_UNK);
};
typedef struct {
    void * f00;
    void * f04;
    u32 __attribute__((aligned(16))) f08;
    u32 f0C;
} CObj;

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

extern "C" void fn_8_25E7C(u8 *arg0, s32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    s32 *temp_r4;
    s32 *temp_r4_4;
    s32 *temp_r5;
    s32 temp_r0;
    s32 temp_r30;
    s32 var_r6;
    u32 temp_r7;
    void **temp_r3_3;
    void **temp_r4_2;
    void *temp_r29;
    void *temp_r31;
    u8 *temp_r3;
    u8 *temp_r3_2;
    void *temp_r4_3;

    temp_r30 = arg1 * 8;
    temp_r3 = (unsigned char *) (M2C_FIELD(arg0, void **, 0x138));
    temp_r31 = temp_r3 + 8;
    if ((u32) (arg0 + (temp_r30 + 0x114)) != (u32) temp_r31) {
        temp_r29 = arg0 + temp_r30;
        temp_r4 = M2C_FIELD(temp_r29, s32 **, 0x118);
        if (temp_r4 != NULL) {
            temp_r0 = *temp_r4 - 1;
            *temp_r4 = temp_r0;
            if (temp_r0 == 0) {
                temp_r5 = M2C_FIELD(temp_r29, s32 **, 0x118);
                if (temp_r5 != NULL) {
                    temp_r3_2 = (unsigned char *) (temp_r5 - 0x10);
                    if ((s32) temp_r3_2 & 0xF) {
                        fn_801F75F0((u32) &lbl_8_rodata_304, farg0, farg1, farg2, farg3, farg4, farg5, farg6, farg7);
                    } else if ((s32) ((CObj *)(temp_r3_2))->f0C != 0) {
                        fn_801F75F0((u32) &lbl_8_rodata_330, farg0, farg1, farg2, farg3, farg4, farg5, farg6, farg7);
                    } else if (((unsigned int) temp_r5 < (u32) lbl_8_bss_10) || ((unsigned int) temp_r5 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        fn_801F75F0((u32) &lbl_8_rodata_364, farg0, farg1, farg2, farg3, farg4, farg5, farg6, farg7);
                    } else {
                        temp_r4_2 = (void **) (((CObj *)(temp_r3_2))->f04);
                        if (temp_r4_2 != NULL) {
                            *temp_r4_2 = ((CObj *)(temp_r3_2))->f00;
                        }
                        temp_r4_3 = ((CObj *)(temp_r3_2))->f00;
                        if (temp_r4_3 != NULL) {
                            M2C_FIELD(temp_r4_3, void ***, 4) = (void **) ((CObj *)(temp_r3_2))->f04;
                        }
                        if ((void *) lbl_8_bss_2C == temp_r3_2) {
                            lbl_8_bss_2C = ((CObj *)(temp_r3_2))->f00;
                        }
                        temp_r7 = ((CObj *)(temp_r3_2))->f08;
                        var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
                        if (temp_r7 >= (u32) lbl_8_bss_34) {
                            var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
                        }
                        if ((void *) lbl_8_bss_18 == (void *) (temp_r3_2 + var_r6)) {
                            lbl_8_bss_18 = temp_r3_2;
                            lbl_8_bss_1C += var_r6;
                        } else if (temp_r7 >= (u32) lbl_8_bss_34) {
                            if ((void *) lbl_8_bss_28 != NULL) {
                                M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3_2;
                            }
                            ((CObj *)(temp_r3_2))->f04 = (void *) 0;
                            ((CObj *)(temp_r3_2))->f00 = (void *) lbl_8_bss_28;
                            lbl_8_bss_28 = temp_r3_2;
                        } else {
                            ((CObj *)(temp_r3_2))->f00 = (void *) M2C_FIELD(lbl_8_bss_24 + (temp_r7 * 4), M2C_UNK *, 0);
                            *((u8 *) (lbl_8_bss_24) + (((CObj *)(temp_r3_2))->f08 * 4)) = (unsigned char) (temp_r3_2);
                        }
                    }
                }
                temp_r3_3 = M2C_FIELD((arg0 + temp_r30), void ***, 0x114);
                if (temp_r3_3 != NULL) {
                    ((CUnit *)(temp_r3_3))->v0(1);
                }
            }
            M2C_FIELD(temp_r29, s32 **, 0x118) = (int *) (NULL);
            M2C_FIELD((arg0 + temp_r30), s32 *, 0x114) = 0;
        }
        M2C_FIELD((arg0 + temp_r30), s32 *, 0x114) = (s32) M2C_FIELD(temp_r3, s32 *, 8);
        M2C_FIELD(temp_r29, s32 **, 0x118) = (s32 *) M2C_FIELD(temp_r31, s32 **, 4);
        temp_r4_4 = M2C_FIELD(temp_r29, s32 **, 0x118);
        if (temp_r4_4 != NULL) {
            *temp_r4_4 += 1;
        }
    }
}
