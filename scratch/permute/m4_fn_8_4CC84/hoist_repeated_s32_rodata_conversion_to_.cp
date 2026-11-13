#include "types.h"



extern "C" M2C_UNK abort();

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_801F7510(M2C_UNK, M2C_UNK, f32, f32, f32, f32, f32, f32, f32, f32);
extern "C" M2C_UNK fn_801F75F0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

M2C_UNK fn_8_4DD3C(M2C_UNK *, s32);                 /* extern */
extern "C" M2C_UNK __files;
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern "C" M2C_UNK *lbl_8_bss_18;
__declspec(section ".data") extern u32 lbl_8_bss_1C;
__declspec(section ".data") extern u32 lbl_8_bss_20;
__declspec(section ".data") extern u8 lbl_8_bss_24[];
extern "C" M2C_UNK *lbl_8_bss_28;
extern "C" M2C_UNK *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern s32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_2A0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_2D0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_ED0;

extern "C" M2C_UNK *fn_8_4CC84(void *arg0, s32 arg1, u8 arg2, u8 arg3, void *arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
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
    u32 temp_r6_3;
    u32 temp_r5;

    if ((u32) M2C_FIELD(arg0, u32 *, 0) <= -2U) {
        goto block_2;
    }
    fn_801F7510((u32) (&__files + 0xA0), (u32) &lbl_8_rodata_ED0, farg0, farg1, farg2, farg3, farg4, farg5, farg6, farg7);
    abort();
block_2:
    temp_r0 = 0x27U >> lbl_8_bss_30;
    if (temp_r0 != 0) {
        goto block_4;
    }
    var_r3 = 0;
    goto block_6;
block_4:
    var_r3 = 0x1F - CLZ(temp_r0);
    if (var_r3 < a = (s32) lbl_8_bss_34;   /* once, before the first call that uses it */) {
        goto block_6;
    }
    var_r3 = -1;
block_6:
    if (var_r3 == -1) {
        goto block_12;
    }
    temp_r6 = var_r3 * 4;
    var_r4 = (int *) (M2C_FIELD(lbl_8_bss_24 + temp_r6, M2C_UNK *, 0));
    if (var_r4 == NULL) {
        goto block_12;
    }
    if ((u32) var_r4 < (u32) (unsigned int) lbl_8_bss_10) {
        goto block_10;
    }
    if ((u32) var_r4 < (u32) (lbl_8_bss_10 + (unsigned int) lbl_8_bss_14)) {
        goto block_11;
    }
block_10:
    fn_801F75F0((u32) &lbl_8_rodata_2A0, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    var_r31 = (M2C_UNK *) 0;
    goto block_38;
block_11:
    *(lbl_8_bss_24 + temp_r6) = M2C_FIELD(var_r4, M2C_UNK *, 0);
    goto block_32;
block_12:
    var_r6 = 0x30;
    var_r4 = lbl_8_bss_18;
    if (var_r3 == -1) {
        goto block_14;
    }
    var_r6 = 1 << (lbl_8_bss_30 + (var_r3 + 1));
block_14:
    temp_r10 = var_r6 + 0x10;
    if (temp_r10 <= (u32) lbl_8_bss_1C) {
        goto block_30;
    }
    var_r7 = lbl_8_bss_28;
    goto loop_27;
block_16:
    temp_r6_2 = M2C_FIELD(var_r7, s32 *, 8);
    temp_r5 = (((temp_r6_2 + 0xF) & 0xFFFFFFF0) + 0x10) - temp_r10;
    if (temp_r5 != 0U) {
        goto block_24;
    }
    temp_r4 = M2C_FIELD(var_r7, M2C_UNK ***, 4);
    if (temp_r4 == NULL) {
        goto block_19;
    }
    *temp_r4 = M2C_FIELD(var_r7, M2C_UNK **, 0);
block_19:
    temp_r4_2 = M2C_FIELD(var_r7, M2C_UNK **, 0);
    if (temp_r4_2 == NULL) {
        goto block_21;
    }
    M2C_FIELD(temp_r4_2, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(var_r7, M2C_UNK ***, 4);
block_21:
    if ((M2C_UNK *) lbl_8_bss_28 != var_r7) {
        goto block_23;
    }
    lbl_8_bss_28 = M2C_FIELD(var_r7, M2C_UNK **, 0);
block_23:
    var_r4 = var_r7;
    goto block_28;
block_24:
    if (temp_r5 <= 0x10U) {
        goto block_26;
    }
    var_r4 = var_r7 + temp_r5;
    M2C_FIELD(var_r7, s32 *, 8) = (s32) (temp_r6_2 - temp_r10);
    goto block_28;
block_26:
    var_r7 = M2C_FIELD(var_r7, M2C_UNK **, 0);
loop_27:
    if (var_r7 != NULL) {
        goto block_16;
    }
block_28:
    if (var_r7 != NULL) {
        goto block_32;
    }
    fn_801F75F0((u32) &lbl_8_rodata_2D0, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    var_r31 = (M2C_UNK *) 0;
    goto block_38;
block_30:
  lbl_8_bss_1C = temp_r6_3;
     temp_r6_3 = lbl_8_bss_1C - temp_r10;
    lbl_8_bss_18 += temp_r10;
    if (temp_r6_3 >= (u32) lbl_8_bss_20) {
        goto block_32;
    }
    lbl_8_bss_20 = temp_r6_3;
block_32:
    if (var_r3 != -1) {
        goto block_34;
    }
    M2C_FIELD(var_r4, s32 *, 8) = 0x28;
    goto block_35;
block_34:
    M2C_FIELD(var_r4, s32 *, 8) = var_r3;
block_35:
    M2C_FIELD(var_r4, s32 *, 4) = 0;
    if ((M2C_UNK *) lbl_8_bss_2C == NULL) {
        goto block_37;
    }
    M2C_FIELD(lbl_8_bss_2C, M2C_UNK **, 4) = var_r4;
block_37:
    var_r31 = var_r4 + 0x10;
    M2C_FIELD(var_r4, M2C_UNK **, 0) = lbl_8_bss_2C;
    lbl_8_bss_2C = var_r4;
    M2C_FIELD(var_r4, s32 *, 0xC) = 0;
block_38:
    temp_r4_3 = var_r31 + 0xC;
    if (temp_r4_3 == NULL) {
        goto block_41;
    }
    M2C_FIELD(var_r31, s32 *, 0xC) = (s32) M2C_FIELD(arg4, s32 *, 0);
    M2C_FIELD(temp_r4_3, s32 *, 4) = (s32) M2C_FIELD(arg4, s32 *, 4);
    M2C_FIELD(temp_r4_3, s32 *, 8) = (s32) M2C_FIELD(arg4, s32 *, 8);
    M2C_FIELD(temp_r4_3, s32 *, 0xC) = (s32) M2C_FIELD(arg4, s32 *, 0xC);
    M2C_FIELD(temp_r4_3, s32 *, 0x10) = (s32) M2C_FIELD(arg4, s32 *, 0x10);
    M2C_FIELD(temp_r4_3, s32 *, 0x14) = (s32) M2C_FIELD(arg4, s32 *, 0x14);
    M2C_FIELD(temp_r4_3, s32 **, 0x18) = (s32 *) M2C_FIELD(arg4, s32 **, 0x18);
    temp_r4_4 = M2C_FIELD(temp_r4_3, s32 **, 0x18);
    if (temp_r4_4 == NULL) {
        goto block_41;
    }
    *temp_r4_4 += 1;
block_41:
    M2C_FIELD(var_r31, s32 *, 4) = 0;
    M2C_FIELD(var_r31, M2C_UNK **, 0) = (int *) (NULL);
    M2C_FIELD(var_r31, s32 *, 8) = (s32) (arg1 | (M2C_FIELD(var_r31, s32 *, 8) & 1));
    if (arg2 == 0) {
        goto block_43;
    }
    M2C_FIELD(arg1, M2C_UNK **, 0) = var_r31;
    goto block_44;
block_43:
    M2C_FIELD(arg1, M2C_UNK **, 4) = var_r31;
block_44:
    M2C_FIELD(arg0, u32 *, 0) = (u32) (M2C_FIELD(arg0, u32 *, 0) + 1);
    fn_8_4DD3C(var_r31, M2C_FIELD(arg0, s32 *, 4));
    if (arg3 == 0) {
        goto block_46;
    }
    M2C_FIELD(arg0, M2C_UNK **, 0xC) = var_r31;
block_46:
    return var_r31;
}
