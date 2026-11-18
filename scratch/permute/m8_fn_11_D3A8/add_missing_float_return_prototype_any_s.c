#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern s32 fn_11_3B674();                       /* extern */
extern M2C_UNK fn_11_3C7F8();       /* extern */
extern f32 fn_11_3E4E8();                               /* extern */
__declspec(section ".data") extern const f32 lbl_11_rodata_9E8;
__declspec(section ".data") extern f32 lbl_11_rodata_9EC;
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_9F0;
__declspec(section ".data") extern const f32 lbl_11_rodata_9FC;
__declspec(section ".data") extern const f32 lbl_11_rodata_A00;
__declspec(section ".data") extern const f32 lbl_11_rodata_A04;
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_A08;
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_A14;
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_A20;
__declspec(section ".data") extern const f32 lbl_11_rodata_A2C;
__declspec(section ".data") extern const f32 lbl_11_rodata_A30;
__declspec(section ".data") extern f32 lbl_11_rodata_A34;
__declspec(section ".data") extern f32 lbl_11_rodata_A38;
extern M2C_UNK lbl_80223480;
extern f32 lbl_80385B08;

void fn_11_D3A8(u8 *arg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    M2C_UNK sp34;
    M2C_UNK sp28;
    M2C_UNK sp1C;
    M2C_UNK sp10;
    f32 sp8;
    f32 temp_f1;
    f32 var_f1;
    f32 var_f30;
    f32 var_f31;
    s32 temp_r0;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_ret;
    u32 temp_ret_2;
    void *temp_r4;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    u32 saved_reg_f31;
    u32 saved_reg_f30;
    var_f30 = saved_reg_f30;
    var_f31 = saved_reg_f31;
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x17C);
    temp_r4 = arg0 + 0x120;
    M2C_FIELD(arg0, f32 *, 0x17C) = (f32) (temp_f1 - lbl_80385B08);
    fn_800208FC((u32) arg0, (u32) temp_r4, (u32) temp_r4, (u32) &sp8, temp_f1, farg1, farg2, farg3, farg4);
    fn_8003B000((u32) &lbl_11_rodata_9F0, sp8);
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r0 == 2) {
        goto block_18;
    }
    if (temp_r0 >= 2) {
        goto block_5;
    }
    if (temp_r0 == 0) {
        goto block_7;
    }
    if (temp_r0 >= 0) {
        goto block_8;
    }
    goto block_27;
block_5:
    if (temp_r0 >= 4) {
        goto block_27;
    }
    goto block_19;
block_7:
    M2C_FIELD(arg0, f32 *, 0x138) = (f32) lbl_11_rodata_9FC;
    M2C_FIELD(arg0, f32 *, 0x134) = (f32) lbl_11_rodata_A00;
    fn_11_3C7F8(M2C_FIELD(arg0, s32 *, 0x180), arg0 + 0x120, &lbl_11_rodata_9FC, lbl_11_rodata_9FC);
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
block_8:
    if (!(M2C_FIELD(arg0, f32 *, 0x17C) < lbl_11_rodata_9EC)) {
        goto block_16;
    }
    M2C_FIELD(arg0, f32 *, 0x17C) = (f32) lbl_11_rodata_A04;
    temp_ret = fn_8001DB04(0U);
    temp_r3 = temp_ret;
    __m2c_bw1 = (fn_8003B000((u32) &lbl_11_rodata_A08, (*( f32 *)(void *)&(temp_ret))));
    var_f1 = (*( f32 *)(void *)&__m2c_bw1);
    if (temp_r3 == 0) {
        goto block_12;
    }
    if ((u8) M2C_FIELD(temp_r3, u8 *, 4) != 6) {
        goto block_12;
    }
    fn_8015E8A8(&sp28, arg0 + 0x80, temp_r3 + 0x80);
    __m2c_bw2 = (fn_8015ECE4());
    var_f31 = (*( f32 *)(void *)&__m2c_bw2);
    fn_8015D214(temp_r3 + 0x40);
    fn_8015EAE8(&sp34, &lbl_80223480);
    /* add `extern f32 fn_8015ECBC(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_f1 = fn_8015ECBC(&sp34, &sp28);
    var_f30 = var_f1 / var_f31;
block_12:
    fn_8003B000((u32) &lbl_11_rodata_A08, var_f1);
    if (temp_r3 == 0) {
        goto block_27;
    }
    fn_8003B000((u32) &lbl_11_rodata_A14, var_f31);
    fn_8003B000((u32) &lbl_11_rodata_A20, var_f30);
    if (!(var_f31 < lbl_11_rodata_A2C)) {
        goto block_27;
    }
    if (!(var_f30 > lbl_11_rodata_A30)) {
        goto block_27;
    }
    M2C_FIELD(arg0, s32 *, 0x34) = 2;
    goto block_27;
block_16:
    if (!(sp8 <= lbl_11_rodata_A34)) {
        goto block_27;
    }
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
    goto block_27;
block_18:
    M2C_FIELD(arg0, f32 *, 0x138) = (f32) lbl_11_rodata_A00;
    M2C_FIELD(arg0, f32 *, 0x134) = (f32) lbl_11_rodata_A38;
    fn_11_3C7F8(M2C_FIELD(arg0, s32 *, 0x180), arg0 + 0x120, &lbl_11_rodata_A00, lbl_11_rodata_A00);
    M2C_FIELD(arg0, f32 *, 0x17C) = (f32) (lbl_11_rodata_A04 + ((f32) fn_800203E4(0xA) / lbl_11_rodata_A34));
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
    goto block_27;
block_19:
    if (!(M2C_FIELD(arg0, f32 *, 0x17C) < lbl_11_rodata_9EC)) {
        goto block_27;
    }
    temp_ret_2 = fn_8001DB04(0U);
    temp_r3_2 = temp_ret_2;
    fn_8003B000((u32) &lbl_11_rodata_A08, (*( f32 *)(void *)&(temp_ret_2)));
    if (temp_r3_2 == 0) {
        goto block_23;
    }
    if ((u8) M2C_FIELD(temp_r3_2, u8 *, 4) != 6) {
        goto block_23;
    }
    fn_8015E8A8(&sp10, arg0 + 0x80, temp_r3_2 + 0x80);
    __m2c_bw3 = (fn_8015ECE4());
    var_f30 = (*( f32 *)(void *)&__m2c_bw3);
    fn_8015D214(temp_r3_2 + 0x40);
    fn_8015EAE8(&sp1C, &lbl_80223480);
    var_f31 = fn_8015ECBC(&sp1C, &sp10) / var_f30;
block_23:
    M2C_FIELD(arg0, s32 *, 0x34) = 2;
    if (temp_r3_2 == 0) {
        goto block_27;
    }
    if (!(var_f30 > lbl_11_rodata_A2C)) {
        goto block_27;
    }
    if (!(var_f31 < lbl_11_rodata_A30)) {
        goto block_27;
    }
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
block_27:
    if (fn_11_3B674(arg0, M2C_FIELD(arg0, s32 *, 0x180)) != 0) {
        goto block_30;
    }
    fn_8001F770((u32) arg0);
    M2C_FIELD(arg0, f32 *, 0x184) = fn_11_3E4E8(M2C_FIELD(arg0, f32 *, 0x184));
    if ((u16) M2C_FIELD(arg0, u16 *, 0xE2) == 0) {
        goto block_30;
    }
    fn_8009145C(0x36U, (u32) (arg0 + 0x80), 0U, 0U, lbl_11_rodata_9E8, lbl_11_rodata_9EC);
    M2C_FIELD(arg0, u16 *, 0xE2) = 0U;
    M2C_FIELD(arg0, f32 *, 0x170) = (f32) lbl_11_rodata_A04;
    M2C_FIELD(arg0, f32 *, 0x184) = (f32) lbl_11_rodata_9E8;
block_30:
    return;
}
