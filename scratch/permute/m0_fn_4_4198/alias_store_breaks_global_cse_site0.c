#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_4_rodata_148;
__declspec(section ".data") extern const f32 lbl_4_rodata_170;
extern M2C_UNK lbl_8029A8B0;
extern M2C_UNK lbl_802A2B60;

void fn_4_4198(void *arg0) {
    s32 sp38;
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    void *sp10;
    void *spC;
    u32 *sp8;
    s16 temp_r3_3;
    s16 var_r5;
    s32 temp_r3_2;
    s32 var_r28;
    u32 *temp_r25;
    u32 *temp_r3;
    u32 *temp_r3_4;

    var_r5 = 0;
    temp_r3 = M2C_FIELD(arg0, u32 **, 0x3C);
    if (temp_r3 == NULL) {
        goto block_3;
    }
    if ((u32) *temp_r3 == (u32) M2C_FIELD(arg0, u32 *, 0x40)) {
        goto block_3;
    }
    M2C_FIELD(arg0, u32 **, 0x3C) = NULL;
block_3:
    temp_r3_2 = M2C_FIELD((&lbl_8029A8B0 + (M2C_FIELD(arg0, s16 *, 0x38) * 0x98)), s32 *, 0x10);
    if (!(temp_r3_2 & 0x100)) {
        goto block_5;
    }
    var_r5 = 1;
block_5:
    if (!(temp_r3_2 & 0x200)) {
        goto block_7;
    }
    var_r5 = -1;
block_7:
    if ((u32 *) M2C_FIELD(arg0, u32 **, 0x3C) != NULL) {
        goto block_10;
    }
    if (var_r5 != 0) {
        goto block_10;
    }
    var_r5 = 1;
block_10:
    if (var_r5 == 0) {
        goto block_16;
    }
    var_r28 = 0;
loop_12:
    M2C_FIELD(arg0, s16 *, 0x3A) = (s16) ((M2C_FIELD(arg0, s16 *, 0x3A) + var_r5) & 3);
    temp_r3_3 = M2C_FIELD(arg0, s16 *, 0x3A);
    if (!(M2C_FIELD(&lbl_802A2B60, u8 *, 0x152) & (1 << temp_r3_3))) {
        goto block_15;
    }
    M2C_FIELD(arg0, u32 **, 0x3C) = (unsigned int *) (fn_8001DBB8((u32) temp_r3_3));
    temp_r3_4 = M2C_FIELD(arg0, u32 **, 0x3C);
    if (temp_r3_4 == NULL) {
        goto block_15;
    }
    M2C_FIELD(arg0, u32 *, 0x40) = (u32) *temp_r3_4;
    temp_r25 = M2C_FIELD(arg0, u32 **, 0x3C);
    sp14 = M2C_FIELD(&lbl_4_rodata_148, s32 *, 0);
    sp18 = M2C_FIELD(&lbl_4_rodata_148, s32 *, 4);
    sp1C = M2C_FIELD(&lbl_4_rodata_148, s32 *, 8);
    sp20 = M2C_FIELD(&lbl_4_rodata_148, s32 *, 0xC);
    sp24 = M2C_FIELD(&lbl_4_rodata_148, s32 *, 0x10);
    sp28 = M2C_FIELD(&lbl_4_rodata_148, s32 *, 0x14);
    sp2C = M2C_FIELD(&lbl_4_rodata_148, s32 *, 0x18);
    sp30 = M2C_FIELD(&lbl_4_rodata_148, s32 *, 0x1C);
    sp34 = M2C_FIELD(&lbl_4_rodata_148, s32 *, 0x20);
    sp38 = M2C_FIELD(&lbl_4_rodata_148, s32 *, 0x24);
    *((s32 *) &sp8) = temp_r25;
    spC = temp_r25 + 0x80;
    sp10 = temp_r25 + 0x90;
    fn_8003E14C((u32) M2C_FIELD(arg0, s16 *, 0x38), (u32) &sp14, (u32) &sp8, lbl_4_rodata_170);
    return;
block_15:
    var_r28 += 1;
    if (var_r28 < 3) {
        goto loop_12;
    }
block_16:
    return;
}
