#include "types.h"

extern M2C_UNK fn_8_4DF2C();               /* extern */
extern M2C_UNK fn_8_4DFAC();                   /* extern */

void fn_8_4DD3C(void * __restrict arg0, void * __restrict arg1) {
    void *self = arg0;
    u16 s0;
    void *sp8;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r3_5;
    s32 temp_r3_6;
    s32 temp_r3_7;
    s32 temp_r5;
    u32 temp_r3;
    void *temp_r4;
    void *temp_r4_2;
    void *var_r31;
    u32 b0;

    var_r31 = self;
    sp8 = arg1;
    M2C_FIELD(self, s32 *, 8) = (s32) (M2C_FIELD(self, s32 *, 8) | 1);
    goto loop_14;
block_1:
    temp_r5 = M2C_FIELD(temp_r3, s32 *, 8) & 0xFFFFFFFE;
    temp_r4 = M2C_FIELD(temp_r5, void **, 0);
    if (temp_r3 != (u32) temp_r4) {
        goto block_8;
    }
    temp_r4_2 = M2C_FIELD(temp_r5, void **, 4);
    if (temp_r4_2 == NULL) {
        goto block_5;
    }
    if ((u32) (M2C_FIELD(temp_r4_2, s32 *, 8) & 1) != 1) {
        goto block_5;
    }
    M2C_FIELD(temp_r3, s32 *, 8) = (s32) (M2C_FIELD(temp_r3, s32 *, 8) & 0xFFFFFFFE);
    M2C_FIELD(temp_r4_2, s32 *, 8) = (s32) (M2C_FIELD(temp_r4_2, s32 *, 8) & 0xFFFFFFFE);
    temp_r3_2 = M2C_FIELD((M2C_FIELD(var_r31, s32 *, 8) & 0xFFFFFFFE), s32 *, 8) & 0xFFFFFFFE;
    temp_r0 = M2C_FIELD(temp_r3_2, s32 *, 8);
    var_r31 = (void *) temp_r3_2;
    M2C_FIELD(temp_r3_2, s32 *, 8) = (s32) (temp_r0 | 1);
    goto loop_14;
block_5:
    if ((u32) var_r31 != (u32) M2C_FIELD(temp_r3, u32 *, 4)) {
        goto block_7;
    }
    var_r31 = (void *) temp_r3;
    fn_8_4DF2C(&sp8);
block_7:
    temp_r3_3 = M2C_FIELD(var_r31, s32 *, 8) & 0xFFFFFFFE;
    M2C_FIELD(temp_r3_3, s32 *, 8) = (s32) (M2C_FIELD(temp_r3_3, s32 *, 8) & 0xFFFFFFFE);
    temp_r3_4 = M2C_FIELD((M2C_FIELD(var_r31, s32 *, 8) & 0xFFFFFFFE), s32 *, 8) & 0xFFFFFFFE;
    M2C_FIELD(temp_r3_4, s32 *, 8) = (s32) (M2C_FIELD(temp_r3_4, s32 *, 8) | 1);
    fn_8_4DFAC(M2C_FIELD((M2C_FIELD(var_r31, s32 *, 8) & 0xFFFFFFFE), s32 *, 8) & 0xFFFFFFFE, &sp8);
    goto loop_14;
block_8:
    if (temp_r4 == NULL) {
        goto block_11;
    }
    if ((u32) (M2C_FIELD(temp_r4, s32 *, 8) & 1) != 1) {
        goto block_11;
    }
    M2C_FIELD(temp_r3, s32 *, 8) = (s32) (M2C_FIELD(temp_r3, s32 *, 8) & 0xFFFFFFFE);
    M2C_FIELD(temp_r4, s32 *, 8) = (s32) (M2C_FIELD(temp_r4, s32 *, 8) & 0xFFFFFFFE);
    temp_r3_5 = M2C_FIELD((M2C_FIELD(var_r31, s32 *, 8) & 0xFFFFFFFE), s32 *, 8) & 0xFFFFFFFE;
    temp_r0_2 = M2C_FIELD(temp_r3_5, s32 *, 8);
    var_r31 = (void *) temp_r3_5;
    M2C_FIELD(temp_r3_5, s32 *, 8) = (s32) (temp_r0_2 | 1);
    goto loop_14;
block_11:
    if ((u32) var_r31 != (u32) M2C_FIELD(temp_r3, u32 *, 0)) {
        goto block_13;
    }
    var_r31 = (void *) temp_r3;
    fn_8_4DFAC((s32) &sp8);
block_13:
    temp_r3_6 = M2C_FIELD(var_r31, s32 *, 8) & 0xFFFFFFFE;
    M2C_FIELD(temp_r3_6, s32 *, 8) = (s32) (M2C_FIELD(temp_r3_6, s32 *, 8) & 0xFFFFFFFE);
    temp_r3_7 = M2C_FIELD((M2C_FIELD(var_r31, s32 *, 8) & 0xFFFFFFFE), s32 *, 8) & 0xFFFFFFFE;
    M2C_FIELD(temp_r3_7, s32 *, 8) = (s32) (M2C_FIELD(temp_r3_7, s32 *, 8) | 1);
    fn_8_4DF2C((void **) (M2C_FIELD((M2C_FIELD(var_r31, s32 *, 8) & 0xFFFFFFFE), s32 *, 8) & 0xFFFFFFFE), &sp8);
loop_14:
    if (var_r31 == sp8) {
        goto block_16;
    }
    temp_r3 = M2C_FIELD(var_r31, s32 *, 8) & 0xFFFFFFFE;
    if ((u32) (M2C_FIELD(temp_r3, s32 *, 8) & 1) == 1) {
        goto block_1;
    }
block_16:
    M2C_FIELD(sp8, s32 *, 8) = (s32) (M2C_FIELD(sp8, s32 *, 8) & 0xFFFFFFFE);
    return;
}
