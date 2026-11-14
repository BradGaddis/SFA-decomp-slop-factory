#include "types.h"

extern void *lbl_803861DC;
extern void *lbl_803861E0;
extern M2C_UNK ********lbl_803861E4;
extern const f32 lbl_803894F0;
extern f32 lbl_803894F4;

u32 fn_800E1260(u32 arg0, u32 arg1) {
    M2C_UNK ********var_r5;
    s32 temp_r0;
    s32 temp_r3_2;
    s32 __attribute__((aligned(16))) temp_r5;
    s32 var_ctr;
    s32 var_r7;
    u32 var_ctr_2;
    u32 var_r4;
    u8 temp_r3;
    u8 var_r0;

    var_r0 = 0;
    temp_r3 = M2C_FIELD(lbl_803861E0, u8 *, 0x70);
    if ((temp_r3 != 0) && (M2C_FIELD(lbl_803861E0, f32 *, 0x6C) != lbl_803894F0)) {
        var_r0 = 1;
    }
    if (var_r0 != 0) {
        temp_r5 = temp_r3 + 1;
        var_r7 = (arg1 + *(arg0 + ((u8 *) M2C_FIELD((u32) lbl_803861DC, u8 ***, 0x55) + 8))) % temp_r5;
        if (temp_r5 <= 2) {
            return arg0 + (M2C_FIELD(lbl_803861DC, u8 *, 0x57) + (var_r7 * 4));
        }
        var_r4 = (u32) var_r7 / 11U;
        var_r5 = lbl_803861E4;
        if (var_r7 >= 0xB) {
            temp_r3_2 = (u32) var_r7 / 88;
            temp_r0 = var_r4 * -0xB;
            var_ctr = temp_r3_2;
            if (temp_r3_2 != 0) {
                do {
                    var_r5 = (int ********) (********var_r5);
                    var_ctr -= 1;
                } while (var_ctr != 0);
                var_r4 &= 7;
                if (var_r4 != 0) {
                    goto block_10;
                }
            } else {
block_10:
                var_ctr_2 = var_r4;
                do {
                    var_r5 = (M2C_UNK ********) *var_r5;
                    var_ctr_2 -= 1;
                } while (var_ctr_2 != 0);
            }
            var_r7 += temp_r0;
        }
        return (u32) &M2C_FIELD(&var_r5[var_r7], M2C_UNK *, 0x9E);
    }
    return arg0 + M2C_FIELD(lbl_803861DC, u8 *, 0x57);
}

u32 fn_800E1354(f32 farg0, f32 farg1, f32 farg2, u8 *arg0) {
    f32 temp_f1;
    f32 temp_f4;

    if (lbl_803894F0 == farg1) {
        return M2C_BITWISE(u32, M2C_FIELD(arg0, f32 *, 0));
    }
    if (farg0 <= farg1) {
        temp_f1 = M2C_FIELD(arg0, f32 *, 0);
        return M2C_BITWISE(u32, (((farg0 / farg1) * (M2C_FIELD(arg0, f32 *, 4) - temp_f1)) + temp_f1));
    }
    temp_f4 = M2C_FIELD(arg0, f32 *, 4);
    return M2C_BITWISE(u32, ((((farg0 - farg1) / (lbl_803894F4 - farg1)) * (M2C_FIELD(arg0, f32 *, 8) - temp_f4)) + temp_f4));
}

u32 fn_800E13B0(u32 arg0, u32 arg1) {
    M2C_UNK ********var_r5;
    s32 temp_r0;
    s32 temp_r3;
    s32 temp_r5;
    s32 var_ctr;
    s32 var_r7;
    u32 var_ctr_2;
    u32 var_r4;

    temp_r5 = M2C_FIELD(lbl_803861E0, u8 *, 0x70) + 1;
    var_r7 = (arg1 + *(arg0 + ((u8 *) M2C_FIELD((u32) lbl_803861DC, u8 ***, 0x55) + 8))) % temp_r5;
    if (temp_r5 <= 2) {
        return arg0 + (M2C_FIELD(lbl_803861DC, u8 *, 0x56) + 0x18 + (var_r7 * 2));
    }
    var_r4 = (u32) var_r7 / 11U;
    var_r5 = lbl_803861E4;
    if (var_r7 >= 0xB) {
        temp_r3 = (u32) var_r7 / 88;
        temp_r0 = var_r4 * -0xB;
        var_ctr = temp_r3;
        if (temp_r3 != 0) {
            do {
                var_r5 = (int ********) (********var_r5);
                var_ctr -= 1;
            } while (var_ctr != 0);
            var_r4 &= 7;
            if (var_r4 != 0) {
                goto block_6;
            }
        } else {
block_6:
            var_ctr_2 = var_r4;
            do {
                var_r5 = (M2C_UNK ********) *var_r5;
                var_ctr_2 -= 1;
            } while (var_ctr_2 != 0);
        }
        var_r7 += temp_r0;
    }
    return (u32) (var_r5 + ((var_r7 * 2) + 0x88));
}

u32 fn_800E1470(u32 arg0, u32 arg1) {
    M2C_UNK ********var_r5;
    s32 temp_r0;
    s32 temp_r3;
    s32 temp_r5;
    s32 var_ctr;
    s32 var_r7;
    u32 var_ctr_2;
    u32 var_r4;

    temp_r5 = M2C_FIELD(lbl_803861E0, u8 *, 0x70) + 1;
    var_r7 = (arg1 + *(arg0 + ((u8 *) M2C_FIELD((u32) lbl_803861DC, u8 ***, 0x55) + 8))) % temp_r5;
    if (temp_r5 <= 2) {
        return arg0 + (M2C_FIELD(lbl_803861DC, u8 *, 0x56) + (var_r7 * 0xC));
    }
    var_r4 = (u32) var_r7 / 11U;
    var_r5 = lbl_803861E4;
    if (var_r7 >= 0xB) {
        temp_r3 = (u32) var_r7 / 88;
        temp_r0 = var_r4 * -0xB;
        var_ctr = temp_r3;
        if (temp_r3 != 0) {
            do {
                var_r5 = (int ********) (********var_r5);
                var_ctr -= 1;
            } while (var_ctr != 0);
            var_r4 &= 7;
            if (var_r4 != 0) {
                goto block_6;
            }
        } else {
block_6:
            var_ctr_2 = var_r4;
            do {
                var_r5 = (M2C_UNK ********) *var_r5;
                var_ctr_2 -= 1;
            } while (var_ctr_2 != 0);
        }
        var_r7 += temp_r0;
    }
    return (u32) (var_r5 + ((var_r7 * 0xC) + 4));
}

u32 fn_800E152C(f32 farg0, u8 *arg0, u8 *arg1) {
    M2C_FIELD(arg0, f32 *, 0) = (f32) (M2C_FIELD(arg1, f32 *, 0) / farg0);
    M2C_FIELD(arg0, f32 *, 4) = (f32) (M2C_FIELD(arg1, f32 *, 4) / farg0);
    M2C_FIELD(arg0, f32 *, 8) = (f32) (M2C_FIELD(arg1, f32 *, 8) / farg0);
    return (u32) arg0;
}

void fn_800E1554(u8 *arg0, u8 *arg1, void *arg2) {
    M2C_FIELD(arg0, f32 *, 0) = (f32) (M2C_FIELD(arg1, f32 *, 0) + M2C_FIELD(arg2, f32 *, 0));
    M2C_FIELD(arg0, f32 *, 4) = (f32) (M2C_FIELD(arg1, f32 *, 4) + M2C_FIELD(arg2, f32 *, 4));
    M2C_FIELD(arg0, f32 *, 8) = (f32) (M2C_FIELD(arg1, f32 *, 8) + M2C_FIELD(arg2, f32 *, 8));
}

u32 fn_800E1588(f32 farg0, u8 *arg0, u8 *arg1) {
    M2C_FIELD(arg0, f32 *, 0) = (f32) (M2C_FIELD(arg1, f32 *, 0) * farg0);
    M2C_FIELD(arg0, f32 *, 4) = (f32) (M2C_FIELD(arg1, f32 *, 4) * farg0);
    M2C_FIELD(arg0, f32 *, 8) = (f32) (M2C_FIELD(arg1, f32 *, 8) * farg0);
    return (u32) arg0;
}
