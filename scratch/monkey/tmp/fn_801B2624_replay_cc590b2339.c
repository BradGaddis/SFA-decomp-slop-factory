#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021A038;
__declspec(section ".data") extern u8 lbl_8021A08C;
extern M2C_UNK *lbl_8036A4E4;
__declspec(section ".data") extern u32 lbl_8036A4E8;

u32 fn_801B2624(u32 arg0, u32 arg1) {
    s32 temp_ctr_2;
    s32 temp_r5;
    s32 temp_r6;
    u32 temp_ctr;
    u8 *temp_r4;
    u8 *phi_r7;
    u32 phi_ctr;
    s32 phi_r5;
    s32 *phi_r4;
    s32 phi_ctr_2;
    s32 phi_r5_2;

    lbl_8036A4E4 = &lbl_8021A038;
    if ((u8) lbl_8021A08C != 1) {
loop_1:
        (M2C_UNK (*)())-1();
        goto loop_1;
    }
    lbl_8036A4E8 = arg1;
    fn_801DF584((void *) arg1, 0, (s32) ((u32) (((arg0 - 1) << 8) + 0x110) >> 2U));
    M2C_FIELD(lbl_8036A4E8, s32 *, 0) = 0;
    M2C_FIELD(lbl_8036A4E8, s32 *, 4) = 0;
    M2C_FIELD(lbl_8036A4E8, s32 *, 8) = 0;
    M2C_FIELD(lbl_8036A4E8, u32 *, 0xC) = arg0;
    temp_r4 = lbl_8036A4E8 + 0x10;
    phi_r5 = 0;
    phi_r5_2 = 0;
    if ((s32) arg0 > 0) {
        temp_r6 = arg0 - 8;
        if ((s32) arg0 > 8) {
            phi_r7 = temp_r4;
            phi_ctr = (u32) (temp_r6 + 7) >> 3U;
            if (temp_r6 > 0) {
                do {
                    M2C_FIELD(phi_r7, s32 *, 0) = 1;
                    temp_r5 = phi_r5_2 + 8;
                    M2C_FIELD(phi_r7, s32 *, 0x100) = 1;
                    M2C_FIELD(phi_r7, s32 *, 0x200) = 1;
                    M2C_FIELD(phi_r7, s32 *, 0x300) = 1;
                    M2C_FIELD(phi_r7, s32 *, 0x400) = 1;
                    M2C_FIELD(phi_r7, s32 *, 0x500) = 1;
                    M2C_FIELD(phi_r7, s32 *, 0x600) = 1;
                    M2C_FIELD(phi_r7, s32 *, 0x700) = 1;
                    temp_ctr = phi_ctr - 1;
                    phi_r7 += 0x800;
                    phi_ctr = temp_ctr;
                    phi_r5 = temp_r5;
                    phi_r5_2 = temp_r5;
                } while (temp_ctr != 0);
            }
        }
        phi_r4 = temp_r4 + (phi_r5 << 8);
        phi_ctr_2 = arg0 - phi_r5;
        if (phi_r5 < (s32) arg0) {
            do {
                *phi_r4 = 1;
                temp_ctr_2 = phi_ctr_2 - 1;
                phi_r4 += 0x100;
                phi_ctr_2 = temp_ctr_2;
            } while (temp_ctr_2 != 0);
        }
    }
    fn_801B1F04();
    fn_801B21B4();
    return 0U;
}