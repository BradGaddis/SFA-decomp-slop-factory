#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8001DC88(M2C_UNK);
extern "C" M2C_UNK fn_8010E1E4(M2C_UNK, M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
extern "C" s16 lbl_803851A0;
extern "C" f32 lbl_803851A4;
extern "C" f32 lbl_803851A8;
extern "C" f32 lbl_803851AC;
extern "C" f32 lbl_803851B0;
extern "C" M2C_UNK lbl_80385CC0;
extern "C" const f32 lbl_80386F80;

extern "C" u32 fn_80020FD4(u32 arg0) {
    f32 temp_f0;
    f32 temp_f1;
    s16 temp_r4;
    s32 temp_r0;
    u16 temp_r3_3;
    u32 temp_r3;
    u8 temp_r3_2;
    u8 temp_r5;
    f32 phi_f1;
    f32 phi_f1_2;
    s32 phi_r3;
    u32 phi_r3_2;
    s32 phi_r0;
    u32 b0;

    temp_r5 = M2C_FIELD(M2C_ERROR(/* Read from unset register $r5 */), u8 *, 0x2A);
    temp_r3 = M2C_FIELD(&lbl_802A2D20, u32 *, 0xC0) + 1;
    M2C_FIELD(&lbl_802A2D20, s32 *, 0xC4) = (s32) M2C_FIELD(M2C_ERROR(/* Read from unset register $r5 */), u16 *, 0x28);
    M2C_FIELD(&lbl_802A2D20, u32 *, 0xC0) = temp_r3;
    M2C_FIELD(&lbl_802A2D20, s32 *, 0xC8) = (s32) M2C_FIELD(arg0, s16 *, 0xF4);
    phi_r3_2 = temp_r3;
    if ((u16) M2C_FIELD(arg0, u16 *, 0xE4) != 0) {
        if (temp_r5 < 8U) {
            temp_r3_2 = *((u8 *)&lbl_80385CC0 + temp_r5);
            phi_r3_2 = (u32) temp_r3_2;
            if ((s8) temp_r3_2 < 0x64) {
                *((u8 *)&lbl_80385CC0 + temp_r5) = temp_r3_2 + 1;
            }
        }
        if (temp_r5 == 0) {
            fn_8010E1E4(arg0 + 0x70, (u32) M2C_FIELD(arg0, u16 *, 0xE4), 2U);
            if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) == 1) {
                return fn_8001DC88((s32) M2C_FIELD(arg0, u16 *, 0xE4));
            }
            temp_r3_3 = M2C_FIELD(arg0, u16 *, 0xE4);
            phi_r3 = (s32) temp_r3_3;
            if (M2C_FIELD(&lbl_802A2D20, f32 *, 0x10) > lbl_80386F80) {
                temp_r4 = M2C_FIELD(&lbl_802A2D20, s16 *, 0x14) + 1;
                M2C_FIELD(&lbl_802A2D20, s16 *, 0x14) = temp_r4;
                if (temp_r4 > 0x3E7) {
                    M2C_FIELD(&lbl_802A2D20, s16 *, 0x14) = 0x3E7;
                }
                temp_f1 = (lbl_803851A8 * (f32) ((s16) M2C_FIELD(&lbl_802A2D20, s16 *, 0x14) / (s16) lbl_803851A0)) + lbl_803851A4;
                phi_f1 = temp_f1;
                phi_f1_2 = temp_f1;
                if (temp_f1 < lbl_803851A4) {
                    phi_f1 = lbl_803851A4;
                    phi_f1_2 = lbl_803851A4;
                }
                if (phi_f1 > lbl_803851AC) {
                    phi_f1_2 = lbl_803851AC;
                }
                temp_f0 = M2C_FIELD(&lbl_802A2D20, f32 *, 0x10) + phi_f1_2;
                M2C_FIELD(&lbl_802A2D20, f32 *, 0x10) = temp_f0;
                if (temp_f0 > lbl_803851B0) {
                    M2C_FIELD(&lbl_802A2D20, f32 *, 0x10) = (f32) lbl_803851B0;
                }
                if ((M2C_FIELD(&lbl_802A2D20, s16 *, 0x14) % 10) == 0) {
                    temp_r0 = (M2C_FIELD(&lbl_802A2D20, s16 *, 0x14) / 10) * 5;
                    phi_r0 = temp_r0;
                    if (temp_r0 > 0x1E) {
                        phi_r0 = 0x1E;
                    }
                    phi_r3 = temp_r3_3 + phi_r0;
                }
            } else {
                M2C_FIELD(&lbl_802A2D20, s16 *, 0x14) = 1;
                M2C_FIELD(&lbl_802A2D20, f32 *, 0x10) = (f32) lbl_803851A4;
            }
            if ((s16) M2C_FIELD(&lbl_802A2D20, s16 *, 0x16) < (s16) M2C_FIELD(&lbl_802A2D20, s16 *, 0x14)) {
                M2C_FIELD(&lbl_802A2D20, s16 *, 0x16) = (s16) M2C_FIELD(&lbl_802A2D20, s16 *, 0x14);
            }
            fn_8001DC88(phi_r3);
            phi_r3_2 = fn_8010E1E4(arg0 + 0x80, 0U, 3U);
            /* Duplicate return node #24. Try simplifying control flow for better match */
            return phi_r3_2;
        }
        /* Duplicate return node #24. Try simplifying control flow for better match */
        return phi_r3_2;
    }
    return phi_r3_2;
}
