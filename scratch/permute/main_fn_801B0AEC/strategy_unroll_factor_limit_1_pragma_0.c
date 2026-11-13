#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80219FE0;
__declspec(section ".data") extern M2C_UNK lbl_8036A2D8;
__declspec(section ".data") extern s32 lbl_8036A4D8;

u32 fn_801B0AEC(f32 farg0, f32 farg1) {
    u32 temp_r4;
    u32 temp_r8;
    s32 temp_ctr;
    s32 temp_r4_2;
    f64 temp_f10_2;
    f64 temp_f10;
    u32 temp_r5;
    u32 temp_r7;
    u32 phi_r4;
    u32 temp_r3;
    M2C_UNK *phi_r10;
    u32 temp_r6;
    u32 phi_r11;
    s32 phi_ctr;

    fn_801B028C();
    lbl_8036A4D8 = M2C_ERROR(/* Read from unset register $r3 */);
    phi_r10 = &lbl_80219FE0;
    phi_r4 = 0U;
    phi_r11 = 0U;
    phi_ctr = 4;
    do {
        temp_f10 = M2C_FIELD(phi_r10, f64 *, 0);
        *((u8 *)&phi_r4 + lbl_8036A2D8) = temp_f10 * M2C_FIELD(&lbl_80219FE0, f64 *, 0);
        *((u8 *)&lbl_8036A2D8 + ((phi_r11 + 1) * 8)) = temp_f10 * M2C_FIELD(&lbl_80219FE0, f64 *, 8);
        *((u8 *)&lbl_8036A2D8 + ((phi_r11 + 2) * 8)) = temp_f10 * M2C_FIELD(&lbl_80219FE0, f64 *, 0x10);
        *((u8 *)&lbl_8036A2D8 + ((phi_r11 + 3) * 8)) = temp_f10 * M2C_FIELD(&lbl_80219FE0, f64 *, 0x18);
        *((u8 *)&lbl_8036A2D8 + ((phi_r11 + 4) * 8)) = temp_f10 * M2C_FIELD(&lbl_80219FE0, f64 *, 0x20);
        *((u8 *)&lbl_8036A2D8 + ((phi_r11 + 5) * 8)) = temp_f10 * M2C_FIELD(&lbl_80219FE0, f64 *, 0x28);
        temp_f10_2 = M2C_FIELD(phi_r10, f64 *, 8);
        *((u8 *)&lbl_8036A2D8 + ((phi_r11 + 6) * 8)) = temp_f10 * M2C_FIELD(&lbl_80219FE0, f64 *, 0x30);
        temp_r8 = (phi_r11 + 9) * 8;
        temp_r4_2 = phi_r4 + 0x40;
        *((u8 *)&lbl_8036A2D8 + ((phi_r11 + 7) * 8)) = temp_f10 * M2C_FIELD(&lbl_80219FE0, f64 *, 0x38);
        *((u8 *)&temp_r4_2 + lbl_8036A2D8) = temp_f10_2 * M2C_FIELD(&lbl_80219FE0, f64 *, 0);
        temp_r7 = (phi_r11 + 0xB) * 8;
        *((u8 *)&lbl_8036A2D8 + temp_r8) = temp_f10_2 * M2C_FIELD(&lbl_80219FE0, f64 *, 8);
        temp_r6 = (phi_r11 + 0xC) * 8;
        temp_r5 = (phi_r11 + 0xD) * 8;
        *((u8 *)&lbl_8036A2D8 + ((phi_r11 + 0xA) * 8)) = temp_f10_2 * M2C_FIELD(&lbl_80219FE0, f64 *, 0x10);
        *((u8 *)&lbl_8036A2D8 + temp_r7) = temp_f10_2 * M2C_FIELD(&lbl_80219FE0, f64 *, 0x18);
        temp_r3 = (phi_r11 + 0xE) * 8;
        *((u8 *)&lbl_8036A2D8 + temp_r6) = temp_f10_2 * M2C_FIELD(&lbl_80219FE0, f64 *, 0x20);
        *((u8 *)&lbl_8036A2D8 + temp_r5) = temp_f10_2 * M2C_FIELD(&lbl_80219FE0, f64 *, 0x28);
        temp_r4 = temp_r4_2 + 0x40;
        *((u8 *)&lbl_8036A2D8 + temp_r3) = temp_f10_2 * M2C_FIELD(&lbl_80219FE0, f64 *, 0x30);
        *((u8 *)&lbl_8036A2D8 + ((phi_r11 + 0xF) * 8)) = temp_f10_2 * M2C_FIELD(&lbl_80219FE0, f64 *, 0x38);
        temp_ctr = phi_ctr - 1;
        phi_r10 += 0x10;
        phi_r4 = temp_r4;
        phi_r11 += 0x10;
        phi_ctr = temp_ctr;
    } while (temp_ctr != 0);
    return fn_801B0770(temp_r3, temp_r4, temp_r5, temp_r6, temp_r7, temp_r8, (u32) &lbl_8036A2D8);
}
