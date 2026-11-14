#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2F30;
__declspec(section ".data") extern M2C_UNK lbl_802B8670;
extern const f32 lbl_80387DA0;
extern const f32 lbl_80387DA4;

u32 fn_800672D8(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    M2C_UNK sp2C;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    u8 *unkspC;
    u8 *unksp18;
    f64 sp14;                                       /* compiler-managed */
    f32 sp10;
    f64 sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f9;
    f64 var_f2;
    s16 temp_r3;
    s16 temp_r3_5;
    s32 temp_r5;
    s32 temp_r5_2;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_4;
    void *temp_r3_6;
    void *temp_r3_7;
    void *temp_r4;
    void *temp_r7;
    void *temp_r7_2;

    if ((s32) arg5 < 0) {
        goto block_2;
    }
    if ((s32) arg5 < 3) {
        goto block_17;
    }
block_2:
    if ((s32) arg0 < 0) {
        goto block_16;
    }
    if ((s32) arg0 >= 0x2D0) {
        goto block_16;
    }
    temp_r7 = (void *)(*((u8 *)&lbl_802B2F30 + (arg0 * 4)));
    if (temp_r7 == NULL) {
        goto block_16;
    }
    if ((s32) arg3 < 0) {
        goto block_16;
    }
    if ((s32) arg3 >= (s16) M2C_FIELD(temp_r7, s16 *, 0x20)) {
        goto block_16;
    }
    M2C_FIELD(&lbl_802B8670, s32 *, 0x14) = (s32) ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    temp_r3 = (short) (*(M2C_FIELD(temp_r7, u8 ***, 0x50) + (arg3 * 0x10)));
    temp_r5 = M2C_FIELD(temp_r7, s32 *, 0x58);
    if (temp_r3 <= 0) {
        goto block_9;
    }
    temp_r3_2 = (void *) (temp_r5 + ((temp_r3 - 1) * 6));
    sp8 = M2C_FIELD(temp_r3_2, f64 *, 0);
    sp10 = (f32) M2C_FIELD(temp_r3_2, f64 *, 4);
    goto block_10;
block_9:
    temp_r3_3 = (void *) (temp_r5 - ((temp_r3 + 1) * 6));
    sp8 = (f64) -M2C_FIELD(temp_r3_3, f64 *, 0);
    sp10 = -M2C_FIELD(temp_r3_3, f64 *, 4);
block_10:
    ((s32)0);
    if (arg1 == 0) {
        goto block_12;
    }
    M2C_FIELD(arg4, f32 *, 0) = (f32) ((sp10 * M2C_FIELD(arg1, f32 *, 0x18)) + (((f32) sp8 * M2C_FIELD(arg1, f32 *, 0)) + ((u32) unkspC * M2C_FIELD(arg1, f32 *, 0xC))));
    M2C_FIELD(arg4, f32 *, 4) = (f32) ((sp10 * M2C_FIELD(arg1, f32 *, 0x1C)) + (((f32) sp8 * M2C_FIELD(arg1, f32 *, 4)) + ((u32) unkspC * M2C_FIELD(arg1, f32 *, 0x10))));
    M2C_FIELD(arg4, f32 *, 8) = (f32) ((sp10 * M2C_FIELD(arg1, f32 *, 0x20)) + (((f32) sp8 * M2C_FIELD(arg1, f32 *, 8)) + ((u32) unkspC * M2C_FIELD(arg1, f32 *, 0x14))));
    goto block_15;
block_12:
    if (arg2 == 0) {
        goto block_14;
    }
    M2C_FIELD(arg4, f32 *, 0) = (f32) ((sp10 * M2C_FIELD(arg2, f32 *, 0x20)) + (((f32) sp8 * M2C_FIELD(arg2, f32 *, 0)) + ((u32) unkspC * M2C_FIELD(arg2, f32 *, 0x10))));
    M2C_FIELD(arg4, f32 *, 4) = (f32) ((sp10 * M2C_FIELD(arg2, f32 *, 0x24)) + (((f32) sp8 * M2C_FIELD(arg2, f32 *, 4)) + ((u32) unkspC * M2C_FIELD(arg2, f32 *, 0x14))));
    M2C_FIELD(arg4, f32 *, 8) = (f32) ((sp10 * M2C_FIELD(arg2, f32 *, 0x28)) + (((f32) sp8 * M2C_FIELD(arg2, f32 *, 8)) + ((u32) unkspC * M2C_FIELD(arg2, f32 *, 0x18))));
    goto block_15;
block_14:
    M2C_FIELD(arg4, f32 *, 0) = (f32) sp8;
    M2C_FIELD(arg4, f32 *, 4) = (float)(u32) (unkspC);
    M2C_FIELD(arg4, f32 *, 8) = sp10;
block_15:
    return 0U;
block_16:
    M2C_FIELD(arg4, f32 *, 0) = (f32) lbl_80387DA4;
    M2C_FIELD(arg4, f32 *, 4) = (f32) lbl_80387DA0;
    M2C_FIELD(arg4, f32 *, 8) = (f32) lbl_80387DA4;
    return -1U;
block_17:
    if ((s32) arg0 < 0) {
        goto block_31;
    }
    if ((s32) arg0 >= 0x2D0) {
        goto block_31;
    }
    temp_r7_2 = (void *) (*((u8 *)&lbl_802B2F30 + (arg0 * 4)));
    if (temp_r7_2 == NULL) {
        goto block_31;
    }
    if ((s32) arg3 >= 0) {
        goto block_22;
    }
    if ((s32) arg3 >= (s16) M2C_FIELD(temp_r7_2, s16 *, 0x20)) {
        goto block_31;
    }
block_22:
    M2C_FIELD(&lbl_802B8670, s32 *, 0x14) = (s32) ((s32)0);
    ((s32)0);
    ((s32)0);
    ((s32)0);
    temp_r3_4 = (void *) (M2C_FIELD(temp_r7_2, s32 *, 0x50) + (arg3 * 0x10) + (arg5 * 2));
    temp_r5_2 = M2C_FIELD(temp_r7_2, s32 *, 0x58);
    temp_r3_5 = M2C_FIELD(temp_r3_4, s16 *, 2);
    temp_r4 = (void *) (M2C_FIELD(temp_r7_2, s32 *, 0x4C) + (M2C_FIELD(temp_r3_4, s16 *, 0xA) * 0xC));
    if (temp_r3_5 <= 0) {
        goto block_24;
    }
    temp_r3_6 = (void *) (temp_r5_2 + ((temp_r3_5 - 1) * 6));
    var_f2 = M2C_FIELD(temp_r3_6, f64 *, 4);
    sp14 = M2C_FIELD(temp_r3_6, f64 *, 0);
    sp1C = (f32) var_f2;
    goto block_25;
block_24:
    temp_r3_7 = (void *) (temp_r5_2 - ((temp_r3_5 + 1) * 6));
    var_f2 = -M2C_FIELD(temp_r3_7, f64 *, 4);
    sp14 = (f64) -M2C_FIELD(temp_r3_7, f64 *, 0);
    sp1C = (f32) var_f2;
block_25:
    if (arg1 == 0) {
        goto block_27;
    }
    fn_80013454(farg0, (f32) var_f2, farg2, farg3, farg4, farg5);
    fn_80011BF8((u32) &sp2C, 0U, arg1);
    fn_800131C4(&sp14, &sp14, &sp2C);
    goto block_30;
block_27:
    if (arg2 == 0) {
        goto block_29;
    }
    fn_80015884(&sp20, temp_r4, (void *) arg2);
    fn_80011AE8((u32) &sp2C, 0U, arg2);
    fn_800131C4(&sp14, &sp14, &sp2C);
    goto block_30;
block_29:
    sp20 = M2C_FIELD(temp_r4, f32 *, 0);
    sp24 = M2C_FIELD(temp_r4, f32 *, 4);
    sp28 = M2C_FIELD(temp_r4, f32 *, 8);
block_30:
    temp_f8 = M2C_FIELD(arg6, f32 *, 4) - sp24;
    temp_f7 = M2C_FIELD(arg6, f32 *, 0) - sp20;
    temp_f6 = M2C_FIELD(arg6, f32 *, 8) - sp28;
    temp_f9 = (temp_f6 * sp1C) + ((temp_f7 * (f32) sp14) + (temp_f8 * (u32) unksp18));
    temp_f1 = (u32) unksp18 * temp_f9;
    temp_f4 = (f32) sp14 * temp_f9;
    temp_f3 = sp1C * temp_f9;
    temp_f8_2 = temp_f8 - temp_f1;
    unksp18 = (unsigned char *)(u32) (temp_f1);
    temp_f7_2 = temp_f7 - temp_f4;
    temp_f6_2 = temp_f6 - temp_f3;
    sp14 = temp_f4;
    sp1C = temp_f3;
    temp_f1_2 = (f32) __frsqrte((temp_f6_2 * temp_f6_2) + ((temp_f7_2 * temp_f7_2) + (temp_f8_2 * temp_f8_2)));
    M2C_FIELD(arg4, f32 *, 0) = (f32) (temp_f7_2 * temp_f1_2);
    M2C_FIELD(arg4, f32 *, 4) = (f32) (temp_f8_2 * temp_f1_2);
    M2C_FIELD(arg4, f32 *, 8) = (f32) (temp_f6_2 * temp_f1_2);
    ((s32)0);
    return 0U;
block_31:
    M2C_FIELD(arg4, f32 *, 0) = (f32) lbl_80387DA4;
    M2C_FIELD(arg4, f32 *, 4) = (f32) lbl_80387DA0;
    M2C_FIELD(arg4, f32 *, 8) = (f32) lbl_80387DA4;
    return -1U;
}
