#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800A7084(void *);
extern "C" M2C_UNK fn_800A70F4(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801EFB1C(f32, f32);

__declspec(section ".data") extern M2C_UNK lbl_802D1C40;
__declspec(section ".data") extern M2C_UNK lbl_802D1CA0;

extern "C" u32 fn_800A8534(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2) {
    s16 sp8;
    s32 __attribute__((aligned(16))) temp_r3_2;
    s32 __attribute__((aligned(16))) temp_r4;
    u32 __attribute__((aligned(16))) temp_r0;
    u32 __attribute__((aligned(16))) temp_r3;
    u32 __attribute__((aligned(16))) temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r5;
    u32 *phi_r29;
    u32 phi_r28;
    s32 phi_r3;

    phi_r3 = (s32) arg0;
    if (arg0 == 0) {
        return 0U;
    }
    M2C_FIELD(&lbl_802D1C40, f32 *, 0x20) = (f32) M2C_FIELD(&lbl_802D1CA0, f32 *, 0x18);
    M2C_FIELD(&lbl_802D1C40, f32 *, 0x24) = (f32) M2C_FIELD(&lbl_802D1CA0, f32 *, 0x1C);
    phi_r29 = (u32 *) arg0;
    phi_r28 = 0U;
loop_21:
    temp_r0 = *phi_r29;
    if (temp_r0 == 0) {
        return phi_r28;
    }
    if ((s32) temp_r0 != -1) {
  sp8 = (s16) temp_r0;
   temp_r4 = temp_r0 & 0xE0000000;
        temp_r5 = ((u32) *phi_r29 >> 0x10U) & 0x1FFF;
        if (temp_r4 != 0) {
            if (temp_r4 < 0) {
                if (temp_r4 != 0xC0000000) {
                    if (temp_r4 < 0xC0000000) {
                        phi_r3 = 0x80000000;
                        if (temp_r4 < 0x80000001) {
                            temp_r3 = fn_801EFB1C((f32) phi_r28 + (((f32) temp_r5 * M2C_FIELD(&lbl_802D1C40, f32 *, 0x20)) + (f32) (s8) M2C_FIELD(&lbl_802D1CA0, u8 *, 0x26)), M2C_FIELD(&lbl_802D1C40, f32 *, 0x20));
                            phi_r28 = temp_r3;
                            phi_r3 = (s32) temp_r3;
                        }
                    }
                } else {
                    fn_800A70F4(phi_r3, temp_r4);
                    /* add `extern f32 fn_800A7084(s32);` at file scope if retail shows a bare `bl` with no conversion */
                    temp_r3_2 = fn_800A7084(&sp8);
                    phi_r28 = (s8) M2C_FIELD(&lbl_802D1CA0, u8 *, 0x26) + (temp_r3_2 + phi_r28);
                    phi_r3 = temp_r3_2;
                }
            } else if (temp_r4 != 0x60000000) {
                if (temp_r4 < 0x60000000) {
                    if (temp_r4 != 0x20000000) {

                    } else {
                            }
                }
            } else {
                temp_r3_3 = fn_801EFB1C((f32) phi_r28 + (((f32) temp_r5 * M2C_FIELD(&lbl_802D1C40, f32 *, 0x20)) + (f32) (s8) M2C_FIELD(&lbl_802D1CA0, u8 *, 0x26)), M2C_FIELD(&lbl_802D1C40, f32 *, 0x20));
                phi_r28 = temp_r3_3;
                phi_r3 = (s32) temp_r3_3;
            }
        } else {
block_16:
            temp_r3_4 = fn_801EFB1C((f32) phi_r28 + (((f32) temp_r5 * M2C_FIELD(&lbl_802D1C40, f32 *, 0x20)) + (f32) (s8) M2C_FIELD(&lbl_802D1CA0, u8 *, 0x26)), M2C_FIELD(&lbl_802D1C40, f32 *, 0x20));
            phi_r28 = temp_r3_4;
            phi_r3 = (s32) temp_r3_4;
        }
        phi_r29 += 4;
        goto loop_21;
    }
    return phi_r28;
}
