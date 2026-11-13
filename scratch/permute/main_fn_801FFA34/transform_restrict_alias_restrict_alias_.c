#include "types.h"

typedef struct S_fn_801FFA34_0 {
    f64 f_000;
} S_fn_801FFA34_0;

void fn_801FFA34(S_fn_801FFA34_0 * __restrict arg0, s32 arg1, f32 farg0) {
    S_fn_801FFA34_0 *self = arg0;
    u8 *unkspC;
    f64 sp8;                                        /* compiler-managed */
    s32 temp_r4;
    s32 temp_r7;
    u32 temp_r4_2;
    u32 temp_r5;

    sp8 = (f64) farg0;
    temp_r5 = M2C_BITWISE(u32, sp8);
    temp_r7 = ((temp_r5 >> 0x14U) & 0x7FF) - 0x3FF;
    if (temp_r7 < 0x14) {
        if ((temp_r7 < 0) != 0) {
            M2C_FIELD(self, u32 *, 0) = (u32) (temp_r5 & 0x80000000);
            M2C_FIELD(self, s32 *, 4) = 0;
            return;
        }
        temp_r4 = 0xFFFFF >> temp_r7;
        if (((u32) unkspC | (temp_r5 & temp_r4)) == 0) {
            sp8 = temp_r5 & 0x80000000;
            unkspC = 0;
            self->f_000 = (f64) farg0;
            return;
        }
        M2C_FIELD(self, u32 *, 0) = (u32) (temp_r5 & ~temp_r4);
        M2C_FIELD(self, s32 *, 4) = 0;
        return;
    }
    if ((temp_r7 > 0x33) != 0) {
        sp8 = temp_r5 & 0x80000000;
        unkspC = 0;
        self->f_000 = (f64) farg0;
        return;
    }
    temp_r4_2 = -1U >> (temp_r7 - 0x14);
    if (!((u32) unkspC & temp_r4_2)) {
        sp8 = temp_r5 & 0x80000000;
        unkspC = 0;
        self->f_000 = (f64) farg0;
        return;
    }
    M2C_FIELD(self, u32 *, 0) = temp_r5;
    M2C_FIELD((u32) self, s32 *, 4) = (s32) ((u32) unkspC & ~temp_r4_2);
}
