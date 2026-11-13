#include "types.h"

extern void fn_16_6EC();
__declspec(section ".data") extern s32 lbl_16_bss_2C0;
__declspec(section ".data") extern u8 lbl_16_bss_2C4;
__declspec(section ".data") extern const f32 lbl_16_rodata_23C;
__declspec(section ".data") extern f32 lbl_16_rodata_244;
__declspec(section ".data") extern f32 lbl_16_rodata_260;
__declspec(section ".data") extern f32 lbl_16_rodata_26C;
__declspec(section ".data") extern f32 lbl_16_rodata_27C;
__declspec(section ".data") extern f32 lbl_16_rodata_294;
__declspec(section ".data") extern const f32 lbl_16_rodata_298;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_16_D4C(u8 *arg0) {
    s32 temp_r0;
    u16 temp_r0_2;
    u32 *var_r30;
    u32 *var_r4;
    u32 temp_r3;
    u32 temp_ret;
    void *temp_r4;

    var_r4 = M2C_FIELD(arg0, u32 **, 0xC8);
    if (var_r4 == NULL) {
        goto block_3;
    }
    if ((u32) *var_r4 != (u32) M2C_FIELD(arg0, u32 *, 0xCC)) {
        goto block_3;
    }
    goto block_4;
block_3:
    var_r4 = NULL;
block_4:
    M2C_FIELD(arg0, s16 *, 0xEA) = 1;
    if (var_r4 == NULL) {
        goto block_32;
    }
    if (M2C_FIELD(var_r4, s16 *, 0xDE) <= 0) {
        goto block_32;
    }
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(var_r4, f32 *, 0x80);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(var_r4, f32 *, 0x84);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(var_r4, f32 *, 0x88);
    if ((s32) M2C_FIELD(var_r4, s32 *, 0x34) != 2) {
        goto block_9;
    }
    ((s32)0);
    if (M2C_FIELD(var_r4, f32 *, 0x364) != lbl_16_rodata_23C) {
        goto block_9;
    }
    M2C_FIELD(arg0, s16 *, 0xEA) = 0;
block_9:
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r0 == 1) {
        goto block_19;
    }
    if (temp_r0 >= 1) {
        goto block_13;
    }
    if (temp_r0 >= 0) {
        goto block_15;
    }
    return;
block_13:
    if (temp_r0 >= 3) {
        goto block_32;
    }
    goto block_20;
block_15:
    M2C_FIELD(arg0, f32 *, 0xC0) = (f32) (M2C_FIELD(arg0, f32 *, 0xC0) - lbl_80385B08);
    if (M2C_FIELD(arg0, f32 *, 0xC0) > lbl_16_rodata_23C) {
        goto block_32;
    }
    if (M2C_FIELD(arg0, s16 *, 0xEA) == 0) {
        goto block_18;
    }
    M2C_FIELD(arg0, f32 *, 0xC0) = (f32) lbl_16_rodata_294;
    return;
block_18:
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
    return;
block_19:
    M2C_FIELD(arg0, s16 *, 0xE8) = fn_800203E4(2);
    M2C_FIELD(arg0, f32 *, 0xC0) = (f32) lbl_16_rodata_298;
    M2C_FIELD(arg0, f32 *, 0xC4) = (f32) lbl_16_rodata_23C;
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
    return;
block_20:
    temp_r4 = arg0 + ((M2C_FIELD(arg0, s16 *, 0xE8) * 8) + 0xD0);
    var_r30 = M2C_FIELD(temp_r4, u32 **, 0);
    if (var_r30 == NULL) {
        goto block_23;
    }
    if ((u32) *var_r30 != (u32) M2C_FIELD(temp_r4, u32 *, 4)) {
        goto block_23;
    }
    goto block_24;
block_23:
    var_r30 = NULL;
block_24:
    if (var_r30 == NULL) {
        goto block_31;
    }
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x400);
    temp_r3 = temp_ret;
    if (temp_r3 == 0) {
        goto block_31;
    }
    if ((s8) lbl_16_bss_2C4 != 0) {
        goto block_28;
    }
    lbl_16_bss_2C4 = 1;
    lbl_16_bss_2C0 = 0;
block_28:
    fn_8002010C(temp_r3, 1U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
    M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_16_6EC);
    M2C_FIELD(temp_r3, s32 *, 0x2C) = 0;
    M2C_FIELD(temp_r3, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3, u8 *, 0xB0) | 0x80);
    temp_r0_2 = lbl_16_bss_2C0 + ((fn_800203E4(0xE00) + 0x100) * 0x10);
    lbl_16_bss_2C0 = (s32) temp_r0_2;
    M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) (lbl_16_rodata_27C * fn_8015EFD0((s32) temp_r0_2));
    M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) (lbl_16_rodata_27C * fn_8015F068(lbl_16_bss_2C0));
    M2C_FIELD(temp_r3, f32 *, 0xC0) = (f32) lbl_16_rodata_244;
    M2C_FIELD(temp_r3, u32 **, 0xC8) = var_r30;
    if (var_r30 == NULL) {
        goto block_30;
    }
    M2C_FIELD(temp_r3, u32 *, 0xCC) = (u32) *var_r30;
block_30:
    M2C_FIELD(temp_r3, f32 *, 0xC4) = (f32) (lbl_16_rodata_260 * lbl_80385B08);
block_31:
    M2C_FIELD(arg0, f32 *, 0xC0) = (f32) ((lbl_16_rodata_26C * (f32) fn_800203E4(0xA)) + lbl_16_rodata_26C);
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
block_32:
    return;
}
