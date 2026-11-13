#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8010E49C(M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
extern "C" u32 lbl_803863F8;
extern "C" s32 lbl_803863FC;

extern "C" u32 fn_80110540(u32 * __restrict arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, s16 * arg6, u32 arg7, f32 farg0) {
    
    s32 temp_r3_2;
    u8 *temp_r3;
    u8 *temp_r31;
    u8 *temp_r3_3;
    u32 offset;
    u32 var_r30;

    var_r30 = 0;
    if ((u32) lbl_803863F8 == 0) {
        return 0U;
    }
    if ((u8) arg2 >= 8U) {
        return 0U;
    }
    temp_r3 = (u8 *)&lbl_802A2D20 + ((arg2 * 0x10) & 0xFF0);
    M2C_FIELD(temp_r3, u32 *, 0x2C) = (unsigned int)(arg0);
    temp_r31 = temp_r3 + 0x24;
    if (arg0 != 0) {
        M2C_FIELD(temp_r31, s32 *, 0xC) = (s32) *arg0;
    }
    if (fn_8010E49C((s32) arg3) == 0) {
        M2C_FIELD(temp_r31, s8 *, 0) = 2;
        if ((u8) arg2 < 8U) {
            if (M2C_FIELD(temp_r31, u8 *, 3) != 0) {
                *arg6 = (s16) M2C_FIELD(temp_r31, s16 *, 4);
            } else {
                M2C_FIELD(temp_r31, s16 *, 4) = (s16) *arg6;
                M2C_FIELD(temp_r31, s16 *, 6) = (s16) *arg6;
            }
        }
    } else {
        temp_r3_2 = lbl_803863FC + 1;
        lbl_803863FC = temp_r3_2;
        if (temp_r3_2 > 4) {
            var_r30 = 0;
            lbl_803863FC = 4;
        } else {
            temp_r3_2 -= 1;
            M2C_FIELD(temp_r31, s8 *, 0) = 1;
            offset = (temp_r3_2 << 6) + 0x40;
            temp_r3_3 = (u8 *)lbl_803863F8 + offset;
            M2C_FIELD(temp_r3_3, u32 *, 0) = (unsigned int)(arg0);
            M2C_FIELD(temp_r3_3, s8 *, 8) = (s8) arg2;
            M2C_FIELD(temp_r3_3, f32 *, 0x10) = farg0;
            M2C_FIELD(temp_r3_3, u32 *, 0x14) = arg3;
            M2C_FIELD(temp_r3_3, u32 *, 4) = arg7;
            if (arg4 != 0) {
                M2C_FIELD(temp_r3_3, f32 *, 0x18) = (f32) M2C_FIELD(arg4, f32 *, 0);
                M2C_FIELD(temp_r3_3, f32 *, 0x1C) = (f32) M2C_FIELD(arg4, f32 *, 4);
                M2C_FIELD(temp_r3_3, f32 *, 0x20) = (f32) M2C_FIELD(arg4, f32 *, 8);
            }
            if (arg5) {
                M2C_FIELD(temp_r3_3, s32 *, 0x30) = (s32) M2C_FIELD(arg5, s32 *, 0);
                M2C_FIELD(temp_r3_3, s32 *, 0x34) = (s32) M2C_FIELD(arg5, s32 *, 4);
                M2C_FIELD(temp_r3_3, s32 *, 0x38) = (s32) M2C_FIELD(arg5, s32 *, 8);
            }
            if ((u8) arg2 < 8U) {
                if (M2C_FIELD(temp_r31, u8 *, 3) != 0) {
                    *arg6 = (s16) M2C_FIELD(temp_r31, s16 *, 4);
                } else {
                    M2C_FIELD(temp_r31, s16 *, 4) = (s16) *arg6;
                    M2C_FIELD(temp_r31, s16 *, 6) = (s16) *arg6;
                }
            }
            var_r30 = lbl_803863F8;
        }
    }
    M2C_FIELD(temp_r31, u8 *, 3) = (u8) (M2C_FIELD(temp_r31, u8 *, 3) + 1);
    return var_r30;
}
