#include "types.h"

extern M2C_UNK memcpy();                 /* extern */

u32 fn_801A03D0(u32 arg0) {
    s32 sp1C;
    s32 sp14;
    s32 spC;
    s8 sp8;
    s16 temp_r5;
    void **temp_r27;
    void *temp_r6;
    void *temp_r6_2;
    void *temp_r6_3;
    void *temp_r6_4;
    void *temp_r6_5;
    void *temp_r6_6;
    void *temp_r7;
    void *temp_r7_2;
    s32 phi_r29;
    u8 *phi_r30;
    s16 phi_r3;
    u32 phi_r28;
    u8 *phi_r31;

    temp_r27 = M2C_FIELD(arg0, void ***, 0xC);
    phi_r29 = 0;
    phi_r30 = (void *) arg0;
    phi_r28 = 0U;
    phi_r31 = (void *) arg0;
loop_16:
    if (phi_r29 < (s32) M2C_FIELD(arg0, s32 *, 0x58)) {
        temp_r5 = M2C_FIELD(arg0, s16 *, 0x2D0);
        M2C_FIELD(arg0, s16 *, 0x2D0) = (s16) (M2C_FIELD(arg0, s16 *, 0x2D4) + (temp_r5 * M2C_FIELD(arg0, s16 *, 0x2D2)));
        M2C_FIELD(arg0, s16 *, 0x2D0) = (s16) (M2C_FIELD(arg0, s16 *, 0x2D0) & 0x7FFF);
        phi_r3 = (s16) (M2C_FIELD(phi_r31, s16 *, 0x290) - 1) ^ temp_r5;
        if (((s32) M2C_FIELD(phi_r30, s32 *, 0x2A8) == 0) && ((s32) M2C_FIELD(phi_r30, s32 *, 0x2AC) == 0) && ((s32) M2C_FIELD(phi_r30, s32 *, 0x2B0) == 0) && ((s32) M2C_FIELD(phi_r30, s32 *, 0x2B4) == 0)) {
            phi_r3 = 0;
        }
        sp8 = (s8) (phi_r3 >> 8);
        temp_r7 = *temp_r27;
        M2C_FIELD(temp_r7, M2C_UNK (**)(void **, M2C_UNK, M2C_UNK, s32 *, void *), 0x18)(temp_r27, 0, 1, &sp1C, temp_r7);
        if (sp20 < 1) {
            temp_r6 = *temp_r27;
            M2C_FIELD(temp_r6, M2C_UNK (**)(void **, M2C_UNK, s32 *, void *), 0x1C)(temp_r27, 0, &sp1C, temp_r6);
        } else {
            memcpy(sp1C, &sp8, 1);
            temp_r6_2 = *temp_r27;
            M2C_FIELD(temp_r6_2, M2C_UNK (**)(void **, M2C_UNK, s32 *, void *), 0x20)(temp_r27, 1, &sp1C, temp_r6_2);
        }
        sp8 = (s8) phi_r3;
        temp_r7_2 = *temp_r27;
        M2C_FIELD(temp_r7_2, M2C_UNK (**)(void **, M2C_UNK, M2C_UNK, s32 *, void *), 0x18)(temp_r27, 0, 1, &sp14, temp_r7_2);
        if (sp18 < 1) {
            temp_r6_3 = *temp_r27;
            M2C_FIELD(temp_r6_3, M2C_UNK (**)(void **, M2C_UNK, s32 *, void *), 0x1C)(temp_r27, 0, &sp14, temp_r6_3);
        } else {
            memcpy(sp14, &sp8, 1);
            temp_r6_4 = *temp_r27;
            M2C_FIELD(temp_r6_4, M2C_UNK (**)(void **, M2C_UNK, s32 *, void *), 0x20)(temp_r27, 1, &sp14, temp_r6_4);
        }
        M2C_FIELD(*temp_r27, M2C_UNK (**)(void **, M2C_UNK, M2C_UNK, s32 *, void *), 0x18)(temp_r27, 0, 0x10, &spC);
        if (sp10 < 0x10) {
            temp_r6_5 = *temp_r27;
            M2C_FIELD(temp_r6_5, M2C_UNK (**)(void **, M2C_UNK, s32 *, void *), 0x1C)(temp_r27, 0, &spC, temp_r6_5);
        } else {
            memcpy(spC, phi_r30 + 0x2A8, 0x10);
            temp_r6_6 = *temp_r27;
            M2C_FIELD(temp_r6_6, M2C_UNK (**)(void **, M2C_UNK, s32 *, void *), 0x20)(temp_r27, 1, &spC, temp_r6_6);
        }
        phi_r29 += 1;
        phi_r30 += 0x10;
        phi_r28 += 0x12;
        phi_r31 += 2;
        goto loop_16;
    }
    return phi_r28;
}