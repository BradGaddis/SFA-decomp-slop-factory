#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
extern const f32 lbl_80387A98;
extern const f32 lbl_80387A9C;
extern const f32 lbl_80387AC0;
extern const f32 lbl_80387AC4;

void fn_80058660(void *arg0) {
    s32 var_ctr;
    s32 var_r5;
    s32 var_r6;
    void *temp_r7;
    u8 *var_r3;
    s16 n;
    u32 b0;

    var_r3 = arg0;
    temp_r7 = M2C_FIELD(var_r3, void **, 0x10);
    n = M2C_FIELD(&lbl_802A2D20, s16 *, 0x18);
    if ((n < 0 ? 0 : n) > 5) {
        var_r5 = 5;
    } else {
        var_r5 = (n < 0 ? 0 : n);
    }
    for (var_r6 = 0; var_r6 < 5; var_r6++) {
        M2C_FIELD(var_r3, f32 *, 0x40) = (f32) ((lbl_80387AC0 * (f32) (var_r6 - 2)) + M2C_FIELD(temp_r7, f32 *, 0x48));
        M2C_FIELD(var_r3, f32 *, 0x44) = (f32) (lbl_80387AC4 + M2C_FIELD(temp_r7, f32 *, 0x4C));
        if (var_r6 < var_r5) {
            M2C_FIELD(var_r3, f32 *, 0x70) = (f32) lbl_80387A98;
            M2C_FIELD(var_r3, f32 *, 0x74) = (f32) lbl_80387A98;
            M2C_FIELD(var_r3, f32 *, 0x78) = (f32) lbl_80387A98;
            M2C_FIELD(var_r3, f32 *, 0x7C) = (f32) lbl_80387A98;
        } else {
            M2C_FIELD(var_r3, f32 *, 0x70) = (f32) lbl_80387A9C;
            M2C_FIELD(var_r3, f32 *, 0x74) = (f32) lbl_80387A9C;
            M2C_FIELD(var_r3, f32 *, 0x78) = (f32) lbl_80387A9C;
            M2C_FIELD(var_r3, f32 *, 0x7C) = (f32) lbl_80387A98;
        }
        var_r3 += 0x50;
    }
}
