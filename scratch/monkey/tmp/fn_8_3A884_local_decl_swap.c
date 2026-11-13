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

f32 fn_8_4CFB8(void *, void *, M2C_UNK, M2C_UNK, s32 *); /* extern */
M2C_UNK fn_8_7634(void ***, M2C_UNK);               /* extern */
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

extern "C" void *fn_8_3A884(u8 *arg0, void *arg1) {
    M2C_UNK *sp24;
    void **sp20;
    u32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    M2C_UNK *spC;
    void **sp8;
    M2C_UNK **temp_r4_2;
    M2C_UNK **temp_r4_4;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r0_2;
    M2C_UNK *temp_r3;
    M2C_UNK *temp_r3_2;
    M2C_UNK *temp_r4_3;
    M2C_UNK *temp_r4_5;
    M2C_UNK var_r29;
    M2C_UNK var_r30;
    f32 temp_ret;
    f32 var_f1;
    s32 temp_r4;
    u8 var_r0;
    s32 temp_r5_2;
    s32 temp_r6;
    s32 var_r6;
    s32 var_r6_2;
    u32 temp_r7;
    u32 temp_r7_2;
    s32 temp_r5;
    u8 var_r0_2;
    void *var_r31;
    u8 *var_r3;
    void *var_r7;

    temp_r6 = M2C_FIELD(arg1, s32 *, 4);
    var_r30 = 1;
    var_r31 = arg0 + 4;
    var_r29 = 1;
    var_r7 = M2C_FIELD(arg0, void **, 4);
    var_r3 = (u8 *) 0;
loop_14:
    if (var_r7 != NULL) {
        var_r31 = var_r7;
        if ((temp_r6 != -1) && (temp_r5 = M2C_FIELD(var_r7, s32 *, 0x10), ((temp_r5 == -1) == 0))) {
            var_r0 = temp_r6 < temp_r5;
        } else if ((temp_r6 != -1) && ((s32) M2C_FIELD(var_r7, s32 *, 0x10) == -1)) {
            var_r0 = 1;
        } else if ((temp_r6 == -1) && ((s32) M2C_FIELD(var_r7, s32 *, 0x10) != -1)) {
            var_r0 = 0;
        } else {
            var_r0 = (u32) M2C_FIELD(arg1, u32 *, 0xC) < (u32) M2C_FIELD(var_r7, u32 *, 0x18);
        }
        if (var_r0 != 0) {
            var_r7 = M2C_FIELD(var_r7, void **, 0);
            var_r30 = 1;
        } else {
            var_r3 = (unsigned char *) (var_r7);
            var_r7 = M2C_FIELD(var_r7, void **, 4);
            var_r30 = 0;
            var_r29 = 0;
        }
        goto loop_14;
    }
    if (var_r3 != NULL) {
        temp_r4 = M2C_FIELD(var_r3, s32 *, 0x10);
        if ((temp_r4 != -1) && (temp_r5_2 = M2C_FIELD(arg1, s32 *, 4), ((temp_r5_2 == -1) == 0))) {
            var_r0_2 = temp_r4 < temp_r5_2;
        } else if ((temp_r4 != -1) && ((s32) M2C_FIELD(arg1, s32 *, 4) == -1)) {
            var_r0_2 = 1;
        } else if ((temp_r4 == -1) && ((s32) M2C_FIELD(arg1, s32 *, 4) != -1)) {
            var_r0_2 = 0;
        } else {
            var_r0_2 = (u32) M2C_FIELD(var_r3, u32 *, 0x18) < (u32) M2C_FIELD(arg1, u32 *, 0xC);
        }
        if (var_r0_2 != 0) {
            goto block_27;
        }
        return var_r3 + 0xC;
    }
block_27:
    fn_8_7634((void ***)(&sp8),0);
    sp10 = M2C_FIELD(arg1, s32 *, 0);
    sp14 = M2C_FIELD(arg1, s32 *, 4);
    sp18 = M2C_FIELD(arg1, s32 *, 8);
    sp1C = M2C_FIELD(arg1, u32 *, 0xC);
    sp20 = sp8;
    sp24 = spC;
    if (spC != NULL) {
        *spC += 1;
    }
    temp_ret = fn_8_4CFB8(arg0, var_r31, var_r30, var_r29, &sp10);
    var_f1 = temp_ret;
    if ((&sp20 != NULL) && (sp24 != NULL)) {
        temp_r0 = (int *) (*sp24 - 1);
        *sp24 = (int) (temp_r0);
        if (temp_r0 == NULL) {
            if (sp24 != NULL) {
                temp_r3 = sp24 - 0x10;
                if ((s32) temp_r3 & 0xF) {
                    var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                } else if ((s32) ((CObj *)(temp_r3))->f0C != 0) {
                    var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                } else if (((unsigned int) sp24 < (u32) lbl_8_bss_10) || ((unsigned int) sp24 >= (u32) (lbl_8_bss_14 + lbl_8_bss_10))) {
                    var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                } else {
                    temp_r4_2 = (int **) (((CObj *)(temp_r3))->f04);
                    if (temp_r4_2 != NULL) {
                        *temp_r4_2 = (int *) (((CObj *)(temp_r3))->f00);
                    }
                    temp_r4_3 = (int *) (((CObj *)(temp_r3))->f00);
                    if (temp_r4_3 != NULL) {
                        M2C_FIELD(temp_r4_3, M2C_UNK ***, 4) = (M2C_UNK **) ((CObj *)(temp_r3))->f04;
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
                        ((CObj *)(temp_r3))->f04 = (void *) 0;
                        ((CObj *)(temp_r3))->f00 = lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3;
                    } else {
                        ((CObj *)(temp_r3))->f00 = (int *) (M2C_FIELD(lbl_8_bss_24 + (temp_r7 * 4), M2C_UNK *, 0));
                        *((u8 *) (lbl_8_bss_24) + (((CObj *)(temp_r3))->f08 * 4)) = (unsigned char) (temp_r3);
                    }
                }
            }
            if (sp20 != NULL) {
                var_f1 = M2C_FIELD(*sp20, f32 (**)(M2C_UNK), 8)(1);
            }
        }
        sp24 = (M2C_UNK *) 0;
        sp20 = (void **) 0;
    }
    if (spC != NULL) {
        temp_r0_2 = (int *) (*spC - 1);
        *spC = (int) (temp_r0_2);
        if (temp_r0_2 == NULL) {
            if (spC != NULL) {
                temp_r3_2 = spC - 0x10;
                if ((s32) temp_r3_2 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if (((unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) spC < (u32) (unsigned int) lbl_8_bss_10) || (spC >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else {
                    temp_r4_4 = M2C_FIELD(temp_r3_2, M2C_UNK ***, 4);
                    if (temp_r4_4 != NULL) {
                        *temp_r4_4 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
                    }
                    temp_r4_5 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
                    if (temp_r4_5 != NULL) {
                        M2C_FIELD(temp_r4_5, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_2, M2C_UNK ***, 4);
                    }
                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_2) {
                        lbl_8_bss_2C = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
                    }
                    temp_r7_2 = M2C_FIELD(temp_r3_2, u32 *, 8);
                    var_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                        var_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_2 + var_r6_2)) {
                        lbl_8_bss_18 = temp_r3_2;
                        lbl_8_bss_1C += var_r6_2;
                    } else if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                        if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_2;
                        }
                        M2C_FIELD(temp_r3_2, M2C_UNK ***, 4) = NULL;
                        M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_2;
                    } else {
                        M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = (int *) (*((u8 *) (lbl_8_bss_24) + (temp_r7_2 * 4)));
                        *((u8 *) (lbl_8_bss_24) + (M2C_FIELD(temp_r3_2, u32 *, 8) * 4)) = (unsigned char) (temp_r3_2);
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
    return (void *) (M2C_BITWISE(s32, temp_ret) + 0xC);
}
