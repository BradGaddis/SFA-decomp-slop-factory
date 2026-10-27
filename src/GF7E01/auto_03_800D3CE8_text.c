#include "types.h"

extern u32 lbl_803861B0;

void fn_800D3CE8(u8 *arg0, f32 farg0) {
    void *__restrict temp_r4;
    void *__restrict temp_r4_2;
    f32 temp_f0;
    f32 temp_f2;
    f32 temp_f3;

    temp_r4 = arg0 + M2C_FIELD(M2C_FIELD(arg0, void **, 0x6C), u8 *, 8);
    temp_f0 = M2C_FIELD(temp_r4, f32 *, 0x6C);
    temp_f3 = M2C_FIELD(temp_r4, f32 *, 0x74);
    temp_f2 = M2C_FIELD(temp_r4, f32 *, 0x70);
    M2C_FIELD(arg0, f32 *, 0x160) = (f32) (temp_f0 - farg0);
    M2C_FIELD(arg0, f32 *, 0x164) = (f32) temp_f2;
    M2C_FIELD(arg0, f32 *, 0x168) = (f32) temp_f3;
    temp_r4_2 = arg0 + M2C_FIELD(M2C_FIELD(arg0, void **, 0x6C), u8 *, 8);
    temp_f0 = M2C_FIELD(temp_r4_2, f32 *, 0x6C);
    temp_f3 = M2C_FIELD(temp_r4_2, f32 *, 0x74);
    temp_f2 = M2C_FIELD(temp_r4_2, f32 *, 0x70);
    M2C_FIELD(arg0, f32 *, 0x16C) = (f32) (farg0 + temp_f0);
    M2C_FIELD(arg0, f32 *, 0x170) = (f32) temp_f2;
    M2C_FIELD(arg0, f32 *, 0x174) = (f32) temp_f3;
    lbl_803861B0 = 0U;
}

void fn_800D3D44(u8 *arg0, void *__restrict arg1) {
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;

    if ((u32) lbl_803861B0 != 0U) {
        M2C_FIELD(arg0, f32 *, 0x16C) = (f32) M2C_FIELD(arg1, f32 *, 0);
        M2C_FIELD(arg0, f32 *, 0x170) = (f32) M2C_FIELD(arg1, f32 *, 4);
        M2C_FIELD(arg0, f32 *, 0x174) = (f32) M2C_FIELD(arg1, f32 *, 8);
        M2C_FIELD(arg0, f32 *, 0x160) = (f32) M2C_FIELD(arg0, f32 *, 0x16C);
        M2C_FIELD(arg0, f32 *, 0x164) = (f32) M2C_FIELD(arg0, f32 *, 0x170);
        M2C_FIELD(arg0, f32 *, 0x168) = (f32) M2C_FIELD(arg0, f32 *, 0x174);
        lbl_803861B0 = 0U;
        return;
    }
    temp_f1 = M2C_FIELD(arg1, f32 *, 0);
    if (temp_f1 < M2C_FIELD(arg0, f32 *, 0x160)) {
        M2C_FIELD(arg0, f32 *, 0x160) = temp_f1;
    } else if (temp_f1 > M2C_FIELD(arg0, f32 *, 0x16C)) {
        M2C_FIELD(arg0, f32 *, 0x16C) = temp_f1;
    }
    temp_f1_2 = M2C_FIELD(arg1, f32 *, 4);
    if (temp_f1_2 < M2C_FIELD(arg0, f32 *, 0x164)) {
        M2C_FIELD(arg0, f32 *, 0x164) = temp_f1_2;
    } else if (temp_f1_2 > M2C_FIELD(arg0, f32 *, 0x170)) {
        M2C_FIELD(arg0, f32 *, 0x170) = temp_f1_2;
    }
    temp_f1_3 = M2C_FIELD(arg1, f32 *, 8);
    if (temp_f1_3 < M2C_FIELD(arg0, f32 *, 0x168)) {
        M2C_FIELD(arg0, f32 *, 0x168) = temp_f1_3;
        return;
    }
    if (temp_f1_3 > M2C_FIELD(arg0, f32 *, 0x174)) {
        M2C_FIELD(arg0, f32 *, 0x174) = temp_f1_3;
    }
}
