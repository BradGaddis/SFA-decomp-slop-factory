#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" M2C_UNK memset(M2C_UNK, M2C_UNK, M2C_UNK, f32);         /* extern */
extern "C" const f32 lbl_803871EC;
extern "C" f32 lbl_80387224;
extern "C" f32 lbl_80387248;
extern "C" f32 lbl_80387260;
extern "C" const f32 lbl_803872F8;

extern "C" u32 fn_800304AC(u32 arg0, u32 arg1, u32 arg2) {
    s16 temp_r3_2;
    s16 temp_r3_3;
    s16 temp_r3_4;
    s16 temp_r3_5;
    s16 temp_r4;
    u32 temp_r3;
    u8 temp_r0;
    s16 phi_r4;
    s32 phi_r3;
    u32 phi_r3_2;

    temp_r0 = (((u32) M2C_ERROR(/* unknown instruction: mfcr $r0 */) >> 0x1DU) & 1) ^ 1;
    memset(arg1, 0, 0x20, (f32)(lbl_803871EC) );
    if (M2C_FIELD(arg2, s32 *, 0x10) & 8) {
        M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) | 0x80);
    }
    if (M2C_FIELD(arg2, s32 *, 0x10) & 4) {
        M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) | 0x100);
    }
    if (M2C_FIELD(arg2, s32 *, 0x10) & 0x800) {
        M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) | 0x400);
    }
    if (M2C_FIELD(arg2, s32 *, 8) & 0x220) {
        M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) | 4);
    }
    if (M2C_FIELD(arg2, s32 *, 0x10) & 0x220) {
        M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) | 8);
    }
    if (M2C_FIELD(arg2, s32 *, 0x10) & 0x100) {
        M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) | 1);
    }
    if (M2C_FIELD(arg2, s32 *, 8) & 0x100) {
        M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) | 0x200);
    }
    M2C_FIELD(arg1, f32 *, 8) = (f32) ((f32) M2C_FIELD(arg2, s16 *, 0x70) * lbl_803872F8);
    if (M2C_FIELD(arg2, s32 *, 8) & 0x400) {
        M2C_FIELD(arg1, f32 *, 8) = (f32) lbl_80387260;
    }
    if (M2C_FIELD(arg2, s32 *, 0x10) & 0x10) {
        M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) | 0x10);
    }
    M2C_FIELD(arg1, f32 *, 0xC) = (f32) ((f32) M2C_FIELD(arg2, s16 *, 0x5A) * lbl_803872F8);
    M2C_FIELD(arg1, f32 *, 0x10) = (f32) ((f32) M2C_FIELD(arg2, s16 *, 0x5C) * lbl_803872F8);
    if ((s8) M2C_FIELD(arg0, u8 *, 0x308) != 0) {
        M2C_FIELD(arg1, f32 *, 0x10) = (f32) -M2C_FIELD(arg1, f32 *, 0x10);
    }
    if (M2C_FIELD(arg2, s32 *, 0x10) & 0x40) {
        temp_r3_3 = M2C_FIELD(arg2, s16 *, 0x5A);
        M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) | 0x3000);
        phi_r3_2 = (u32) temp_r3_3;
        if (temp_r3_3 > 0xA) {
            M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) | 0x20);
            return (u32) temp_r3_3;
        }
        if (temp_r3_3 < -0xA) {
            M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) | 0x40);
            return (u32) temp_r3_3;
        }
        /* Duplicate return node #37. Try simplifying control flow for better match */
        return phi_r3_2;
    }
    if ((s16) M2C_FIELD(arg2, s16 *, 0x6E) > 0x64) {
        M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) | 0x3000);
        phi_r3 = 0xDC;
        if ((s32) temp_r0 != 0) {
            phi_r3 = 0xD2;
        }
        if (M2C_FIELD(arg0, f32 *, 0x2C8) < lbl_80387248) {
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (M2C_FIELD(arg0, f32 *, 0x2DC) == lbl_803871EC) {
                temp_r4 = M2C_FIELD(arg2, s16 *, 0x5A);
                phi_r4 = temp_r4;
                if (temp_r4 < 0) {
                    phi_r4 = -temp_r4;
                }
                if (phi_r4 > phi_r3) {
                    temp_r3_2 = M2C_FIELD(arg2, s16 *, 0x5A);
                    M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) | 0x3000);
                    M2C_FIELD(arg1, s32 *, 0x18) = (s32) (M2C_FIELD(arg1, s32 *, 0x18) & ~0x40C);
                    M2C_FIELD(arg1, f32 *, 0) = (f32) lbl_803871EC;
                    M2C_FIELD(arg1, f32 *, 4) = (f32) ((f32) temp_r3_2 * lbl_803872F8);
                    M2C_FIELD(arg1, f32 *, 0xC) = (f32) lbl_803871EC;
                    M2C_FIELD(arg1, f32 *, 8) = (f32) lbl_803871EC;
                    return temp_r3_2 ^ 0x80000000;
                }
                goto block_34;
            }
        }
block_34:
        temp_r3_4 = M2C_FIELD(arg2, s16 *, 0x5C);
        temp_r3 = temp_r3_4 ^ 0x80000000;
        M2C_FIELD(arg1, f32 *, 4) = (f32) lbl_803871EC;
        M2C_FIELD(arg1, f32 *, 8) = (f32) ((f32) temp_r3_4 * lbl_803872F8);
        phi_r3_2 = temp_r3;
        if ((s32) temp_r0 != 0) {
            M2C_FIELD(arg0, f32 *, 0x2DC) = (f32) lbl_80387224;
            return temp_r3;
        }
        /* Duplicate return node #37. Try simplifying control flow for better match */
        return phi_r3_2;
    }
    temp_r3_5 = M2C_FIELD(arg2, s16 *, 0x5A);
    M2C_FIELD(arg1, f32 *, 0) = (f32) ((f32) temp_r3_5 * lbl_803872F8);
    phi_r3_2 = (u32) temp_r3_5;
    return phi_r3_2;
}
