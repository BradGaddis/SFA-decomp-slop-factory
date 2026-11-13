#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern s32 fn_11_3E944(); /* extern */
extern void fn_11_3E884();
extern M2C_UNK lbl_802A2B50;
extern M2C_UNK lbl_802B2900;
extern u8 *lbl_80386450;

s32 fn_11_3E684(s32 arg0, s32 arg1, u32 arg2, s32 arg3) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(s32 *)(sp_frame - 0xC))
#define arg_sp18 (*(s32 *)(sp_frame - 0x8))

    s32 temp_ctr;
    s32 temp_r3;
    s32 temp_r7;
    s32 temp_r7_2;
    u32 temp_r3_2;
    u32 temp_r6;
    u32 temp_r6_2;
    u8 *phi_r4;
    s32 phi_ctr;
    s32 phi_r0;
    s32 phi_r8;

    phi_r8 = 0;
    if ((arg1 == 0x19) || (arg1 == 0x1A)) {
        phi_r4 = lbl_80386450 + 0x714;
        phi_ctr = 0x10;
loop_3:
        temp_r6 = M2C_FIELD(phi_r4, u32 *, 0);
        if ((temp_r6 != 0U) || ((s32) M2C_FIELD(phi_r4, s32 *, 4) != 0)) {
            temp_r7 = M2C_FIELD(phi_r4, s32 *, 4);
            if ((temp_r7 == -1) && (temp_r6 == arg2)) {
                phi_r0 = 1;
            } else if (((u32) (temp_r6 + 0x10000) == 0xFFFF) && (temp_r7 == arg3)) {
                phi_r0 = 1;
            } else {
                temp_r6_2 = M2C_FIELD(phi_r4, u32 *, 8);
                if ((temp_r6_2 != 0U) || ((s32) M2C_FIELD(phi_r4, s32 *, 0xC) != 0)) {
                    temp_r7_2 = M2C_FIELD(phi_r4, s32 *, 0xC);
                    if ((temp_r7_2 == -1) && (temp_r6_2 == arg2)) {
                        phi_r0 = 1;
                    } else if (((u32) (temp_r6_2 + 0x10000) == 0xFFFF) && (temp_r7_2 == arg3)) {
                        phi_r0 = 1;
                    } else {
                        temp_ctr = phi_ctr - 1;
                        phi_r4 += 0x10;
                        phi_ctr = temp_ctr;
                        if (temp_ctr == 0) {
                            goto block_20;
                        }
                        goto loop_3;
                    }
                } else {
                    goto block_20;
                }
            }
        } else {
block_20:
            phi_r0 = 0;
        }
        if (phi_r0 == 0) {
            temp_r3 = fn_8001F46C(arg0, (s32) (u8) arg1);
            if (temp_r3 != 0) {
                temp_r3_2 = fn_8003D1D4((s32) &lbl_802B2900, M2C_FIELD(lbl_80386450, s32 *, 0x10C), -1, 0x50);
                if (temp_r3_2 != 0) {
                    fn_80020288((s32) temp_r3_2, 0);
                    M2C_FIELD(temp_r3_2, M2C_UNK **, 0x20) = (int *) (&fn_11_3E884);
                    M2C_FIELD(temp_r3_2, s32 *, 0x3C) = (s32) M2C_FIELD(temp_r3, u8 *, 4);
                    M2C_FIELD(temp_r3_2, s32 *, 0x40) = (s32) M2C_FIELD(temp_r3, s32 *, 0);
                    M2C_FIELD(temp_r3_2, s32 *, 0x38) = temp_r3;
                    M2C_FIELD(temp_r3_2, u32 *, 0x48) = arg2;
                    M2C_FIELD(temp_r3_2, s32 *, 0x4C) = arg3;
                }
            }
            return temp_r3;
        }
        goto block_27;
    }
    arg_sp10 = M2C_FIELD(&lbl_802A2B50, s32 *, 0);
    arg_sp14 = M2C_FIELD(&lbl_802A2B50, s32 *, 4);
    arg_sp18 = M2C_FIELD(&lbl_802A2B50, s32 *, 8);
    phi_r8 = fn_11_3E944(M2C_FIELD(lbl_80386450, s32 *, 0x10C), arg2, 3, arg1, arg0, &arg_sp10, 0);
block_27:
    return phi_r8;
}
