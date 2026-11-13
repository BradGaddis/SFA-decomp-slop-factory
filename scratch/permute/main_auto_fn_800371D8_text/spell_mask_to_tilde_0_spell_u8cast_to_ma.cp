#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8001DB04(M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_802B25B0;
extern "C" const f32 lbl_80385AF8;
extern "C" const f32 lbl_8038736C;

extern "C" u32 fn_800371D8(u32 arg0, u32 arg1, u32 arg2) {
    s32 temp_ctr;
    u32 temp_r3;
    u32 temp_r4;
    M2C_UNK *phi_r5;
    s32 phi_ctr;
    u32 phi_r4;
    u32 phi_r4_2;

    temp_r3 = fn_8001DB04((u32) (arg2 & ~0xFFFFFF00));
    if (temp_r3 == 0) {
        return -1U;
    }
    if ((arg1 & 0xFF) >= 4U) {
        phi_r4 = -1U;
    } else if ((u8) arg2 >= 4U) {
        phi_r4 = -1U;
    } else {
        phi_r5 = &lbl_802B25B0;
        phi_ctr = 0x10;
        phi_r4 = 0U;
        phi_r4_2 = 0U;
loop_7:
        if ((u32) M2C_FIELD(phi_r5, u32 *, 0) == 0) {
            M2C_FIELD(phi_r5, u32 *, 0) = temp_r3;
            M2C_FIELD(phi_r5, u8 ***, 8) = (unsigned char **) ((s32) M2C_FIELD(temp_r3, M2C_UNK *, 0));
            M2C_FIELD(phi_r5, u32 *, 4) = arg0;
            M2C_FIELD(phi_r5, u8 ***, 0xC) = (unsigned char **) ((s32) M2C_FIELD(arg0, M2C_UNK *, 0));
            M2C_FIELD(phi_r5, s16 *, 0x12) = (s16) (lbl_8038736C * -lbl_80385AF8);
            M2C_FIELD(phi_r5, s16 *, 0x16) = 0;
            M2C_FIELD(phi_r5, s16 *, 0x14) = 0;
            M2C_FIELD(phi_r5, s8 *, 0x10) = (s8) arg2;
            M2C_FIELD(phi_r5, s8 *, 0x11) = (s8) arg1;
            M2C_FIELD(phi_r5, s8 *, 0x1C) = 0;
        } else {
            temp_r4 = phi_r4_2 + 1;
            temp_ctr = phi_ctr - 1;
            phi_r5 += 0x20;
            phi_ctr = temp_ctr;
            phi_r4 = temp_r4;
            phi_r4_2 = temp_r4;
            if (temp_ctr == 0) {
                phi_r4 = -1U;
            } else {
                goto loop_7;
            }
        }
    }
    return phi_r4;
}
