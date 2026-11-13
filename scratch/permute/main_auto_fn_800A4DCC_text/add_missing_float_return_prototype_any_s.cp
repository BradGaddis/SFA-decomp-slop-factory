#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80076554(M2C_UNK, f32, f32);

extern "C" f32 lbl_80385B00;
extern "C" f32 lbl_80385B08;
extern "C" const f32 lbl_80388C38;
extern "C" f32 lbl_80388C44;

    extern M2C_UNK jumptable_80248C40;
extern "C" u32 fn_800A4DCC(u32 arg0) {
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    u32 temp_r0;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r3_5;
    u32 temp_r3_6;
    u32 temp_r3_7;
    u32 temp_ret;
    u32 phi_r3;
    u32 phi_r3_2;
    u32 phi_r3_3;
    u32 phi_r3_4;
    u32 phi_r3_5;

    /* add `extern f32 fn_80076554(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_80076554(0U, M2C_FIELD(arg0, f32 *, 0x80), M2C_FIELD(arg0, f32 *, 0x88));
    M2C_FIELD(arg0, f32 *, 0x84) = (*( f32 *)(void *)&(temp_ret));
    temp_r0 = M2C_FIELD(arg0, u32 *, 0xC8);
    phi_r3_5 = temp_ret;
    if ((temp_r0 <= 7U) != 0) {
        phi_r3_5 = (u32) &jumptable_80248C40;
        switch (temp_r0) {
        case 0:
            M2C_FIELD(arg0, s32 *, 0xD8) = (s32) (((f32) M2C_FIELD(arg0, s32 *, 0xE0) * lbl_80385B00) + (f32) M2C_FIELD(arg0, s32 *, 0xD8));
            phi_r3 = 0x43300000U;
            if ((s32) M2C_FIELD(arg0, s32 *, 0xD8) > 0x1555) {
                temp_r3_4 = M2C_FIELD(arg0, u32 *, 0xC8);
                M2C_FIELD(arg0, u32 *, 0xC8) = (u32) (temp_r3_4 + 1);
                M2C_FIELD(arg0, f32 *, 0xCC) = (f32) lbl_80388C38;
                *((s32 *) &phi_r3) = temp_r3_4;
            }
            M2C_FIELD(arg0, s32 *, 0x98) = (s32) M2C_FIELD(arg0, s32 *, 0xD8);
            return phi_r3;
        case 1:
            temp_f1 = M2C_FIELD(arg0, f32 *, 0xCC) + lbl_80385B08;
            M2C_FIELD(arg0, f32 *, 0xCC) = temp_f1;
            if (temp_f1 > lbl_80388C44) {
                temp_r3 = M2C_FIELD(arg0, u32 *, 0xC8);
                M2C_FIELD(arg0, u32 *, 0xC8) = (u32) (temp_r3 + 1);
                return temp_r3;
            }
            /* Duplicate return node #22. Try simplifying control flow for better match */
            return phi_r3_5;
        case 2:
            M2C_FIELD(arg0, s32 *, 0xD4) = (s32) (((f32) M2C_FIELD(arg0, s32 *, 0xE0) * lbl_80385B00) + (f32) M2C_FIELD(arg0, s32 *, 0xD4));
            phi_r3_2 = 0x43300000U;
            if ((s32) M2C_FIELD(arg0, s32 *, 0xD4) > 0x1555) {
                temp_r3_5 = M2C_FIELD(arg0, u32 *, 0xC8);
                M2C_FIELD(arg0, u32 *, 0xC8) = (u32) (temp_r3_5 + 1);
                M2C_FIELD(arg0, f32 *, 0xCC) = (f32) lbl_80388C38;
                phi_r3_2 = temp_r3_5;
            }
            M2C_FIELD(arg0, s32 *, 0x90) = (s32) M2C_FIELD(arg0, s32 *, 0xD4);
            return phi_r3_2;
        case 3:
            temp_f1_2 = M2C_FIELD(arg0, f32 *, 0xCC) + lbl_80385B08;
            M2C_FIELD(arg0, f32 *, 0xCC) = temp_f1_2;
            if (temp_f1_2 > lbl_80388C44) {
                temp_r3_2 = M2C_FIELD(arg0, u32 *, 0xC8);
                M2C_FIELD(arg0, u32 *, 0xC8) = (u32) (temp_r3_2 + 1);
                return temp_r3_2;
            }
            /* Duplicate return node #22. Try simplifying control flow for better match */
            return phi_r3_5;
        case 4:
            M2C_FIELD(arg0, s32 *, 0xD8) = (s32) -(((f32) M2C_FIELD(arg0, s32 *, 0xE0) * lbl_80385B00) - (f32) M2C_FIELD(arg0, s32 *, 0xD8));
            phi_r3_3 = 0x43300000U;
            if ((s32) M2C_FIELD(arg0, s32 *, 0xD8) < -0x1555) {
                temp_r3_6 = M2C_FIELD(arg0, u32 *, 0xC8);
                M2C_FIELD(arg0, u32 *, 0xC8) = (u32) (temp_r3_6 + 1);
                M2C_FIELD(arg0, f32 *, 0xCC) = (f32) lbl_80388C38;
                phi_r3_3 = temp_r3_6;
            }
            M2C_FIELD(arg0, s32 *, 0x98) = (s32) M2C_FIELD(arg0, s32 *, 0xD8);
            return phi_r3_3;
        case 5:
            temp_f1_3 = M2C_FIELD(arg0, f32 *, 0xCC) + lbl_80385B08;
            M2C_FIELD(arg0, f32 *, 0xCC) = temp_f1_3;
            if (temp_f1_3 > lbl_80388C44) {
                temp_r3_3 = M2C_FIELD(arg0, u32 *, 0xC8);
                M2C_FIELD(arg0, u32 *, 0xC8) = (u32) (temp_r3_3 + 1);
                return temp_r3_3;
            }
            /* Duplicate return node #22. Try simplifying control flow for better match */
            return phi_r3_5;
        case 6:
            M2C_FIELD(arg0, s32 *, 0xD4) = (s32) -(((f32) M2C_FIELD(arg0, s32 *, 0xE0) * lbl_80385B00) - (f32) M2C_FIELD(arg0, s32 *, 0xD4));
            phi_r3_4 = 0x43300000U;
            if ((s32) M2C_FIELD(arg0, s32 *, 0xD4) < -0x1555) {
                temp_r3_7 = M2C_FIELD(arg0, u32 *, 0xC8);
                M2C_FIELD(arg0, u32 *, 0xC8) = (u32) (temp_r3_7 + 1);
                M2C_FIELD(arg0, f32 *, 0xCC) = (f32) lbl_80388C38;
                phi_r3_4 = temp_r3_7;
            }
            M2C_FIELD(arg0, s32 *, 0x90) = (s32) M2C_FIELD(arg0, s32 *, 0xD4);
            return phi_r3_4;
        case 7:
            temp_f1_4 = M2C_FIELD(arg0, f32 *, 0xCC) + lbl_80385B08;
            M2C_FIELD(arg0, f32 *, 0xCC) = temp_f1_4;
            if (temp_f1_4 > lbl_80388C44) {
                M2C_FIELD(arg0, u32 *, 0xC8) = 0U;
            }
            /* Duplicate return node #22. Try simplifying control flow for better match */
            return phi_r3_5;
        }
    } else {
        return phi_r3_5;
    }
}
