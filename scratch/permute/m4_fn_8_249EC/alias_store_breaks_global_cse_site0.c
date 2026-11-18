#include "types.h"

M2C_UNK fn_8_39790(M2C_UNK *, u8 *, u8 **);     /* extern */
f32 fn_8_4131C(M2C_UNK *, u8 *, s32 *, u8 ***); /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern u32 lbl_8_bss_18;
extern u8 *lbl_8_bss_1C;
extern u8 *lbl_8_bss_24;
extern u8 *lbl_8_bss_28;
extern u32 lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

void fn_8_249EC(u8 *arg0) {
    M2C_UNK *sp34;
    u8 **sp30;
    M2C_UNK *sp2C;
    u8 **sp28;
    u8 *sp24;
    M2C_UNK sp20;
    u8 *sp1C;
    M2C_UNK sp18;
    s32 sp14;
    M2C_UNK sp10;
    s32 spC;
    M2C_UNK sp8;
    M2C_UNK **temp_r4_3;
    M2C_UNK **temp_r4_5;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r0_2;
    M2C_UNK *temp_r3_3;
    M2C_UNK *temp_r3_4;
    M2C_UNK *temp_r4;
    M2C_UNK *temp_r4_2;
    M2C_UNK *temp_r4_4;
    M2C_UNK *temp_r4_6;
    f32 var_f1;
    s32 temp_r31;
    s32 var_r6;
    s32 var_r6_2;
    u32 temp_r7;
    u32 temp_r7_2;
    u8 *temp_r3;
    u8 *temp_r3_2;

    temp_r31 = (int)(arg0 + 0x138);
    temp_r3 = M2C_FIELD(arg0, u8 **, 0x138);
    sp30 = M2C_FIELD(temp_r3, u8 ***, 8);
    temp_r4 = M2C_FIELD(temp_r3, M2C_UNK **, 0xC);
    *((s32 *) &sp34) = temp_r4;
    if (temp_r4 != 0) {
        *temp_r4 += 1;
    }
    sp24 = M2C_FIELD(arg0, u8 **, 0x138);
    fn_8_39790(&sp20, arg0 + 0x134, &sp24);
    temp_r3_2 = M2C_FIELD(arg0, u8 **, 0x138);
    sp28 = M2C_FIELD(temp_r3_2, u8 ***, 8);
  sp2C = temp_r4_2;
     temp_r4_2 = M2C_FIELD(temp_r3_2, M2C_UNK **, 0xC);
    if (temp_r4_2 != 0) {
        *temp_r4_2 += 1;
    }
    sp1C = M2C_FIELD(arg0, u8 **, 0x138);
    fn_8_39790(&sp18, arg0 + 0x134, &sp1C);
    sp14 = temp_r31;
    fn_8_4131C(&sp10, arg0 + 0x134, &sp14, &sp30);
    spC = temp_r31;
    var_f1 = fn_8_4131C(&sp8, arg0 + 0x134, &spC, &sp28);
    if (sp2C != 0) {
        temp_r0 = (int *)(*sp2C - 1);
        *sp2C = (int)(temp_r0);
        if (temp_r0 == 0) {
            if (sp2C != 0) {
                temp_r3_3 = sp2C - 0x10;
                if ((s32) temp_r3_3 & 0xF) {
                    var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_304, var_f1));
                } else if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0xC) != 0) {
                    var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_330, var_f1));
                } else if (((u32)(sp2C) < (u32) lbl_8_bss_10) || ((u32)(sp2C) >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    var_f1 = M2C_BITWISE(f32, fn_801F75F0((u32) &lbl_8_rodata_364, var_f1));
                } else {
                    temp_r4_3 = M2C_FIELD(temp_r3_3, M2C_UNK ***, 4);
                    if (temp_r4_3 != 0) {
                        *temp_r4_3 = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
                    }
                    temp_r4_4 = M2C_FIELD(temp_r3_3, M2C_UNK **, 0);
                    if (temp_r4_4 != 0) {
                        M2C_FIELD(temp_r4_4, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_3, M2C_UNK ***, 4);
                    }
                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_3) {
                        lbl_8_bss_2C = (unsigned int)(M2C_FIELD(temp_r3_3, M2C_UNK **, 0));
                    }
                    temp_r7 = M2C_FIELD(temp_r3_3, u32 *, 8);
                    var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7 >= (u32) lbl_8_bss_34) {
                        var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((u8 *)((M2C_UNK *) lbl_8_bss_18) == (u8 *) (temp_r3_3 + var_r6)) {
                        lbl_8_bss_18 = (unsigned int)(temp_r3_3);
                        lbl_8_bss_1C += var_r6;
                    } else if (temp_r7 >= (u32) lbl_8_bss_34) {
                        if ((M2C_UNK *) lbl_8_bss_28 != 0) {
                            M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_3;
                        }
                        M2C_FIELD(temp_r3_3, M2C_UNK ***, 4) = 0;
                        M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = (int *)(lbl_8_bss_28);
                        lbl_8_bss_28 = (unsigned char *)(temp_r3_3);
                    } else {
                        M2C_FIELD(temp_r3_3, M2C_UNK **, 0) = (int *)(*(lbl_8_bss_24 + (temp_r7 * 4)));
                        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_3, u32 *, 8) * 4)) = (unsigned char)(temp_r3_3);
                    }
                }
            }
            if (sp28 != 0) {
                var_f1 = M2C_FIELD(*sp28, f32 (*)(M2C_UNK), 8)(1);
            }
        }
        sp2C = 0;
        sp28 = 0;
    }
    if (sp34 != 0) {
        temp_r0_2 = (int *)(*sp34 - 1);
        *sp34 = (int)(temp_r0_2);
        if (temp_r0_2 == 0) {
            if (sp34 != 0) {
                temp_r3_4 = sp34 - 0x10;
                if ((s32) temp_r3_4 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, var_f1);
                } else if ((s32) M2C_FIELD(temp_r3_4, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, var_f1);
                } else if (((u32)(sp34) < (u32) lbl_8_bss_10) || ((u32)(sp34) >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364, var_f1);
                } else {
                    temp_r4_5 = M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
                    if (temp_r4_5 != 0) {
                        *temp_r4_5 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
                    }
                    temp_r4_6 = M2C_FIELD(temp_r3_4, M2C_UNK **, 0);
                    if (temp_r4_6 != 0) {
                        M2C_FIELD(temp_r4_6, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_4, M2C_UNK ***, 4);
                    }
                    if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_4) {
                        lbl_8_bss_2C = (unsigned int)(M2C_FIELD(temp_r3_4, M2C_UNK **, 0));
                    }
                    temp_r7_2 = M2C_FIELD(temp_r3_4, u32 *, 8);
                    var_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                        var_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((u8 *)((M2C_UNK *) lbl_8_bss_18) == (u8 *) (temp_r3_4 + var_r6_2)) {
                        lbl_8_bss_18 = (unsigned int)(temp_r3_4);
                        lbl_8_bss_1C += var_r6_2;
                    } else if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                        if ((M2C_UNK *) lbl_8_bss_28 != 0) {
                            M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_4;
                        }
                        M2C_FIELD(temp_r3_4, M2C_UNK ***, 4) = 0;
                        M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = (int *)(lbl_8_bss_28);
                        lbl_8_bss_28 = (unsigned char *)(temp_r3_4);
                    } else {
                        M2C_FIELD(temp_r3_4, M2C_UNK **, 0) = (int *)(*(lbl_8_bss_24 + (temp_r7_2 * 4)));
                        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_4, u32 *, 8) * 4)) = (unsigned char)(temp_r3_4);
                    }
                }
            }
            if (sp30 != 0) {
                M2C_FIELD(*sp30, M2C_UNK (*)(M2C_UNK), 8)(1);
            }
        }
        sp34 = 0;
        sp30 = 0;
    }
}
