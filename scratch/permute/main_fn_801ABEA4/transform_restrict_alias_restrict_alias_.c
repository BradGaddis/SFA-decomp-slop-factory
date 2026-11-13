#include "types.h"

typedef struct S_fn_801ABEA4_0 {
    u8 * f_000;
    s32 f_004;
    u8 pad_008[0x28];
    u8 * f_030;
    u8 pad_034[0x4];
    u8 * f_038;
} S_fn_801ABEA4_0;
typedef struct S_fn_801ABEA4_3 {
    u8 pad_000[0x20];
    s32 f_020;
} S_fn_801ABEA4_3;
extern u8 lbl_80364774[];

void fn_801ABEA4(S_fn_801ABEA4_0 * __restrict arg0, s32 arg1, s32 arg2, S_fn_801ABEA4_3 * __restrict arg3) {
    S_fn_801ABEA4_0 *self = arg0;
    s32 temp_r0;
    s32 temp_r29;
    s32 temp_r30;
    u32 temp_r4;
    u32 temp_r5;
    void **temp_r3;
    void **temp_r3_2;
    s32 *temp_r27;
    u8 *temp_r28;
    u8 *temp_r31;
    void *temp_r6;
    void *temp_r6_2;

    temp_r0 = self->f_004;
    temp_r4 = temp_r0 & 0x7FFFFFFF;
    temp_r5 = temp_r4 >> 0x1FU;
    temp_r30 = ((temp_r0 & 1) ^ temp_r5) - temp_r5;
    temp_r31 = lbl_80364774 + (((s32) (temp_r5 + temp_r4) >> 1) * 0xE8);
    temp_r29 = temp_r30 * 4;
    temp_r27 = (s32 *)(temp_r31 + temp_r29);
    if (*(temp_r27 += 24) == 1) {
        temp_r3 = M2C_FIELD((temp_r31 + temp_r29), void ***, 0x30);
        temp_r28 = temp_r31 + (temp_r30 * 8);
        temp_r6 = *temp_r3;
        M2C_FIELD(temp_r6, M2C_UNK (**)(void **, M2C_UNK, void *, void *), 0x20)(temp_r3, 0, temp_r28 + 0x40, temp_r6);
        temp_r3_2 = M2C_FIELD((temp_r31 + temp_r29), void ***, 0x38);
        temp_r6_2 = *temp_r3_2;
        M2C_FIELD(temp_r6_2, M2C_UNK (**)(void **, M2C_UNK, void *, void *), 0x20)(temp_r3_2, 1, temp_r28 + 0x50, temp_r6_2);
        *temp_r27 = 0;
        if (temp_r30 == (s32) ((s8) M2C_FIELD(temp_r31, u8 *, 3) - 1)) {
            M2C_FIELD(temp_r31, s32 *, 0x6C) = (s32) (M2C_FIELD(temp_r31, s32 *, 0x6C) + M2C_FIELD(temp_r31, s32 *, 0x68));
        }
    }
}
