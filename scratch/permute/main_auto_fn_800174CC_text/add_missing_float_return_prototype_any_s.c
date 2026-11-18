#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8029B008;
__declspec(section ".data") extern M2C_UNK lbl_8029B148;
extern s32 lbl_80385BDC;
extern s32 lbl_80385BE4;
extern s32 lbl_80385BE8;
extern s32 lbl_80385BEC;
extern s16 lbl_80385BF4;
extern u16 lbl_80385BF6;
extern u8 *lbl_80385BF8;

extern void *memcpy(...);
s32 fn_800174CC(s32 arg0) {
    M2C_UNK sp8;
    M2C_UNK *temp_r10;
    s32 temp_ctr_2;
    s32 temp_r3_2;
    s32 temp_r3_4;
    s32 temp_r3_5;
    s32 temp_r4;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r8;
    u16 temp_r6;
    u32 temp_ctr;
    u32 temp_r0;
    u32 temp_ret;
    u32 temp_ret_2;
    void *temp_r28;
    void *temp_r3;
    void *temp_r3_3;
    u8 *temp_r7;
    void *temp_r9;
    s32 phi_r28_2;
    void *temp_r9_3;
    void *temp_r9_4;
    void *temp_r9_5;
    s32 phi_r28;
    void *temp_r9_2;
    s32 phi_r28_3;
    s32 phi_r8;
    M2C_UNK *phi_r10;
    u32 phi_ctr;
    s32 phi_r8_2;
    M2C_UNK *phi_r10_2;
    s32 phi_ctr_2;
    s32 phi_r3;
    s32 phi_r3_2;
    s32 phi_r3_3;

    u8 *sp1C;
    u8 *sp40;
    if ((s32) lbl_80385BEC <= 0) {
        return -1;
    }
    temp_r28 = (void *) (lbl_80385BE4 + lbl_80385BDC);
    fn_8001A598(arg0, &sp8);
    if ((u32) sp40 == 3) {
        if ((s16) !lbl_80385BF4) {
            DCFlushRange(temp_r28, sp1C);
            temp_r7 = (unsigned char *) (lbl_80385BDC + lbl_80385BE4);
            M2C_FIELD(&lbl_8029B148, s32 *, 0) = (s32) M2C_FIELD(temp_r7, s32 *, 0);
            M2C_FIELD(&lbl_8029B148, u8 *, 4) = (u8) M2C_FIELD(temp_r7, u8 *, 4);
            M2C_FIELD(&lbl_8029B148, u8 *, 5) = (u8) M2C_FIELD(temp_r7, u8 *, 5);
            temp_r6 = M2C_FIELD(temp_r7, u16 *, 6);
            M2C_FIELD(&lbl_8029B148, u16 *, 6) = temp_r6;
            M2C_STRUCT_COPY(&lbl_8029B148, temp_r7, 0x18);
            lbl_80385BF6 = temp_r6;
            M2C_FIELD(&lbl_8029B148, u16 *, 6) = 1U;
            lbl_80385BF8 = temp_r7 + 0x20;
            lbl_80385BF4 = 1;
            phi_r28 = 0x10000;
            phi_r3_2 = 1;
loop_9:
            if (phi_r28 > 0) {
                if ((s16) lbl_80385BF6 > 0) {
                    temp_r3 = lbl_80385BF8 - 0x20;
                    M2C_FIELD(lbl_80385BF8, s32 *, -0x20) = (s32) M2C_FIELD(&lbl_8029B148, s32 *, 0);
                    M2C_FIELD(temp_r3, u8 *, 4) = (u8) M2C_FIELD(&lbl_8029B148, u8 *, 4);
                    M2C_FIELD(temp_r3, u8 *, 5) = (u8) M2C_FIELD(&lbl_8029B148, u8 *, 5);
                    M2C_FIELD(temp_r3, u16 *, 6) = (u16) M2C_FIELD(&lbl_8029B148, u16 *, 6);
                    M2C_STRUCT_COPY(temp_r3, &lbl_8029B148, 0x18);
                    temp_ret = fn_8017AF20((u32) temp_r3, 0U, 0U, M2C_FIELD(&lbl_8029B008, s32 *, 0) + 2);
                    temp_r3_2 = temp_ret;
                    phi_r3_2 = temp_r3_2;
                    if (temp_r3_2 == 1) {
                        lbl_80385BF6 = (s16) lbl_80385BF6 - 1;
                        temp_r5 = M2C_FIELD(lbl_80385BF8, s32 *, 0);
                        lbl_80385BF8 += temp_r5;
                        phi_r28 -= temp_r5;
                        goto loop_9;
                    }
                    fn_8001747C((*( f32 *)(void *)&(temp_ret)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    lbl_80385BE8 = 4;
                    phi_r3_2 = -1;
                }
            }
            if ((s16) lbl_80385BF6 <= 0) {
                lbl_80385BF4 = 0;
                phi_r3_2 = 0;
            }
            phi_r28_3 = phi_r3_2;
        } else {
            lbl_80385BF4 = 1;
            phi_r28_2 = 0x10000;
            phi_r3 = 1;
loop_18:
            if (phi_r28_2 > 0) {
                if ((s16) lbl_80385BF6 > 0) {
                    temp_r3_3 = lbl_80385BF8 - 0x20;
                    M2C_FIELD(lbl_80385BF8, s32 *, -0x20) = (s32) M2C_FIELD(&lbl_8029B148, s32 *, 0);
                    M2C_FIELD(temp_r3_3, u8 *, 4) = (u8) M2C_FIELD(&lbl_8029B148, u8 *, 4);
                    M2C_FIELD(temp_r3_3, u8 *, 5) = (u8) M2C_FIELD(&lbl_8029B148, u8 *, 5);
                    M2C_FIELD(temp_r3_3, u16 *, 6) = (u16) M2C_FIELD(&lbl_8029B148, u16 *, 6);
                    M2C_STRUCT_COPY(temp_r3_3, &lbl_8029B148, 0x18);
                    /* add `extern f32 fn_8017AF20(s32);` at file scope if retail shows a bare `bl` with no conversion */
                    temp_ret_2 = fn_8017AF20((u32) temp_r3_3, 0U, 0U, M2C_FIELD(&lbl_8029B008, s32 *, 0) + 2);
                    temp_r3_4 = temp_ret_2;
                    phi_r3 = temp_r3_4;
                    if (temp_r3_4 == 1) {
                        lbl_80385BF6 = (s16) lbl_80385BF6 - 1;
                        temp_r5_2 = M2C_FIELD(lbl_80385BF8, s32 *, 0);
                        lbl_80385BF8 += temp_r5_2;
                        phi_r28_2 -= temp_r5_2;
                        goto loop_18;
                    }
                    fn_8001747C((*( f32 *)(void *)&(temp_ret_2)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    lbl_80385BE8 = 4;
                    phi_r3 = -1;
                }
            }
            if ((s16) lbl_80385BF6 <= 0) {
                lbl_80385BF4 = 0;
                phi_r3 = 0;
            }
            phi_r28_3 = phi_r3;
        }
    } else {
        lbl_80385BE8 = 0x10;
        phi_r28_3 = -1;
    }
    if (phi_r28_3 < 0) {
        fn_8001A658(M2C_FIELD(&lbl_8029B008, s32 *, 0x10), ((s32)0));
        if ((s32) lbl_80385BEC > 0) {
            temp_r4 = lbl_80385BEC - 1;
            phi_r8 = 0;
            phi_r10 = &lbl_8029B008;
            phi_r8_2 = 0;
            phi_r10_2 = &lbl_8029B008;
            phi_r3_3 = temp_r4;
            if (temp_r4 > 0) {
  phi_ctr = temp_r0;
   temp_r0 = (u32) temp_r4 >> 2U;
                if (temp_r0 != 0) {
                    do {
                        temp_r9 = (u8 *)&lbl_8029B008 + ((phi_r8 + 1) * 0x14);
                        M2C_FIELD(phi_r10, s32 *, 0) = (s32) M2C_FIELD(temp_r9, s32 *, 0);
                        M2C_FIELD(phi_r10, s32 *, 4) = (s32) M2C_FIELD(temp_r9, s32 *, 4);
                        M2C_FIELD(phi_r10, s32 *, 8) = (s32) M2C_FIELD(temp_r9, s32 *, 8);
                        M2C_FIELD(phi_r10, s32 *, 0xC) = (s32) M2C_FIELD(temp_r9, s32 *, 0xC);
                        temp_r9_2 = (u8 *)&lbl_8029B008 + ((phi_r8 + 2) * 0x14);
                        M2C_FIELD(phi_r10, s32 *, 0x10) = (s32) M2C_FIELD(temp_r9, s32 *, 0x10);
                        temp_r8 = phi_r8 + 4;
                        M2C_FIELD(phi_r10, s32 *, 0x14) = (s32) M2C_FIELD(temp_r9_2, s32 *, 0);
                        M2C_FIELD(phi_r10, s32 *, 0x18) = (s32) M2C_FIELD(temp_r9_2, s32 *, 4);
                        M2C_FIELD(phi_r10, s32 *, 0x1C) = (s32) M2C_FIELD(temp_r9_2, s32 *, 8);
                        M2C_FIELD(phi_r10, s32 *, 0x20) = (s32) M2C_FIELD(temp_r9_2, s32 *, 0xC);
                        temp_r9_3 = (u8 *)&lbl_8029B008 + ((phi_r8 + 3) * 0x14);
                        M2C_FIELD(phi_r10, s32 *, 0x24) = (s32) M2C_FIELD(temp_r9_2, s32 *, 0x10);
                        M2C_FIELD(phi_r10, s32 *, 0x28) = (s32) M2C_FIELD(temp_r9_3, s32 *, 0);
                        M2C_FIELD(phi_r10, s32 *, 0x2C) = (s32) M2C_FIELD(temp_r9_3, s32 *, 4);
                        M2C_FIELD(phi_r10, s32 *, 0x30) = (s32) M2C_FIELD(temp_r9_3, s32 *, 8);
                        M2C_FIELD(phi_r10, s32 *, 0x34) = (s32) M2C_FIELD(temp_r9_3, s32 *, 0xC);
                        temp_r9_4 = (u8 *)&lbl_8029B008 + ((phi_r8 + 4) * 0x14);
                        M2C_FIELD(phi_r10, s32 *, 0x38) = (s32) M2C_FIELD(temp_r9_3, s32 *, 0x10);
                        M2C_FIELD(phi_r10, s32 *, 0x3C) = (s32) M2C_FIELD(temp_r9_4, s32 *, 0);
                        M2C_FIELD(phi_r10, s32 *, 0x40) = (s32) M2C_FIELD(temp_r9_4, s32 *, 4);
                        M2C_FIELD(phi_r10, s32 *, 0x44) = (s32) M2C_FIELD(temp_r9_4, s32 *, 8);
                        M2C_FIELD(phi_r10, s32 *, 0x48) = (s32) M2C_FIELD(temp_r9_4, s32 *, 0xC);
                        M2C_FIELD(phi_r10, s32 *, 0x4C) = (s32) M2C_FIELD(temp_r9_4, s32 *, 0x10);
                        temp_r10 = phi_r10 + 0x50;
                        temp_ctr = phi_ctr - 1;
                        phi_r8 = temp_r8;
                        phi_r10 = temp_r10;
                        phi_ctr = temp_ctr;
                        phi_r8_2 = temp_r8;
                        phi_r10_2 = temp_r10;
                    } while (temp_ctr != 0);
                    temp_r3_5 = temp_r4 & 3;
                    phi_r3_3 = temp_r3_5;
                    if (temp_r3_5 != 0) {
                        goto block_29;
                    }
                } else {
block_29:
                    phi_ctr_2 = phi_r3_3;
                    do {
                        temp_r9_5 = (u8 *)&lbl_8029B008 + ((phi_r8_2 + 1) * 0x14);
                        M2C_FIELD(phi_r10_2, s32 *, 0) = (s32) M2C_FIELD(temp_r9_5, s32 *, 0);
                        M2C_FIELD(phi_r10_2, s32 *, 4) = (s32) M2C_FIELD(temp_r9_5, s32 *, 4);
                        M2C_FIELD(phi_r10_2, s32 *, 8) = (s32) M2C_FIELD(temp_r9_5, s32 *, 8);
                        M2C_FIELD(phi_r10_2, s32 *, 0xC) = (s32) M2C_FIELD(temp_r9_5, s32 *, 0xC);
                        M2C_FIELD(phi_r10_2, s32 *, 0x10) = (s32) M2C_FIELD(temp_r9_5, s32 *, 0x10);
                        temp_ctr_2 = phi_ctr_2 - 1;
                        phi_r8_2 += 1;
                        phi_r10_2 += 0x14;
                        phi_ctr_2 = temp_ctr_2;
                    } while (temp_ctr_2 != 0);
                }
            }
            lbl_80385BEC = temp_r4;
        }
    }
    return phi_r28_3;
}
