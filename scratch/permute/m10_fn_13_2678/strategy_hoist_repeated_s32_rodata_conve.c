#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_13_bss_190;
__declspec(section ".data") extern f32 lbl_13_rodata_1A0;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802A50C0;
extern M2C_UNK lbl_802B2900;
extern const f32 lbl_80385AF8;
extern u8 lbl_80385C90;

void fn_13_2678(u8 * __restrict arg0) {
    u8 *self = arg0;
    s32 spC;
    f32 sp8;
    M2C_UNK (*temp_r12)(void *);
    s16 temp_r0_2;
    s16 temp_r6;
    s32 temp_r0;
    s32 temp_r3;
    u32 *temp_r3_2;
    u32 *temp_r3_3;
    u32 *var_r31;
    u32 *var_r5;
    u32 *var_r5_2;
    void *temp_r3_4;
    void *temp_r4;

    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) < 8U) {
        goto block_3;
    }
    if ((u16) M2C_FIELD(self, u16 *, 8) == 0) {
        goto block_34;
    }
    fn_8003CE84((u32) &lbl_802B2900, (u32) self);
    return;
block_3:
    fn_80106DBC(&spC, &sp8);
    temp_r0 = (s32) (lbl_13_rodata_1A0 * sp8) + (spC * 0x64);
    spC = temp_r0;
    M2C_FIELD(&lbl_13_bss_190, s16 *, 0x2DC) = (s16) temp_r0;
    goto loop_13;
block_4:
    temp_r4 = &lbl_802A50C0 + ((temp_r3 * 0x1C) + 0xC);
    if ((s16) M2C_FIELD(temp_r4, s16 *, 0) > spC) {
        goto block_14;
    }
    temp_r6 = M2C_FIELD(temp_r4, s16 *, 4);
    if (temp_r6 <= 0) {
        goto block_7;
    }
    if ((s32) (temp_r6 - 1) <= a = (s32) lbl_80385C90;   /* once, before the first call that uses it */) {
        goto block_9;
    }
block_7:
    if (temp_r6 >= 0) {
        goto block_12;
    }
    if ((s32) (1 - temp_r6) < (s32) lbl_80385C90) {
        goto block_12;
    }
block_9:
    temp_r0_2 = M2C_FIELD(temp_r4, s16 *, 6);
    if ((u32) temp_r0_2 >= 0x15U) {
        goto block_12;
    }
    temp_r12 = (int (*)(void *)) (*((u8 *)&lbl_13_bss_190 + 0x260 + (temp_r0_2 * 4)));
    if (temp_r12 == NULL) {
        goto block_12;
    }
    temp_r12(self);
block_12:
    M2C_FIELD(self, s32 *, 0x3C) = (s32) (M2C_FIELD(self, s32 *, 0x3C) + 1);
loop_13:
    temp_r3 = M2C_FIELD(self, s32 *, 0x3C);
    if (temp_r3 < (s32) M2C_FIELD(&lbl_802A50C0, s32 *, 8)) {
        goto block_4;
    }
block_14:
    var_r5 = M2C_FIELD(&lbl_13_bss_190, u32 **, 0x2B8);
    if (var_r5 == NULL) {
        goto block_17;
    }
    if ((u32) *var_r5 != (u32) M2C_FIELD(((u8 *)&lbl_13_bss_190 + 0x2B8), u32 *, 4)) {
        goto block_17;
    }
    goto block_18;
block_17:
    var_r5 = NULL;
block_18:
    if (var_r5 != NULL) {
        goto block_21;
    }
    temp_r3_2 = (unsigned int *) (fn_8001DBB8(0U));
    M2C_FIELD(&lbl_13_bss_190, u32 **, 0x2B8) = temp_r3_2;
    if (temp_r3_2 == NULL) {
        goto block_21;
    }
    M2C_FIELD(((u8 *)&lbl_13_bss_190 + 0x2B8), u32 *, 4) = (u32) *temp_r3_2;
block_21:
    var_r5_2 = M2C_FIELD(&lbl_13_bss_190, u32 **, 0x2C0);
    if (var_r5_2 == NULL) {
        goto block_24;
    }
    if ((u32) *var_r5_2 != (u32) M2C_FIELD(((u8 *)&lbl_13_bss_190 + 0x2C0), u32 *, 4)) {
        goto block_24;
    }
    goto block_25;
block_24:
    var_r5_2 = NULL;
block_25:
    if (var_r5_2 != NULL) {
        goto block_28;
    }
    temp_r3_3 = (unsigned int *) (fn_8003AC30(0));
    M2C_FIELD(&lbl_13_bss_190, u32 **, 0x2C0) = temp_r3_3;
    if (temp_r3_3 == NULL) {
        goto block_28;
    }
    M2C_FIELD(((u8 *)&lbl_13_bss_190 + 0x2C0), u32 *, 4) = (u32) *temp_r3_3;
block_28:
    var_r31 = M2C_FIELD(&lbl_13_bss_190, u32 **, 0x2C0);
    if (var_r31 == NULL) {
        goto block_31;
    }
    if ((u32) *var_r31 != (u32) M2C_FIELD(((u8 *)&lbl_13_bss_190 + 0x2C0), u32 *, 4)) {
        goto block_31;
    }
    goto block_32;
block_31:
    var_r31 = NULL;
block_32:
    if (var_r31 == NULL) {
        goto block_34;
    }
    fn_8015E8A8((u8 *)&lbl_13_bss_190 + 0x2D0, var_r31 + 0x80, self + 0x40);
    temp_r3_4 = (u8 *)&lbl_13_bss_190 + 0x2D0;
    M2C_FIELD(self, f32 *, 0x40) = (f32) M2C_FIELD(var_r31, f32 *, 0x80);
    M2C_FIELD(self, f32 *, 0x44) = (f32) M2C_FIELD(var_r31, f32 *, 0x84);
    M2C_FIELD(self, f32 *, 0x48) = (f32) M2C_FIELD(var_r31, f32 *, 0x88);
    fn_8015E8DC(temp_r3_4, temp_r3_4, (s32) &lbl_80385AF8);
block_34:
    return;
}
