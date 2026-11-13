#include "types.h"

M2C_UNK fn_8_4DD3C(M2C_UNK *, s32);                 /* extern */
extern M2C_UNK __files;
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern M2C_UNK *lbl_8_bss_18;
__declspec(section ".data") extern u32 lbl_8_bss_1C;
__declspec(section ".data") extern u32 lbl_8_bss_20;
__declspec(section ".data") extern u8 lbl_8_bss_24[];
extern M2C_UNK *lbl_8_bss_28;
extern M2C_UNK *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern s32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_2A0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_2D0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_ED0;

M2C_UNK fn_8_4CC84[0](void *arg0, s32 arg1, u8 arg2, u8 arg3, void *arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    M2C_UNK **temp_r4;
    M2C_UNK *temp_r4_2;
    M2C_UNK *temp_r4_3;
    M2C_UNK *var_r31;
    M2C_UNK *var_r4;
    M2C_UNK *var_r7;
    s32 *temp_r4_4;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 var_r3;
    s32 var_r6;
    u32 temp_r0;
    u32 temp_r10;
    u32 temp_r5;
    u32 temp_r6_3;

    if ((u32) M2C_FIELD(arg0, u32 *, 0) > -2U) {
        fn_801F7510((u32) (&__files + 0xA0), (u32) &lbl_8_rodata_ED0, farg0, farg1, farg2, farg3, farg4, farg5, farg6, farg7);
        abort();
    }
    temp_r0 = 0x27U >> lbl_8_bss_30;
    if (temp_r0 == 0) {
        var_r3 = 0;
    } else {
        var_r3 = 0x1F - CLZ(temp_r0);
        if (var_r3 >= (s32) lbl_8_bss_34) {
            var_r3 = -1;
        }
    }
    if (var_r3 != -1) {
        temp_r6 = var_r3 * 4;
        var_r4 = (int *) (M2C_FIELD(lbl_8_bss_24 + temp_r6, M2C_UNK *, 0));
        if (var_r4 != NULL) {
            if ((u32) var_r4 >= (u32) (unsigned int) lbl_8_bss_10) {
                if ((u32) var_r4 >= (u32) ((unsigned int) lbl_8_bss_10 + lbl_8_bss_14)) {
                    goto block_10;
                }
                *(lbl_8_bss_24 + temp_r6) = M2C_FIELD(var_r4, M2C_UNK *, 0);
                goto block_32;
            }
block_10:
            fn_801F75F0((u32) &lbl_8_rodata_2A0, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            var_r31 = NULL;
        } else {
            goto block_12;
        }
    } else {
block_12:
        var_r6 = 0x30;
        var_r4 = lbl_8_bss_18;
        if (var_r3 != -1) {
            var_r6 = 1 << (lbl_8_bss_30 + (var_r3 + 1));
        }
        temp_r10 = var_r6 + 0x10;
        if (temp_r10 > (u32) lbl_8_bss_1C) {
            var_r7 = lbl_8_bss_28;
loop_27:
            if (var_r7 != NULL) {
                temp_r6_2 = M2C_FIELD(var_r7, s32 *, 8);
                temp_r5 = (((temp_r6_2 + 0xF) & 0xFFFFFFF0) + 0x10) - temp_r10;
                if (temp_r5 == 0U) {
                    temp_r4 = M2C_FIELD(var_r7, M2C_UNK ***, 4);
                    if (temp_r4 != NULL) {
                        *temp_r4 = M2C_FIELD(var_r7, M2C_UNK **, 0);
                    }
                    temp_r4_2 = M2C_FIELD(var_r7, M2C_UNK **, 0);
                    if (temp_r4_2 != NULL) {
                        M2C_FIELD(temp_r4_2, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(var_r7, M2C_UNK ***, 4);
                    }
                    if ((M2C_UNK *) lbl_8_bss_28 == var_r7) {
                        lbl_8_bss_28 = M2C_FIELD(var_r7, M2C_UNK **, 0);
                    }
                    var_r4 = var_r7;
                } else if (temp_r5 > 0x10U) {
                    var_r4 = var_r7 + temp_r5;
                    M2C_FIELD(var_r7, s32 *, 8) = (s32) (temp_r6_2 - temp_r10);
                } else {
                    var_r7 = M2C_FIELD(var_r7, M2C_UNK **, 0);
                    goto loop_27;
                }
            }
            if (var_r7 == NULL) {
                fn_801F75F0((u32) &lbl_8_rodata_2D0, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                var_r31 = NULL;
            } else {
                goto block_32;
            }
        } else {
            temp_r6_3 = lbl_8_bss_1C - temp_r10;
            lbl_8_bss_1C = temp_r6_3;
            lbl_8_bss_18 += temp_r10;
            if (temp_r6_3 < (u32) lbl_8_bss_20) {
                lbl_8_bss_20 = temp_r6_3;
            }
block_32:
            if (var_r3 == -1) {
                M2C_FIELD(var_r4, s32 *, 8) = 0x28;
            } else {
                M2C_FIELD(var_r4, s32 *, 8) = var_r3;
            }
            M2C_FIELD(var_r4, s32 *, 4) = 0;
            if ((M2C_UNK *) lbl_8_bss_2C != NULL) {
                M2C_FIELD(lbl_8_bss_2C, M2C_UNK **, 4) = var_r4;
            }
            var_r31 = var_r4 + 0x10;
            M2C_FIELD(var_r4, M2C_UNK **, 0) = lbl_8_bss_2C;
            lbl_8_bss_2C = var_r4;
            M2C_FIELD(var_r4, s32 *, 0xC) = 0;
        }
    }
    temp_r4_3 = var_r31 + 0xC;
    if (temp_r4_3 != NULL) {
        M2C_FIELD(var_r31, s32 *, 0xC) = (s32) M2C_FIELD(arg4, s32 *, 0);
        M2C_FIELD(temp_r4_3, s32 *, 4) = (s32) M2C_FIELD(arg4, s32 *, 4);
        M2C_FIELD(temp_r4_3, s32 *, 8) = (s32) M2C_FIELD(arg4, s32 *, 8);
        M2C_FIELD(temp_r4_3, s32 *, 0xC) = (s32) M2C_FIELD(arg4, s32 *, 0xC);
        M2C_FIELD(temp_r4_3, s32 *, 0x10) = (s32) M2C_FIELD(arg4, s32 *, 0x10);
        M2C_FIELD(temp_r4_3, s32 *, 0x14) = (s32) M2C_FIELD(arg4, s32 *, 0x14);
        M2C_FIELD(temp_r4_3, s32 **, 0x18) = (s32 *) M2C_FIELD(arg4, s32 **, 0x18);
        temp_r4_4 = M2C_FIELD(temp_r4_3, s32 **, 0x18);
        if (temp_r4_4 != NULL) {
            *temp_r4_4 += 1;
        }
    }
    M2C_FIELD(var_r31, s32 *, 4) = 0;
    M2C_FIELD(var_r31, M2C_UNK **, 0) = NULL;
    M2C_FIELD(var_r31, s32 *, 8) = (s32) (arg1 | (M2C_FIELD(var_r31, s32 *, 8) & 1));
    if (arg2 != 0) {
        M2C_FIELD(arg1, M2C_UNK **, 0) = var_r31;
    } else {
        M2C_FIELD(arg1, M2C_UNK **, 4) = var_r31;
    }
    M2C_FIELD(arg0, u32 *, 0) = (u32) (M2C_FIELD(arg0, u32 *, 0) + 1);
    fn_8_4DD3C(var_r31, M2C_FIELD(arg0, s32 *, 4));
    if (arg3 != 0) {
        M2C_FIELD(arg0, M2C_UNK **, 0xC) = var_r31;
    }
    return var_r31;
}
