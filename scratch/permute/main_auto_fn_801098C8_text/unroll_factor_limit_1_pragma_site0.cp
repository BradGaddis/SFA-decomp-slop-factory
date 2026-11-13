#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80109524(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

__declspec(section ".data") extern f32 lbl_8025EB40;
__declspec(section ".data") extern f32 lbl_8025EB7C;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern "C" f32 lbl_80385B00;
extern "C" f32 lbl_80385B08;
extern "C" const f32 lbl_8038A030;
extern "C" const f32 lbl_8038A068;
extern "C" const f32 lbl_8038A06C;
extern "C" const f32 lbl_8038A070;

extern "C" u32 fn_801098C8(u32 arg0) {
    f32 temp_f1;
    f32 temp_f1_2;
    s32 temp_ctr;
    s32 temp_ctr_2;
    s32 temp_r0;
    s32 temp_r29;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    u8 *phi_r31;
    u32 phi_r29;
    u8 *phi_r5;
    f32 *phi_r6;
    s32 phi_r7;
    s32 phi_ctr;
    u8 *phi_r5_2;
    f32 *phi_r6_2;
    s32 phi_r7_2;
    s32 phi_ctr_2;
    u32 phi_r3;

    phi_r3 = arg0;
    if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1)) {
        phi_r31 = (unsigned char *) ((void *) arg0);
        phi_r29 = 0U;
        do {
            if ((s32) M2C_FIELD(phi_r31, s32 *, 0x1E0) > -1) {
                temp_r0 = M2C_FIELD(phi_r31, s32 *, 0x1E8);
                switch (temp_r0) {                  /* irregular */
                case 0:
                    fn_80109524(arg0, phi_r29, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */));
                    temp_r3 = M2C_FIELD(phi_r31, s32 *, 0x1E8);
                    M2C_FIELD(phi_r31, s32 *, 0x1E8) = (s32) (temp_r3 + 1);
                    phi_r3 = (u32) temp_r3;
                    /* fallthrough */
                case 1:
                    M2C_FIELD(phi_r31, f32 *, 0x1EC) = (f32) (M2C_FIELD(phi_r31, f32 *, 0x1EC) + lbl_80385B08);
                    if (M2C_FIELD(phi_r31, f32 *, 0x1EC) > lbl_8038A068) {
                        M2C_FIELD(phi_r31, f32 *, 0x1EC) = (f32) lbl_8038A030;
                        temp_r3_2 = M2C_FIELD(phi_r31, s32 *, 0x1E8);
                        M2C_FIELD(phi_r31, s32 *, 0x1E8) = (s32) (temp_r3_2 + 1);
                        phi_r3 = (u32) temp_r3_2;
                    }
                    break;
                case 2:
                    phi_r5_2 = phi_r31;
                    phi_r6_2 = &lbl_8025EB7C;
                    phi_r7_2 = 0;
                    phi_ctr_2 = 5;
                    phi_r3 = 1U;
                    do {
                        M2C_FIELD(phi_r5_2, f32 *, 0x1F4) = (f32) ((lbl_8038A06C * lbl_80385B00) + M2C_FIELD(phi_r5_2, f32 *, 0x1F4));
                        temp_f1 = *phi_r6_2;
                        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                        if (M2C_FIELD(phi_r5_2, f32 *, 0x1F4) == temp_f1) {
                            M2C_FIELD(phi_r5_2, f32 *, 0x1F4) = temp_f1;
                            M2C_FIELD(phi_r31, u32 *, 0x1F0) = (u32) (M2C_FIELD(phi_r31, u32 *, 0x1F0) | (1 << phi_r7_2));
                        }
                        temp_ctr = phi_ctr_2 - 1;
                        phi_r5_2 += 4;
                        phi_r6_2 += 4;
                        phi_r7_2 += 1;
                        phi_ctr_2 = temp_ctr;
                    } while (temp_ctr != 0);
                    if ((u32) M2C_FIELD(phi_r31, u32 *, 0x1F0) == 0x1F) {
                        M2C_FIELD(phi_r31, u32 *, 0x1F0) = 0U;
                        temp_r3_3 = M2C_FIELD(phi_r31, s32 *, 0x1E8);
                        M2C_FIELD(phi_r31, s32 *, 0x1E8) = (s32) (temp_r3_3 + 1);
                        phi_r3 = (u32) temp_r3_3;
                    }
                    break;
                case 3:
                    M2C_FIELD(phi_r31, f32 *, 0x1EC) = (f32) (M2C_FIELD(phi_r31, f32 *, 0x1EC) + lbl_80385B08);
                    if (M2C_FIELD(phi_r31, f32 *, 0x1EC) > lbl_8038A070) {
                        M2C_FIELD(phi_r31, f32 *, 0x1EC) = (f32) lbl_8038A030;
                        temp_r3_4 = M2C_FIELD(phi_r31, s32 *, 0x1E8);
                        M2C_FIELD(phi_r31, s32 *, 0x1E8) = (s32) (temp_r3_4 + 1);
                        phi_r3 = (u32) temp_r3_4;
                    }
                    break;
                case 4:
                    phi_r5 = phi_r31;
                    phi_r6 = &lbl_8025EB40;
                    phi_r7 = 0;
                    phi_ctr = 5;
                    phi_r3 = 1U;
                    do {
                        M2C_FIELD(phi_r5, f32 *, 0x1F4) = (f32) -((lbl_8038A06C * lbl_80385B00) - M2C_FIELD(phi_r5, f32 *, 0x1F4));
                        temp_f1_2 = *phi_r6;
                        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                        if (M2C_FIELD(phi_r5, f32 *, 0x1F4) == temp_f1_2) {
                            M2C_FIELD(phi_r5, f32 *, 0x1F4) = temp_f1_2;
                            M2C_FIELD(phi_r31, u32 *, 0x1F0) = (u32) (M2C_FIELD(phi_r31, u32 *, 0x1F0) | (1 << phi_r7));
                        }
                        temp_ctr_2 = phi_ctr - 1;
                        phi_r5 += 4;
                        phi_r6 += 4;
                        phi_r7 += 1;
                        phi_ctr = temp_ctr_2;
                    } while (temp_ctr_2 != 0);
                    if ((u32) M2C_FIELD(phi_r31, u32 *, 0x1F0) == 0x1F) {
                        M2C_FIELD(phi_r31, u32 *, 0x1F0) = 0U;
                        M2C_FIELD(phi_r31, s32 *, 0x1E8) = 0;
                        M2C_FIELD(phi_r31, s32 *, 0x1E0) = -1;
                        M2C_FIELD(phi_r31, s32 *, 0x1E4) = -1;
                        phi_r3 = 0U;
                    }
                    break;
                }
            }
            temp_r29 = phi_r29 + 1;
            phi_r31 += 0x50;
            phi_r29 = (u32) temp_r29;
        } while (temp_r29 < 3);
    }
    return phi_r3;
}
