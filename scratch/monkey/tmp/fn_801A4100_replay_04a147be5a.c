#include "types.h"


void fn_801A4100(u32 arg0, u32 arg1, u32 arg2) {
    u8 *sp24;
    void *sp1C;
    void *sp14;
    void *spC;
    s16 spA;
    s16 sp8;
    s32 temp_r3;
    s32 var_r3;
    void **temp_r29;
    void *temp_r30;
    void *temp_r6;
    void *temp_r6_10;
    void *temp_r6_2;
    void *temp_r6_3;
    void *temp_r6_4;
    void *temp_r6_5;
    void *temp_r6_6;
    void *temp_r6_7;
    void *temp_r6_8;
    void *temp_r6_9;
    void *temp_r7;

    temp_r30 = M2C_FIELD(arg0, void **, 4);
    temp_r29 = M2C_FIELD(arg0, void ***, 0x14);
    if ((s8) M2C_FIELD(arg0, u8 *, 0x98) != 0) {
        sp8 = 0;
        temp_r7 = *temp_r29;
        M2C_FIELD(temp_r7, M2C_UNK (**)(void **, M2C_UNK, M2C_UNK, void **, void *), 0x18)(temp_r29, 1, 0x7FFFFFFF, &sp24, temp_r7);
        M2C_FIELD(*temp_r29, M2C_UNK (**)(void **, M2C_UNK, M2C_UNK, void **, void *), 0x18)(temp_r29, 1, 0x7FFFFFFF, &sp14);
        if (fn_8019DC9C(sp24, sp28, &spA) != 0) {
            fn_801A2248((void *) arg0, 0);
            temp_r6 = *temp_r29;
            M2C_FIELD(temp_r6, M2C_UNK (**)(void **, M2C_UNK, void **, void *), 0x1C)(temp_r29, 1, &sp14, temp_r6);
            temp_r6_2 = *temp_r29;
            M2C_FIELD(temp_r6_2, M2C_UNK (**)(void **, M2C_UNK, void **, void *), 0x1C)(temp_r29, 1, &sp24, temp_r6_2);
            return;
        }
        temp_r3 = fn_8019E1C8(sp24 + spA, sp28 - spA, &spA);
        if (temp_r3 == 0) {
            var_r3 = -1;
        } else {
            var_r3 = fn_8019E1C8(sp14, sp18, &sp8);
        }
        if ((temp_r3 != 0) && (var_r3 != 0)) {
            temp_r6_3 = *temp_r29;
            M2C_FIELD(temp_r6_3, M2C_UNK (**)(void **, M2C_UNK, void **, void *), 0x1C)(temp_r29, 1, &sp14, temp_r6_3);
            temp_r6_4 = *temp_r29;
            M2C_FIELD(temp_r6_4, M2C_UNK (**)(void **, M2C_UNK, void **, void *), 0x1C)(temp_r29, 1, &sp24, temp_r6_4);
            fn_801A2248((void *) arg0, 0);
            return;
        }
        if (temp_r3 == 0) {
            temp_r6_5 = *temp_r29;
            M2C_FIELD(temp_r6_5, M2C_UNK (**)(void **, M2C_UNK, void **, void *), 0x1C)(temp_r29, 1, &sp14, temp_r6_5);
            fn_801AA83C(&sp24, spA * 2, &sp24, &sp1C);
            temp_r6_6 = *temp_r29;
            M2C_FIELD(temp_r6_6, M2C_UNK (**)(void **, M2C_UNK, void **, void *), 0x20)(temp_r29, 0, &sp24, temp_r6_6);
            temp_r6_7 = *temp_r29;
            M2C_FIELD(temp_r6_7, M2C_UNK (**)(void **, M2C_UNK, void **, void *), 0x1C)(temp_r29, 1, &sp1C, temp_r6_7);
        } else {
            temp_r6_8 = *temp_r29;
            M2C_FIELD(temp_r6_8, M2C_UNK (**)(void **, M2C_UNK, void **, void *), 0x20)(temp_r29, 0, &sp24, temp_r6_8);
            fn_801AA83C(&sp14, (s32) sp8, &sp14, &spC);
            temp_r6_9 = *temp_r29;
            M2C_FIELD(temp_r6_9, M2C_UNK (**)(void **, M2C_UNK, void **, void *), 0x20)(temp_r29, 0, &sp14, temp_r6_9);
            temp_r6_10 = *temp_r29;
            M2C_FIELD(temp_r6_10, M2C_UNK (**)(void **, M2C_UNK, void **, void *), 0x1C)(temp_r29, 1, &spC, temp_r6_10);
        }
        M2C_FIELD(arg0, s32 *, 0xA4) = (s32) (M2C_FIELD(arg0, s32 *, 0xA4) + fn_801981FC(temp_r30));
        fn_80198260((u32) temp_r30, (u32) (u64) fn_80198DF8((s32) temp_r30, (s32) (u32) (u64) fn_80198DC0((s32) temp_r30), M2C_ERROR(/* Read from unset register $r5 */)), M2C_ERROR(/* Read from unset register $r5 */));
        if (fn_80198EB4((s32) temp_r30) != 2) {
            fn_801A2248((void *) arg0, 0);
            return;
        }
        fn_80198E64(temp_r30, M2C_FIELD(arg0, s32 *, 0x48));
        fn_801980F0(temp_r30);
        fn_801981D8(temp_r30, M2C_ERROR(/* Read from unset register $r3 */));
        fn_801981C8(temp_r30, 0);
        fn_801981D0(temp_r30, 0);
    }
}