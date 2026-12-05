#include "types.h"


s32 fn_801CCCC0(u32 arg0, u32 arg1, u32 arg2) {
    s32 temp_r30;
    M2C_UNK sp20[4] __attribute__((aligned(16)));
    void *temp_r6_4;
    void *temp_r6_3;
    void *temp_r5;
    u8 *temp_r3;
    void *temp_r31;
    void **temp_r26_2;
    u32 temp_r4;
    s32 temp_r28;
    s32 temp_r0;
    M2C_UNK *temp_r7;
    M2C_UNK *temp_r6_2;
    M2C_UNK *temp_r6;
    M2C_UNK *temp_r25;
    M2C_UNK **temp_r26;
    u32 sp8;
    u32 sp10;
    s32 sp14;
    M2C_UNK sp18;

    u8 *sp24;
    u8 *sp1C;
    u8 *spC;
    temp_r30 = 0;
    temp_r3 = (unsigned char *) (arg0 + (arg1 * 0x74));
    temp_r31 = temp_r3 + 0x1318;
    temp_r26 = M2C_FIELD(temp_r3, M2C_UNK ***, 0x131C);
    if (arg2 == 0) {

    } else if (((s32) M2C_FIELD(temp_r3, s32 *, 0x130C) == 0) || (temp_r26 == NULL)) {

    } else {
        temp_r7 = *temp_r26;
        M2C_FIELD(temp_r7, M2C_UNK (**)(M2C_UNK **, M2C_UNK, M2C_UNK *, M2C_UNK *), 0x18)(temp_r26, 1, sp20, temp_r7);
        temp_r6 = *temp_r26;
        M2C_FIELD(temp_r6, M2C_UNK (**)(M2C_UNK **, M2C_UNK, M2C_UNK *, M2C_UNK *), 0x20)(temp_r26, 0, sp20, temp_r6);
        if ((int) (u32) sp24 < (s32) arg2) {
            temp_r25 = (int *) (arg2 - (u32) sp24);
            M2C_FIELD(*temp_r26, M2C_UNK (**)(M2C_UNK **, M2C_UNK, M2C_UNK *, M2C_UNK *), 0x18)(temp_r26, 1, temp_r25, &sp18);
            temp_r6_2 = *temp_r26;
            M2C_FIELD(temp_r6_2, M2C_UNK (**)(M2C_UNK **, M2C_UNK, M2C_UNK *, M2C_UNK *), 0x20)(temp_r26, 0, &sp18, temp_r6_2);
            if ((int *) (u32) sp1C < temp_r25) {
                temp_r30 = fn_801CEB3C((s32) arg0, -0xFFFBF5);
            }
        }
        if ((s32) arg1 == 1) {
            temp_r26_2 = M2C_FIELD(temp_r31, void ***, 4);
            temp_r5 = *temp_r26_2;
            temp_r28 = M2C_FIELD(temp_r5, s32 (**)(void **, M2C_UNK, void *), 0x24)(temp_r26_2, 1, temp_r5);
            M2C_FIELD(temp_r26_2[0], M2C_UNK (**)(void **, M2C_UNK, M2C_UNK, u32 *), 0x18)(temp_r26_2, 1, 0x7FFFFFFF, &sp8);
            if ((int) (u32) spC < temp_r28) {
                M2C_FIELD(*temp_r26_2, M2C_UNK (**)(void **, M2C_UNK, M2C_UNK, u32 *), 0x18)(temp_r26_2, 1, 0x7FFFFFFF, &sp10);
                temp_r6_3 = *temp_r26_2;
                M2C_FIELD(temp_r6_3, M2C_UNK (**)(void **, M2C_UNK, u32 *, void *), 0x1C)(temp_r26_2, 1, &sp10, temp_r6_3);
            } else {
                sp10 = 0U;
                sp14 = 0;
            }
            temp_r6_4 = *temp_r26_2;
            M2C_FIELD(temp_r6_4, M2C_UNK (**)(void **, M2C_UNK, u32 *, void *), 0x1C)(temp_r26_2, 1, &sp8, temp_r6_4);
            temp_r4 = M2C_FIELD(temp_r31, u32 *, 0x18);
            if (((temp_r4 < sp8) || (temp_r4 >= (u32) (sp8 + spC))) && ((temp_r4 < sp10) || (temp_r4 >= (u32) (sp10 + sp14)))) {
                M2C_FIELD(temp_r31, u32 *, 0x18) = 0U;
                M2C_FIELD(temp_r31, s32 *, 0x1C) = 0;
            }
        }
        temp_r0 = M2C_FIELD(temp_r31, s32 *, 0x24);
        if ((temp_r0 >= 0) != 0) {
            M2C_FIELD(temp_r31, s32 *, 0x24) = (s32) (temp_r0 + arg2);
        }
        M2C_FIELD(arg0, s32 *, 0x44) = 1;
    }
    return temp_r30;
}
