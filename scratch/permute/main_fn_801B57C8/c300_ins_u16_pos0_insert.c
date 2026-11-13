#include "types.h"

extern s32 fn_801B48A8();                               /* extern */

u32 fn_801B57C8(u32 arg0, u32 arg1, u32 arg2) {
    u16 s0;
    u32 sp20;
    u32 sp18;
    u32 sp10;
    u32 sp8;
    s32 temp_r25;
    s32 temp_r4;
    u32 temp_r3;
    void *temp_r6;
    void *temp_r6_2;
    void *temp_r6_3;
    void *temp_r6_4;
    void *temp_r6_5;
    void *temp_r6_6;
    void *temp_r6_7;
    s32 phi_r25;
    s32 phi_r30;

    u8 *sp14;
    u8 *spC;
    u8 *sp24;
    M2C_FIELD(arg0, s32 *, 0x1324) = (s32) M2C_FIELD(arg0, s32 *, 0x1AC);
loop_1:
    temp_r4 = M2C_FIELD(arg0, s32 *, 0x194);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x1300) == 0) {
        goto block_5;
    }
    M2C_FIELD(arg0, s32 *, 0x1300) = 0;
    M2C_FIELD(arg0, s32 *, 0x1304) = (s32) (M2C_FIELD(arg0, s32 *, 0x1304) + 1);
    M2C_FIELD(arg0, s32 *, 0x25C) = (s32) (M2C_FIELD(arg0, s32 *, 0x25C) + 1);
    if (temp_r4 != 0) {
        goto block_4;
    }
    phi_r30 = -2;
    goto block_18;
block_4:
    M2C_FIELD(arg0, s32 *, 0x260) = (s32) (M2C_FIELD(arg0, s32 *, 0x260) + 1);
block_5:
    if (temp_r4 != 0) {
        goto block_7;
    }
    phi_r30 = -2;
    goto block_8;
block_7:
    phi_r30 = -3;
block_8:
loop_9:
    M2C_FIELD(M2C_FIELD(arg1, M2C_UNK *, 0), M2C_UNK (**)(u32, M2C_UNK, M2C_UNK, u32 *), 0x18)(arg1, 1, 0x7FFFFFFF, &sp10);
    if ((int) (u32) sp14 >= 4) {
        goto block_11;
    }
    temp_r6 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
    M2C_FIELD(temp_r6, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x1C)(arg1, 1, &sp10, temp_r6);
    phi_r25 = 0;
    goto block_14;
block_11:
    temp_r3 = fn_801B46BC(sp10, (u32) sp14, -1U);
    if (temp_r3 != 0) {
        goto block_13;
    }
    fn_801AA83C(&sp10, sp14 - 3, &sp10, &sp18);
    temp_r6_2 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
    M2C_FIELD(temp_r6_2, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x20)(arg1, 0, &sp10, temp_r6_2);
    temp_r6_3 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
    M2C_FIELD(temp_r6_3, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x1C)(arg1, 1, &sp18, temp_r6_3);
    goto loop_9;
block_13:
    temp_r25 = fn_801B48A8();
    fn_801AA83C(&sp10, temp_r3 - sp10, &sp10, &sp18);
    temp_r6_4 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
    M2C_FIELD(temp_r6_4, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x20)(arg1, 0, &sp10, temp_r6_4);
    temp_r6_5 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
    M2C_FIELD(temp_r6_5, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x1C)(arg1, 1, &sp18, temp_r6_5);
    *((s32 *) &phi_r25) = temp_r25;
block_14:
    if (phi_r25 == 0) {
        goto block_18;
    }
    if (phi_r25 == 0) {
        goto block_17;
    }
    phi_r30 = 0;
    goto block_18;
block_17:
    M2C_FIELD(M2C_FIELD(arg1, M2C_UNK *, 0), M2C_UNK (**)(u32, M2C_UNK, M2C_UNK, u32 *), 0x18)(arg1, 1, 4, &sp8);
    temp_r6_6 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
    M2C_FIELD(temp_r6_6, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x20)(arg1, 0, &sp8, temp_r6_6);
    if ((u32) spC == 4) {
        goto loop_9;
    }
block_18:
    if (phi_r30 == 0) {
        goto block_20;
    }
    return fn_801B4FC4((s32) arg0, phi_r30);
block_20:
    M2C_FIELD(M2C_FIELD(arg1, M2C_UNK *, 0), M2C_UNK (**)(u32, M2C_UNK, M2C_UNK, u32 *), 0x18)(arg1, 1, 0x7FFFFFFF, &sp20);
    temp_r6_7 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
    M2C_FIELD(temp_r6_7, M2C_UNK (**)(u32, M2C_UNK, u32 *, void *), 0x1C)(arg1, 1, &sp20, temp_r6_7);
    if ((int) (u32) sp24 < 4) {
        goto block_23;
    }
    if (!(fn_801B48A8(sp20) & 1)) {
        goto block_23;
    }
    fn_801B5548(arg0, arg1);
    goto loop_1;
block_23:
    return 0U;
}
