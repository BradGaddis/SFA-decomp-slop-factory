#include "types.h"

extern void * fn_8003E900(s32, u32);
extern void fn_8003E14C(s32, s32, s32, s32, s32, s32, s32, s32);
extern void fn_8004227C(s32, s32, s32, s32, f32);
extern const f32 lbl_80387620;
extern u8 lbl_8020A470[];

void fn_80042068(s32 arg0, s32 arg1, s32 arg2, f32 farg0) {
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
    s32 sp8;
    s32 temp_r7;
    void *temp_r3;
    void *temp_r3_2;
    u32 b0;

    temp_r7 = arg1 + 0x80;
    sp18 = M2C_FIELD(lbl_8020A470, s32 *, 4);
    sp8 = arg1;
    *((s32 *) &sp18) = arg2;
    sp14 = M2C_FIELD(lbl_8020A470, s32 *, 0);
    sp1C = M2C_FIELD(lbl_8020A470, s32 *, 8);
    sp20 = M2C_FIELD(lbl_8020A470, s32 *, 0xC);
    sp24 = M2C_FIELD(lbl_8020A470, s32 *, 0x10);
    sp28 = M2C_FIELD(lbl_8020A470, s32 *, 0x14);
    sp2C = M2C_FIELD(lbl_8020A470, s32 *, 0x18);
    sp30 = M2C_FIELD(lbl_8020A470, s32 *, 0x1C);
    sp34 = M2C_FIELD(lbl_8020A470, s32 *, 0x20);
    sp38 = M2C_FIELD(lbl_8020A470, s32 *, 0x24);
    spC = temp_r7;
    sp10 = arg1 + 0x90;
    fn_8003E14C(arg0, (s32) &sp14, (s32) &sp8, 1, temp_r7, M2C_FIELD(lbl_8020A470, s32 *, 0x24), M2C_FIELD(lbl_8020A470, s32 *, 0x20), M2C_FIELD(lbl_8020A470, s32 *, 0x1C));
    temp_r3 = fn_8003E900(arg0, 0U);
    if (temp_r3 != NULL) {
        fn_8004227C((s32) temp_r3, 0, 0, 0, lbl_80387620);
    }
    temp_r3_2 = fn_8003E900(arg0, 1U);
    if (temp_r3_2 != NULL) {
        fn_8004227C((s32) temp_r3_2, 1, 0, 0, lbl_80387620);
    }
}
