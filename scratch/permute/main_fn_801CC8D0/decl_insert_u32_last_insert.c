#include "types.h"

typedef struct {
    s32 unk0;
    s32 unk4;
} TwoInts;

u32 fn_801CC8D0(u32 arg0, u32 arg1) {
    TwoInts sp10;
    TwoInts sp8;
    s32 temp_r31;
    s32 var_r4;
    s32 var_r5;
    void **temp_r30;
    void *temp_r3;
    void *temp_r5;
    void *temp_r6;
    void *temp_r6_2;
    u32 b0;

    var_r4 = 0;
    temp_r3 = (void *)(arg0 + (arg1 * 0x74));
    var_r5 = (s32)(u32)var_r4;
    temp_r30 = M2C_FIELD(temp_r3, void ***, 0x131C);
    if (((s32) M2C_FIELD(temp_r3, s32 *, 0x130C) != 0) && (temp_r30 != NULL)) {
        temp_r5 = *temp_r30;
        temp_r31 = M2C_FIELD(temp_r5, s32 (**)(void **, M2C_UNK, void *), 0x24)(temp_r30, 1, temp_r5);
        M2C_FIELD(*temp_r30, M2C_UNK (**)(void **, M2C_UNK, M2C_UNK, TwoInts *), 0x18)(temp_r30, 1, 0x7FFFFFFF, &sp8);
        if (sp8.unk4 < temp_r31) {
            M2C_FIELD(*temp_r30, M2C_UNK (**)(void **, M2C_UNK, M2C_UNK, TwoInts *), 0x18)(temp_r30, 1, 0x7FFFFFFF, &sp10);
            temp_r6 = *temp_r30;
            M2C_FIELD(temp_r6, M2C_UNK (**)(void **, M2C_UNK, TwoInts *, void *), 0x1C)(temp_r30, 1, &sp10, temp_r6);
        } else {
            sp10.unk0 = 0;
            sp10.unk4 = 0;
        }
        temp_r6_2 = *temp_r30;
        M2C_FIELD(temp_r6_2, M2C_UNK (**)(void **, M2C_UNK, TwoInts *, void *), 0x1C)(temp_r30, 1, &sp8, temp_r6_2);
        var_r4 = sp8.unk4;
        var_r5 = sp10.unk4;
    }
    return var_r4 + var_r5;
}
