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

u8 fn_8_508D0(void *, s32);                         /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern "C" lbl_8_bss_18 * void;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern u8 lbl_8_bss_24[];
extern "C" void *lbl_8_bss_28;
extern "C" lbl_8_bss_2C * void;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

extern "C" void fn_8_39FCC(u8 *arg0, void *arg1) {
    f32 var_f1;
    s32 temp_cr0_eq;
    s32 var_r6;
    u32 temp_r31;
    u32 temp_r7;
    u8 temp_r3;
    u8 temp_r3_3;
    u8 temp_ret;
    u8 temp_ret_2;
    void **temp_r3_2;
    void **temp_r3_4;
    void **temp_r4_2;
    void *temp_r25;
    void *temp_r29;
    void *var_r29;
    void *temp_r4;
    void *temp_r4_3;
    u8 *temp_r5;
    u8 *temp_r3_5;
    void *var_r30;

    temp_r31 = (unsigned int) (arg0 + 4);
    var_r30 = M2C_FIELD(arg0, void **, 8);
loop_40:
    if ((u32) var_r30 != temp_r31) {
        temp_r29 = M2C_FIELD(var_r30, void **, 8);
        temp_ret = fn_8_508D0(temp_r29, M2C_FIELD(arg1, s32 *, 0));
        var_f1 = M2C_BITWISE(f32, temp_ret);
        temp_r3 = temp_ret;
        if (temp_r3 != 0) {
            M2C_FIELD(M2C_FIELD(temp_r29, void **, 8), M2C_UNK (**)(void *, M2C_UNK), 8)(temp_r29, -1);
            temp_r3_2 = M2C_FIELD(arg1, void ***, 4);
            var_f1 = M2C_FIELD(*temp_r3_2, f32 (**)(void **, void *), 0x10)(temp_r3_2, temp_r29);
        }
        if (temp_r3 != 0) {
            var_r29 = M2C_FIELD(var_r30, void **, 4);
loop_9:
            if ((u32) var_r29 != temp_r31) {
                temp_r25 = M2C_FIELD(var_r29, void **, 8);
                temp_ret_2 = fn_8_508D0(temp_r25, M2C_FIELD(arg1, s32 *, 0));
                var_f1 = M2C_BITWISE(f32, temp_ret_2);
                temp_r3_3 = temp_ret_2;
                if (temp_r3_3 != 0) {
                    M2C_FIELD(M2C_FIELD(temp_r25, void **, 8), M2C_UNK (**)(void *, M2C_UNK), 8)(temp_r25, -1);
                    temp_r3_4 = M2C_FIELD(arg1, void ***, 4);
                    var_f1 = M2C_FIELD(*temp_r3_4, f32 (**)(void **, void *), 0x10)(temp_r3_4, temp_r25);
                }
                if (temp_r3_3 != 0) {
                    var_r29 = M2C_FIELD(var_r29, void **, 4);
                    goto loop_9;
                }
            }
            if (var_r30 == var_r29) {

            } else {
                temp_r4 = M2C_FIELD(var_r29, void **, 0);
                M2C_FIELD(M2C_FIELD(var_r30, void **, 0), void ***, 4) = (void **) M2C_FIELD(temp_r4, void ***, 4);
                *M2C_FIELD(temp_r4, void ***, 4) = M2C_FIELD(var_r30, void **, 0);
loop_37:
                if (var_r30 != var_r29) {
                    temp_r5 = (unsigned char *) (var_r30);
                    temp_cr0_eq = temp_r5 == NULL;
                    var_r30 = M2C_FIELD(var_r30, void **, 4);
                    if (temp_cr0_eq == 0) {
                        temp_r3_5 = temp_r5 - 0x10;
                        if ((s32) temp_r3_5 & 0xF) {
                            var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_304, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                        } else if ((s32) ((CObj *)(temp_r3_5))->f0C != 0) {
                            var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_330, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                        } else if (((unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) temp_r5 < (u32) (unsigned int) lbl_8_bss_10) || (temp_r5 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                            var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_364, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                        } else {
                            temp_r4_2 = ((CObj *)(temp_r3_5))->f04;
                            if (temp_r4_2 != NULL) {
                                *temp_r4_2 = ((CObj *)(temp_r3_5))->f00;
                            }
                            temp_r4_3 = ((CObj *)(temp_r3_5))->f00;
                            if (temp_r4_3 != NULL) {
                                M2C_FIELD(temp_r4_3, void ***, 4) = (void **) ((CObj *)(temp_r3_5))->f04;
                            }
                            if ((void *) lbl_8_bss_2C == temp_r3_5) {
                                lbl_8_bss_2C = ((CObj *)(temp_r3_5))->f00;
                            }
                            temp_r7 = ((CObj *)(temp_r3_5))->f08;
                            var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
                            if (temp_r7 >= (u32) lbl_8_bss_34) {
                                var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
                            }
                            if ((void *) lbl_8_bss_18 == (void *) (temp_r3_5 + var_r6)) {
                                lbl_8_bss_18 = temp_r3_5;
                                lbl_8_bss_1C += var_r6;
                            } else if (temp_r7 >= (u32) lbl_8_bss_34) {
                                if ((void *) lbl_8_bss_28 != NULL) {
                                    M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3_5;
                                }
                                ((CObj *)(temp_r3_5))->f04 = (void *) 0;
                                ((CObj *)(temp_r3_5))->f00 = (void *) lbl_8_bss_28;
                                lbl_8_bss_28 = temp_r3_5;
                            } else {
                                ((CObj *)(temp_r3_5))->f00 = (void *) M2C_FIELD(lbl_8_bss_24 + (temp_r7 * 4), M2C_UNK *, 0);
                                *((u8 *) (lbl_8_bss_24) + (((CObj *)(temp_r3_5))->f08 * 4)) = (unsigned char) (temp_r3_5);
                            }
                        }
                    }
                    M2C_FIELD(arg0, s32 *, 0) = (s32) (M2C_FIELD(arg0, s32 *, 0) - 1);
                    goto loop_37;
                }
            }
            var_r30 = var_r29;
            if ((u32) var_r29 != temp_r31) {
                goto block_39;
            }
        } else {
block_39:
            var_r30 = M2C_FIELD(var_r30, void **, 4);
            goto loop_40;
        }
    }
}
