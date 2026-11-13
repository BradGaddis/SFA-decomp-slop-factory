#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8020A498;
__declspec(section ".data") extern M2C_UNK lbl_802272B8;
__declspec(section ".data") extern M2C_UNK lbl_802B2BC0;
extern s32 lbl_80385D50;
extern s32 lbl_80385D60;
extern const f32 lbl_80387650;

u32 fn_800433EC(u32 arg0, u32 arg1) {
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
    s32 sp10;
    s32 spC;
    u32 sp8;
    s32 temp_r6;
    u8 *temp_r3;

    sp8 = arg1;
    sp14 = M2C_FIELD(&lbl_8020A498, s32 *, 0);
    sp18 = M2C_FIELD(&lbl_8020A498, s32 *, 4);
    sp1C = M2C_FIELD(&lbl_8020A498, s32 *, 8);
    sp20 = M2C_FIELD(&lbl_8020A498, s32 *, 0xC);
    sp24 = M2C_FIELD(&lbl_8020A498, s32 *, 0x10);
    sp28 = M2C_FIELD(&lbl_8020A498, s32 *, 0x14);
    sp2C = M2C_FIELD(&lbl_8020A498, s32 *, 0x18);
    sp30 = M2C_FIELD(&lbl_8020A498, s32 *, 0x1C);
    sp34 = M2C_FIELD(&lbl_8020A498, s32 *, 0x20);
    sp38 = M2C_FIELD(&lbl_8020A498, s32 *, 0x24);
    spC = arg1 + 0x80;
    sp10 = arg1 + 0x90;
    fn_8003E14C(arg0, (u32) &sp14, (u32) &sp8, lbl_80387650);
    temp_r3 = (unsigned char *) (fn_8003E900((s32) arg0, 0));
    if (temp_r3 == NULL) {
        goto block_6;
    }
    if ((s32) M2C_FIELD(temp_r3, s32 *, 0x300) == 1) {
        goto block_6;
    }
    M2C_FIELD(temp_r3, s32 *, 0x2F4) = 1;
    M2C_FIELD(temp_r3, s32 *, 0x2F8) = 0;
    M2C_FIELD(temp_r3, s32 *, 0x2FC) = 0;
    temp_r6 = M2C_FIELD(temp_r3, s32 *, 0x2F4);
    keep the source, add -opt nocse so 5 is reloaded per chain {
        goto block_4;
    }
    fn_80040C8C(temp_r3 + 0x110, (u8 *)&lbl_802272B8 + (lbl_80385D60 * 0xA0) + (temp_r6 << 5), M2C_FIELD(temp_r3, s32 *, 0x2FC), temp_r6);
    goto block_5;
block_4:
    fn_80040C8C(temp_r3 + 0x110, &lbl_802B2BC0, M2C_FIELD(temp_r3, s32 *, 0x2FC), temp_r6);
block_5:
    M2C_FIELD(temp_r3, s32 *, 0x300) = (s32) M2C_FIELD(temp_r3, s32 *, 0x2F4);
    M2C_FIELD(temp_r3, s32 *, 0x2F4) = -1;
block_6:
    lbl_80385D50 = M2C_FIELD(arg1, s32 *, 0x2B0);
    return fn_8003E738(arg0);
}
