#include "types.h"
extern u32 lbl_8_bss_10;
extern u32 lbl_8_bss_14;
extern u32 lbl_8_bss_18;
extern u8 *lbl_8_bss_1C;
extern u8 *lbl_8_bss_24;
extern u8 *lbl_8_bss_28;
extern u32 lbl_8_bss_2C;
extern u32 lbl_8_bss_30;
extern u32 lbl_8_bss_34;
extern f64 lbl_8_data_128C[21];
extern u32 lbl_8_data_1334[7];
extern f64 lbl_8_data_183C[21];
extern f64 lbl_8_data_1D68[21];
extern u8 lbl_8_rodata_304[41];
extern u8 lbl_8_rodata_330[49];
extern f64 lbl_8_rodata_364[7];

extern M2C_UNK fn_8_271E0();                 /* extern */
extern M2C_UNK fn_8_39BB0();             /* extern */
extern M2C_UNK fn_8_3B768(); /* extern */
extern f32 fn_8_4131C();    /* extern */
extern M2C_UNK fn_8_42020();                          /* extern */
u8 *fn_8_4AB4(M2C_UNK);                           /* extern */
extern M2C_UNK fn_8_7634();                /* extern */

void fn_8_2E62C(u8 const *arg0, s32 arg1) {
    M2C_UNK sp2C;
    u8 **sp28;
    u8 **sp24;
    u8 **sp20;
    u8 **sp1C;
    M2C_UNK sp10;
    s32 sp14;
    u32 sp18;
    s32 spC;
    M2C_UNK sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    s32 var_r6;
    s32 var_r6_2;
    s8 var_r28;
    u32 temp_r7;
    u32 temp_r7_2;
    u8 **temp_r3_2;
    u8 **temp_r3_4;
    u8 **temp_r4;
    u8 **temp_r4_3;
    u8 *temp_r0;
    u8 *temp_r0_2;
    u8 *temp_r3;
    u8 *temp_r3_3;
    u8 *temp_r4_2;
    u8 *temp_r4_4;

    temp_r3 = fn_8_4AB4(8);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, u32 **, 0) = lbl_8_data_1334;
        M2C_FIELD(temp_r3, u32 **, 0) = (u32 *) lbl_8_data_128C;
        M2C_FIELD(temp_r3, s32 *, 4) = 0;
        M2C_FIELD(temp_r3, u32 **, 0) = (u32 *) lbl_8_data_183C;
    }
    fn_8_7634(&sp24, temp_r3);
    sp14 = arg1 + 4;
    temp_f1 = fn_8_4131C(&sp10, arg1, &sp14, &sp24);
    if (sp28 != 0) {
        temp_r0 = *sp28 - 1;
        *sp28 = temp_r0;
        if (temp_r0 == 0) {
            if (sp28 != 0) {
                temp_r3_2 = sp28 - 0x10;
                if ((s32) temp_r3_2 & 0xF) {
                    fn_801F75F0((u32) lbl_8_rodata_304, temp_f1);
                } else if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) lbl_8_rodata_330, temp_f1);
                } else if (((u32)(sp28) < (u32) lbl_8_bss_10) || ((u32)(sp28) >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) lbl_8_rodata_364, temp_f1);
                } else {
                    temp_r4 = M2C_FIELD(temp_r3_2, u8 ***, 4);
                    if (temp_r4 != 0) {
                        *temp_r4 = M2C_FIELD(temp_r3_2, u8 **, 0);
                    }
                    temp_r4_2 = M2C_FIELD(temp_r3_2, u8 **, 0);
                    if (temp_r4_2 != 0) {
                        M2C_FIELD(temp_r4_2, u8 ***, 4) = (u8 **) M2C_FIELD(temp_r3_2, u8 ***, 4);
                    }
                    if ((u8 *)(((unsigned char *)(u32) lbl_8_bss_2C)) == (u8 *)(temp_r3_2)) {
                        lbl_8_bss_2C = (u32) M2C_FIELD(temp_r3_2, u8 **, 0);
                    }
  temp_r7 = M2C_FIELD(temp_r3_2, u32 *, 8);
   var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7 >= (u32) lbl_8_bss_34) {
                        var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((u32) lbl_8_bss_18 == (u32) (temp_r3_2 + var_r6)) {
                        lbl_8_bss_18 = (u32) temp_r3_2;
                        lbl_8_bss_1C += var_r6;
                    } else if (temp_r7 >= (u32) lbl_8_bss_34) {
                        if ((u32) lbl_8_bss_28 != 0) {
                            M2C_FIELD(lbl_8_bss_28, u8 ***, 4) = temp_r3_2;
                        }
                        M2C_FIELD(temp_r3_2, u8 ***, 4) = 0;
                        M2C_FIELD(temp_r3_2, u8 **, 0) = (u8 *) lbl_8_bss_28;
                        lbl_8_bss_28 = (unsigned char *)(temp_r3_2);
                    } else {
                        M2C_FIELD(temp_r3_2, u8 **, 0) = (unsigned char *)(*(lbl_8_bss_24 + (temp_r7 * 4)));
                        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_2, u32 *, 8) * 4)) = (unsigned char)(temp_r3_2);
                    }
                }
            }
            if (sp24 != 0) {
                M2C_FIELD(*sp24, M2C_UNK (*)(M2C_UNK), 8)(1);
            }
        }
        sp28 = 0;
        sp24 = 0;
    }
    sp18 = M2C_FIELD(arg0, u32 *, 0x14);
loop_64:
    if ((u32)(sp18) != (u32)((u8 *) (arg0 + 0xC))) {
        var_r28 = 0;
        temp_r3_3 = fn_8_4AB4(0x28);
        if (temp_r3_3 != 0) {
            fn_8_271E0(&sp2C, sp18 + 0xC);
            M2C_FIELD(temp_r3_3, u32 **, 0) = lbl_8_data_1334;
            M2C_FIELD(temp_r3_3, u32 **, 0) = (u32 *) lbl_8_data_128C;
            M2C_FIELD(temp_r3_3, s32 *, 4) = 0;
            var_r28 = 1;
            M2C_FIELD(temp_r3_3, u32 **, 0) = (u32 *) lbl_8_data_1D68;
            M2C_FIELD(temp_r3_3, s8 *, 8) = 1;
            M2C_FIELD(temp_r3_3, s32 *, 0xC) = 0;
            M2C_FIELD(temp_r3_3, s32 *, 0x10) = -1;
            M2C_FIELD(temp_r3_3, s32 *, 0x14) = 0;
            M2C_FIELD(temp_r3_3, s32 *, 0x18) = 0;
            fn_8_3B768(temp_r3_3 + 0x1C, &sp2C, 1, lbl_8_data_1D68, 0);
        }
        fn_8_7634(&sp1C, temp_r3_3);
        spC = arg1 + 4;
        /* add `extern f32 fn_8_4131C(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_f1_2 = fn_8_4131C(&sp8, arg1, &spC, &sp1C);
        if (sp20 != 0) {
            temp_r0_2 = *sp20 - 1;
            *sp20 = temp_r0_2;
            if (temp_r0_2 == 0) {
                if (sp20 != 0) {
                    temp_r3_4 = sp20 - 0x10;
                    if ((s32) temp_r3_4 & 0xF) {
                        fn_801F75F0((u32) lbl_8_rodata_304, temp_f1_2);
                    } else if ((s32) M2C_FIELD(temp_r3_4, s32 *, 0xC) != 0) {
                        fn_801F75F0((u32) lbl_8_rodata_330, temp_f1_2);
                    } else if (((u32)(sp20) < (u32) lbl_8_bss_10) || ((u32)(sp20) >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        fn_801F75F0((u32) lbl_8_rodata_364, temp_f1_2);
                    } else {
                        temp_r4_3 = M2C_FIELD(temp_r3_4, u8 ***, 4);
                        if (temp_r4_3 != 0) {
                            *temp_r4_3 = M2C_FIELD(temp_r3_4, u8 **, 0);
                        }
                        temp_r4_4 = M2C_FIELD(temp_r3_4, u8 **, 0);
                        if (temp_r4_4 != 0) {
                            M2C_FIELD(temp_r4_4, u8 ***, 4) = (u8 **) M2C_FIELD(temp_r3_4, u8 ***, 4);
                        }
                        if ((u8 *)(((unsigned char *)(u32) lbl_8_bss_2C)) == (u8 *)(temp_r3_4)) {
                            lbl_8_bss_2C = (u32) M2C_FIELD(temp_r3_4, u8 **, 0);
                        }
                        temp_r7_2 = M2C_FIELD(temp_r3_4, u32 *, 8);
                        var_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
                        if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                            var_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
                        }
                        if ((u32) lbl_8_bss_18 == (u32) (temp_r3_4 + var_r6_2)) {
                            lbl_8_bss_18 = (u32) temp_r3_4;
                            lbl_8_bss_1C += var_r6_2;
                        } else if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                            if ((u32) lbl_8_bss_28 != 0) {
                                M2C_FIELD(lbl_8_bss_28, u8 ***, 4) = temp_r3_4;
                            }
                            M2C_FIELD(temp_r3_4, u8 ***, 4) = 0;
                            M2C_FIELD(temp_r3_4, u8 **, 0) = (u8 *) lbl_8_bss_28;
                            lbl_8_bss_28 = (unsigned char *)(temp_r3_4);
                        } else {
                            M2C_FIELD(temp_r3_4, u8 **, 0) = (unsigned char *)(*(lbl_8_bss_24 + (temp_r7_2 * 4)));
                            *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_4, u32 *, 8) * 4)) = (unsigned char)(temp_r3_4);
                        }
                    }
                }
                if (sp1C != 0) {
                    M2C_FIELD(*sp1C, M2C_UNK (*)(M2C_UNK), 8)(1);
                }
            }
            sp20 = 0;
            sp1C = 0;
        }
        if (var_r28 != 0) {
            fn_8_39BB0(&sp2C, -1);
        }
        fn_8_42020(&sp18);
        goto loop_64;
    }
}
