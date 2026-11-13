#include "types.h"

M2C_UNK fn_8_4AFDC(void *, s32, s32, s32, u8 *);    /* extern */
extern M2C_UNK __files;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
extern M2C_UNK **lbl_8_bss_24;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_B2C;

void *fn_8_3B644(void *arg0, s32 arg1, s32 arg2) {
    u8 spC;
    M2C_UNK **var_r7;
    M2C_UNK *var_r3;
    f32 temp_f1;
    s32 temp_r3;
    s32 var_r5;
    s32 var_r6;
    s32 var_r8;
    u32 temp_r31;
    u32 temp_ret;
    u32 var_ctr;

    u8 *sp8;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    temp_ret = strlen(arg1, arg1);
    temp_f1 = (*( f32 *)(void *)&(temp_ret));
    var_r7 = lbl_8_bss_24;
    temp_r31 = temp_ret;
    var_r6 = 0;
    var_r8 = lbl_8_bss_30;
    var_ctr = lbl_8_bss_34;
    if ((u32) lbl_8_bss_34 <= 0U) {
        goto block_5;
    }
loop_1:
    var_r3 = *var_r7;
    var_r5 = 0;
    goto loop_3;
block_2:
    var_r3 = (int *) (*var_r3);
    var_r5 += 1;
loop_3:
    if (var_r3 != NULL) {
        goto block_2;
    }
    var_r7 += 4;
    temp_r3 = 1 << (var_r8 + 1);
    var_r8 += 1;
    var_r6 += (temp_r3 + 0x10) * var_r5;
    var_ctr -= 1;
    if (var_ctr != 0U) {
        goto loop_1;
    }
block_5:
    if (temp_r31 <= (u32) (var_r6 + (lbl_8_bss_1C - 1))) {
        goto block_7;
    }
    fn_801F7510((u32) (&__files + 0xA0), (u32) &lbl_8_rodata_B2C, temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    abort();
block_7:
    spC = (unsigned char) (sp8);
    fn_8_4AFDC(arg0, arg1, arg1 + temp_r31, arg2, &spC);
    return arg0;
}
