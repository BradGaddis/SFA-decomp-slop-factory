#pragma ppc_unroll_factor_limit 1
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

extern "C" s32 fn_8_2DA58(void *arg0, s32 arg1, void *arg2) {
    M2C_UNK *spC;
    void **sp8;
    M2C_UNK **temp_r4_2;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r3_2;
    M2C_UNK *temp_r4;
    M2C_UNK *temp_r4_3;
    f32 temp_f1;
    f32 temp_ret;
    s32 var_r6;
    u32 temp_r7;
    void **temp_r3;

    if ((void **) M2C_FIELD(arg0, void ***, 4) != NULL) {
        temp_r4 = M2C_FIELD(arg2, M2C_UNK **, 4);
        spC = temp_r4;
        sp8 = M2C_FIELD(arg2, void ***, 0);
        if (temp_r4 != NULL) {
            *temp_r4 += 1;
        }
        temp_r3 = M2C_FIELD(arg0, void ***, 4);
        temp_ret = M2C_FIELD(*temp_r3, f32 (**)(void **, void *, s32, void ***), 0xB8)(temp_r3, arg0, arg1, &sp8);
        temp_f1 = temp_ret;
        if (spC != NULL) {
            temp_r0 = (int *) (*spC - 1);
            *spC = (int) (temp_r0);
            if (temp_r0 == NULL) {
                if (spC != NULL) {
                    temp_r3_2 = spC - 0x10;
                    if ((s32) temp_r3_2 & 0xF) {
                        fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else if ((s32) ((CObj *)(temp_r3_2))->f0C != 0) {
                        fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else if (((unsigned int) spC < (u32) lbl_8_bss_10) || ((unsigned int) spC >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    } else {
                        temp_r4_2 = (int **) (((CObj *)(temp_r3_2))->f04);
                        if (temp_r4_2 != NULL) {
                            *temp_r4_2 = (int *) (((CObj *)(temp_r3_2))->f00);
                        }
                        temp_r4_3 = (int *) (((CObj *)(temp_r3_2))->f00);
                        if (temp_r4_3 != NULL) {
                            M2C_FIELD(temp_r4_3, M2C_UNK ***, 4) = (M2C_UNK **) ((CObj *)(temp_r3_2))->f04;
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
                if (sp8 != NULL) {
                    M2C_FIELD(*sp8, M2C_UNK (**)(M2C_UNK), 8)(1);
                }
            }
            spC = (M2C_UNK *) 0;
            sp8 = (void **) 0;
        }
        if (M2C_BITWISE(u8, temp_ret) != 0) {
            return 1;
        }
        goto block_33;
    }
block_33:
    return 0;
}
