#include "types.h"

extern const f32 lbl_803879D0;
extern const f32 lbl_803879D4;
extern const f32 lbl_803879D8;
extern f32 lbl_803879DC;
extern const f32 lbl_803879E0;

void fn_80055010(void *arg0) {
    void *temp_r3;

    temp_r3 = M2C_FIELD(arg0, void **, 0x338);
    M2C_FIELD(temp_r3, s8 *, 0x161) = 0;
    M2C_FIELD(temp_r3, s8 *, 0x162) = 0;
    M2C_FIELD(temp_r3, f32 *, 0x104) = (f32) lbl_803879D0;
    M2C_FIELD(temp_r3, f32 *, 0x108) = (f32) lbl_803879D4;
}

void fn_80055034(void *arg0, void *arg1) {
    void *temp_r5;

    temp_r5 = M2C_FIELD(arg0, void **, 0x338);
    M2C_FIELD(temp_r5, s8 *, 0x161) = 1;
    M2C_FIELD(temp_r5, s8 *, 0x162) = 0;
    if (arg1 != NULL) {
        M2C_FIELD(temp_r5, f32 *, 0x164) = (f32) M2C_FIELD(arg1, f32 *, 0);
        M2C_FIELD(temp_r5, f32 *, 0x168) = (f32) M2C_FIELD(arg1, f32 *, 4);
        M2C_FIELD(temp_r5, f32 *, 0x16C) = (f32) M2C_FIELD(arg1, f32 *, 8);
    } else {
        M2C_FIELD(temp_r5, f32 *, 0x164) = (f32) M2C_FIELD(temp_r5, f32 *, 0x140);
        M2C_FIELD(temp_r5, f32 *, 0x168) = (f32) (lbl_803879D8 + M2C_FIELD(temp_r5, f32 *, 0x144));
        M2C_FIELD(temp_r5, f32 *, 0x16C) = (f32) M2C_FIELD(temp_r5, f32 *, 0x148);
    }
    M2C_FIELD(temp_r5, f32 *, 0x104) = (f32) lbl_803879DC;
    M2C_FIELD(temp_r5, f32 *, 0x108) = (f32) lbl_803879E0;
}
