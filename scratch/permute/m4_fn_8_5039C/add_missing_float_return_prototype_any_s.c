#include "types.h"

void *fn_8_50394(void *);                           /* extern */
s32 fn_8_50608(void *);                             /* extern */

void *fn_8_5039C(void *arg0, s32 arg1, u8 arg2) {
    void *temp_r3;
    void *var_r15;
    void *var_r16;
    void *var_r18;
    void *var_r19;
    void *var_r20;
    void *var_r21;
    void *var_r22;
    void *var_r23;

    var_r15 = M2C_FIELD(arg0, void **, 0xA8);
    goto loop_70;
block_1:
    if (arg1 != (s32) M2C_FIELD(var_r15, s32 *, 0x94)) {
        goto block_3;
    }
    return var_r15;
block_3:
    if (arg2 == 0) {
        goto block_69;
    }
    var_r23 = M2C_FIELD(var_r15, void **, 0xA8);
    goto loop_65;
block_5:
    if (arg1 != (s32) M2C_FIELD(var_r23, s32 *, 0x94)) {
        goto block_7;
    }
    goto block_67;
block_7:
    if (arg2 == 0) {
        goto block_64;
    }
    var_r22 = M2C_FIELD(var_r23, void **, 0xA8);
    goto loop_60;
block_9:
    if (arg1 != (s32) M2C_FIELD(var_r22, s32 *, 0x94)) {
        goto block_11;
    }
    goto block_62;
block_11:
    if (arg2 == 0) {
        goto block_59;
    }
    var_r21 = M2C_FIELD(var_r22, void **, 0xA8);
    goto loop_55;
block_13:
    if (arg1 != (s32) M2C_FIELD(var_r21, s32 *, 0x94)) {
        goto block_15;
    }
    goto block_57;
block_15:
    if (arg2 == 0) {
        goto block_54;
    }
    var_r20 = M2C_FIELD(var_r21, void **, 0xA8);
    goto loop_50;
block_17:
    if (arg1 != (s32) M2C_FIELD(var_r20, s32 *, 0x94)) {
        goto block_19;
    }
    goto block_52;
block_19:
    if (arg2 == 0) {
        goto block_49;
    }
    var_r19 = M2C_FIELD(var_r20, void **, 0xA8);
    goto loop_45;
block_21:
    if (arg1 != (s32) M2C_FIELD(var_r19, s32 *, 0x94)) {
        goto block_23;
    }
    goto block_47;
block_23:
    if (arg2 == 0) {
        goto block_44;
    }
    var_r18 = M2C_FIELD(var_r19, void **, 0xA8);
    goto loop_40;
block_25:
    if (arg1 != (s32) M2C_FIELD(var_r18, s32 *, 0x94)) {
        goto block_27;
    }
    goto block_42;
block_27:
    if (arg2 == 0) {
        goto block_39;
    }
    var_r16 = M2C_FIELD(var_r18, void **, 0xA8);
    goto loop_35;
block_29:
    if (arg1 != fn_8_50608(var_r16)) {
        goto block_31;
    }
    goto block_37;
block_31:
    if (arg2 == 0) {
        goto block_34;
    }
    temp_r3 = fn_8_5039C(var_r16, arg1, arg2);
    if (temp_r3 == NULL) {
        goto block_34;
    }
    var_r16 = temp_r3;
    goto block_37;
block_34:
    /* add `extern f32 fn_8_50394(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r16 = fn_8_50394(var_r16);
loop_35:
    if (var_r16 != NULL) {
        goto block_29;
    }
    var_r16 = NULL;
block_37:
    if (var_r16 == NULL) {
        goto block_39;
    }
    var_r18 = var_r16;
    goto block_42;
block_39:
    var_r18 = M2C_FIELD(var_r18, void **, 0x18);
loop_40:
    if (var_r18 != NULL) {
        goto block_25;
    }
    var_r18 = NULL;
block_42:
    if (var_r18 == NULL) {
        goto block_44;
    }
    var_r19 = var_r18;
    goto block_47;
block_44:
    var_r19 = M2C_FIELD(var_r19, void **, 0x18);
loop_45:
    if (var_r19 != NULL) {
        goto block_21;
    }
    var_r19 = NULL;
block_47:
    if (var_r19 == NULL) {
        goto block_49;
    }
    var_r20 = var_r19;
    goto block_52;
block_49:
    var_r20 = M2C_FIELD(var_r20, void **, 0x18);
loop_50:
    if (var_r20 != NULL) {
        goto block_17;
    }
    var_r20 = NULL;
block_52:
    if (var_r20 == NULL) {
        goto block_54;
    }
    var_r21 = var_r20;
    goto block_57;
block_54:
    var_r21 = M2C_FIELD(var_r21, void **, 0x18);
loop_55:
    if (var_r21 != NULL) {
        goto block_13;
    }
    var_r21 = NULL;
block_57:
    if (var_r21 == NULL) {
        goto block_59;
    }
    var_r22 = var_r21;
    goto block_62;
block_59:
    var_r22 = M2C_FIELD(var_r22, void **, 0x18);
loop_60:
    if (var_r22 != NULL) {
        goto block_9;
    }
    var_r22 = NULL;
block_62:
    if (var_r22 == NULL) {
        goto block_64;
    }
    var_r23 = var_r22;
    goto block_67;
block_64:
    var_r23 = M2C_FIELD(var_r23, void **, 0x18);
loop_65:
    if (var_r23 != NULL) {
        goto block_5;
    }
    var_r23 = NULL;
block_67:
    if (var_r23 == NULL) {
        goto block_69;
    }
    return var_r23;
block_69:
    var_r15 = M2C_FIELD(var_r15, void **, 0x18);
loop_70:
    if (var_r15 != NULL) {
        goto block_1;
    }
    return NULL;
}
