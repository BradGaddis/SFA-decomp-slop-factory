#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK memcpy();          /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8036CE28;

u32 fn_801D131C(u32 arg0, u32 arg1) {
    s32 temp_ctr;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r30;
    void *temp_r4;
    u32 *phi_r3;
    s32 phi_ctr;
    s32 phi_r0;
    u8 *phi_r29;
    u8 *phi_r28;
    s32 phi_r30;

    temp_r4 = (u8 *)&lbl_8036CE28 + 0x58;
    temp_r0 = M2C_FIELD(temp_r4, s32 *, 0x1C);
    if ((temp_r0 <= 0) || (temp_r0 > 0x10)) {
        phi_r0 = -1;
    } else if (((u32) M2C_FIELD(temp_r4, u32 *, 0x10) == 0U) || ((u32) M2C_FIELD(temp_r4, u32 *, 0x20) == 0U)) {
        if ((u32) M2C_FIELD(&lbl_8036CE28, u32 *, 0x50) == 0U) {
            phi_r0 = -1;
        } else if ((u32) M2C_FIELD(((u8 *)&lbl_8036CE28 + 0x50), u32 *, 4) == 0U) {
            phi_r0 = -1;
        } else {
            temp_r0_2 = M2C_FIELD(temp_r4, s32 *, 0x1C);
            phi_r3 = (unsigned int *) ((u8 *)&lbl_8036CE28 + 0x10);
            phi_ctr = temp_r0_2;
            if (temp_r0_2 > 0) {
loop_10:
                if ((u32) *phi_r3 == 0U) {
                    phi_r0 = -1;
                } else {
                    temp_ctr = phi_ctr - 1;
                    phi_r3 += 4;
                    phi_ctr = temp_ctr;
                    if (temp_ctr == 0) {
                        goto block_13;
                    }
                    goto loop_10;
                }
            } else {
                goto block_13;
            }
        }
    } else {
block_13:
        phi_r0 = 0;
    }
    if (phi_r0 != 0) {
        return fn_801CEB3C(0, -0xFFF0EB);
    }
    M2C_FIELD(arg1, s32 *, 4) = (s32) M2C_FIELD(&lbl_8036CE28, s32 *, 0x58);
    M2C_FIELD(arg1, s32 *, 8) = (s32) M2C_FIELD(&lbl_8036CE28, s32 *, 0x5C);
    M2C_FIELD(arg1, s32 *, 0xC) = (s32) M2C_FIELD(&lbl_8036CE28, s32 *, 0x60);
    M2C_FIELD(arg1, s32 *, 0x10) = (s32) M2C_FIELD(&lbl_8036CE28, s32 *, 0x64);
    M2C_FIELD(arg1, s32 *, 0x14) = (s32) M2C_FIELD(&lbl_8036CE28, s32 *, 0x68);
    M2C_FIELD(arg1, s32 *, 0x18) = (s32) M2C_FIELD(&lbl_8036CE28, s32 *, 0x6C);
    M2C_FIELD(arg1, s32 *, 0x1C) = (s32) M2C_FIELD(&lbl_8036CE28, s32 *, 0x70);
    M2C_FIELD(arg1, s32 *, 0x20) = (s32) M2C_FIELD(&lbl_8036CE28, s32 *, 0x74);
    M2C_FIELD(arg1, s32 *, 0x24) = (s32) M2C_FIELD(&lbl_8036CE28, s32 *, 0x78);
    memcpy(arg1 + 0x28, (u8 *)&lbl_8036CE28 + 0x50, 8, M2C_FIELD(&lbl_8036CE28, s32 *, 0x70));
    memcpy(arg1 + 0x30, (u8 *)&lbl_8036CE28 + 0x10, 0x40);
    M2C_FIELD(arg1, s32 *, 0) = 0;
    M2C_FIELD(arg1, s32 *, 0x70) = 0;
    M2C_FIELD(arg1, s32 *, 0x74) = 5;
    M2C_FIELD(arg1, s32 *, 0x78) = 0xC0;
    M2C_FIELD(arg1, s32 *, 0x138) = 0;
    M2C_FIELD(arg1, s32 *, 0x13C) = 1;
    M2C_FIELD(arg1, s32 *, 0x7C) = 0;
    M2C_FIELD(arg1, s32 *, 0x80) = 0;
    M2C_FIELD(arg1, s32 *, 0x160) = 0;
    M2C_FIELD(arg1, s32 *, 0x164) = 0;
    M2C_FIELD(arg1, s32 *, 0x168) = 0;
    M2C_FIELD(arg1, s32 *, 0x16C) = 0;
    M2C_FIELD(arg1, s32 *, 0x170) = 0;
    M2C_FIELD(arg1, s32 *, 0x174) = 0;
    phi_r29 = (unsigned char *) (arg1 + 0x180);
    phi_r28 = (void *) arg1;
    phi_r30 = 0;
    do {
        M2C_FIELD(phi_r29, s32 *, 0) = 0;
        M2C_FIELD(phi_r29, s32 *, 4) = 0;
        fn_801DAD58(phi_r29 + 0xC, 0);
        M2C_FIELD(phi_r29, s32 *, 8) = (s32) M2C_FIELD(phi_r28, s32 *, 0x30);
        M2C_FIELD(phi_r29, s32 *, 0x38) = 0;
        M2C_FIELD(phi_r29, s32 *, 0x3C) = 1;
        M2C_FIELD(phi_r29, s32 *, 0x40) = 0;
        M2C_FIELD(phi_r29, s32 *, 0x44) = 0;
        M2C_FIELD(phi_r29, s32 *, 0x48) = 0;
        M2C_FIELD(phi_r29, s32 *, 0x4C) = 0;
        M2C_FIELD(phi_r29, s32 *, 0x50) = 0;
        fn_801DF584(phi_r29 + 0x58, -1, 0x20);
        temp_r30 = phi_r30 + 1;
        phi_r29 += 0xE0;
        phi_r28 += 4;
        phi_r30 = temp_r30;
    } while (temp_r30 < 0x10);
    M2C_FIELD(arg1, s32 *, 0x84) = 0;
    M2C_FIELD(arg1, s32 *, 0x88) = 0;
    fn_801DF584(arg1 + 0x8C, -1, 0x20);
    M2C_FIELD(arg1, s32 *, 0x10C) = -1;
    M2C_FIELD(arg1, s32 *, 0x110) = 0;
    M2C_FIELD(arg1, s32 *, 0x114) = 0x7FFFFFFF;
    M2C_FIELD(arg1, s32 *, 0x118) = 0;
    M2C_FIELD(arg1, s32 *, 0x11C) = 0;
    M2C_FIELD(arg1, s32 *, 0x120) = 0;
    M2C_FIELD(arg1, s32 *, 0x12C) = -1;
    M2C_FIELD(arg1, s32 *, 0x128) = -1;
    M2C_FIELD(arg1, s32 *, 0x130) = 0;
    M2C_FIELD(arg1, s32 *, 0x134) = -1;
    M2C_FIELD(arg1, s32 *, 0xF80) = 0;
    M2C_FIELD(arg1, s32 *, 0xF84) = 0;
    M2C_FIELD(arg1, s32 *, 0xF88) = 0;
    M2C_FIELD(arg1, s32 *, 0xF8C) = 0;
    M2C_FIELD(arg1, s32 *, 0xF90) = 0;
    M2C_FIELD(arg1, s32 *, 0xF94) = 0;
    M2C_FIELD(arg1, s32 *, 0xF98) = 0;
    M2C_FIELD(arg1, s32 *, 0xF9C) = 0;
    M2C_FIELD(arg1, s32 *, 0xFA0) = 0;
    M2C_FIELD(arg1, s32 *, 0xFA4) = 0;
    M2C_FIELD(arg1, s32 *, 0xFA8) = 0;
    M2C_FIELD(arg1, s32 *, 0xFAC) = 0;
    M2C_FIELD(arg1, s32 *, 0xFB0) = 0;
    M2C_FIELD(arg1, s32 *, 0xFB4) = 0;
    M2C_FIELD(arg1, s32 *, 0xFB8) = 0;
    M2C_FIELD(arg1, s32 *, 0xFBC) = 0;
    M2C_FIELD(arg1, s32 *, 0xFC0) = 0;
    M2C_FIELD(arg1, s32 *, 0xFC4) = 0;
    M2C_FIELD(arg1, s32 *, 0xFC8) = 0;
    M2C_FIELD(arg1, s32 *, 0xFCC) = 0;
    M2C_FIELD(arg1, s32 *, 0xFD0) = 0;
    M2C_FIELD(arg1, s32 *, 0xFD4) = 0;
    M2C_FIELD(arg1, s32 *, 0xFD8) = 0;
    M2C_FIELD(arg1, s32 *, 0xFDC) = 0;
    M2C_FIELD(arg1, s32 *, 0xFE0) = 0;
    M2C_FIELD(arg1, s32 *, 0xFE4) = 0;
    M2C_FIELD(arg1, s32 *, 0xFE8) = 0;
    M2C_FIELD(arg1, s32 *, 0xFEC) = 0;
    M2C_FIELD(arg1, s32 *, 0xFF0) = 0;
    M2C_FIELD(arg1, s32 *, 0xFF4) = 0;
    M2C_FIELD(arg1, s32 *, 0xFF8) = 0;
    M2C_FIELD(arg1, s32 *, 0xFFC) = 0;
    M2C_FIELD(arg1, s32 *, 0x1000) = 0;
    M2C_FIELD(arg1, s32 *, 0x1004) = 0;
    M2C_FIELD(arg1, s32 *, 0x1008) = 0;
    M2C_FIELD(arg1, s32 *, 0x100C) = 0;
    M2C_FIELD(arg1, s32 *, 0x1010) = 0;
    M2C_FIELD(arg1, s32 *, 0x1D4) = (s32) (arg1 + 0xF94);
    M2C_FIELD(arg1, s32 *, 0x2B4) = (s32) (arg1 + 0xF9C);
    M2C_FIELD(arg1, s32 *, 0x394) = (s32) (arg1 + 0xFA4);
    M2C_FIELD(arg1, s32 *, 0x474) = (s32) (arg1 + 0xFAC);
    M2C_FIELD(arg1, s32 *, 0x554) = (s32) (arg1 + 0xFB4);
    M2C_FIELD(arg1, s32 *, 0x634) = (s32) (arg1 + 0xFBC);
    M2C_FIELD(arg1, s32 *, 0x714) = (s32) (arg1 + 0xFC4);
    M2C_FIELD(arg1, s32 *, 0x7F4) = (s32) (arg1 + 0xFCC);
    M2C_FIELD(arg1, s32 *, 0x8D4) = (s32) (arg1 + 0xFD4);
    M2C_FIELD(arg1, s32 *, 0x9B4) = (s32) (arg1 + 0xFDC);
    M2C_FIELD(arg1, s32 *, 0xA94) = (s32) (arg1 + 0xFE4);
    M2C_FIELD(arg1, s32 *, 0xB74) = (s32) (arg1 + 0xFEC);
    M2C_FIELD(arg1, s32 *, 0xC54) = (s32) (arg1 + 0xFF4);
    M2C_FIELD(arg1, s32 *, 0xD34) = (s32) (arg1 + 0xFFC);
    M2C_FIELD(arg1, s32 *, 0xE14) = (s32) (arg1 + 0x1004);
    M2C_FIELD(arg1, s32 *, 0xEF4) = (s32) (arg1 + 0x100C);
    return 0U;
}
