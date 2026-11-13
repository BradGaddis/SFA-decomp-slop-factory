#include "types.h"

extern u8 *lbl_80386118;
extern s32 lbl_80386124;

void fn_800C29C4(void) {
    s32 var_r5;
    s32 var_r6;
    u32 var_r7;
    void **temp_r0;
    void **var_r8;
    u8 *var_r9;
    u32 b0;

    if ((s32) lbl_80386124 == 0) {
        goto block_15;
    }
    if ((void *) lbl_80386118 == NULL) {
        goto block_15;
    }
    temp_r0 = (void **) (lbl_80386118 + 0x40);
    if (temp_r0 != NULL) {
        goto block_4;
    }
    return;
block_4:
    var_r8 = temp_r0;
    lbl_80386124 = 0;
    var_r5 = 0;
    var_r6 = 0;
    goto loop_12;
block_5:
    var_r9 = *var_r8;
    var_r7 = 0U;
    goto loop_10;
block_6:
    if ((s32) M2C_FIELD(var_r9, u8 *, 0xD) == 1) {
        goto block_8;
    }
    goto block_9;
block_8:
    M2C_FIELD(var_r9, u8 *, 0xD) = 0U;
block_9:
    var_r7 += 1;
    var_r9 += 0x20;
loop_10:
    if (var_r7 < (u32) *(var_r5 + (lbl_80386118 + 0x58))) {
        goto block_6;
    }
    var_r5 += 4;
    var_r6 += 1;
    var_r8 += 4;
loop_12:
    if (var_r6 < (s32) M2C_FIELD(lbl_80386118, u8 *, 0x68)) {
        goto block_5;
    }
    return;
block_15:
    return;
}

void fn_800C2A5C(void) {
    s32 var_r5;
    s32 var_r6;
    u32 var_r7;
    void **var_r8;
    u8 *var_r9;

    if ((void *) lbl_80386118 == NULL) {
        goto block_9;
    }
    var_r5 = 0;
    var_r8 = (void **) (lbl_80386118 + 0x40);
    var_r6 = 0;
    goto loop_6;
block_2:
    var_r9 = *var_r8;
    var_r7 = 0U;
    goto loop_4;
block_3:
    M2C_FIELD(var_r9, s8 *, 0xD) = 0;
    var_r7 += 1;
    var_r9 += 0x20;
loop_4:
    if (var_r7 < (u32) *(var_r5 + (lbl_80386118 + 0x58))) {
        goto block_3;
    }
    var_r5 += 4;
    var_r6 += 1;
    var_r8 += 4;
loop_6:
    if (var_r6 < (s32) M2C_FIELD(lbl_80386118, u8 *, 0x68)) {
        goto block_2;
    }
    return;
block_9:
    return;
}
