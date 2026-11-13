#include "types.h"

extern M2C_UNK memset();         /* extern */
extern const f32 lbl_803871EC;
extern f32 lbl_80387224;
extern const f32 lbl_80387248;
extern f32 lbl_803872F8;

void fn_8002FDD0(u32 arg0, u32 arg1, u32 arg2) {
    u16 s0;
    s16 temp_r0_2;
    s16 temp_r30;
    s16 temp_r3_3;
    s16 var_r4;
    s32 temp_r31;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 var_r3;
    u8 temp_r0;

    temp_r31 = M2C_FIELD(arg1, s32 *, 0x18);
    temp_r30 = M2C_FIELD(arg1, s16 *, 0x1C);
    temp_r0 = (((u32) M2C_ERROR(/* unknown instruction: mfcr $r0 */) >> 0x1DU) & 1) ^ 1;
    memset(arg1, 0, 0x20, lbl_803871EC);
    M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) | 0x4000);
    if (M2C_FIELD(arg2, s32 *, 0x10) & 8) {
        M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) | 0x80);
    }
    if (M2C_FIELD(arg2, s32 *, 0x10) & 4) {
        M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) | 0x100);
    }
    if (M2C_FIELD(arg2, s32 *, 8) & 0x700) {
        M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) | 4);
    }
    if (M2C_FIELD(arg2, s32 *, 0x10) & 0x700) {
        M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) | 8);
    }
    if (M2C_FIELD(arg2, s32 *, 0x10) & 0x800) {
        M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) | 0x400);
    }
    if (M2C_FIELD(arg2, s32 *, 0x10) & 0x10) {
        M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) | 0x10);
    }
    temp_r0_2 = M2C_FIELD(arg2, s16 *, 0x70);
    temp_r3 = temp_r0_2 - temp_r30;
    if ((temp_r3 > 8) || (temp_r0_2 > 0xC8)) {
        M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) | 0x200);
    } else if ((temp_r3 >= -8) && (temp_r0_2 >= 0x14)) {
        M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) | (temp_r31 & 0x200));
    }
    temp_r3_2 = M2C_FIELD(arg1, s32 *, 0x18);
    if ((temp_r3_2 & 0x200) && !(temp_r31 & 0x200)) {
        M2C_FIELD(arg1, s32 *, 0x18) = (s32) (temp_r3_2 | 1);
    }
    M2C_FIELD(arg1, s16 *, 0x1C) = (s16) M2C_FIELD(arg2, s16 *, 0x70);
    M2C_FIELD(arg1, f32 *, 0xC) = (f32) (((f32) M2C_FIELD(arg2, s16 *, 0x56) * lbl_803872F8) + M2C_FIELD(arg1, f32 *, 0xC));
    if ((s8) M2C_FIELD(arg0, u8 *, 0x308) != 0) {
        M2C_FIELD(arg1, f32 *, 0x10) = (f32) -(((f32) M2C_FIELD(arg2, s16 *, 0x58) * lbl_803872F8) - M2C_FIELD(arg1, f32 *, 0x10));
    } else {
        M2C_FIELD(arg1, f32 *, 0x10) = (f32) (((f32) M2C_FIELD(arg2, s16 *, 0x58) * lbl_803872F8) + M2C_FIELD(arg1, f32 *, 0x10));
    }
    M2C_FIELD(arg1, f32 *, 0) = (f32) ((f32) M2C_FIELD(arg2, s16 *, 0x56) * lbl_803872F8);
    if (M2C_FIELD(arg2, s32 *, 0x10) & 0x40) {
        temp_r3_3 = M2C_FIELD(arg2, s16 *, 0x5A);
        M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) | 0x3000);
        if (temp_r3_3 > 0xA) {
            M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) | 0x20);
        } else if (temp_r3_3 < -0xA) {
            M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) | 0x40);
        }
    }
    if ((s16) M2C_FIELD(arg2, s16 *, 0x6E) > 0x64) {
        M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) & 0xFFFFBFFF);
        M2C_FIELD(arg1, f32 *, 0x10) = (f32) lbl_803871EC;
    }
    var_r3 = 0xDC;
    if ((s32) temp_r0 != 0) {
        var_r3 = 0xD2;
    }
    if (M2C_FIELD(arg0, f32 *, 0x2C8) < lbl_80387248) {
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        if (M2C_FIELD(arg0, f32 *, 0x2DC) == lbl_803871EC) {
            var_r4 = M2C_FIELD(arg2, s16 *, 0x5A);
            if (var_r4 < 0) {
                var_r4 = -var_r4;
            }
            if (var_r4 > var_r3) {
                M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) | 0x3000);
                M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) & ~0x40C);
                M2C_FIELD(arg1, f32 *, 0) = (f32) lbl_803871EC;
                M2C_FIELD(arg1, f32 *, 4) = (f32) ((f32) M2C_FIELD(arg2, s16 *, 0x5A) * lbl_803872F8);
                M2C_FIELD(arg1, f32 *, 0xC) = (f32) lbl_803871EC;
                M2C_FIELD(arg1, f32 *, 8) = (f32) lbl_803871EC;
                return;
            }
            goto block_39;
        }
    }
block_39:
    M2C_FIELD(arg1, f32 *, 4) = (f32) lbl_803871EC;
    M2C_FIELD(arg1, f32 *, 8) = (f32) ((f32) M2C_FIELD(arg2, s16 *, 0x5C) * lbl_803872F8);
    if ((s32) temp_r0 != 0) {
        M2C_FIELD(arg0, f32 *, 0x2DC) = (f32) lbl_80387224;
    }
}
