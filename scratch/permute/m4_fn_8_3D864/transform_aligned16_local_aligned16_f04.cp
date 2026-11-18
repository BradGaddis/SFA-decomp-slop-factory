#include "types.h"










#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" M2C_UNK abort();

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_801F7510(M2C_UNK, M2C_UNK, f32, f32, f32, f32, f32, f32, f32, f32);
extern "C" M2C_UNK fn_801F75F0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

typedef struct {
    void * f00;
    void * f08;
    u32 __attribute__((aligned(16))) f04;
    u32 f0C;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1C;
    u8 f20;
    u8 pad_21[0x3];
    u32 f24;
    u32 f28;
    u32 f2C;
} CObj;

extern "C" M2C_UNK __files;
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
__declspec(section ".data") extern u32 lbl_8_bss_18;
__declspec(section ".data") extern u32 lbl_8_bss_1C;
__declspec(section ".data") extern u32 lbl_8_bss_20;
extern "C" M2C_UNK **lbl_8_bss_24;
extern "C" M2C_UNK *lbl_8_bss_28;
extern "C" M2C_UNK *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_data_994;
__declspec(section ".data") extern M2C_UNK lbl_8_data_9A0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_284;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_2A0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_2D0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_B70;

extern "C" void fn_8_3D864(void *arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    M2C_UNK *sp10;
    s32 spC;
    u32 sp8;
    M2C_UNK **temp_r4;
    M2C_UNK **temp_r4_4;
    M2C_UNK **var_r7;
    M2C_UNK *temp_r3_3;
    M2C_UNK *temp_r3_5;
    M2C_UNK *temp_r4_2;
    M2C_UNK *temp_r4_5;
    M2C_UNK *var_r3;
    M2C_UNK *var_r4;
    M2C_UNK *var_r5_2;
    M2C_UNK *var_r6_2;
    M2C_UNK *var_r8_2;
    s32 temp_cr0_eq;
    s32 temp_r3;
    s32 temp_r3_4;
    s32 temp_r7;
    s32 var_r3_2;
    s32 var_r5;
    s32 var_r6;
    s32 var_r6_3;
    s32 var_r7_2;
    s32 var_r8;
    u32 temp_r0;
    u32 temp_r11;
    u32 temp_r3_2;
    u32 temp_r4_3;
    u32 temp_r5;
    u32 temp_r6;
    u32 temp_r7_2;
    u32 temp_r7_3;
    u32 var_ctr;
    u32 var_ctr_2;
    u8 *var_r30;

    if (arg1 > (u32) M2C_FIELD(arg0, u32 *, 0)) {
        var_r8 = lbl_8_bss_30;
        var_r6 = 0;
        var_r7 = lbl_8_bss_24;
        var_ctr = lbl_8_bss_34;
        if ((u32) lbl_8_bss_34 > 0U) {
            do {
                var_r3 = *var_r7;
                var_r5 = 0;
loop_4:
                if (var_r3 != NULL) {
                    var_r3 = (int *) (*var_r3);
                    var_r5 += 1;
                    goto loop_4;
                }
                var_r7 += 4;
                temp_r3 = 1 << (var_r8 + 1);
                var_r8 += 1;
                var_r6 += (temp_r3 + 0x10) * var_r5;
                var_ctr -= 1;
            } while (var_ctr != 0U);
        }
        if (arg1 > (u32) (var_r6 + lbl_8_bss_1C)) {
            fn_801F7510((u32) (&__files + 0xA0), (u32) &lbl_8_rodata_B70, farg0, farg1, farg2, farg3, farg4, farg5, farg6, farg7);
            abort();
        }
        temp_r5 = arg1 * 0x30;
        var_r3_2 = 0;
        sp8 = 0;
        spC = 0;
        sp10 = (M2C_UNK *) 0;
        if (temp_r5 == 0) {
            fn_801F75F0((u32) &lbl_8_rodata_284, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            var_r6_2 = (M2C_UNK *) 0;
        } else {
            temp_r0 = (u32) (temp_r5 - 1) >> lbl_8_bss_30;
            if (temp_r0 == 0) {

            } else {
                var_r3_2 = 0x1F - CLZ(temp_r0);
                if (var_r3_2 >= (s32) lbl_8_bss_34) {
                    var_r3_2 = -1;
                }
            }
            if (var_r3_2 != -1) {
                var_r4 = lbl_8_bss_24[var_r3_2];
                if (var_r4 != NULL) {
                    if ((unsigned int) (u32) var_r4 >= (u32) lbl_8_bss_10) {
                        if ((u32) var_r4 >= (u32) ((unsigned int) lbl_8_bss_10 + lbl_8_bss_14)) {
                            goto block_18;
                        }
                        lbl_8_bss_24[var_r3_2] = (int *) (*var_r4);
                        goto block_40;
                    }
block_18:
                    fn_801F75F0((u32) &lbl_8_rodata_2A0, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    var_r6_2 = (M2C_UNK *) 0;
                } else {
                    goto block_20;
                }
            } else {
block_20:
                var_r4 = (M2C_UNK *) lbl_8_bss_18;
                var_r7_2 = 1 << (lbl_8_bss_30 + (var_r3_2 + 1));
                if (var_r3_2 == -1) {
                    var_r7_2 = (temp_r5 + 0xF) & 0xFFFFFFF0;
                }
                temp_r11 = var_r7_2 + 0x10;
                if (temp_r11 > (u32) lbl_8_bss_1C) {
                    var_r8_2 = lbl_8_bss_28;
loop_35:
                    if (var_r8_2 != NULL) {
                        temp_r7 = M2C_FIELD(var_r8_2, s32 *, 8);
                        temp_r6 = (((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10) - temp_r11;
                        if (temp_r6 == 0U) {
                            temp_r4 = M2C_FIELD(var_r8_2, M2C_UNK ***, 4);
                            if (temp_r4 != NULL) {
                                *temp_r4 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
                            }
                            temp_r4_2 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
                            if (temp_r4_2 != NULL) {
                                M2C_FIELD(temp_r4_2, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(var_r8_2, M2C_UNK ***, 4);
                            }
                            if ((M2C_UNK *) lbl_8_bss_28 == var_r8_2) {
                                lbl_8_bss_28 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
                            }
                            var_r4 = (M2C_UNK *) var_r8_2;
                        } else if (temp_r6 > 0x10U) {
                            var_r4 = var_r8_2 + temp_r6;
                            M2C_FIELD(var_r8_2, s32 *, 8) = (s32) (temp_r7 - temp_r11);
                        } else {
                            var_r8_2 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
                            goto loop_35;
                        }
                    }
                    if (var_r8_2 == NULL) {
                        fn_801F75F0((u32) &lbl_8_rodata_2D0, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                        var_r6_2 = (M2C_UNK *) 0;
                    } else {
                        goto block_40;
                    }
                } else {
                    temp_r7_2 = lbl_8_bss_1C - temp_r11;
                    lbl_8_bss_1C = temp_r7_2;
                    lbl_8_bss_18 += temp_r11;
                    if (temp_r7_2 < (u32) lbl_8_bss_20) {
                        lbl_8_bss_20 = temp_r7_2;
                    }
block_40:
                    if (var_r3_2 == -1) {
                        M2C_FIELD(var_r4, u32 *, 8) = temp_r5;
                    } else {
                        M2C_FIELD(var_r4, u32 *, 8) = (u32) var_r3_2;
                    }
                    M2C_FIELD(var_r4, s32 *, 4) = 0;
                    if ((M2C_UNK *) lbl_8_bss_2C != NULL) {
                        M2C_FIELD(lbl_8_bss_2C, M2C_UNK **, 4) = var_r4;
                    }
                    var_r6_2 = var_r4 + 0x10;
                    M2C_FIELD(var_r4, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_2C;
                    lbl_8_bss_2C = (M2C_UNK *) var_r4;
                    M2C_FIELD(var_r4, s32 *, 0xC) = 0;
                }
            }
        }
        sp10 = var_r6_2;
        sp8 = arg1;
        var_r5_2 = M2C_FIELD(arg0, M2C_UNK **, 8);
        temp_r4_3 = (unsigned int) (var_r5_2 + (M2C_FIELD(arg0, s32 *, 4) * 0x30));
        var_ctr_2 = (u32) ((temp_r4_3 + 0x2F) - (u32) var_r5_2) / 48U;
        if ((u32) var_r5_2 < (unsigned int) temp_r4_3) {
            do {
                if (var_r6_2 != NULL) {
                    ((CObj *)(var_r6_2))->f08 = &lbl_8_data_9A0;
                    ((CObj *)(var_r6_2))->f00 = M2C_FIELD(var_r5_2, M2C_UNK **, 0);
                    ((CObj *)(var_r6_2))->f04 = (s32) M2C_FIELD(var_r5_2, s32 *, 4);
                    ((CObj *)(var_r6_2))->f08 = &lbl_8_data_994;
                    ((CObj *)(var_r6_2))->f0C = (s32) M2C_FIELD(var_r5_2, s32 *, 0xC);
                    ((CObj *)(var_r6_2))->f10 = (s32) M2C_FIELD(var_r5_2, s32 *, 0x10);
                    ((CObj *)(var_r6_2))->f14 = (s32) M2C_FIELD(var_r5_2, s32 *, 0x14);
                    ((CObj *)(var_r6_2))->f18 = (s32) M2C_FIELD(var_r5_2, s32 *, 0x18);
                    ((CObj *)(var_r6_2))->f1C = (s32) M2C_FIELD(var_r5_2, s32 *, 0x1C);
                    ((CObj *)(var_r6_2))->f20 = (u8) M2C_FIELD(var_r5_2, u8 *, 0x20);
                    ((CObj *)(var_r6_2))->f24 = (s32) M2C_FIELD(var_r5_2, s32 *, 0x24);
                    ((CObj *)(var_r6_2))->f28 = (s32) M2C_FIELD(var_r5_2, s32 *, 0x28);
                    ((CObj *)(var_r6_2))->f2C = (s32) M2C_FIELD(var_r5_2, s32 *, 0x2C);
                }
                var_r5_2 += 0x30;
                var_r6_2 += 0x30;
                spC += 1;
                var_ctr_2 -= 1;
            } while (var_ctr_2 != 0);
        }
        if (&sp8 != arg0) {
            temp_r3_2 = sp8;
            sp8 = M2C_FIELD(arg0, u32 *, 0);
            M2C_FIELD(arg0, u32 *, 0) = temp_r3_2;
            temp_r3_3 = sp10;
            sp10 = M2C_FIELD(arg0, M2C_UNK **, 8);
            M2C_FIELD(arg0, M2C_UNK **, 8) = temp_r3_3;
            temp_r3_4 = spC;
            spC = M2C_FIELD(arg0, s32 *, 4);
            M2C_FIELD(arg0, s32 *, 4) = temp_r3_4;
        }
        var_r30 = (unsigned char *) (sp10 + (spC * 0x30));
loop_54:
        if ((int *) (u32) var_r30 > sp10) {
            var_r30 -= 0x30;
            M2C_FIELD(M2C_FIELD(var_r30, void **, 8), M2C_UNK (**)(void *, M2C_UNK), 8)(var_r30, -1);
            goto loop_54;
        }
        spC = 0;
        temp_cr0_eq = !sp10;
        if (temp_cr0_eq == 0) {
            if (temp_cr0_eq == 0) {
                temp_r3_5 = sp10 - 0x10;
                if ((s32) temp_r3_5 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    return;
                }
                if ((s32) M2C_FIELD(temp_r3_5, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    return;
                }
                if ((unsigned int) (u32) sp10 >= (u32) lbl_8_bss_10) {
                    if ((u32) sp10 >= (u32) ((unsigned int) lbl_8_bss_10 + lbl_8_bss_14)) {
                        goto block_63;
                    }
                    temp_r4_4 = M2C_FIELD(temp_r3_5, M2C_UNK ***, 4);
                    if (temp_r4_4 != NULL) {
                        *temp_r4_4 = M2C_FIELD(temp_r3_5, M2C_UNK **, 0);
                    }
                    temp_r4_5 = M2C_FIELD(temp_r3_5, M2C_UNK **, 0);
                    if (temp_r4_5 != NULL) {
                        M2C_FIELD(temp_r4_5, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_5, M2C_UNK ***, 4);
                    }
                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_5) {
                        lbl_8_bss_2C = (M2C_UNK *) M2C_FIELD(temp_r3_5, M2C_UNK **, 0);
                    }
  var_r6_3 = (1 << (temp_r7_3 + (lbl_8_bss_30 + 1))) + 0x10;
                     temp_r7_3 = M2C_FIELD(temp_r3_5, u32 *, 8);
                    if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                        var_r6_3 = ((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((u32) lbl_8_bss_18 == (u32) (temp_r3_5 + var_r6_3)) {
                        lbl_8_bss_18 = (u32) temp_r3_5;
                        lbl_8_bss_1C += var_r6_3;
                        return;
                    }
                    if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                        if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_5;
                        }
                        M2C_FIELD(temp_r3_5, M2C_UNK ***, 4) = (int **) (NULL);
                        M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_28;
                        lbl_8_bss_28 = (M2C_UNK *) temp_r3_5;
                        return;
                    }
                    M2C_FIELD(temp_r3_5, M2C_UNK **, 0) = lbl_8_bss_24[temp_r7_3];
                    lbl_8_bss_24[M2C_FIELD(temp_r3_5, u32 *, 8)] = temp_r3_5;
                } else {
block_63:
                    fn_801F75F0((u32) &lbl_8_rodata_364, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                }
            }
        }
    }
}
