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
extern u8 lbl_8_rodata_304[41];
extern u8 lbl_8_rodata_330[49];
extern f64 lbl_8_rodata_364[7];

extern f32 fn_8_39BB0();                    /* extern */
extern M2C_UNK fn_8_A744();                          /* extern */
extern M2C_UNK fn_8_A908();                 /* extern */
extern M2C_UNK fn_8_AAC4();                             /* extern */
extern M2C_UNK fn_8_AACC();                          /* extern */
extern M2C_UNK fn_8_AAF4();                             /* extern */

void fn_8_A390(s32 arg0, u8 *arg1) {
    f32 temp_f1;
    s32 var_r6;
    u32 temp_r7;
    u8 **temp_r4;
    u8 *temp_r28;
    u8 *temp_r28_2;
    u8 *temp_r28_3;
    u8 *temp_r29;
    u8 *temp_r29_2;
    u8 *temp_r29_3;
    u8 *temp_r3;
    u8 *temp_r4_2;

    temp_r29 = M2C_FIELD(arg1, u8 **, 0);
    if (temp_r29 != 0) {
        temp_r28 = M2C_FIELD(temp_r29, u8 **, 0);
        if (temp_r28 != 0) {
            if ((u32) M2C_FIELD(temp_r28, u32 *, 0) != 0U) {
                ((M2C_UNK (*)())fn_8_A390)();
            }
            if ((u32) M2C_FIELD(temp_r28, u32 *, 4) != 0U) {
                ((M2C_UNK (*)())fn_8_A390)(arg0);
            }
            fn_8_AAF4(arg0);
            fn_8_AACC(temp_r28 + 0xC);
            fn_8_AAC4(arg0);
            fn_8_A908(temp_r28, 1);
        }
        temp_r28_2 = M2C_FIELD(temp_r29, u8 **, 4);
        if (temp_r28_2 != 0) {
            if ((u32) M2C_FIELD(temp_r28_2, u32 *, 0) != 0U) {
                ((M2C_UNK (*)())fn_8_A390)(arg0);
            }
            if ((u32) M2C_FIELD(temp_r28_2, u32 *, 4) != 0U) {
                ((M2C_UNK (*)())fn_8_A390)(arg0);
            }
            fn_8_AAF4(arg0);
            fn_8_AACC(temp_r28_2 + 0xC);
            fn_8_AAC4(arg0);
            fn_8_A908(temp_r28_2, 1);
        }
        fn_8_AAF4(arg0);
        fn_8_39BB0(temp_r29 + 0xC, -1);
        fn_8_AAC4(arg0);
        fn_8_A744(temp_r29);
    }
    temp_r28_3 = M2C_FIELD(arg1, u8 **, 4);
    if (temp_r28_3 != 0) {
        temp_r29_2 = M2C_FIELD(temp_r28_3, u8 **, 0);
        if (temp_r29_2 != 0) {
            if ((u32) M2C_FIELD(temp_r29_2, u32 *, 0) != 0U) {
                ((M2C_UNK (*)())fn_8_A390)(arg0);
            }
            if ((u32) M2C_FIELD(temp_r29_2, u32 *, 4) != 0U) {
                ((M2C_UNK (*)())fn_8_A390)(arg0);
            }
            fn_8_AAF4(arg0);
            fn_8_AACC(temp_r29_2 + 0xC);
            fn_8_AAC4(arg0);
            fn_8_A908(temp_r29_2, 1);
        }
        temp_r29_3 = M2C_FIELD(temp_r28_3, u8 **, 4);
        if (temp_r29_3 != 0) {
            if ((u32) M2C_FIELD(temp_r29_3, u32 *, 0) != 0U) {
                ((M2C_UNK (*)())fn_8_A390)(arg0);
            }
            if ((u32) M2C_FIELD(temp_r29_3, u32 *, 4) != 0U) {
                ((M2C_UNK (*)())fn_8_A390)(arg0);
            }
            fn_8_AAF4(arg0);
            fn_8_AACC(temp_r29_3 + 0xC);
            fn_8_AAC4(arg0);
            fn_8_A908(temp_r29_3, 1);
        }
        fn_8_AAF4(arg0);
        fn_8_39BB0(temp_r28_3 + 0xC, -1);
        fn_8_AAC4(arg0);
        fn_8_A744(temp_r28_3);
    }
    /* add `extern f32 fn_8_39BB0(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_f1 = fn_8_39BB0(arg1 + 0xC, -1);
    if (arg1 != 0) {
        temp_r3 = arg1 - 0x10;
        if ((s32) temp_r3 & 0xF) {
            fn_801F75F0((u32) lbl_8_rodata_304, temp_f1);
            return;
        }
        if ((s32) M2C_FIELD(temp_r3, s32 *, 0xC) != 0) {
            fn_801F75F0((u32) lbl_8_rodata_330, temp_f1);
            return;
        }
        if (((u32)(arg1) < (u32) lbl_8_bss_10) || ((u32)(arg1) >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
            fn_801F75F0((u32) lbl_8_rodata_364, temp_f1);
            return;
        }
        temp_r4 = M2C_FIELD(temp_r3, u8 ***, 4);
        if (temp_r4 != 0) {
            *temp_r4 = M2C_FIELD(temp_r3, u8 **, 0);
        }
        temp_r4_2 = M2C_FIELD(temp_r3, u8 **, 0);
        if (temp_r4_2 != 0) {
            M2C_FIELD(temp_r4_2, u8 ***, 4) = (u8 **) M2C_FIELD(temp_r3, u8 ***, 4);
        }
        if ((u32) lbl_8_bss_2C == (u32)((unsigned char *)(temp_r3))) {
            lbl_8_bss_2C = (u32) M2C_FIELD(temp_r3, u8 **, 0);
        }
        temp_r7 = M2C_FIELD(temp_r3, u32 *, 8);
        var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
        if (temp_r7 >= (u32) lbl_8_bss_34) {
            var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
        }
        if ((u32) lbl_8_bss_18 == (u32) (temp_r3 + var_r6)) {
            lbl_8_bss_18 = (u32) temp_r3;
            lbl_8_bss_1C += var_r6;
            return;
        }
        if (temp_r7 >= (u32) lbl_8_bss_34) {
            if ((u32) lbl_8_bss_28 != 0) {
                M2C_FIELD(lbl_8_bss_28, u8 **, 4) = temp_r3;
            }
            M2C_FIELD(temp_r3, u8 ***, 4) = 0;
            M2C_FIELD(temp_r3, u8 **, 0) = (u8 *) lbl_8_bss_28;
            lbl_8_bss_28 = (unsigned char *)(temp_r3);
            return;
        }
        M2C_FIELD(temp_r3, u8 **, 0) = (u8 *) *(lbl_8_bss_24 + (temp_r7 * 4));
        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3, u32 *, 8) * 4)) = (unsigned char)(temp_r3);
    }
}
