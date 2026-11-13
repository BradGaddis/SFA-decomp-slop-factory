#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8020A208;
extern const f32 lbl_803871EC;
extern const f32 lbl_80387200;
extern f32 lbl_80387240;

u32 fn_8002B6B4(u32 arg0, u32 arg1) {
    M2C_UNK sp30;
    u32 sp2C;
    u32 *sp28;
    u32 sp24;
    u32 *sp20;
    u32 sp1C;
    u32 *sp18;
    u32 sp14;
    u32 *sp10;
    u32 spC;
    u32 *sp8;
    s32 temp_r3_3;
    u32 *temp_r3_4;
    u32 *temp_r3_6;
    u32 *temp_r3_8;
    u32 *temp_r5;
    u32 temp_r3;
    u32 temp_r3_5;
    u32 temp_r3_7;
    u8 temp_r3_2;
    u8 phi_r4;
    u8 phi_r4_2;
    u32 phi_r0;
    u32 phi_r3;

    /* add `extern f32 fn_8002B934(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_8002B934(arg0);
    phi_r3 = temp_r3;
    if (temp_r3 != 0) {
        M2C_FIELD(arg0, u32 *, 0x90) = fn_80031934(M2C_FIELD(arg0, u32 *, 0x90), (u32) -M2C_FIELD(temp_r3, s32 *, 0x2F4), 0x2F8U, 1U);
        if ((s8) M2C_FIELD(temp_r3, u8 *, 0x313) != 0) {
            fn_800CF3D0(arg0, (u32) (s8) M2C_FIELD(temp_r3, u8 *, 0x30A), arg0 + 0x40, (u32) &lbl_8020A208, 1U, lbl_80387200);
        }
        if (((s8) M2C_FIELD(temp_r3, u8 *, 0x312) != 0) && (temp_r3_2 = M2C_FIELD(temp_r3, u8 *, 0xE6), ((temp_r3_2 < 4U) != 0))) {
            if ((s32) M2C_FIELD(arg0, s32 *, 0x13C) == -1) {
                M2C_FIELD(arg0, s32 *, 0x13C) = fn_80091A44((u32) temp_r3_2, 5U, 0U, 0U, 0U, lbl_80387200, lbl_803871EC, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
            }
        } else {
            temp_r3_3 = M2C_FIELD(arg0, s32 *, 0x13C);
            if (temp_r3_3 != -1) {
                fn_80091020((u32) temp_r3_3, lbl_803871EC);
                M2C_FIELD(arg0, s32 *, 0x13C) = -1;
            }
        }
        if ((s8) M2C_FIELD(temp_r3, u8 *, 0x311) != 0) {
            temp_r3_4 = M2C_FIELD(arg0, u32 **, 0x134);
            phi_r4 = 0U;
            phi_r3 = (u32) temp_r3_4;
            if (temp_r3_4 != NULL) {
                temp_r3_5 = *temp_r3_4;
                phi_r3 = temp_r3_5;
                if (temp_r3_5 == (u32) M2C_FIELD(arg0, u32 *, 0x138)) {
                    phi_r4 = 1U;
                }
            }
            if (phi_r4 == 0) {
                fn_800D335C((u32) &sp30, arg0 + 0x134, arg0, 0x48U, 0U, 0U, 0U, 1U, lbl_80387240);
                sp28 = M2C_FIELD(arg0, u32 **, 0x134);
                sp2C = M2C_FIELD(arg0, u32 *, 0x138);
                fn_800D2DF8(&sp28, temp_r3 + 0x40);
                sp20 = M2C_FIELD(arg0, u32 **, 0x134);
                sp24 = M2C_FIELD(arg0, u32 *, 0x138);
                fn_800D2D78(&sp20, temp_r3 + 0x1DC);
                sp18 = M2C_FIELD(arg0, u32 **, 0x134);
                sp1C = M2C_FIELD(arg0, u32 *, 0x138);
                return fn_800D1D54((u32) &sp18, 4U);
            }
            /* Duplicate return node #23. Try simplifying control flow for better match */
            return phi_r3;
        }
        temp_r3_6 = M2C_FIELD(arg0, u32 **, 0x134);
        phi_r4_2 = 0U;
        phi_r3 = (u32) temp_r3_6;
        if (temp_r3_6 != NULL) {
            temp_r3_7 = *temp_r3_6;
            phi_r3 = temp_r3_7;
            if (temp_r3_7 == (u32) M2C_FIELD(arg0, u32 *, 0x138)) {
                phi_r4_2 = 1U;
            }
        }
        if (phi_r4_2 != 0) {
            sp10 = M2C_FIELD(arg0, u32 **, 0x134);
            sp14 = M2C_FIELD(arg0, u32 *, 0x138);
            fn_800D23DC(&sp10);
            temp_r5 = M2C_FIELD(arg0, u32 **, 0x134);
            sp8 = temp_r5;
            spC = M2C_FIELD(arg0, u32 *, 0x138);
            fn_800D32DC(&sp8, 0, (s32) temp_r5, M2C_ERROR(/* Read from unset register $r6 */));
            M2C_FIELD(arg0, u32 **, 0x134) = NULL;
            temp_r3_8 = M2C_FIELD(arg0, u32 **, 0x134);
            phi_r3 = (u32) temp_r3_8;
            if (temp_r3_8 != NULL) {
                phi_r0 = *temp_r3_8;
            } else {
                phi_r0 = -1U;
            }
            M2C_FIELD(arg0, u32 *, 0x138) = phi_r0;
        }
        /* Duplicate return node #23. Try simplifying control flow for better match */
        return phi_r3;
    }
    return phi_r3;
}
