#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern s32 lbl_80386B4C;
extern u8 lbl_80386B50;

void fn_8019436C(u32 arg0, u32 arg1, u32 arg2) {
    s16 sp30;
    s32 sp2C;
    s16 sp28;
    f32 sp24;
    s32 sp20;
    s32 sp1C;
    u16 sp1A;
    s16 sp18;
    M2C_UNK sp14;
    M2C_UNK sp8;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    u16 temp_r3;

    u8 *sp10;
    if ((s8) lbl_80386B50 == 0) {
        lbl_80386B4C = 0;
        lbl_80386B50 = 1;
    }
    temp_r0 = M2C_FIELD(arg1, s32 *, 0);
    if ((temp_r0 != -1) && (temp_r0 != 0xFF) && ((temp_r0_2 = M2C_FIELD(arg1, s32 *, 4), ((temp_r0_2 == 0) != 0)) || ((arg2 != 0) && (temp_r0_2 == 2)) || ((arg2 == 0) && (temp_r0_2 == 3)))) {
        temp_r3 = M2C_FIELD(arg0, u16 *, 6);
        sp1A = temp_r3;
        temp_r0_3 = M2C_FIELD(arg1, s32 *, 0);
        sp18 = (s16) temp_r0_3;
        sp24 = M2C_FIELD(arg0, f32 *, 0x10);
        sp28 = M2C_FIELD(arg0, s16 *, 0x14);
        sp30 = M2C_FIELD(arg0, s16 *, 0x1C);
        sp20 = M2C_FIELD(arg0, s32 *, 0xC);
        sp1C = M2C_FIELD(arg0, s32 *, 8);
        sp2C = M2C_FIELD(arg1, s32 *, 8);
        fn_8018B588((s32) temp_r3, (s32) (u16) temp_r0_3, (s32) &sp14);
        fn_8018B630((void *) M2C_FIELD(arg0, u16 *, 6), (void *) M2C_FIELD(arg0, u16 *, 4), &sp8);
        temp_r0_4 = lbl_80386B4C + 1;
        lbl_80386B4C = temp_r0_4;
        sp2C -= (int) sp10;
        if (temp_r0_4 < 0x10) {
            fn_8018B710((s32) M2C_FIELD(arg0, u16 *, 6), (s32) (u16) M2C_FIELD(arg1, s32 *, 0), &sp14);
            M2C_FIELD(arg0, s32 *, 0xC) = sp20;
        }
        lbl_80386B4C -= 1;
    }
}
