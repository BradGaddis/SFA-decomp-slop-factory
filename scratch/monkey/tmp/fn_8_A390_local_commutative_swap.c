#include "types.h"

f32 fn_8_39BB0(void *, M2C_UNK);                    /* extern */
M2C_UNK fn_8_A744(void *);                          /* extern */
M2C_UNK fn_8_A908(void *, M2C_UNK);                 /* extern */
M2C_UNK fn_8_AAC4(s32);                             /* extern */
M2C_UNK fn_8_AACC(void *);                          /* extern */
M2C_UNK fn_8_AAF4(s32);                             /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern void *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern u8 lbl_8_bss_24[];
extern void *lbl_8_bss_28;
extern void *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

void fn_8_A390(s32 arg0, u8 *arg1) {
    f32 temp_f1;
    s32 var_r6;
    u32 temp_r7;
    void **temp_r4;
    u8 *temp_r28;
    u8 *temp_r28_2;
    u8 *temp_r28_3;
    u8 *temp_r29;
    temp_r29_2 * u8;
    u8 *temp_r29_3;
    u8 *temp_r3;
    void *temp_r4_2;

    temp_r29 = M2C_FIELD(arg1, void **, 0);
    if (temp_r29 != NULL) {
        temp_r28 = M2C_FIELD(temp_r29, void **, 0);
        if (temp_r28 != NULL) {
            if ((u32) M2C_FIELD(temp_r28, u32 *, 0) != 0U) {
extern M2C_UNK fn_8_A390();
            }
            if ((u32) M2C_FIELD(temp_r28, u32 *, 4) != 0U) {
                fn_8_A390(arg0);
            }
            fn_8_AAF4(arg0);
            fn_8_AACC(temp_r28 + 0xC);
            fn_8_AAC4(arg0);
            fn_8_A908(temp_r28, 1);
        }
        temp_r28_2 = M2C_FIELD(temp_r29, void **, 4);
        if (temp_r28_2 != NULL) {
            if ((u32) M2C_FIELD(temp_r28_2, u32 *, 0) != 0U) {
                fn_8_A390(arg0);
            }
            if ((u32) M2C_FIELD(temp_r28_2, u32 *, 4) != 0U) {
                fn_8_A390(arg0);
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
    temp_r28_3 = M2C_FIELD(arg1, void **, 4);
    if (temp_r28_3 != NULL) {
        temp_r29_2 = M2C_FIELD(temp_r28_3, void **, 0);
        if (temp_r29_2 != NULL) {
            if ((u32) M2C_FIELD(temp_r29_2, u32 *, 0) != 0U) {
                fn_8_A390(arg0);
            }
            if ((u32) M2C_FIELD(temp_r29_2, u32 *, 4) != 0U) {
                fn_8_A390(arg0);
            }
            fn_8_AAF4(arg0);
            fn_8_AACC(temp_r29_2 + 0xC);
            fn_8_AAC4(arg0);
            fn_8_A908(temp_r29_2, 1);
        }
        temp_r29_3 = M2C_FIELD(temp_r28_3, void **, 4);
        if (temp_r29_3 != NULL) {
            if ((u32) M2C_FIELD(temp_r29_3, u32 *, 0) != 0U) {
                fn_8_A390(arg0);
            }
            if ((u32) M2C_FIELD(temp_r29_3, u32 *, 4) != 0U) {
                fn_8_A390(arg0);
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
    temp_f1 = fn_8_39BB0(arg1 + 0xC, -1);
    if (arg1 != NULL) {
        temp_r3 = arg1 - 0x10;
        if ((s32) temp_r3 & 0xF) {
            fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            return;
        }
        if ((s32) M2C_FIELD(temp_r3, s32 *, 0xC) != 0) {
            fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            return;
        }
        if ((arg1 < (u32) (unsigned int) lbl_8_bss_10) || (arg1 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
            fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
            return;
        }
        temp_r4 = M2C_FIELD(temp_r3, void ***, 4);
        if (temp_r4 != NULL) {
            *temp_r4 = M2C_FIELD(temp_r3, void **, 0);
        }
        temp_r4_2 = M2C_FIELD(temp_r3, void **, 0);
        if (temp_r4_2 != NULL) {
            M2C_FIELD(temp_r4_2, void ***, 4) = (void **) M2C_FIELD(temp_r3, void ***, 4);
        }
        if ((void *) lbl_8_bss_2C == temp_r3) {
            lbl_8_bss_2C = M2C_FIELD(temp_r3, void **, 0);
        }
        temp_r7 = M2C_FIELD(temp_r3, u32 *, 8);
        var_r6 = (1 << (temp_r7 + (1 + lbl_8_bss_30))) + 0x10;
        if (temp_r7 >= (u32) lbl_8_bss_34) {
            var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
        }
        if ((void *) lbl_8_bss_18 == (void *) (temp_r3 + var_r6)) {
            lbl_8_bss_18 = temp_r3;
            lbl_8_bss_1C += var_r6;
            return;
        }
        if (temp_r7 >= (u32) lbl_8_bss_34) {
            if ((void *) lbl_8_bss_28 != NULL) {
                M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3;
            }
            M2C_FIELD(temp_r3, void ***, 4) = NULL;
            M2C_FIELD(temp_r3, void **, 0) = (void *) lbl_8_bss_28;
            lbl_8_bss_28 = temp_r3;
            return;
        }
        M2C_FIELD(temp_r3, void **, 0) = (void *) M2C_FIELD(lbl_8_bss_24 + (temp_r7 * 4), M2C_UNK *, 0);
        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3, u32 *, 8) * 4)) = (unsigned char) (temp_r3);
    }
}
