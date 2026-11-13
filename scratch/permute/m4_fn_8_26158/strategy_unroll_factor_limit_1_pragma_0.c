#pragma ppc_unroll_factor_limit 1
#include "types.h"

M2C_UNK fn_8_39790(M2C_UNK *, void *, void **);     /* extern */
extern M2C_UNK fn_8_4131C();
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern M2C_UNK *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern u8 lbl_8_bss_24[];
extern M2C_UNK *lbl_8_bss_28;
extern M2C_UNK *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_data_100C;
__declspec(section ".data") extern M2C_UNK lbl_8_data_FF0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

s32 fn_8_26158(u8 *arg0) {
    M2C_UNK *sp24;
    u32 sp20;
    void *sp1C;
    M2C_UNK sp18;
    void *sp14;
    M2C_UNK sp10;
    void *spC;
    M2C_UNK sp8;
    M2C_UNK **temp_r4_2;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r3_2;
    M2C_UNK *temp_r4;
    M2C_UNK *temp_r4_3;
    f32 temp_f1;
    f32 temp_ret;
    s32 var_r6;
    u32 temp_r7_2;
    void *temp_r3;
    void *temp_r7;

    temp_r3 = M2C_FIELD(arg0, void **, 0x138);
    sp20 = M2C_FIELD(temp_r3, u32 *, 8);
    temp_r4 = M2C_FIELD(temp_r3, M2C_UNK **, 0xC);
    sp24 = temp_r4;
    if (temp_r4 != NULL) {
        temp_r4[0] += 1;
    }
    sp1C = M2C_FIELD(arg0, void **, 0x138);
    fn_8_39790(&sp18, arg0 + 0x134, &sp1C);
    if (fn_801EF850(sp20, 0U, (u32) &lbl_8_data_100C, (u32) &lbl_8_data_FF0, 0U) == 0) {
        temp_r7 = arg0 + 0x148;
        sp14 = temp_r7;
        fn_8_4131C(&sp10, arg0 + 0x144, &sp14, M2C_FIELD(arg0, s32 *, 0x148) + (unsigned int *) 8, temp_r7);
    } else {
        spC = arg0 + 0x148;
        fn_8_4131C(&sp8, arg0 + 0x144, &spC, &sp20);
    }
    temp_ret = M2C_FIELD(M2C_FIELD(sp20, M2C_UNK *, 0), f32 (**)(u32), 0x28)(sp20);
    temp_f1 = temp_ret;
    if (sp24 != NULL) {
        temp_r0 = (int *) (*sp24 - 1);
        *sp24 = (int) (temp_r0);
        if (temp_r0 == NULL) {
            if (sp24 != NULL) {
                temp_r3_2 = sp24 - 0x10;
                if ((s32) temp_r3_2 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if (((unsigned int) sp24 < (u32) lbl_8_bss_10) || ((unsigned int) sp24 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else {
                    temp_r4_2 = M2C_FIELD(temp_r3_2, M2C_UNK ***, 4);
                    if (temp_r4_2 != NULL) {
                        *temp_r4_2 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
                    }
                    temp_r4_3 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
                    if (temp_r4_3 != NULL) {
                        M2C_FIELD(temp_r4_3, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_2, M2C_UNK ***, 4);
                    }
                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_2) {
                        lbl_8_bss_2C = M2C_FIELD(temp_r3_2, M2C_UNK **, 0);
                    }
                    temp_r7_2 = M2C_FIELD(temp_r3_2, u32 *, 8);
                    var_r6 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                        var_r6 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_2 + var_r6)) {
                        lbl_8_bss_18 = temp_r3_2;
                        lbl_8_bss_1C += var_r6;
                    } else if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                        if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_2;
                        }
                        M2C_FIELD(temp_r3_2, M2C_UNK ***, 4) = NULL;
                        M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_2;
                    } else {
                        M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = (int *) (M2C_FIELD(lbl_8_bss_24 + (temp_r7_2 * 4), M2C_UNK *, 0));
                        *((u8 *) (lbl_8_bss_24) + (M2C_FIELD(temp_r3_2, u32 *, 8) * 4)) = (unsigned char) (temp_r3_2);
                    }
                }
            }
            if (sp20 != 0) {
                M2C_FIELD(M2C_FIELD(sp20, M2C_UNK *, 0), M2C_UNK (**)(M2C_UNK), 8)(1);
            }
        }
        sp24 = NULL;
        sp20 = 0;
    }
    return M2C_BITWISE(s32, temp_ret);
}
