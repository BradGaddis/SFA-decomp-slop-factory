#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80297240;

#define TBL(k) (*(u32 *)((u8 *)&lbl_80297240 + ((s8)M2C_FIELD(var_r30, u8 *, (k)) * 4)))
#define KEY() (TBL(8) * 0x10 + TBL(9))
#define K2(v, k) ((v) * 0x10 + TBL(k))

u32 fn_801AA628(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u32 temp_r29;
    u8 *temp_r4;
    u8 *var_r30;
    u32 k;

    M2C_FIELD(arg3, void **, 0) = NULL;
    M2C_FIELD(arg3, s32 *, 4) = 0;
    temp_r4 = M2C_FIELD(arg0, void **, 0);
    var_r30 = temp_r4;
    temp_r29 = (unsigned int) (temp_r4 + M2C_FIELD(arg0, s32 *, 4));
    goto loop_7;
block_1:
    if (strncmp(var_r30, (void *) arg1, 7) != 0) {
        goto block_3;
    }
    M2C_FIELD(arg3, void **, 0) = (void *) (var_r30 + 0x10);
    k = K2(TBL(8), 9);
    k = K2(k, 0xA);
    k = K2(k, 0xB);
    k = K2(k, 0xC);
    k = K2(k, 0xD);
    k = K2(k, 0xE);
    M2C_FIELD(arg3, s32 *, 4) = (s32)k;
    goto block_8;
block_3:
    if (arg2 == 0) {
        goto block_6;
    }
    if (strncmp(var_r30, (void *) arg2, 7) != 0) {
        goto block_6;
    }
    return 0U;
block_6:
    k = K2(TBL(8), 9);
    k = K2(k, 0xA);
    k = K2(k, 0xB);
    k = K2(k, 0xC);
    k = K2(k, 0xD);
    k = K2(k, 0xE);
    var_r30 = (u8 *)(k + (u32)var_r30 + 0x10);
loop_7:
    if ((u32) var_r30 < (unsigned int) temp_r29) {
        goto block_1;
    }
block_8:
    if ((u32) var_r30 >= (unsigned int) temp_r29) {
        goto block_10;
    }
    return (u32) var_r30;
block_10:
    return 0U;
}
