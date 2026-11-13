#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern s32 fn_11_33EB8();                      /* extern */
extern M2C_UNK fn_11_34440();
extern M2C_UNK fn_11_35BA4();                /* extern */
extern s32 fn_11_35C78();             /* extern */
extern M2C_UNK lbl_802A2B60;
extern u32 lbl_80386450;

s32 fn_11_3BD3C(u32 arg0, u8 * __restrict arg1) {
    u8 *self = arg1;
    s16 temp_r0;
    s32 temp_cr0_eq;
    s32 temp_cr0_eq_2;
    u8 temp_r4;
    void *temp_r3;
    s32 phi_r3;
    s32 phi_r28;
    u8 *phi_r29;
    s32 phi_r27;
    s32 phi_r26;

    if ((u32) lbl_80386450 == 0U) {
        return 1;
    }
    temp_cr0_eq = (!self);
    if (temp_cr0_eq) {
        return 1;
    }
    if (temp_cr0_eq) {
        phi_r3 = 1;
    } else if (M2C_FIELD(fn_11_34440(M2C_FIELD(self, u8 *, 0xE), M2C_FIELD(self, s16 *, 0xA)), u8 *, 6) & 1) {
        M2C_FIELD(self, u8 *, 1) = (u8) (M2C_FIELD(self, u8 *, 1) | 1);
        phi_r3 = -1;
    } else {
        phi_r3 = 1;
    }
    if (phi_r3 < 0) {
        return -1;
    }
    temp_r4 = M2C_FIELD(self, u8 *, 0xF);
    if (((s8) temp_r4 != 0) && ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) >= (s8) temp_r4)) {
        return -1;
    }
    if (arg0 == 0U) {
        return 1;
    }
    phi_r29 = self + 0x20;
    if ((s16) M2C_FIELD(self, s16 *, 2) == 0) {
        return 1;
    }
    phi_r28 = 0;
loop_38:
    if (phi_r28 >= (s16) M2C_FIELD(self, s16 *, 2)) {
        return 1;
    }
    if ((s16) M2C_FIELD(phi_r29, s16 *, 0) == 0x40) {
        temp_r0 = M2C_FIELD(phi_r29, s16 *, 2);
        if (temp_r0 != 1) {
            if ((temp_r0 < 1) != 0) {
                if (temp_r0 < 0) {
                    goto block_37;
                }
                if (fn_11_35C78(arg0, (s8) M2C_FIELD(phi_r29, u8 *, 7), M2C_FIELD(phi_r29, s16 *, 0x18), M2C_FIELD(phi_r29, s32 *, 8), (s8) M2C_FIELD(phi_r29, u8 *, 0xC)) == 1) {
                    fn_11_35BA4(phi_r29, self);
                    M2C_FIELD(self, u8 *, 1) = (u8) (M2C_FIELD(self, u8 *, 1) | 1);
                    return -1;
                }
                goto block_37;
            }
            goto block_37;
        }
        phi_r27 = 0;
        phi_r26 = 0;
loop_27:
        if (fn_11_33EB8(M2C_FIELD(self, u8 *, 0xE), M2C_FIELD(phi_r29, s32 *, 0x14), phi_r27) >= 0) {
            temp_r3 = (void *) (fn_11_34440(M2C_FIELD(self, u8 *, 0xE)));
            temp_cr0_eq_2 = (M2C_FIELD(temp_r3, u8 *, 4) & 4) == 0;
            if (temp_cr0_eq_2 != 0) {
                return 1;
            }
            if (((temp_cr0_eq_2 == 0)) && ((M2C_FIELD(temp_r3, s16 *, 0) + (s8) M2C_FIELD(temp_r3, u8 *, 0xA)) == 0)) {
                phi_r26 += 1;
            }
            phi_r27 += 1;
            goto loop_27;
        }
        if ((phi_r27 != 0) && (phi_r27 == phi_r26)) {
            fn_11_35BA4(phi_r29, self);
            return -1;
        }
        goto block_37;
    }
block_37:
    phi_r28 += 1;
    phi_r29 += 0x20;
    goto loop_38;
}
