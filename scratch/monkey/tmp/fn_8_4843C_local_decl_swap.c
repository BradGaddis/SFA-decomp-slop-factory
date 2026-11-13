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

f32 fn_8_48750(s32, s32, s32 *, s32 *, s32, void ***); /* extern */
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

extern "C" void fn_8_4843C(void ***arg0, void *arg1) {
    s32 sp4C;
    s32 sp48;
    s32 sp44;
    s32 sp40;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp10;
    M2C_UNK *spC;
    void **sp8;
    M2C_UNK **temp_r4_3;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r3;
    temp_r4_4 * M2C_UNK;
    f32 temp_f1;
    s32 var_r6;
    s8 var_r29;
    u32 temp_r7;
    void ***var_r28;
    void **temp_r27;
    void **temp_r4;
    void **temp_r4_2;
    void *temp_r6;

    u32 sp14;
    u32 sp1C;
    u32 sp18;
    u32 sp34;
    u32 sp38;
    u32 sp3C;
    var_r29 = 0;
    if ((s32) M2C_FIELD(arg1, s32 *, 0x30) == 4) {
        var_r28 = (void ***) (M2C_FIELD(arg1, u8 **, 0x34) + 0x18);
    } else {
        fn_8_7634((void ***)(&sp8),0);
        var_r29 = 1;
        var_r28 = &sp8;
    }
    temp_r6 = M2C_FIELD(arg1, void **, 0x34);
    temp_r4 = M2C_FIELD(temp_r6, void ***, 8);
    temp_r27 = M2C_FIELD(temp_r6, void ***, 0x10);
    M2C_FIELD(*temp_r4, M2C_UNK (**)(s32 *, void **, s32, void *), 0x54)(&sp10, temp_r4, M2C_FIELD(arg1, s32 *, 0x28), temp_r6);
    sp20 = sp10;
    sp24 = sp14;
    sp28 = sp18;
    sp2C = sp1C;
    temp_r4_2 = M2C_FIELD(M2C_FIELD(arg1, void **, 0x34), void ***, 0);
    M2C_FIELD(*temp_r4_2, M2C_UNK (**)(s32 *, void **, s32, s32), 0x54)(&sp30, temp_r4_2, M2C_FIELD(arg1, s32 *, 0x28), sp10);
    sp40 = (int) ((int *) (sp30));
    sp44 = (int) (sp34);
    sp48 = sp38;
    sp4C = sp3C;
    temp_f1 = fn_8_48750(M2C_FIELD(arg1, s32 *, 0x28), M2C_FIELD(arg1, s32 *, 0x2C), &sp40, &sp20, M2C_FIELD(*temp_r27, s32 (**)(void **, s32, s32, s32), 0x60)(temp_r27, sp38, sp34, sp30), var_r28);
    if ((var_r29 != 0) && (spC != NULL)) {
        temp_r0 = (int *) (*spC - 1);
        *spC = (int) (temp_r0);
        if (temp_r0 == NULL) {
            if (spC != NULL) {
                temp_r3 = spC - 0x10;
                if ((s32) temp_r3 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((s32) ((CObj *)(temp_r3))->f0C != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if (((unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) (unsigned int) spC < (u32) (unsigned int) lbl_8_bss_10) || (spC >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else {
                    temp_r4_3 = ((CObj *)(temp_r3))->f04;
                    if (temp_r4_3 != NULL) {
                        *temp_r4_3 = ((CObj *)(temp_r3))->f00;
                    }
                    temp_r4_4 = ((CObj *)(temp_r3))->f00;
                    if (temp_r4_4 != NULL) {
                        M2C_FIELD(temp_r4_4, M2C_UNK ***, 4) = (M2C_UNK **) ((CObj *)(temp_r3))->f04;
                    }
                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3) {
                        lbl_8_bss_2C = ((CObj *)(temp_r3))->f00;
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
            if (sp8 != NULL) {
                M2C_FIELD(*sp8, M2C_UNK (**)(M2C_UNK), 8)(1);
            }
        }
        spC = (M2C_UNK *) 0;
        sp8 = (void **) 0;
    }
    fn_8_7634(arg0, 0);
}
