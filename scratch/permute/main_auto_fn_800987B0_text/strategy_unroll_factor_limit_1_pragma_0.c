#pragma ppc_unroll_factor_limit 1
#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern const f32 lbl_803887A8;
extern f32 lbl_803887AC;

u32 fn_8001EEC0();
void fn_800EB088();
void fn_80020FD4();
void fn_8009145C();

u32 fn_800987B0(u32 arg0, u32 arg1, u32 arg2) {
    u32 temp_r3;
    s32 v17C;
    s32 vDE;
    s32 v17A;

    if ((u8) M2C_FIELD(arg1, u8 *, 0x2A) != 0) {
        return 0U;
    }
    v17C = M2C_FIELD(arg0, s16 *, 0x17C);
    if (v17C <= 0) {
        vDE = M2C_FIELD(arg0, s16 *, 0xDE);
        if (0 < vDE) {
            M2C_FIELD(arg0, s16 *, 0x174) = 4;
            temp_r3 = fn_8001EEC0(arg1);
            M2C_FIELD(arg0, u16 *, 0xE2) = (u16) (M2C_FIELD(arg0, u16 *, 0xE2) + temp_r3);
            M2C_FIELD(arg0, s16 *, 0xDE) = (s16) (M2C_FIELD(arg0, s16 *, 0xDE) - temp_r3);
            fn_800EB088(arg2 + 8, (u32) M2C_FIELD(arg1, u8 *, 0x2A), 5U, 0U);
            vDE = M2C_FIELD(arg0, s16 *, 0xDE);
            if (vDE <= 0) {
                fn_80020FD4(arg0, 6U, arg1, arg2);
                M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0xFFFFFFFD);
                v17A = M2C_FIELD(arg0, s16 *, 0x17A);
                if (v17A == 0) {
                    M2C_FIELD(arg0, s16 *, 0x17A) = 7;
                } else {
                    M2C_FIELD(arg0, s16 *, 0x17A) = 8;
                }
                M2C_FIELD(arg0, s32 *, 0x16C) = 0x3C00;
                return 1U;
            }
            fn_8009145C(0x36U, (u32) (arg0 + 0x100), 0U, 0U, lbl_803887A8, lbl_803887AC);
        }
    }
    return 0U;
}
