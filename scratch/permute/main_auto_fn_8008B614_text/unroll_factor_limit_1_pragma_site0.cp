#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800139B8(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" f32 lbl_80385B00;
extern "C" const f32 lbl_8038850C;

extern "C" void fn_8008B614(u32 arg0, u32 arg1) {
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f2;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    s16 temp_r9;

    if (arg0 == 0) {
        goto block_5;
    }
    temp_f2 = M2C_FIELD(arg1, f32 *, 0x3C);
    if (!(temp_f2 > lbl_8038850C)) {
        goto block_5;
    }
    if (!(lbl_80385B00 < temp_f2)) {
        goto block_4;
    }
    temp_r9 = M2C_FIELD(arg0, s16 *, 0x11C);
    temp_f31 = lbl_80385B00 * __fres(temp_f2);
    M2C_FIELD(arg0, s16 *, 0x11C) = (s16) (temp_r9 + (s32) ((f32) (s16) (M2C_FIELD(arg1, s16 *, 0) - temp_r9) * temp_f31));
    M2C_FIELD(arg0, s16 *, 0x11E) = (s16) (M2C_FIELD(arg0, s16 *, 0x11E) + (s32) ((f32) (s16) (M2C_FIELD(arg1, s16 *, 2) - M2C_FIELD(arg0, s16 *, 0x11E)) * temp_f31));
    M2C_FIELD(arg0, s16 *, 0x120) = (s16) (M2C_FIELD(arg0, s16 *, 0x120) + (s32) ((f32) (s16) (M2C_FIELD(arg1, s16 *, 4) - M2C_FIELD(arg0, s16 *, 0x120)) * temp_f31));
    fn_800139B8(arg0 + 0x60, arg0 + 0x11C, 0, arg0 + 0x104);
    temp_f4 = M2C_FIELD(arg0, f32 *, 0x38);
    M2C_FIELD(arg0, f32 *, 0x38) = (f32) (temp_f4 + ((M2C_FIELD(arg1, f32 *, 8) - temp_f4) * temp_f31));
    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) (M2C_FIELD(arg0, f32 *, 0x3C) + ((M2C_FIELD(arg1, f32 *, 0xC) - M2C_FIELD(arg0, f32 *, 0x3C)) * temp_f31));
    M2C_FIELD(arg0, f32 *, 0x40) = (f32) (M2C_FIELD(arg0, f32 *, 0x40) + ((M2C_FIELD(arg1, f32 *, 0x10) - M2C_FIELD(arg0, f32 *, 0x40)) * temp_f31));
    temp_f3 = M2C_FIELD(arg0, f32 *, 0x44);
    M2C_FIELD(arg0, f32 *, 0x44) = (f32) (temp_f3 + ((M2C_FIELD(arg1, f32 *, 0x14) - temp_f3) * temp_f31));
    M2C_FIELD(arg0, f32 *, 0x48) = (f32) (M2C_FIELD(arg0, f32 *, 0x48) + ((M2C_FIELD(arg1, f32 *, 0x18) - M2C_FIELD(arg0, f32 *, 0x48)) * temp_f31));
    M2C_FIELD(arg0, f32 *, 0x4C) = (f32) (M2C_FIELD(arg0, f32 *, 0x4C) + ((M2C_FIELD(arg1, f32 *, 0x1C) - M2C_FIELD(arg0, f32 *, 0x4C)) * temp_f31));
    temp_f3_2 = M2C_FIELD(arg0, f32 *, 0x50);
    M2C_FIELD(arg0, f32 *, 0x50) = (f32) (temp_f3_2 + ((M2C_FIELD(arg1, f32 *, 0x20) - temp_f3_2) * temp_f31));
    M2C_FIELD(arg0, f32 *, 0x54) = (f32) (M2C_FIELD(arg0, f32 *, 0x54) + ((M2C_FIELD(arg1, f32 *, 0x24) - M2C_FIELD(arg0, f32 *, 0x54)) * temp_f31));
    M2C_FIELD(arg0, f32 *, 0x58) = (f32) (M2C_FIELD(arg0, f32 *, 0x58) + ((M2C_FIELD(arg1, f32 *, 0x28) - M2C_FIELD(arg0, f32 *, 0x58)) * temp_f31));
    temp_f1 = M2C_FIELD(arg0, f32 *, 0xD4);
    M2C_FIELD(arg0, f32 *, 0xD4) = (f32) ((temp_f31 * (M2C_FIELD(arg1, f32 *, 0x2C) - temp_f1)) + temp_f1);
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0xD8);
    M2C_FIELD(arg0, f32 *, 0xD8) = (f32) ((temp_f31 * (M2C_FIELD(arg1, f32 *, 0x30) - temp_f1_2)) + temp_f1_2);
    temp_f1_3 = M2C_FIELD(arg0, f32 *, 0xDC);
    M2C_FIELD(arg0, f32 *, 0xDC) = (f32) ((temp_f31 * (M2C_FIELD(arg1, f32 *, 0x34) - temp_f1_3)) + temp_f1_3);
    temp_f1_4 = M2C_FIELD(arg0, f32 *, 0xE0);
    M2C_FIELD(arg0, f32 *, 0xE0) = (f32) ((temp_f31 * (M2C_FIELD(arg1, f32 *, 0x38) - temp_f1_4)) + temp_f1_4);
    M2C_FIELD(arg1, f32 *, 0x3C) = (f32) (M2C_FIELD(arg1, f32 *, 0x3C) - lbl_80385B00);
    return;
block_4:
    M2C_FIELD(arg0, f32 *, 0x38) = (f32) M2C_FIELD(arg1, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) M2C_FIELD(arg1, f32 *, 0xC);
    M2C_FIELD(arg0, f32 *, 0x40) = (f32) M2C_FIELD(arg1, f32 *, 0x10);
    M2C_FIELD(arg0, f32 *, 0x44) = (f32) M2C_FIELD(arg1, f32 *, 0x14);
    M2C_FIELD(arg0, f32 *, 0x48) = (f32) M2C_FIELD(arg1, f32 *, 0x18);
    M2C_FIELD(arg0, f32 *, 0x4C) = (f32) M2C_FIELD(arg1, f32 *, 0x1C);
    M2C_FIELD(arg0, f32 *, 0x50) = (f32) M2C_FIELD(arg1, f32 *, 0x20);
    M2C_FIELD(arg0, f32 *, 0x54) = (f32) M2C_FIELD(arg1, f32 *, 0x24);
    M2C_FIELD(arg0, f32 *, 0x58) = (f32) M2C_FIELD(arg1, f32 *, 0x28);
    fn_800139B8(arg0 + 0x60, (s32) arg1, 0, 0);
    M2C_FIELD(arg0, f32 *, 0xD4) = (f32) M2C_FIELD(arg1, f32 *, 0x2C);
    M2C_FIELD(arg0, f32 *, 0xD8) = (f32) M2C_FIELD(arg1, f32 *, 0x30);
    M2C_FIELD(arg0, f32 *, 0xDC) = (f32) M2C_FIELD(arg1, f32 *, 0x34);
    M2C_FIELD(arg0, f32 *, 0xE0) = (f32) M2C_FIELD(arg1, f32 *, 0x38);
    M2C_FIELD(arg1, f32 *, 0x3C) = (f32) lbl_8038850C;
block_5:
    return;
}
