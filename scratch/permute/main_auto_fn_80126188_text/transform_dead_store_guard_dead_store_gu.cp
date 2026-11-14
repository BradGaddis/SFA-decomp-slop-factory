#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80142BD8(void *);
extern "C" M2C_UNK fn_80181630(M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_80260448;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802DD4C0;
extern "C" f32 lbl_80385B08;
extern "C" f32 lbl_8038A8EC;

extern "C" void fn_80126188(void) {
    s32 temp_r31;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f31;
    s32 temp_r28;
    s32 phi_r31;
    u32 b0;
    void *temp_r3;
    s32 phi_r28;
    M2C_UNK *phi_r27;
    M2C_UNK *phi_r27_2;
    f32 sp8;

    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1) {
        fn_80142BD8(&lbl_80260448);
        *((s32 *) &temp_f31) = lbl_8038A8EC;
        phi_r28 = 0;
        phi_r27 = &lbl_802DD4C0;
        do {
            fn_80181630(phi_r28 & 3, 0);
            M2C_FIELD(phi_r27, s8 *, 0) = 0;
            temp_r28 = phi_r28 + 1;
            M2C_FIELD(phi_r27, s8 *, 1) = 0;
            M2C_FIELD(phi_r27, f32 *, 4) = temp_f31;
            M2C_FIELD(phi_r27, s32 *, 8) = 0;
            phi_r28 = temp_r28;
            phi_r27 += 0xC;
        } while (temp_r28 < 4);
    }
    phi_r27_2 = &lbl_802DD4C0;
    phi_r31 = 0;
    do {
        *((s32 *) &sp8) = lbl_8038A8EC;
        if (((void *) M2C_FIELD(phi_r27_2, void **, 8) != NULL) && ((s8) M2C_FIELD(phi_r27_2, u8 *, 2) != 0)) {
            if ((s32) M2C_FIELD(phi_r27_2, u8 *, 0) == 1) {
                M2C_FIELD(phi_r27_2, u8 *, 0) = 2U;
            }
            if ((s32) M2C_FIELD(phi_r27_2, u8 *, 0) == 2) {
                temp_f1 = M2C_FIELD(phi_r27_2, f32 *, 4);
                if (lbl_8038A8EC == temp_f1) {
                    temp_r3 = M2C_FIELD(phi_r27_2, void **, 8);
                    temp_f1_2 = M2C_FIELD(temp_r3, f32 *, 4);
                    ((s32)0);
                    if (temp_f1_2 == lbl_8038A8EC) {
                        *((s32 *) &sp8) = temp_f1_2;
                        M2C_FIELD(phi_r27_2, u8 *, 0) = 0U;
                        M2C_FIELD(phi_r27_2, s8 *, 1) = 0;
                        if (M2C_FIELD(phi_r27_2, s8 *, 1)) M2C_FIELD(phi_r27_2, f32 *, 4) = (f32) lbl_8038A8EC;
                        M2C_FIELD(phi_r27_2, void **, 8) = NULL;
                    } else {
                        sp8 = M2C_FIELD(temp_r3, f32 *, 0);
                        M2C_FIELD(phi_r27_2, f32 *, 4) = temp_f1_2;
                    }
                } else {
                    M2C_FIELD(phi_r27_2, f32 *, 4) = (f32) (temp_f1 - lbl_80385B08);
                    ((s32)0);
                    if (M2C_FIELD(phi_r27_2, f32 *, 4) == lbl_8038A8EC) {
                        M2C_FIELD(phi_r27_2, u8 **, 8) = (u8 *) (M2C_FIELD(phi_r27_2, u8 **, 8) + 8);
                        M2C_FIELD(phi_r27_2, f32 *, 4) = (f32) lbl_8038A8EC;
                        sp8 = M2C_FIELD(M2C_FIELD(phi_r27_2, void **, 8), f32 *, 0);
                    } else {
                        sp8 = M2C_FIELD(M2C_FIELD(phi_r27_2, void **, 8), f32 *, 0);
                    }
                }
            }
        }
        fn_80181630(phi_r31 & 3, 0);
        temp_r31 = phi_r31 + 1;
        phi_r27_2 += 0xC;
        phi_r31 = temp_r31;
    } while (temp_r31 < 4);
}
