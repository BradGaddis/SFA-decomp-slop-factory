#pragma ppc_unroll_factor_limit 1
#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" M2C_UNK memset(void *, M2C_UNK, M2C_UNK);        /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80223B40;
__declspec(section ".data") extern M2C_UNK lbl_802A6580;
extern "C" M2C_UNK lbl_80385C90;

extern "C" void fn_800218EC(void) {
    s32 temp_ctr;
    u8 *temp_r4;
    u8 *temp_r4_2;
    u8 *temp_r4_3;
    u8 *temp_r4_4;
    u8 *temp_r5;
    u8 *temp_r5_2;
    u8 *temp_r5_3;
    u8 *temp_r5_4;
    M2C_UNK *phi_r4;
    s32 phi_ctr;
    M2C_UNK *phi_r5;

    memset((void *)(&lbl_802A6580),0,0x1E);
    phi_r4 = &lbl_80223B40;
    phi_r5 = &lbl_802A6580;
    phi_ctr = 5;
    do {
        if (M2C_FIELD(phi_r4, u8 *, 2) & 4) {
            M2C_FIELD(phi_r5, s8 *, 0) = 1;
        }
        temp_r5 = (unsigned char *) (phi_r5 + 1);
        temp_r4 = (unsigned char *) (phi_r4 + 0xE);
        if (M2C_FIELD(phi_r4, u8 *, 0x10) & 4) {
            M2C_FIELD(phi_r5, s8 *, 1) = 1;
        }
        temp_r5_2 = temp_r5 + 1;
        temp_r4_2 = temp_r4 + 0xE;
        if (M2C_FIELD(temp_r4, u8 *, 0x10) & 4) {
            M2C_FIELD(temp_r5, s8 *, 1) = 1;
        }
        temp_r5_3 = temp_r5_2 + 1;
        temp_r4_3 = temp_r4_2 + 0xE;
        if (M2C_FIELD(temp_r4_2, u8 *, 0x10) & 4) {
            M2C_FIELD(temp_r5_2, s8 *, 1) = 1;
        }
        temp_r5_4 = temp_r5_3 + 1;
        temp_r4_4 = temp_r4_3 + 0xE;
        if (M2C_FIELD(temp_r4_3, u8 *, 0x10) & 4) {
            M2C_FIELD(temp_r5_3, s8 *, 1) = 1;
        }
        if (M2C_FIELD(temp_r4_4, u8 *, 0x10) & 4) {
            M2C_FIELD(temp_r5_4, s8 *, 1) = 1;
        }
        temp_ctr = phi_ctr - 1;
        phi_r4 = (int *) (temp_r4_4 + 0xE + 0xE);
        phi_r5 = (int *) (temp_r5_4 + 1 + 1);
        phi_ctr = temp_ctr;
    } while (temp_ctr != 0);
    if ((u8) M2C_FIELD(&lbl_80385C90, u8 *, 1) == 2) {
        M2C_FIELD(&lbl_802A6580, s8 *, 0x19) = 0;
        M2C_FIELD(&lbl_802A6580, s8 *, 0x1A) = 0;
    }
}
