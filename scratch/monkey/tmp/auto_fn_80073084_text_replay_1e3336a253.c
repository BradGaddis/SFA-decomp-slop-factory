#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021D238;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern u32 lbl_803853A0;
extern s8 lbl_80385E30;
extern const M2C_UNK lbl_8038808C;

u32 fn_80073084(u32 arg0, u32 arg1) {
    f32 temp_f1;
    s32 temp_r31;
    u32 temp_r3;
    u32 temp_r4;
    s32 phi_r31;
    u32 *phi_r29;
    s32 phi_r31_2;
    f32 phi_f1;
    u32 phi_r3;

    phi_r31 = saved_reg_r31;
    __typeof__(fn_80071E0C(phi_r31)) __m2c_bw1;
    __typeof__(fn_8003CE84((u32) &lbl_802B2900, temp_r4)) __m2c_bw2;
    if ((u32) lbl_803853A0 != 0) {
        fn_8003CE84((u32) &lbl_802B2900, lbl_803853A0);
        fn_8003CFD0((u32) &lbl_802B2900, lbl_803853A0);
    }
    temp_r3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x400);
    phi_r3 = temp_r3;
    if (temp_r3 != 0) {
        M2C_FIELD(&lbl_802A2B60, u32 *, 0x194) = temp_r3;
        M2C_FIELD(temp_r3, s16 *, 0xE) = 0x24C;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x1C) = &lbl_8038808C;
        M2C_FIELD(temp_r3, s16 *, 0x38) = (s16) arg1;
        M2C_FIELD(temp_r3, s16 *, 0x3A) = 0;
        M2C_FIELD(temp_r3, void (**)(void *), 0x20) = fn_80072A54;
        M2C_FIELD(temp_r3, void (**)(), 0x24) = fn_80072A34;
        M2C_FIELD(temp_r3, u32 (**)(f32), 0x2C) = fn_80072930;
        M2C_FIELD(temp_r3, void (**)(), 0x28) = fn_80072A1C;
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        M2C_FIELD(temp_r3, s8 *, 0x23C) = 1;
        M2C_FIELD(temp_r3, s8 *, 0x23D) = 0;
        M2C_FIELD(temp_r3, f32 *, 0x240) = (f32) M2C_FIELD(&lbl_8021D238, f32 *, 0);
        M2C_FIELD(temp_r3, f32 *, 0x244) = (f32) M2C_FIELD(&lbl_8021D238, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0x248) = (f32) M2C_FIELD(&lbl_8021D238, f32 *, 8);
        lbl_803853A0 = temp_r3;
        switch (arg1) {
        case 7:
        case 25:
        case 28:
            phi_r31 = 1;
            break;
        case 23:
        case 26:
            phi_r31 = 2;
            break;
        }
        phi_r29 = &lbl_803853A0;
        phi_r31_2 = 0;
        __m2c_bw1 = (fn_80071E0C(phi_r31));
        phi_f1 = (*( f32 *)(void *)&__m2c_bw1);
        do {
            temp_r4 = *phi_r29;
            if (temp_r4 != 0) {
                __m2c_bw2 = (fn_8003CE84((u32) &lbl_802B2900, temp_r4));
                temp_f1 = (*( f32 *)(void *)&__m2c_bw2);
                phi_f1 = temp_f1;
                phi_f1 = temp_f1;
            }
            temp_r31 = phi_r31_2 + 1;
            phi_r29 += 4;
            phi_r31_2 = temp_r31;
        } while (temp_r31 < 2);
        fn_80071874(phi_f1, M2C_ERROR(/* Read from unset register $f2 */));
        fn_80015B24(2, (s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E));
        fn_80015AE8(2, (s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E));
        lbl_80385E30 = 0;
        phi_r3 = fn_8007323C(0U, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
    }
    return phi_r3;
}