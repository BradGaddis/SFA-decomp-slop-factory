#include "types.h"

void fn_801CD4F8(u8 *arg0) {
    void **temp_r3;
    void **temp_r3_2;
    void **temp_r3_3;
    void *temp_r31;
    void *temp_r31_2;
    void *temp_r31_3;
    void *temp_r4;
    void *temp_r4_2;
    void *temp_r4_3;

    temp_r31 = arg0 + 0x1318;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x1308) == 5) {
        temp_r3 = M2C_FIELD(temp_r31, void ***, 4);
        if (temp_r3 != NULL) {
            temp_r4 = *temp_r3;
            M2C_FIELD(temp_r4, M2C_UNK (**)(void *), 0xC)(temp_r4);
            M2C_FIELD(temp_r31, void ***, 4) = NULL;
        }
    }
    temp_r31_2 = arg0 + 0x138C;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x137C) == 5) {
        temp_r3_2 = M2C_FIELD(temp_r31_2, void ***, 4);
        if (temp_r3_2 != NULL) {
            temp_r4_2 = *temp_r3_2;
            M2C_FIELD(temp_r4_2, M2C_UNK (**)(void *), 0xC)(temp_r4_2);
            M2C_FIELD(temp_r31_2, void ***, 4) = NULL;
        }
    }
    temp_r31_3 = arg0 + 0x1400;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x13F0) == 5) {
        temp_r3_3 = M2C_FIELD(temp_r31_3, void ***, 4);
        if (temp_r3_3 != NULL) {
            temp_r4_3 = *temp_r3_3;
            M2C_FIELD(temp_r4_3, M2C_UNK (**)(void *), 0xC)(temp_r4_3);
            M2C_FIELD(temp_r31_3, void ***, 4) = NULL;
        }
    }
}
