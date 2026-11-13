#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8_data_2760;
__declspec(section ".data") extern M2C_UNK lbl_8_data_2774;

void fn_8_4EA2C(void * __restrict arg0, void * __restrict arg2, s32 arg3) {
    void *self = arg0;
    u32 temp_r28;
    u32 var_r27;
    void **temp_r3;
    void **temp_r3_2;
    void **temp_r3_3;
    void **temp_r3_4;
    void *temp_r3_5;
    void *temp_r9;

    temp_r3 = M2C_FIELD(self, void ***, 0x10);
    temp_r9 = M2C_FIELD(self, void **, 0x20);
    temp_r28 = (unsigned int) (M2C_FIELD(temp_r9, u8 ***, 0) + M2C_FIELD(M2C_FIELD(temp_r9, s32 *, 0x20) + ((M2C_FIELD(arg2, s32 *, 8) * 8) + 4), M2C_UNK *, 0));
    var_r27 = fn_801EF850(M2C_FIELD(*temp_r3, u32 (**)(void **, s32), 0x10)(temp_r3, M2C_FIELD(arg2, s32 *, 4)), 8U, (u32) &lbl_8_data_2774, (u32) &lbl_8_data_2760, 0U);
    if (var_r27 == 0) {
        goto block_3;
    }
    if ((u32) M2C_FIELD(var_r27, u32 *, 0x24) != temp_r28) {
        goto block_3;
    }
    if ((s32) M2C_FIELD(arg2, s32 *, 0xC) == (s32) M2C_FIELD(var_r27, s32 *, 0x94)) {
        goto block_6;
    }
block_3:
    if (var_r27 == 0) {
        goto block_5;
    }
    temp_r3_2 = M2C_FIELD(self, void ***, 0x10);
    M2C_FIELD(*temp_r3_2, M2C_UNK (**)(void **, u32), 0x20)(temp_r3_2, var_r27);
block_5:
    temp_r3_3 = M2C_FIELD(self, void ***, 0x10);
    var_r27 = M2C_FIELD(*temp_r3_3, u32 (**)(void **, void *, void *, u32, s32, M2C_UNK), 0x1C)(temp_r3_3, self, M2C_FIELD(self, void **, 0x20), temp_r28, M2C_FIELD(arg2, s32 *, 0xC), 0);
block_6:
    M2C_FIELD(var_r27, void **, 0) = arg2;
    M2C_FIELD(var_r27, s32 *, 4) = arg3;
    temp_r3_4 = M2C_FIELD(self, void ***, 0x10);
    M2C_FIELD(*temp_r3_4, M2C_UNK (**)(void **, s32, u32), 0x14)(temp_r3_4, M2C_FIELD(arg2, s32 *, 4), var_r27);
    M2C_FIELD(var_r27, s32 *, 0x18) = 0;
    M2C_FIELD(var_r27, void **, 0x1C) = (void *) M2C_FIELD(self, void **, 0xAC);
    temp_r3_5 = M2C_FIELD(self, void **, 0xAC);
    if (temp_r3_5 == NULL) {
        goto block_8;
    }
    M2C_FIELD(temp_r3_5, u32 *, 0x18) = var_r27;
block_8:
    M2C_FIELD(self, void **, 0xAC) = (void *) var_r27;
    if ((void *) M2C_FIELD(self, void **, 0xA8) != NULL) {
        goto block_10;
    }
    M2C_FIELD(self, void **, 0xA8) = (void *) M2C_FIELD(self, void **, 0xAC);
block_10:
    return;
}
