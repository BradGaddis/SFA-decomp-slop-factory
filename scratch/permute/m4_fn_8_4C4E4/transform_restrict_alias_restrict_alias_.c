#include "types.h"

extern M2C_UNK fn_8_4DF2C();  /* extern */
extern M2C_UNK fn_8_4DFAC(); /* extern */

void fn_8_4C4E4(M2C_UNK * __restrict arg0, M2C_UNK * __restrict arg1) {
    M2C_UNK *self = arg0;
    M2C_UNK *sp8;
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r3_6;
    M2C_UNK *temp_r5_2;
    M2C_UNK *temp_r5_5;
    M2C_UNK *temp_r6_3;
    M2C_UNK *temp_r6_4;
    M2C_UNK *temp_r7_2;
    M2C_UNK *temp_r7_3;
    M2C_UNK *var_r4;
    M2C_UNK *var_r5;
    M2C_UNK *var_r5_2;
    s32 temp_cr0_eq;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r3;
    s32 temp_r3_3;
    s32 temp_r3_5;
    s32 temp_r3_7;
    s32 temp_r5;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 temp_r7;
    s32 var_r31;
    u8 var_r0;
    u8 var_r30;
    void *temp_r3_2;
    void *temp_r3_4;
    void *temp_r4;
    void *temp_r5_3;
    void *temp_r5_4;

    sp8 = arg1;
    var_r4 = self;
    if ((M2C_UNK *) M2C_FIELD(self, M2C_UNK **, 0) == NULL) {
        goto block_11;
    }
    var_r5 = M2C_FIELD(self, M2C_UNK **, 4);
    temp_cr0_eq = !var_r5;
    if (temp_cr0_eq != 0) {
        goto block_11;
    }
    if (temp_cr0_eq != 0) {
        goto loop_9;
    }
    goto loop_5;
block_4:
    var_r5 = temp_r0;
loop_5:
    temp_r0 = (int *) (*var_r5);
    if (temp_r0 != NULL) {
        goto block_4;
    }
    var_r4 = var_r5;
    goto block_11;
block_8:
    var_r4 = (M2C_UNK *) temp_r5;
loop_9:
    temp_r5 = M2C_FIELD(var_r4, s32 *, 8) & 0xFFFFFFFE;
    if ((u32) var_r4 != (u32) M2C_FIELD(temp_r5, M2C_UNK *, 0)) {
        goto block_8;
    }
    var_r4 = (M2C_UNK *) temp_r5;
block_11:
    var_r5_2 = M2C_FIELD(var_r4, M2C_UNK **, 0);
    if (var_r5_2 == NULL) {
        goto block_13;
    }
    goto block_14;
block_13:
    var_r5_2 = M2C_FIELD(var_r4, M2C_UNK **, 4);
block_14:
    temp_r6 = M2C_FIELD(var_r4, s32 *, 8) & 0xFFFFFFFE;
    var_r31 = temp_r6;
    if (var_r5_2 == NULL) {
        goto block_16;
    }
    M2C_FIELD(var_r5_2, s32 *, 8) = (s32) (temp_r6 | (M2C_FIELD(var_r5_2, s32 *, 8) & 1));
block_16:
    temp_r6_2 = M2C_FIELD(var_r4, s32 *, 8) & 0xFFFFFFFE;
    if (var_r4 != (M2C_UNK *) M2C_FIELD(temp_r6_2, M2C_UNK **, 0)) {
        goto block_18;
    }
    M2C_FIELD(temp_r6_2, M2C_UNK **, 0) = var_r5_2;
    var_r30 = 1;
    goto block_19;
block_18:
    M2C_FIELD(temp_r6_2, M2C_UNK **, 4) = var_r5_2;
    var_r30 = 0;
block_19:
    var_r0 = (M2C_FIELD(var_r4, s32 *, 8) & 1) == 0;
    if (var_r4 == self) {
        goto block_34;
    }
    M2C_FIELD(var_r4, s32 *, 8) = (s32) ((M2C_FIELD(var_r4, s32 *, 8) & ~0xFFFFFFFE) | (M2C_FIELD(self, s32 *, 8) & 0xFFFFFFFE));
    temp_r7 = M2C_FIELD(var_r4, s32 *, 8) & 0xFFFFFFFE;
    if (self != (M2C_UNK *) M2C_FIELD(temp_r7, M2C_UNK **, 0)) {
        goto block_22;
    }
    M2C_FIELD(temp_r7, M2C_UNK **, 0) = var_r4;
    goto block_23;
block_22:
    M2C_FIELD(temp_r7, M2C_UNK **, 4) = var_r4;
block_23:
    M2C_FIELD(var_r4, M2C_UNK **, 0) = M2C_FIELD(self, M2C_UNK **, 0);
    temp_r7_2 = M2C_FIELD(var_r4, M2C_UNK **, 0);
    if (temp_r7_2 == NULL) {
        goto block_25;
    }
    M2C_FIELD(temp_r7_2, s32 *, 8) = (s32) ((s32) var_r4 | (M2C_FIELD(temp_r7_2, s32 *, 8) & 1));
    goto block_26;
block_25:
    var_r31 = (s32) var_r4;
block_26:
    M2C_FIELD(var_r4, M2C_UNK **, 4) = (M2C_UNK *) M2C_FIELD(self, M2C_UNK **, 4);
    temp_r7_3 = M2C_FIELD(var_r4, M2C_UNK **, 4);
    if (temp_r7_3 == NULL) {
        goto block_28;
    }
    M2C_FIELD(temp_r7_3, s32 *, 8) = (s32) ((s32) var_r4 | (M2C_FIELD(temp_r7_3, s32 *, 8) & 1));
    goto block_29;
block_28:
    var_r31 = (s32) var_r4;
block_29:
    if (!(M2C_FIELD(self, s32 *, 8) & 1)) {
        goto block_31;
    }
    M2C_FIELD(var_r4, s32 *, 8) = (s32) (M2C_FIELD(var_r4, s32 *, 8) | 1);
    goto block_32;
block_31:
    M2C_FIELD(var_r4, s32 *, 8) = (s32) (M2C_FIELD(var_r4, s32 *, 8) & 0xFFFFFFFE);
block_32:
    if (sp8 != self) {
        goto block_37;
    }
    sp8 = var_r4;
    goto block_37;
block_34:
    if (var_r5_2 != NULL) {
        goto block_37;
    }
    if (self != sp8) {
        goto block_37;
    }
    var_r0 = 0;
block_37:
    if ((!var_r0)) {
        goto block_73;
    }
    goto loop_68;
block_39:
    if (var_r30 == 0) {
        goto block_54;
    }
    temp_r6_3 = M2C_FIELD(var_r31, M2C_UNK **, 4);
    temp_r3 = M2C_FIELD(temp_r6_3, s32 *, 8);
    if ((u32) (temp_r3 & 1) != 1) {
        goto block_42;
    }
    M2C_FIELD(temp_r6_3, s32 *, 8) = (s32) (temp_r3 & 0xFFFFFFFE);
    M2C_FIELD(var_r31, s32 *, 8) = (s32) (M2C_FIELD(var_r31, s32 *, 8) | 1);
    fn_8_4DF2C((M2C_UNK *) var_r31, &sp8);
block_42:
    temp_r5_2 = M2C_FIELD(M2C_FIELD(var_r31, M2C_UNK **, 4), M2C_UNK **, 0);
    if (temp_r5_2 == NULL) {
        goto block_44;
    }
    if (M2C_FIELD(temp_r5_2, s32 *, 8) & 1) {
        goto block_47;
    }
block_44:
    temp_r3_2 = M2C_FIELD(M2C_FIELD(var_r31, M2C_UNK **, 4), void **, 4);
    if (temp_r3_2 == NULL) {
        goto block_46;
    }
    if (M2C_FIELD(temp_r3_2, s32 *, 8) & 1) {
        goto block_47;
    }
block_46:
    var_r5_2 = (M2C_UNK *) var_r31;
    M2C_FIELD(M2C_FIELD(var_r31, M2C_UNK **, 4), s32 *, 8) = (s32) (M2C_FIELD(M2C_FIELD(var_r31, M2C_UNK **, 4), s32 *, 8) | 1);
    temp_r3_3 = M2C_FIELD(var_r31, s32 *, 8) & 0xFFFFFFFE;
    temp_r0_2 = M2C_FIELD(temp_r3_3, M2C_UNK *, 0);
    var_r31 = temp_r3_3;
    var_r30 = (u32) var_r5_2 == temp_r0_2;
    goto loop_68;
block_47:
    temp_r3_4 = M2C_FIELD(M2C_FIELD(var_r31, M2C_UNK **, 4), void **, 4);
    if (temp_r3_4 == NULL) {
        goto block_49;
    }
    if (M2C_FIELD(temp_r3_4, s32 *, 8) & 1) {
        goto block_50;
    }
block_49:
    M2C_FIELD(temp_r5_2, s32 *, 8) = (s32) (M2C_FIELD(temp_r5_2, s32 *, 8) & 0xFFFFFFFE);
    M2C_FIELD(M2C_FIELD(var_r31, M2C_UNK **, 4), s32 *, 8) = (s32) (M2C_FIELD(M2C_FIELD(var_r31, M2C_UNK **, 4), s32 *, 8) | 1);
    fn_8_4DFAC(M2C_FIELD(var_r31, M2C_UNK **, 4), &sp8);
block_50:
    if (!(M2C_FIELD(var_r31, s32 *, 8) & 1)) {
        goto block_52;
    }
    M2C_FIELD(M2C_FIELD(var_r31, M2C_UNK **, 4), s32 *, 8) = (s32) (M2C_FIELD(M2C_FIELD(var_r31, M2C_UNK **, 4), s32 *, 8) | 1);
    goto block_53;
block_52:
    M2C_FIELD(M2C_FIELD(var_r31, M2C_UNK **, 4), s32 *, 8) = (s32) (M2C_FIELD(M2C_FIELD(var_r31, M2C_UNK **, 4), s32 *, 8) & 0xFFFFFFFE);
block_53:
    M2C_FIELD(var_r31, s32 *, 8) = (s32) (M2C_FIELD(var_r31, s32 *, 8) & 0xFFFFFFFE);
    temp_r5_3 = M2C_FIELD(M2C_FIELD(var_r31, M2C_UNK **, 4), void **, 4);
    M2C_FIELD(temp_r5_3, s32 *, 8) = (s32) (M2C_FIELD(temp_r5_3, s32 *, 8) & 0xFFFFFFFE);
    fn_8_4DF2C((M2C_UNK *) var_r31, &sp8, temp_r5_3);
    var_r5_2 = sp8;
    goto loop_68;
block_54:
    temp_r6_4 = M2C_FIELD(var_r31, M2C_UNK **, 0);
    temp_r3_5 = M2C_FIELD(temp_r6_4, s32 *, 8);
    if ((u32) (temp_r3_5 & 1) != 1) {
        goto block_56;
    }
    M2C_FIELD(temp_r6_4, s32 *, 8) = (s32) (temp_r3_5 & 0xFFFFFFFE);
    M2C_FIELD(var_r31, s32 *, 8) = (s32) (M2C_FIELD(var_r31, s32 *, 8) | 1);
    fn_8_4DFAC((M2C_UNK *) var_r31, &sp8);
block_56:
    temp_r3_6 = M2C_FIELD(M2C_FIELD(var_r31, M2C_UNK **, 0), M2C_UNK **, 0);
    if ((temp_r3_6 == 0)) {
        goto block_58;
    }
    if (M2C_FIELD(temp_r3_6, s32 *, 8) & 1) {
        goto block_61;
    }
block_58:
    temp_r4 = M2C_FIELD(M2C_FIELD(var_r31, M2C_UNK **, 0), void **, 4);
    if (temp_r4 == NULL) {
        goto block_60;
    }
    if (M2C_FIELD(temp_r4, s32 *, 8) & 1) {
        goto block_61;
    }
block_60:
    var_r5_2 = (M2C_UNK *) var_r31;
    M2C_FIELD(M2C_FIELD(var_r31, M2C_UNK **, 0), s32 *, 8) = (s32) (M2C_FIELD(M2C_FIELD(var_r31, M2C_UNK **, 0), s32 *, 8) | 1);
    temp_r3_7 = M2C_FIELD(var_r31, s32 *, 8) & 0xFFFFFFFE;
    temp_r0_3 = M2C_FIELD(temp_r3_7, M2C_UNK *, 0);
    var_r31 = temp_r3_7;
    var_r30 = (u32) var_r5_2 == temp_r0_3;
    goto loop_68;
block_61:
    if (temp_r3_6 == NULL) {
        goto block_63;
    }
    if (M2C_FIELD(temp_r3_6, s32 *, 8) & 1) {
        goto block_64;
    }
block_63:
    temp_r5_4 = M2C_FIELD(M2C_FIELD(var_r31, M2C_UNK **, 0), void **, 4);
    M2C_FIELD(temp_r5_4, s32 *, 8) = (s32) (M2C_FIELD(temp_r5_4, s32 *, 8) & 0xFFFFFFFE);
    M2C_FIELD(M2C_FIELD(var_r31, M2C_UNK **, 0), s32 *, 8) = (s32) (M2C_FIELD(M2C_FIELD(var_r31, M2C_UNK **, 0), s32 *, 8) | 1);
    fn_8_4DF2C(M2C_FIELD(var_r31, M2C_UNK **, 0), &sp8, temp_r5_4);
block_64:
    if (!(M2C_FIELD(var_r31, s32 *, 8) & 1)) {
        goto block_66;
    }
    M2C_FIELD(M2C_FIELD(var_r31, M2C_UNK **, 0), s32 *, 8) = (s32) (M2C_FIELD(M2C_FIELD(var_r31, M2C_UNK **, 0), s32 *, 8) | 1);
    goto block_67;
block_66:
    M2C_FIELD(M2C_FIELD(var_r31, M2C_UNK **, 0), s32 *, 8) = (s32) (M2C_FIELD(M2C_FIELD(var_r31, M2C_UNK **, 0), s32 *, 8) & 0xFFFFFFFE);
block_67:
    M2C_FIELD(var_r31, s32 *, 8) = (s32) (M2C_FIELD(var_r31, s32 *, 8) & 0xFFFFFFFE);
    temp_r5_5 = M2C_FIELD(M2C_FIELD(var_r31, M2C_UNK **, 0), M2C_UNK **, 0);
    M2C_FIELD(temp_r5_5, s32 *, 8) = (s32) (M2C_FIELD(temp_r5_5, s32 *, 8) & 0xFFFFFFFE);
    fn_8_4DFAC((M2C_UNK *) var_r31, &sp8, temp_r5_5);
    var_r5_2 = sp8;
loop_68:
    if (var_r5_2 == sp8) {
        goto block_71;
    }
    if (var_r5_2 == NULL) {
        goto block_39;
    }
    if (!(M2C_FIELD(var_r5_2, s32 *, 8) & 1)) {
        goto block_39;
    }
block_71:
    if (var_r5_2 == NULL) {
        goto block_73;
    }
    M2C_FIELD(var_r5_2, s32 *, 8) = (s32) (M2C_FIELD(var_r5_2, s32 *, 8) & 0xFFFFFFFE);
block_73:
    return;
}
