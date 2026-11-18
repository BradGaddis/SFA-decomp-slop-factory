#include "types.h"
extern u32 saved_reg_lr;

u32 fn_801F26FC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    void *temp_r4_3;
    s32 *var_r6;
    s32 *temp_r8_2;
    s32 temp_r0_2;
    s32 __attribute__((aligned(16))) temp_r4_2;
    s32 __attribute__((aligned(16))) temp_r5_2;
    s32 __attribute__((aligned(16))) temp_r5_4;
    s32 __attribute__((aligned(16))) temp_r6;
    s32 temp_r6_2;
    s32 temp_r7;
    s32 temp_r9_2;
    u32 temp_r0;
    u32 temp_r0_3;
    u32 temp_r4;
    s32 *temp_r8;
    void *temp_r4_4;
    void *temp_r4_5;
    void *temp_r5;
    void *temp_r5_3;
    u8 *temp_r9;
    u32 b0;
    void *temp_r7_2;

    temp_r9 = (unsigned char *)(arg0 + 0x10);
    M2C_FIELD(arg0, s32 *, 0xC) = (s32) (arg1 | 3);
    temp_r0 = arg1 - 0x18;
    M2C_FIELD(arg0 + (arg1 - 8), M2C_UNK *, 0) = M2C_FIELD(arg0, s32 *, 0xC);
    M2C_FIELD(arg0, s32 *, 0x14) = (s32) (arg0 | 1);
    M2C_FIELD(arg0, u32 *, 0x10) = temp_r0;
    M2C_FIELD((arg1 + temp_r9), u32 *, -0x1C) = temp_r0;
    M2C_FIELD(arg0, u32 *, 8) = temp_r0;
    M2C_FIELD(arg0 + ((M2C_FIELD(arg0, s32 *, 0xC) & 0xFFFFFFF8) - 4), M2C_UNK *, 0) = 0;
    temp_r4 = M2C_FIELD(arg0, u32 *, 0x10);
    temp_r4_2 = temp_r4 & 0xFFFFFFF8;
    M2C_FIELD(arg0, u32 *, 0x10) = (u32) (temp_r4 & ~2);
    temp_r5 = temp_r9 + temp_r4_2;
    M2C_FIELD(temp_r5, s32 *, 0) = (s32) (M2C_FIELD(temp_r5, s32 *, 0) & 0xFFFFFFFB);
    M2C_FIELD(temp_r5, s32 *, -4) = temp_r4_2;
    temp_r0_2 = (M2C_FIELD(arg0, s32 *, 0xC) & 0xFFFFFFF8) - 4;
    temp_r4_3 = (void *) (M2C_FIELD(arg0 + temp_r0_2, M2C_UNK *, 0));
    if (temp_r4_3 != NULL) {
        M2C_FIELD(temp_r9, void **, 8) = (void *) M2C_FIELD(temp_r4_3, void **, 8);
        M2C_FIELD(M2C_FIELD(temp_r9, void **, 8), void **, 0xC) = temp_r9;
        M2C_FIELD(temp_r9, void **, 0xC) = (void *) M2C_FIELD(arg0 + temp_r0_2, M2C_UNK *, 0);
        M2C_FIELD(M2C_FIELD(arg0 + temp_r0_2, M2C_UNK *, 0), void **, 8) = temp_r9;
        M2C_FIELD(arg0 + temp_r0_2, M2C_UNK *, 0) = (int) (temp_r9);
        temp_r8 = (int *) (M2C_FIELD(arg0 + temp_r0_2, M2C_UNK *, 0));
        if (!(M2C_FIELD(temp_r8, s32 *, 0) & 4)) {
            temp_r7 = M2C_FIELD(temp_r8, s32 *, -4);
            if (temp_r7 & 2) {
                var_r6 = temp_r8;
            } else {
                var_r6 = temp_r8 - temp_r7;
                *var_r6 &= 7;
                *var_r6 |= (temp_r7 + (M2C_FIELD(temp_r8, s32 *, 0) & 0xFFFFFFF8)) & 0xFFFFFFF8;
                if (!(*var_r6 & 2)) {
                    temp_r5_2 = temp_r7 + (M2C_FIELD(temp_r8, s32 *, 0) & 0xFFFFFFF8);
                    *(var_r6 + (temp_r5_2 - 4)) = temp_r5_2;
                }
                temp_r4_4 = (void *) (M2C_FIELD(arg0 + temp_r0_2, M2C_UNK *, 0));
                if (temp_r4_4 == temp_r8) {
                    M2C_FIELD(arg0 + temp_r0_2, M2C_UNK *, 0) = M2C_FIELD(temp_r4_4, s32 *, 0xC);
                }
                M2C_FIELD(M2C_FIELD(temp_r8, void **, 0xC), void **, 8) = (void *) M2C_FIELD(temp_r8, void **, 8);
                temp_r5_3 = M2C_FIELD(temp_r8, void **, 0xC);
                M2C_FIELD(M2C_FIELD(temp_r5_3, void **, 8), void **, 0xC) = temp_r5_3;
            }
        } else {
            var_r6 = temp_r8;
        }
        M2C_FIELD(arg0 + temp_r0_2, M2C_UNK *, 0) = (int) (var_r6);
        temp_r8_2 = (int *) (M2C_FIELD(arg0 + temp_r0_2, M2C_UNK *, 0));
        temp_r5_4 = *temp_r8_2;
        temp_r9_2 = temp_r5_4 & 0xFFFFFFF8;
        temp_r7_2 = temp_r8_2 + temp_r9_2;
        temp_r6 = M2C_FIELD(temp_r7_2, s32 *, 0);
        if (!(temp_r6 & 2)) {
            *temp_r8_2 = temp_r5_4 & 7;
            temp_r6_2 = temp_r9_2 + (temp_r6 & 0xFFFFFFF8);
            *temp_r8_2 |= temp_r6_2 & 0xFFFFFFF8;
            if (!(*temp_r8_2 & 2)) {
                *(temp_r8_2 + (temp_r6_2 - 4)) = temp_r6_2;
            }
            if (!(*temp_r8_2 & 2)) {
                *(temp_r8_2 + temp_r6_2) = *(temp_r8_2 + temp_r6_2) & 0xFFFFFFFB;
            } else {
                *(temp_r8_2 + temp_r6_2) = *(temp_r8_2 + temp_r6_2) | 4;
            }
            temp_r4_5 = (void *) (M2C_FIELD(arg0 + temp_r0_2, M2C_UNK *, 0));
            if (temp_r4_5 == temp_r7_2) {
                M2C_FIELD(arg0 + temp_r0_2, M2C_UNK *, 0) = M2C_FIELD(temp_r4_5, s32 *, 0xC);
            }
            if ((u32) M2C_FIELD(arg0 + temp_r0_2, M2C_UNK *, 0) == (u32) temp_r7_2) {
                M2C_FIELD(arg0 + temp_r0_2, M2C_UNK *, 0) = 0;
            }
            M2C_FIELD(M2C_FIELD(temp_r7_2, void **, 0xC), void **, 8) = (void *) M2C_FIELD(temp_r7_2, void **, 8);
            M2C_FIELD(M2C_FIELD(temp_r7_2, void **, 8), void **, 0xC) = (void *) M2C_FIELD(temp_r7_2, void **, 0xC);
        }
    } else {
        M2C_FIELD(arg0 + temp_r0_2, M2C_UNK *, 0) = (int) (temp_r9);
        M2C_FIELD(temp_r9, void **, 8) = temp_r9;
        M2C_FIELD(temp_r9, void **, 0xC) = temp_r9;
    }
    temp_r0_3 = M2C_FIELD(M2C_FIELD(arg0 + temp_r0_2, M2C_UNK *, 0), M2C_UNK *, 0) & 0xFFFFFFF8;
    if ((u32) M2C_FIELD(arg0, u32 *, 8) < temp_r0_3) {
        M2C_FIELD(arg0, u32 *, 8) = temp_r0_3;
        return arg0;
    }
    return arg0;
}
