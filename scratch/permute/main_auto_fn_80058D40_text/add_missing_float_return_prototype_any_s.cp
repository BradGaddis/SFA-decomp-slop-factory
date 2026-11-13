#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8003D1D4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern "C" const f32 lbl_80387A98;

    extern M2C_UNK fn_80058F50;
extern "C" u32 fn_80058D40(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    u32 temp_ctr;
    u32 temp_ctr_2;
    u32 temp_r0;
    u32 temp_r3;
    u32 temp_r4;
    void *temp_r7;
    void *temp_r7_2;
    void *temp_r8;
    u8 *phi_r8;
    u8 *phi_r7;
    u32 phi_ctr;
    u8 *phi_r8_2;
    u8 *phi_r7_2;
    u32 phi_ctr_2;
    u32 phi_r4;

    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, (s32) (s16) arg4);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, u32 *, 0x38) = arg2;
        temp_r7 = (void *) (temp_r3 + 0x40);
        phi_r8 = (unsigned char *) ((void *) arg1);
        phi_r7 = (unsigned char *) (temp_r7);
        phi_r8_2 = (unsigned char *) ((void *) arg1);
        phi_r7_2 = (unsigned char *) (temp_r7);
        phi_r4 = arg2;
        if ((s32) arg2 > 0) {
            temp_r0 = arg2 >> 1U;
            phi_ctr = temp_r0;
            if (temp_r0 != 0) {
                do {
                    M2C_FIELD(phi_r7, s32 *, 0x44) = (s32) (M2C_FIELD(phi_r8, s32 *, 0) | 0x10000000);
                    M2C_FIELD(phi_r7, f32 *, 0) = (f32) M2C_FIELD(phi_r8, f32 *, 4);
                    M2C_FIELD(phi_r7, f32 *, 4) = (f32) M2C_FIELD(phi_r8, f32 *, 8);
                    M2C_FIELD(phi_r7, f32 *, 8) = (f32) M2C_FIELD(phi_r8, f32 *, 0xC);
                    M2C_FIELD(phi_r7, f32 *, 0x10) = (f32) M2C_FIELD(phi_r8, f32 *, 0x10);
                    M2C_FIELD(phi_r7, f32 *, 0x14) = (f32) M2C_FIELD(phi_r8, f32 *, 0x14);
                    M2C_FIELD(phi_r7, f32 *, 0x18) = (f32) M2C_FIELD(phi_r8, f32 *, 0x18);
                    M2C_FIELD(phi_r7, f32 *, 0x1C) = (f32) M2C_FIELD(phi_r8, f32 *, 0x1C);
                    M2C_FIELD(phi_r7, f32 *, 0x20) = (f32) lbl_80387A98;
                    M2C_FIELD(phi_r7, f32 *, 0x24) = (f32) lbl_80387A98;
                    M2C_FIELD(phi_r7, s32 *, 0x28) = 0;
                    M2C_FIELD(phi_r7, s32 *, 0x2C) = 4;
                    M2C_FIELD(phi_r7, f32 *, 0x30) = (f32) lbl_80387A98;
                    M2C_FIELD(phi_r7, f32 *, 0x34) = (f32) lbl_80387A98;
                    M2C_FIELD(phi_r7, f32 *, 0x38) = (f32) lbl_80387A98;
                    M2C_FIELD(phi_r7, f32 *, 0x3C) = (f32) lbl_80387A98;
                    M2C_FIELD(phi_r7, u32 *, 0x40) = arg3;
                    M2C_FIELD(phi_r7, s32 *, 0x94) = (s32) (M2C_FIELD(phi_r8, s32 *, 0x20) | 0x10000000);
                    M2C_FIELD(phi_r7, f32 *, 0x50) = (f32) M2C_FIELD(phi_r8, f32 *, 0x24);
                    M2C_FIELD(phi_r7, f32 *, 0x54) = (f32) M2C_FIELD(phi_r8, f32 *, 0x28);
                    M2C_FIELD(phi_r7, f32 *, 0x58) = (f32) M2C_FIELD(phi_r8, f32 *, 0x2C);
                    M2C_FIELD(phi_r7, f32 *, 0x60) = (f32) M2C_FIELD(phi_r8, f32 *, 0x30);
                    M2C_FIELD(phi_r7, f32 *, 0x64) = (f32) M2C_FIELD(phi_r8, f32 *, 0x34);
                    M2C_FIELD(phi_r7, f32 *, 0x68) = (f32) M2C_FIELD(phi_r8, f32 *, 0x38);
                    temp_r8 = phi_r8 + 0x40;
                    M2C_FIELD(phi_r7, f32 *, 0x6C) = (f32) M2C_FIELD(phi_r8, f32 *, 0x3C);
                    M2C_FIELD(phi_r7, f32 *, 0x70) = (f32) lbl_80387A98;
                    M2C_FIELD(phi_r7, f32 *, 0x74) = (f32) lbl_80387A98;
                    M2C_FIELD(phi_r7, s32 *, 0x78) = 0;
                    M2C_FIELD(phi_r7, s32 *, 0x7C) = 4;
                    M2C_FIELD(phi_r7, f32 *, 0x80) = (f32) lbl_80387A98;
                    M2C_FIELD(phi_r7, f32 *, 0x84) = (f32) lbl_80387A98;
                    M2C_FIELD(phi_r7, f32 *, 0x88) = (f32) lbl_80387A98;
                    M2C_FIELD(phi_r7, f32 *, 0x8C) = (f32) lbl_80387A98;
                    M2C_FIELD(phi_r7, u32 *, 0x90) = arg3;
                    temp_r7_2 = phi_r7 + 0xA0;
                    temp_ctr = phi_ctr - 1;
                    phi_r8 = (unsigned char *) (temp_r8);
                    phi_r7 = (unsigned char *) (temp_r7_2);
                    phi_ctr = temp_ctr;
                    phi_r8_2 = (unsigned char *) (temp_r8);
                    phi_r7_2 = (unsigned char *) (temp_r7_2);
                } while (temp_ctr != 0);
                temp_r4 = arg2 & 1;
                phi_r4 = temp_r4;
                if (temp_r4 != 0) {
                    goto block_5;
                }
            } else {
block_5:
                phi_ctr_2 = phi_r4;
                do {
                    M2C_FIELD(phi_r7_2, s32 *, 0x44) = (s32) (M2C_FIELD(phi_r8_2, s32 *, 0) | 0x10000000);
                    M2C_FIELD(phi_r7_2, f32 *, 0) = (f32) M2C_FIELD(phi_r8_2, f32 *, 4);
                    M2C_FIELD(phi_r7_2, f32 *, 4) = (f32) M2C_FIELD(phi_r8_2, f32 *, 8);
                    M2C_FIELD(phi_r7_2, f32 *, 8) = (f32) M2C_FIELD(phi_r8_2, f32 *, 0xC);
                    M2C_FIELD(phi_r7_2, f32 *, 0x10) = (f32) M2C_FIELD(phi_r8_2, f32 *, 0x10);
                    M2C_FIELD(phi_r7_2, f32 *, 0x14) = (f32) M2C_FIELD(phi_r8_2, f32 *, 0x14);
                    M2C_FIELD(phi_r7_2, f32 *, 0x18) = (f32) M2C_FIELD(phi_r8_2, f32 *, 0x18);
                    M2C_FIELD(phi_r7_2, f32 *, 0x1C) = (f32) M2C_FIELD(phi_r8_2, f32 *, 0x1C);
                    M2C_FIELD(phi_r7_2, f32 *, 0x20) = (f32) lbl_80387A98;
                    M2C_FIELD(phi_r7_2, f32 *, 0x24) = (f32) lbl_80387A98;
                    M2C_FIELD(phi_r7_2, s32 *, 0x28) = 0;
                    M2C_FIELD(phi_r7_2, s32 *, 0x2C) = 4;
                    M2C_FIELD(phi_r7_2, f32 *, 0x30) = (f32) lbl_80387A98;
                    M2C_FIELD(phi_r7_2, f32 *, 0x34) = (f32) lbl_80387A98;
                    M2C_FIELD(phi_r7_2, f32 *, 0x38) = (f32) lbl_80387A98;
                    M2C_FIELD(phi_r7_2, f32 *, 0x3C) = (f32) lbl_80387A98;
                    M2C_FIELD(phi_r7_2, u32 *, 0x40) = arg3;
                    temp_ctr_2 = phi_ctr_2 - 1;
                    phi_r8_2 += 0x20;
                    phi_r7_2 += 0x50;
                    phi_ctr_2 = temp_ctr_2;
                } while (temp_ctr_2 != 0);
            }
        }
        M2C_FIELD(temp_r3, u32 (**)(s32), 0x2C) = (unsigned int (*)(int)) (fn_80058F50);
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
    }
    return temp_r3;
}
