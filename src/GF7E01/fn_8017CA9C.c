#include "types.h"

u32 fn_8017CA9C(u32 arg0, u32 arg1, u32 arg2) {

    void *temp_r6_2;
    u8 *temp_r4;
    void *temp_r3_2;
    u8 *temp_r3;
    u8 *temp_r30;
    s32 temp_r29;
    M2C_UNK *temp_r6;
    M2C_UNK *temp_r7;
    M2C_UNK *temp_r5;

    temp_r3 = (unsigned char *) (fn_80181684(arg0, M2C_FIELD(M2C_FIELD(arg1, M2C_UNK *, 0), s32 *, 8) - 0x20));
    temp_r30 = temp_r3 - 0x20;
    temp_r4 = M2C_FIELD(temp_r30, void **, 0);
    if ((u32) temp_r4 == (u32) (temp_r30 + M2C_FIELD(temp_r30, s32 *, 8))) {
        *M2C_FIELD(temp_r4, void ***, 4) = M2C_FIELD(temp_r4, void **, 0);
        M2C_FIELD(M2C_FIELD(temp_r4, void **, 0), void ***, 4) = (void **) M2C_FIELD(temp_r4, void ***, 4);
        M2C_FIELD(temp_r30, s32 *, 8) = (s32) (M2C_FIELD(temp_r30, s32 *, 8) + M2C_FIELD(temp_r4, s32 *, 8));
    }
    temp_r29 = M2C_FIELD(temp_r4, s32 *, 8);
    temp_r3_2 = temp_r30 + 0x20;
    temp_r6_2 = M2C_FIELD(temp_r4, void **, 0xC);
    M2C_FIELD(temp_r6_2, void **, 0x1C) = temp_r3_2;
    M2C_FIELD(temp_r30, void **, 0xC) = temp_r6_2;
    fn_801602AC((u32) temp_r3_2, (u32) (temp_r4 + 0x20), temp_r29 - 0x20, (u32) temp_r6_2);
    temp_r7 = M2C_FIELD(temp_r30, void **, 0);
    temp_r6 = (int *) (temp_r30 + temp_r29);
    M2C_FIELD(temp_r6, M2C_UNK **, 0) = temp_r7;
    M2C_FIELD(temp_r6, M2C_UNK **, 4) = (M2C_UNK *) M2C_FIELD(temp_r7, M2C_UNK **, 4);
    temp_r5 = M2C_FIELD(temp_r7, M2C_UNK **, 4);
    *temp_r5 = (int) temp_r6;
    M2C_FIELD(temp_r7, M2C_UNK **, 4) = temp_r6;
    M2C_FIELD(temp_r6, s32 *, 8) = (s32) (M2C_FIELD(temp_r30, s32 *, 8) - temp_r29);
    M2C_FIELD(temp_r30, s32 *, 8) = temp_r29;
    return fn_80181748(arg0, (u32) ((u8 *) temp_r6 + 0x20), (u32) temp_r5);
}
