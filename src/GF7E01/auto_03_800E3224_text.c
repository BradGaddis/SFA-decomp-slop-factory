#include "types.h"

extern const f32 lbl_803894F0;

void fn_800E3224(void *arg0, void *__restrict arg1) {
    f32 temp_f6 = M2C_FIELD(arg0, f32 *, 0);
    f32 temp_f5 = M2C_FIELD(arg0, f32 *, 4);
    f32 temp_f7 = M2C_FIELD(arg0, f32 *, 8);
    f32 o0 = M2C_FIELD(arg1, f32 *, 0x24) + ((temp_f7 * M2C_FIELD(arg1, f32 *, 0x18)) + ((temp_f6 * M2C_FIELD(arg1, f32 *, 0x0)) + (temp_f5 * M2C_FIELD(arg1, f32 *, 0xC))));
    f32 o2 = M2C_FIELD(arg1, f32 *, 0x2C) + ((temp_f7 * M2C_FIELD(arg1, f32 *, 0x20)) + ((temp_f6 * M2C_FIELD(arg1, f32 *, 0x8)) + (temp_f5 * M2C_FIELD(arg1, f32 *, 0x14))));
    f32 o1 = M2C_FIELD(arg1, f32 *, 0x28) + ((temp_f7 * M2C_FIELD(arg1, f32 *, 0x1C)) + ((temp_f6 * M2C_FIELD(arg1, f32 *, 0x4)) + (temp_f5 * M2C_FIELD(arg1, f32 *, 0x10))));
    M2C_FIELD(arg0, f32 *, 0) = o0;
    M2C_FIELD(arg0, f32 *, 4) = o1;
    M2C_FIELD(arg0, f32 *, 8) = o2;
}
u32 fn_800E32A0(u32 arg0, s32 arg1) {
    switch (arg1) {
    case 1:
                M2C_FIELD(arg0, f32 *, 0x20) = lbl_803894F0;
                M2C_FIELD(arg0, f32 *, 0x14) = lbl_803894F0;
                M2C_FIELD(arg0, f32 *, 8) = lbl_803894F0;
        break;
    case 2:
                M2C_FIELD(arg0, f32 *, 0x18) = lbl_803894F0;
                M2C_FIELD(arg0, f32 *, 0xC) = lbl_803894F0;
                M2C_FIELD(arg0, f32 *, 0) = lbl_803894F0;
        break;
    case 3:
                M2C_FIELD(arg0, f32 *, 0x1C) = lbl_803894F0;
                M2C_FIELD(arg0, f32 *, 0x10) = lbl_803894F0;
                M2C_FIELD(arg0, f32 *, 4) = lbl_803894F0;
        break;
    }
    return arg0;
}
