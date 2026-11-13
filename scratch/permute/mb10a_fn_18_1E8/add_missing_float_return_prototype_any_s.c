#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK fn_11_3B74C();                   /* extern */
extern s32 fn_11_3BD3C();                       /* extern */
extern void fn_18_3E8();
extern void fn_8002010C(u32 a, u32 b, s32 c);
__declspec(section ".data") extern M2C_UNK lbl_18_bss_0;
__declspec(section ".data") extern f32 lbl_18_rodata_70;
__declspec(section ".data") extern const f32 lbl_18_rodata_74;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802B2900;
extern u8 lbl_80385C90;

void fn_18_1E8(void * __restrict arg0) {
    void *self = arg0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    u32 temp_r3;
    u32 temp_ret;
    u8 var_r5;
    void *temp_r4;

    if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 0x100)) {
        goto block_3;
    }
    if ((u16) M2C_FIELD(self, u16 *, 8) == 0) {
        goto block_17;
    }
    fn_8003CE84((u32) &lbl_802B2900, (u32) self);
    goto block_17;
block_3:
    if ((u16) M2C_FIELD(self, u16 *, 8) != 0) {
        goto block_17;
    }
    var_r5 = 3;
    if ((s32) lbl_80385C90 > 3) {
        goto block_6;
    }
    var_r5 = lbl_80385C90;
block_6:
    var_f0 = lbl_18_rodata_70;
    temp_r4 = M2C_FIELD(&lbl_18_bss_0, u8 **, 0x260) + (M2C_FIELD(M2C_FIELD(&lbl_18_bss_0, u8 **, 0x260), s32 *, 4) + (var_r5 * 0x24));
    M2C_FIELD(&lbl_18_bss_0, void **, 0x264) = temp_r4;
    M2C_FIELD(&lbl_18_bss_0, u8 **, 0x268) = (u8 *) (M2C_FIELD(&lbl_18_bss_0, u8 **, 0x260) + (M2C_FIELD(M2C_FIELD(&lbl_18_bss_0, u8 **, 0x260), s32 *, 8) + (var_r5 * 0x14)));
    temp_f1 = M2C_FIELD(temp_r4, f32 *, 8);
    if (!(var_f0 > temp_f1)) {
        goto block_8;
    }
    goto block_9;
block_8:
    var_f0 = temp_f1;
block_9:
    M2C_FIELD(temp_r4, f32 *, 8) = var_f0;
    var_f0_2 = lbl_18_rodata_70;
    temp_f1_2 = M2C_FIELD(M2C_FIELD(&lbl_18_bss_0, void **, 0x264), f32 *, 0xC);
    if (!(var_f0_2 > temp_f1_2)) {
        goto block_11;
    }
    goto block_12;
block_11:
    var_f0_2 = temp_f1_2;
block_12:
    M2C_FIELD(M2C_FIELD(&lbl_18_bss_0, void **, 0x264), f32 *, 0xC) = var_f0_2;
    var_f0_3 = lbl_18_rodata_70;
    temp_f1_3 = M2C_FIELD(M2C_FIELD(&lbl_18_bss_0, void **, 0x264), f32 *, 0x18);
    if (!(var_f0_3 > temp_f1_3)) {
        goto block_14;
    }
    goto block_15;
block_14:
    var_f0_3 = temp_f1_3;
block_15:
    M2C_FIELD(M2C_FIELD(&lbl_18_bss_0, void **, 0x264), f32 *, 0x18) = var_f0_3;
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) self, -1, 0x160);
    temp_r3 = temp_ret;
    if (temp_r3 == 0) {
        goto block_17;
    }
    fn_8002010C(temp_r3, 1U, 0);
    M2C_FIELD(temp_r3, s32 *, 0xA8) = 0;
    M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) lbl_18_rodata_74;
    M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) lbl_18_rodata_74;
    M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) lbl_18_rodata_74;
    M2C_FIELD(temp_r3, s32 *, 0x98) = 0;
    M2C_FIELD(temp_r3, s32 *, 0x94) = 0;
    M2C_FIELD(temp_r3, s32 *, 0x90) = 0;
    M2C_FIELD(temp_r3, s8 *, 0xAC) = 2;
    M2C_FIELD(temp_r3, s8 *, 0xD4) = 0;
    M2C_FIELD(temp_r3, f32 *, 0xD0) = (f32) lbl_18_rodata_74;
    M2C_FIELD(temp_r3, f32 *, 0xCC) = (f32) lbl_18_rodata_74;
    M2C_FIELD(temp_r3, f32 *, 0xC8) = (f32) lbl_18_rodata_74;
    M2C_FIELD(temp_r3, s8 *, 0xD5) = 0;
    M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_18_3E8);
    M2C_FIELD(temp_r3, s32 *, 0x24) = 0;
    M2C_FIELD(temp_r3, s32 *, 0x2C) = 0;
    M2C_FIELD(temp_r3, s32 *, 0x28) = 0;
    M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) & 0xFFFE);
block_17:
    if (fn_11_3BD3C(self, M2C_FIELD(self, s32 *, 0x38)) >= 0) {
        goto block_19;
    }
    fn_11_3B74C(self, M2C_FIELD(self, s32 *, 0x38));
    fn_8003CE84((u32) &lbl_802B2900, (u32) self);
    fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
block_19:
    return;
}
