#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

M2C_UNK memset(u32, M2C_UNK, M2C_UNK, f32);         /* extern */
extern "C" const f32 lbl_803871EC;
extern "C" const f32 lbl_80387224;
extern "C" const f32 lbl_80387248;
extern "C" f32 lbl_803872F8;
extern "C" const f32 lbl_803872FC;

extern "C" u32 fn_80030144(u32 arg0, u32 arg1, u32 arg2) {
    s16 temp_r3;
    s16 temp_r3_2;
    s16 temp_r5;
    s16 var_r4;
    s32 var_r3_2;
    u32 var_r3;
    u8 temp_r0;

    temp_r0 = (((u32) M2C_ERROR(/* unknown instruction: mfcr $r0 */) >> 0x1DU) & 1) ^ 1;
    memset(arg1, 0, 0x20, lbl_803871EC);
    if (M2C_FIELD(arg2, s32 *, 0x10) & 8) {
        M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) | 0x80);
    }
    if (M2C_FIELD(arg2, s32 *, 0x10) & 4) {
        M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) | 0x100);
    }
    if (M2C_FIELD(arg2, s32 *, 8) & 0x600) {
        M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) | 4);
    }
    if (M2C_FIELD(arg2, s32 *, 0x10) & 0x600) {
        M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) | 8);
    }
    if (M2C_FIELD(arg2, s32 *, 0x10) & 0x800) {
        M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) | 0x400);
    }
    if (M2C_FIELD(arg2, s32 *, 0x10) & 0x10) {
        M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) | 0x10);
    }
    if (M2C_FIELD(arg2, s32 *, 8) & 0x100) {
        M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) | 0x200);
    }
    if (M2C_FIELD(arg2, s32 *, 0x10) & 0x100) {
        M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) | 1);
    }
    temp_r5 = M2C_FIELD(arg2, s16 *, 0x5A);
    M2C_FIELD(arg1, f32 *, 0xC) = (f32) (((f32) lbl_803872F8 * temp_r5) + M2C_FIELD(arg1, f32 *, 0xC));
    if (M2C_FIELD(arg2, s32 *, 0x10) & 0x40) {
        M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) | 0x3000);
        if (temp_r5 > 0xA) {
            M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) | 0x20);
            return 0x43300000U;
        }
        if (temp_r5 < -0xA) {
            M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) | 0x40);
            return 0x43300000U;
        }
        /* Duplicate return node #38. Try simplifying control flow for better match */
        return 0x43300000U;
    }
    if ((s16) M2C_FIELD(arg2, s16 *, 0x6E) > 0x64) {
        var_r3_2 = 0xDC;
        if ((s32) temp_r0 != 0) {
            var_r3_2 = 0xD2;
        }
        if ((M2C_FIELD(arg0, f32 *, 0x2C8) < lbl_80387248) && (M2C_ERROR(/* unknown instruction: cror eq, lt, eq */), ((M2C_FIELD(arg0, f32 *, 0x2DC) == lbl_803871EC) != 0))) {
            var_r4 = M2C_FIELD(arg2, s16 *, 0x5A);
            if (var_r4 < 0) {
                var_r4 = -var_r4;
            }
            if (var_r4 > var_r3_2) {
                temp_r3 = M2C_FIELD(arg2, s16 *, 0x5A);
                var_r3 = temp_r3 ^ 0x80000000;
                M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) | 0x3000);
                M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) & ~0x40C);
                M2C_FIELD(arg1, f32 *, 0) = (f32) lbl_803871EC;
                M2C_FIELD(arg1, f32 *, 4) = (f32) ((f32) temp_r3 * lbl_803872F8);
                M2C_FIELD(arg1, f32 *, 0xC) = (f32) lbl_803871EC;
                M2C_FIELD(arg1, f32 *, 8) = (f32) lbl_803871EC;
            } else {
                goto block_30;
            }
        } else {
block_30:
            temp_r3_2 = M2C_FIELD(arg2, s16 *, 0x5C);
            var_r3 = temp_r3_2 ^ 0x80000000;
            M2C_FIELD(arg1, f32 *, 4) = (f32) lbl_803871EC;
            M2C_FIELD(arg1, f32 *, 8) = (f32) ((f32) lbl_803872F8 * temp_r3_2);
            if ((s32) temp_r0 != 0) {
                M2C_FIELD(arg0, f32 *, 0x2DC) = (f32) lbl_80387224;
            }
        }
        M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) | 0x3000);
        return var_r3;
    }
    M2C_FIELD(arg1, f32 *, 0) = (f32) ((f32) lbl_803872F8 * temp_r5);
    if ((s16) M2C_FIELD(arg2, s16 *, 0x70) > 0x64) {
        M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) | 0x4000);
        if ((s8) M2C_FIELD(arg0, u8 *, 0x308) != 0) {
            M2C_FIELD(arg1, f32 *, 0x10) = (f32) -(((f32) M2C_FIELD(arg2, s16 *, 0x5C) * lbl_803872F8) - M2C_FIELD(arg1, f32 *, 0x10));
            return 0x43300000U;
        }
        M2C_FIELD(arg1, f32 *, 0x10) = (f32) (((f32) M2C_FIELD(arg2, s16 *, 0x5C) * lbl_803872F8) + M2C_FIELD(arg1, f32 *, 0x10));
        return 0x43300000U;
    }
    M2C_FIELD(arg1, f32 *, 8) = (f32) ((f32) M2C_FIELD(arg2, s16 *, 0x5C) * lbl_803872F8);
    M2C_FIELD(arg1, f32 *, 0x10) = (f32) lbl_803872FC;
    return 0x43300000U;
}
