#include "types.h"

extern void *lbl_8038687C;
extern void *lbl_80386880;
extern void *lbl_80386884;

void __DSP_insert_task(void *arg0) {
    void *temp_r4;
    void *var_r5;

    if ((void *) lbl_80386880 != NULL) {
        goto block_2;
    }
    lbl_80386884 = arg0;
    lbl_8038687C = arg0;
    lbl_80386880 = arg0;
    M2C_FIELD(arg0, void **, 0x3C) = NULL;
    M2C_FIELD(arg0, void **, 0x38) = NULL;
    return;
block_2:
    var_r5 = lbl_80386880;
    goto loop_8;
block_3:
    if ((u32) M2C_FIELD(arg0, u32 *, 4) >= (u32) M2C_FIELD(var_r5, u32 *, 4)) {
        goto block_7;
    }
    M2C_FIELD(arg0, void **, 0x3C) = (void *) M2C_FIELD(var_r5, void **, 0x3C);
    M2C_FIELD(var_r5, void **, 0x3C) = arg0;
    M2C_FIELD(arg0, void **, 0x38) = var_r5;
    temp_r4 = M2C_FIELD(arg0, void **, 0x3C);
    if (temp_r4 != NULL) {
        goto block_6;
    }
    lbl_80386880 = arg0;
    goto block_9;
block_6:
    M2C_FIELD(temp_r4, void **, 0x38) = arg0;
    goto block_9;
block_7:
    var_r5 = M2C_FIELD(var_r5, void **, 0x38);
loop_8:
    if (var_r5 != NULL) {
        goto block_3;
    }
block_9:
    if (var_r5 != NULL) {
        goto block_12;
    }
    M2C_FIELD(lbl_8038687C, void **, 0x38) = arg0;
    M2C_FIELD(arg0, void **, 0x38) = NULL;
    M2C_FIELD(arg0, void **, 0x3C) = (void *) lbl_8038687C;
    lbl_8038687C = arg0;
    return;
block_12:
    return;
}
