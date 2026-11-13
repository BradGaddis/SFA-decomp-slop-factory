#include "types.h"

extern const f32 lbl_8038ACD8;

void fn_8016A5EC(u32 arg0) {
    u8 sp17;
    s8 sp16;
    s8 sp15;
    s8 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r0;
    void *temp_r31;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x60);
    temp_r31 = M2C_FIELD(arg0, void **, 0x8C);
    if (temp_r0 == 2) {
        goto block_8;
    }
    if (temp_r0 >= 2) {
        goto block_7;
    }
    if (temp_r0 == 0) {
        goto block_9;
    }
    keep the source, add -opt nocse so 0 is reloaded per chain {
        goto block_6;
    }
    return;
block_6:
    sp17 = M2C_FIELD(arg0, u8 *, 0x64);
    sp14 = (s8) (lbl_8038ACD8 * M2C_FIELD(temp_r31, f32 *, 0x40));
    sp15 = (s8) (lbl_8038ACD8 * M2C_FIELD(temp_r31, f32 *, 0x44));
    sp16 = (s8) (lbl_8038ACD8 * M2C_FIELD(temp_r31, f32 *, 0x48));
    sp10 = (s32) sp14;
    fn_80184810(5, &sp10);
block_7:
    sp17 = M2C_FIELD(arg0, u8 *, 0x64);
    sp14 = (s8) (lbl_8038ACD8 * M2C_FIELD(temp_r31, f32 *, 0x28));
    sp15 = (s8) (lbl_8038ACD8 * M2C_FIELD(temp_r31, f32 *, 0x2C));
    sp16 = (s8) (lbl_8038ACD8 * M2C_FIELD(temp_r31, f32 *, 0x30));
    spC = (s32) sp14;
    fn_80184810(4, &spC);
    return;
block_8:
    sp14 = 0;
    sp15 = 0;
    sp16 = 0;
    sp17 = M2C_FIELD(arg0, u8 *, 0x64);
    sp8 = (s32) sp14;
    fn_80184810(5, &sp8);
block_9:
    return;
}
