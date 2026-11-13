#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800679D4(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80067A14(M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" u32 fn_80044AD0(u32 arg0) {
    s16 temp_r3;
    u32 *temp_r4;
    u32 temp_r5;
    u8 temp_r4_2;
    u8 *temp_r31;
    void *temp_r3_2;
    u8 *temp_r6;
    u8 *temp_r7;
    u32 *phi_r4;
    u8 phi_r30;
    u8 phi_r29;
    u32 phi_r4_2;
    u32 phi_r3;

    temp_r6 = (unsigned char *) (M2C_FIELD(arg0, void **, 0x10));
    temp_r5 = M2C_FIELD(arg0, u32 *, 0xE0);
    temp_r7 = temp_r6 + 0x24E;
    temp_r31 = temp_r6 + 0x248;
    phi_r30 = *(temp_r7 + temp_r5);
    if ((M2C_FIELD(temp_r6, u16 *, 6) & 2) && ((s16) M2C_FIELD((temp_r6 + (temp_r5 * 2)), s16 *, 0x264) > 0)) {
        temp_r4 = M2C_FIELD(temp_r6, u32 **, 0x104);
        phi_r4 = temp_r4;
        if ((temp_r4 != NULL) && ((u32) *temp_r4 == (u32) M2C_FIELD(temp_r6, u32 *, 0x108))) {

        } else {
            phi_r4 = (u32 *) 0;
        }
        if (phi_r4 != NULL) {
            goto block_7;
        }
    } else {
block_7:
        phi_r30 = 0U;
    }
    temp_r3 = M2C_FIELD(arg0, s16 *, 0xDC);
    phi_r29 = M2C_FIELD((u8 *) temp_r7, u8 *, temp_r5 + 3);
    phi_r3 = (u32) temp_r3;
    if ((temp_r3 < 0) != 0) {
        phi_r29 = 0U;
    }
    phi_r4_2 = (u32) phi_r30;
    if ((phi_r30 != (u8) *(temp_r31 + temp_r5)) || (temp_r4_2 = M2C_FIELD((u8 *) temp_r31, u8 *, temp_r5 + 3), phi_r4_2 = (u32) temp_r4_2, ((temp_r4_2 == phi_r29) == 0))) {
        if (phi_r30 != 0) {
            if (phi_r29 != 0) {
                fn_800679D4((u32) temp_r3, phi_r4_2, temp_r5);
                M2C_FIELD(arg0, u16 *, 0xC8) = (u16) (M2C_FIELD(arg0, u16 *, 0xC8) | 0x2000);
            } else {
                fn_80067A14((u32) temp_r3, phi_r4_2, temp_r5);
                M2C_FIELD(arg0, u16 *, 0xC8) = (u16) (M2C_FIELD(arg0, u16 *, 0xC8) & 0xFFFFDFFF);
            }
            M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) | 2);
        } else {
            fn_80067A14((u32) temp_r3, phi_r4_2, temp_r5);
            M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0xFFFFFFFD);
        }
        *(temp_r31 + M2C_FIELD(arg0, u32 *, 0xE0)) = phi_r30;
        temp_r3_2 = temp_r31 + M2C_FIELD(arg0, u32 *, 0xE0);
        M2C_FIELD(temp_r3_2, u8 *, 3) = phi_r29;
        phi_r3 = (u32) temp_r3_2;
    }
    return phi_r3;
}
