#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern void *lbl_80298300;

u32 fn_801E5BFC(u32 arg0) {
    M2C_UNK (*temp_r12)(u32);
    M2C_UNK (*temp_r12_2)(void *);
    s32 var_r0;
    s32 var_r0_2;
    u32 (*temp_r12_3)();
    u32 temp_r0;
    u32 temp_r31;
    u32 var_r3;
    void **temp_r29;
    void *temp_r30;
    void *temp_r4;
    void *temp_r5;

    var_r3 = arg0;
    temp_r31 = var_r3;
    if ((void *) lbl_80298300 != NULL) {
        goto block_2;
    }
    var_r0 = 0;
    goto block_7;
block_2:
    if ((s32) M2C_FIELD(temp_r31, s32 *, 0) == 1) {
        goto block_4;
    }
    var_r0 = 0;
    goto block_7;
block_4:
    if ((void *) M2C_FIELD(temp_r31, void **, 0x14) != NULL) {
        goto block_6;
    }
    var_r0 = 0;
    goto block_7;
block_6:
    var_r0 = 1;
block_7:
    if (var_r0 != 1) {
        goto block_29;
    }
    temp_r30 = M2C_FIELD(temp_r31, void **, 0x14);
    temp_r29 = M2C_FIELD(temp_r31, void ***, 0xC);
    if (temp_r30 == NULL) {
        goto block_29;
    }
    fn_801E0514();
    if ((void *) lbl_80298300 != NULL) {
        goto block_11;
    }
    var_r0_2 = 0;
    goto block_16;
block_11:
    if ((s32) M2C_FIELD(temp_r30, s32 *, 0) == 1) {
        goto block_13;
    }
    var_r0_2 = 0;
    goto block_16;
block_13:
    if ((u32) M2C_FIELD(temp_r30, u32 *, 0x14) != 0U) {
        goto block_15;
    }
    var_r0_2 = 0;
    goto block_16;
block_15:
    var_r0_2 = 1;
block_16:
    if (var_r0_2 != 1) {
        goto block_20;
    }
    if ((void *) lbl_80298300 == NULL) {
        goto block_20;
    }
    temp_r12 = M2C_FIELD(lbl_80298300, M2C_UNK (**)(u32), 0x18);
    if (temp_r12 == NULL) {
        goto block_20;
    }
    temp_r12(M2C_FIELD(temp_r30, u32 *, 0x14));
block_20:
    M2C_FIELD(temp_r31, s32 *, 0) = 0;
    if (temp_r30 == NULL) {
        goto block_24;
    }
    if ((void *) lbl_80298300 == NULL) {
        goto block_24;
    }
    temp_r12_2 = M2C_FIELD(lbl_80298300, M2C_UNK (**)(void *), 0x10);
    if (temp_r12_2 == NULL) {
        goto block_24;
    }
    temp_r12_2(temp_r30);
block_24:
    temp_r4 = *temp_r29;
    M2C_FIELD(temp_r4, M2C_UNK (**)(void **, void *), 0xC)(temp_r29, temp_r4);
    var_r3 = (u32) &lbl_80298300;
    M2C_FIELD(temp_r31, s32 *, 0x14) = 0;
    temp_r5 = M2C_FIELD((u32) &lbl_80298300, void **, 0);
    if (temp_r5 == NULL) {
        goto block_29;
    }
    var_r3 = M2C_FIELD((u32) &lbl_80298300, u32 *, 4);
    if ((s32) var_r3 == 0) {
        goto block_29;
    }
    temp_r0 = var_r3 - 1;
    M2C_FIELD((u32) &lbl_80298300, u32 *, 4) = temp_r0;
    if (temp_r0 != 0) {
        goto block_29;
    }
    temp_r12_3 = M2C_FIELD(temp_r5, u32 (**)(), 4);
    if (temp_r12_3 == NULL) {
        goto block_29;
    }
    var_r3 = temp_r12_3();
block_29:
    return var_r3;
}
