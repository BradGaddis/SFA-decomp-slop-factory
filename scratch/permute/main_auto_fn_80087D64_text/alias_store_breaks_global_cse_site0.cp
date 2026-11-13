#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80015AFC(M2C_UNK);
extern "C" M2C_UNK fn_8001DBB8(M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_8029B2F0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern "C" const f32 lbl_8038839C;
extern "C" const f32 lbl_803883E8;
extern "C" const f32 lbl_803883EC;

extern "C" u32 fn_80087D64(u32 arg0) {
    s16 temp_r0;
    s32 temp_cr0_eq;
    s32 temp_r3_2;
    s32 temp_r3_4;
    u32 temp_r3;
    u32 temp_r3_3;
    void *temp_r30;
    u32 phi_r3;
    u32 phi_r3_2;

    temp_r0 = M2C_FIELD(arg0, s16 *, 0x54);
    temp_r30 = M2C_FIELD(arg0, void **, 0x38);
    if (temp_r0 != 2) {
        if (temp_r0 < 2) {
            if (temp_r0 != 0) {
                goto block_13;
            }
            temp_r3_2 = fn_80015AFC(0) & 3;
            phi_r3 = (u32) temp_r3_2;
            if ((temp_r3_2 == (s16) M2C_FIELD(arg0, s16 *, 0x4E)) || (temp_r3_2 >= (s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153))) {
                phi_r3 = (u32) M2C_FIELD(((u8 *)&lbl_8029B2F0 + ((s8) M2C_FIELD(temp_r30, u8 *, 0x1FA) * 0xBC)), s16 *, 0xBA);
            }
            temp_r3 = fn_8001DBB8(phi_r3);
            temp_cr0_eq = temp_r3 == 0;
            *((s32 *) &phi_r3_2) = temp_r3;
            if (temp_cr0_eq == 0) {
                M2C_FIELD(arg0, s32 *, 0x88) = (s32) (temp_r3 + 0x13C);
                M2C_FIELD(arg0, f32 *, 0x8C) = (f32) lbl_8038839C;
                M2C_FIELD(arg0, f32 *, 0x90) = (f32) lbl_803883E8;
                M2C_FIELD(arg0, f32 *, 0x94) = (f32) lbl_8038839C;
                M2C_FIELD(arg0, f32 *, 0x98) = (f32) lbl_803883EC;
                M2C_FIELD(arg0, s16 *, 0x54) = 2;
                M2C_FIELD(arg0, s8 *, 0x109) = 1;
                M2C_FIELD(arg0, u32 *, 0x80) = 0U;
                M2C_FIELD(arg0, u32 *, 0x84) = -1U;
                if ((temp_cr0_eq == 0) && ((u32) (M2C_FIELD(temp_r3, M2C_UNK *, 0) + 0x10000) != 0xFFFF)) {
                    M2C_FIELD(arg0, u32 *, 0x80) = temp_r3;
                    M2C_FIELD(arg0, u8 ***, 0x84) = (unsigned char **) ((u32) M2C_FIELD(temp_r3, M2C_UNK *, 0));
                    return temp_r3;
                }
            }
            /* Duplicate return node #18. Try simplifying control flow for better match */
            return phi_r3_2;
        }
        if (temp_r0 < 4) {
            return arg0;
        }
        goto block_13;
    }
block_13:
    temp_r3_3 = M2C_FIELD(arg0, u32 *, 0x80);
    if ((temp_r3_3 == 0) || ((u32) M2C_FIELD(temp_r3_3, M2C_UNK *, 0) != (u32) M2C_FIELD(arg0, u8 ***, 0x84))) {
        M2C_FIELD(arg0, s16 *, 0x54) = 0;
    }
    temp_r3_4 = fn_80015AFC(0);
    phi_r3_2 = (u32) temp_r3_4;
    if (temp_r3_4 < 8) {
        M2C_FIELD(arg0, s16 *, 0x54) = 0;
    }
    return phi_r3_2;
}
