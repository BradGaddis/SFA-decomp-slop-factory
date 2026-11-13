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

M2C_UNK fn_8_2710C(s32 *, s32 *, s32 *);            /* extern */
M2C_UNK fn_8_27174(s32 *, M2C_UNK *, s32 *);        /* extern */
M2C_UNK fn_8_271E0(s32 *, s32);                     /* extern */
M2C_UNK fn_8_39790(M2C_UNK *, void *, void **);     /* extern */
f32 fn_8_39BB0(s32 *, M2C_UNK);                     /* extern */
s32 fn_8_3A2C0(void *, void **);                    /* extern */
M2C_UNK fn_8_3B484(s32 *, s32 *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK fn_8_3B768(void *, s32 *, M2C_UNK, M2C_UNK *, M2C_UNK, void *); /* extern */
f32 fn_8_4131C(M2C_UNK *, void *, s32 *, void ***); /* extern */
void *fn_8_4AB4(M2C_UNK);                           /* extern */
M2C_UNK fn_8_7634(void ***, void *);                /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern "C" M2C_UNK *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern u8 lbl_8_bss_24[];
extern "C" M2C_UNK *lbl_8_bss_28;
extern "C" M2C_UNK *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_data_128C;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1334;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1D68;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_4F8;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_644;

extern "C" void fn_8_26B4C(u8 *arg0) {
    s32 sp58;
    s32 sp54;
    s32 sp50;
    s32 sp44;
    s32 sp38;
    s32 sp2C;
    M2C_UNK *sp28;
    void **sp24;
    M2C_UNK *sp20;
    void **sp1C;
    void *sp18;
    void *sp14;
    M2C_UNK sp10;
    s32 spC;
    M2C_UNK sp8;
    M2C_UNK **temp_r4_2;
    M2C_UNK **temp_r4_4;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r0_2;
    M2C_UNK *temp_r3_3;
    M2C_UNK *temp_r3_4;
    M2C_UNK *temp_r4;
    M2C_UNK *temp_r4_3;
    M2C_UNK *temp_r4_5;
    M2C_UNK *var_r4;
    f32 temp_f1;
    f32 temp_f1_2;
    s32 var_r6;
    s32 var_r6_2;
    u32 temp_r7;
    u32 temp_r7_2;
    void *temp_r3;
    void *var_r28;
    u8 *temp_r3_2;

    temp_r3 = M2C_FIELD(arg0, void **, 0x138);
    temp_r4 = M2C_FIELD(temp_r3, M2C_UNK **, 0xC);
    sp28 = temp_r4;
    sp24 = M2C_FIELD(temp_r3, void ***, 8);
    if (temp_r4 != NULL) {
        *temp_r4 += 1;
    }
    sp14 = M2C_FIELD(arg0, void **, 0x138);
    fn_8_39790((M2C_UNK *)(&sp10),arg0 + 0x134,(void **)(&sp14));
    sp54 = 0;
    sp50 = 0;
    sp58 = 0;
    sp54 = 0;
    var_r28 = M2C_FIELD(*sp24, void *(**)(void **), 0x28)(sp24);
loop_6:
    if (var_r28 != NULL) {
        sp18 = var_r28;
        var_r28 = M2C_FIELD(var_r28, void **, 0x14);
        fn_8_271E0((s32 *)(&sp44),fn_8_3A2C0(arg0 + 0x150,(void **)(&sp18)) + 4);
        var_r4 = &lbl_8_rodata_644;
        if (var_r28 == NULL) {
            var_r4 = &lbl_8_rodata_4F8;
        }
        fn_8_27174((s32 *)(&sp38),(M2C_UNK *)(var_r4),(s32 *)(&sp44));
        fn_8_2710C(&sp2C, &sp38, &sp50);
        fn_8_3B484((s32 *)(&sp50),(s32 *)(&sp2C),0,-1);
        fn_8_39BB0((s32 *)(&sp2C),-1);
        fn_8_39BB0((s32 *)(&sp38),-1);
        fn_8_39BB0((s32 *)(&sp44),-1);
        goto loop_6;
    }
    temp_r3_2 = (unsigned char *) (fn_8_4AB4(0x28));
    if (temp_r3_2 != NULL) {
        M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = &lbl_8_data_1334;
        M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = &lbl_8_data_128C;
        M2C_FIELD(temp_r3_2, s32 *, 4) = 0;
        M2C_FIELD(temp_r3_2, M2C_UNK **, 0) = &lbl_8_data_1D68;
        M2C_FIELD(temp_r3_2, s8 *, 8) = 1;
        M2C_FIELD(temp_r3_2, s32 *, 0xC) = 0;
        M2C_FIELD(temp_r3_2, s32 *, 0x10) = -1;
        M2C_FIELD(temp_r3_2, s32 *, 0x14) = 0;
        M2C_FIELD(temp_r3_2, s32 *, 0x18) = 0;
        fn_8_3B768(temp_r3_2 + 0x1C,(s32 *)(&sp50),1,(M2C_UNK *)(&lbl_8_data_1D68),0,(void *)(temp_r3_2));
    }
    fn_8_7634((void ***)(&sp1C),(void *)(temp_r3_2));
    spC = (int) (arg0 + 0x138);
    temp_f1 = fn_8_4131C((M2C_UNK *)(&sp8),arg0 + 0x134,(s32 *)(&spC),(void ***)(&sp1C));
    if (sp20 != NULL) {
        temp_r0 = (int *) (*sp20 - 1);
        *sp20 = (int) (temp_r0);
        if (temp_r0 == NULL) {
            if (sp20 != NULL) {
                temp_r3_3 = sp20 - 0x10;
                if ((s32) temp_r3_3 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((s32) ((CObj *)(temp_r3_3))->f0C != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if (((unsigned int) sp20 < (u32) lbl_8_bss_10) || ((unsigned int) sp20 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else {
                    temp_r4_2 = (int **) (((CObj *)(temp_r3_3))->f04);
                    if (temp_r4_2 != NULL) {
                        *temp_r4_2 = (int *) (((CObj *)(temp_r3_3))->f00);
                    }
                    temp_r4_3 = (int *) (((CObj *)(temp_r3_3))->f00);
                    if (temp_r4_3 != NULL) {
                        M2C_FIELD(temp_r4_3, M2C_UNK ***, 4) = (M2C_UNK **) ((CObj *)(temp_r3_3))->f04;
                    }
                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_3) {
                        lbl_8_bss_2C = (int *) (((CObj *)(temp_r3_3))->f00);
                    }
                    temp_r7 = ((CObj *)(temp_r3_3))->f08;
                    var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7 >= (u32) lbl_8_bss_34) {
                        var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_3 + var_r6)) {
                        lbl_8_bss_18 = temp_r3_3;
                        lbl_8_bss_1C += var_r6;
                    } else if (temp_r7 >= (u32) lbl_8_bss_34) {
                        if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_3;
                        }
                        ((CObj *)(temp_r3_3))->f04 = (void *) 0;
                        ((CObj *)(temp_r3_3))->f00 = lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_3;
                    } else {
                        ((CObj *)(temp_r3_3))->f00 = (int *) (M2C_FIELD(lbl_8_bss_24 + (temp_r7 * 4), M2C_UNK *, 0));
                        *((u8 *) (lbl_8_bss_24) + (((CObj *)(temp_r3_3))->f08 * 4)) = (unsigned char) (temp_r3_3);
                    }
                }
            }
            if (sp1C != NULL) {
                M2C_FIELD(*sp1C, M2C_UNK (**)(M2C_UNK), 8)(1);
            }
        }
        sp20 = (M2C_UNK *) 0;
        sp1C = (void **) 0;
    }
    /* add `extern f32 fn_8_39BB0(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_f1_2 = fn_8_39BB0((s32 *)(&sp50),-1);
    if (sp28 != NULL) {
        temp_r0_2 = (int *) (*sp28 - 1);
        *sp28 = (int) (temp_r0_2);
        if (temp_r0_2 == NULL) {
            if (sp28 != NULL) {
                temp_r3_4 = sp28 - 0x10;
                if ((s32) temp_r3_4 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((s32) M2C_FIELD(temp_r3_4, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if (((unsigned int) sp28 < (u32) lbl_8_bss_10) || ((unsigned int) sp28 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else {
                    temp_r4_4 = M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
                    if (temp_r4_4 != NULL) {
                        *temp_r4_4 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
                    }
                    temp_r4_5 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
                    if (temp_r4_5 != NULL) {
                        M2C_FIELD(temp_r4_5, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
                    }
                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_4) {
                        lbl_8_bss_2C = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
                    }
                    temp_r7_2 = M2C_FIELD(temp_r3_4, u32 *, 8);
                    var_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                        var_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((M2C_UNK *) lbl_8_bss_18 == (void *) (temp_r3_4 + var_r6_2)) {
                        lbl_8_bss_18 = temp_r3_4;
                        lbl_8_bss_1C += var_r6_2;
                    } else if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                        if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_4;
                        }
                        M2C_FIELD(temp_r3_4, M2C_UNK ***, 4) = (int **) (NULL);
                        M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_4;
                    } else {
                        M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = (int *) (*((u8 *) (lbl_8_bss_24) + (temp_r7_2 * 4)));
                        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_4, u32 *, 8) * 4)) = (unsigned char) (temp_r3_4);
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
