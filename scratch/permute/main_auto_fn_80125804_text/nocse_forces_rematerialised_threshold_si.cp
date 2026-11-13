#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80014E84(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015D214(M2C_UNK);
extern "C" M2C_UNK fn_8015D840(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8017FBE4(M2C_UNK, M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_802A2B50;
__declspec(section ".data") extern M2C_UNK lbl_802DD420;
extern "C" const f32 lbl_8038A8B0;
extern "C" const f32 lbl_8038A8B4;
extern "C" const f32 lbl_8038A8B8;
extern "C" f32 lbl_8038A8BC;

extern "C" void fn_80125804(u32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    u8 sp_frame[64] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame + 0x0))
#define arg_sp10 (*(M2C_UNK *)(sp_frame + 0x10))

    f32 temp_f1;
    s32 temp_ctr;
    s32 temp_ctr_2;
    s32 temp_ctr_3;
    s32 temp_r0;
    u32 temp_r3;
    u8 *phi_r7;
    M2C_UNK *phi_r6;
    s32 phi_r5;
    f32 phi_f0;
    s32 phi_ctr;
    u8 *phi_r4;
    M2C_UNK *phi_r5_2;
    s32 phi_r6_2;
    f32 phi_f0_2;
    f32 phi_f0_3;
    f32 phi_f0_4;
    f32 phi_f0_5;
    s32 phi_ctr_2;
    u8 *phi_r7_2;
    M2C_UNK *phi_r6_3;
    s32 phi_r5_3;
    f32 phi_f0_6;
    s32 phi_ctr_3;

    if (arg0 != 0) {
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x30);
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        keep the source, add -opt nocse so lbl_8038A8B0 is reloaded per chain {
            temp_r0 = M2C_FIELD(arg0, u8 *, 0x44) & 0xF;
            switch (temp_r0) {                      /* irregular */
            case 0:
                phi_r7 = (unsigned char *) ((void *) arg0);
                phi_r6 = &lbl_802DD420;
                phi_r5 = 0;
                phi_ctr = 3;
                do {
                    M2C_FIELD(phi_r6, f32 *, 0) = (f32) M2C_FIELD(phi_r7, f32 *, 0);
                    M2C_FIELD(phi_r6, f32 *, 4) = (f32) M2C_FIELD(phi_r7, f32 *, 4);
                    M2C_FIELD(phi_r6, f32 *, 8) = (f32) M2C_FIELD(phi_r7, f32 *, 8);
                    M2C_FIELD(phi_r6, f32 *, 0x10) = (f32) ((f32) M2C_FIELD(arg0, u8 *, 0x40) / lbl_8038A8B4);
                    M2C_FIELD(phi_r6, f32 *, 0x14) = (f32) ((f32) M2C_FIELD(arg0, u8 *, 0x41) / lbl_8038A8B4);
                    M2C_FIELD(phi_r6, f32 *, 0x18) = (f32) ((f32) M2C_FIELD(arg0, u8 *, 0x42) / lbl_8038A8B4);
                    if (phi_r5 == 1) {
                        phi_f0 = ((f32) M2C_FIELD(arg0, u8 *, 0x43) / lbl_8038A8B4) * (temp_f1 / M2C_FIELD(arg0, f32 *, 0x38));
                    } else {
                        phi_f0 = lbl_8038A8B0;
                    }
                    M2C_FIELD(phi_r6, f32 *, 0x1C) = phi_f0;
                    temp_ctr = phi_ctr - 1;
                    phi_r7 += 0xC;
                    phi_r6 += 0x20;
                    phi_r5 += 1;
                    phi_ctr = temp_ctr;
                } while (temp_ctr != 0);
                if (M2C_FIELD(arg0, u8 *, 0x44) & 0x40) {
                    M2C_FIELD(&lbl_802DD420, f32 *, 0) = (f32) lbl_8038A8B0;
                    M2C_FIELD(&lbl_802DD420, f32 *, 4) = (f32) lbl_8038A8B0;
                    M2C_FIELD(&lbl_802DD420, f32 *, 8) = (f32) lbl_8038A8B0;
                }
                break;
            case 1:
                phi_r7_2 = (unsigned char *) ((void *) arg0);
                phi_r6_3 = &lbl_802DD420;
                phi_r5_3 = 0;
                phi_ctr_3 = 3;
                do {
                    M2C_FIELD(phi_r6_3, f32 *, 0) = (f32) M2C_FIELD(phi_r7_2, f32 *, 0);
                    M2C_FIELD(phi_r6_3, f32 *, 4) = (f32) M2C_FIELD(phi_r7_2, f32 *, 4);
                    M2C_FIELD(phi_r6_3, f32 *, 8) = (f32) M2C_FIELD(phi_r7_2, f32 *, 8);
                    M2C_FIELD(phi_r6_3, f32 *, 0x10) = (f32) ((f32) M2C_FIELD(arg0, u8 *, 0x40) / lbl_8038A8B4);
                    M2C_FIELD(phi_r6_3, f32 *, 0x14) = (f32) ((f32) M2C_FIELD(arg0, u8 *, 0x41) / lbl_8038A8B4);
                    M2C_FIELD(phi_r6_3, f32 *, 0x18) = (f32) ((f32) M2C_FIELD(arg0, u8 *, 0x42) / lbl_8038A8B4);
                    if (phi_r5_3 == 1) {
                        phi_f0_6 = ((f32) M2C_FIELD(arg0, u8 *, 0x43) / lbl_8038A8B4) * (temp_f1 / M2C_FIELD(arg0, f32 *, 0x38));
                    } else {
                        phi_f0_6 = lbl_8038A8B0;
                    }
                    M2C_FIELD(phi_r6_3, f32 *, 0x1C) = phi_f0_6;
                    temp_ctr_2 = phi_ctr_3 - 1;
                    phi_r7_2 += 0xC;
                    phi_r6_3 += 0x20;
                    phi_r5_3 += 1;
                    phi_ctr_3 = temp_ctr_2;
                } while (temp_ctr_2 != 0);
                if (M2C_FIELD(arg0, u8 *, 0x44) & 0x40) {
                    M2C_FIELD(&lbl_802DD420, f32 *, 0) = (f32) lbl_8038A8B0;
                    M2C_FIELD(&lbl_802DD420, f32 *, 4) = (f32) lbl_8038A8B0;
                    M2C_FIELD(&lbl_802DD420, f32 *, 8) = (f32) lbl_8038A8B0;
                }
                break;
            default:
                phi_r4 = (unsigned char *) ((void *) arg0);
                phi_r5_2 = &lbl_802DD420;
                phi_r6_2 = 0;
                phi_ctr_2 = 3;
                do {
                    M2C_FIELD(phi_r5_2, f32 *, 0) = (f32) M2C_FIELD(phi_r4, f32 *, 0);
                    M2C_FIELD(phi_r5_2, f32 *, 4) = (f32) M2C_FIELD(phi_r4, f32 *, 4);
                    M2C_FIELD(phi_r5_2, f32 *, 8) = (f32) M2C_FIELD(phi_r4, f32 *, 8);
                    if (phi_r6_2 == 0) {
                        phi_f0_2 = lbl_8038A8B8;
                    } else {
                        phi_f0_2 = lbl_8038A8BC;
                    }
                    M2C_FIELD(phi_r5_2, f32 *, 0x10) = phi_f0_2;
                    if (phi_r6_2 == 1) {
                        phi_f0_3 = lbl_8038A8B8;
                    } else {
                        phi_f0_3 = lbl_8038A8BC;
                    }
                    M2C_FIELD(phi_r5_2, f32 *, 0x14) = phi_f0_3;
                    if (phi_r6_2 == 2) {
                        phi_f0_4 = lbl_8038A8B8;
                    } else {
                        phi_f0_4 = lbl_8038A8BC;
                    }
                    M2C_FIELD(phi_r5_2, f32 *, 0x18) = phi_f0_4;
                    if (phi_r6_2 == 1) {
                        phi_f0_5 = ((f32) M2C_FIELD(arg0, u8 *, 0x43) / lbl_8038A8B4) * (temp_f1 / M2C_FIELD(arg0, f32 *, 0x38));
                    } else {
                        phi_f0_5 = lbl_8038A8B0;
                    }
                    M2C_FIELD(phi_r5_2, f32 *, 0x1C) = phi_f0_5;
                    temp_ctr_3 = phi_ctr_2 - 1;
                    phi_r4 += 0xC;
                    phi_r5_2 += 0x20;
                    phi_r6_2 += 1;
                    phi_ctr_2 = temp_ctr_3;
                } while (temp_ctr_3 != 0);
                if (M2C_FIELD(arg0, u8 *, 0x44) & 0x40) {
                    M2C_FIELD(&lbl_802DD420, f32 *, 0) = (f32) lbl_8038A8B0;
                    M2C_FIELD(&lbl_802DD420, f32 *, 4) = (f32) lbl_8038A8B0;
                    M2C_FIELD(&lbl_802DD420, f32 *, 8) = (f32) lbl_8038A8B0;
                }
                break;
            }
            temp_r3 = M2C_FIELD(arg0, u32 *, 0x24);
            if (temp_r3 != 0U) {
                fn_8015D214((s32) temp_r3);
            } else {
                fn_80014E84((u32) &arg_sp10, arg0 + 0x28, 4U, (u32) &lbl_802A2B50);
                fn_8015D214((s32) &arg_sp10);
            }
            if (M2C_FIELD(arg0, u8 *, 0x44) & 0x40) {
                fn_8015D840(M2C_ERROR(/* Read from unset register $r3 */), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
            }
            fn_8017FBE4((s32) &lbl_802DD420, 3, 0);
        }
    }
}
