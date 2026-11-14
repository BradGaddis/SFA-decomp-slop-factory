#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800C3AB8(M2C_UNK);
extern "C" M2C_UNK fn_800C3AF8(M2C_UNK);

extern "C" void *lbl_80386068;
extern "C" u8 *lbl_80386118;
extern "C" s32 lbl_80386124;
extern "C" const f32 lbl_80388FE8;

extern "C" u32 fn_800B44B4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6) {
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r3_2;
    u32 b0;
    void **temp_r9;
    u8 phi_r3;
    u32 phi_r6;
    void *temp_r4;
    void *temp_r4_2;
    void *temp_r4_3;
    s32 phi_r8;
    s32 phi_r7;
    void *temp_r3;
    void *temp_r31;
    u8 *phi_r5;
    u32 phi_r3_2;
    void **phi_r9;

    temp_r31 = lbl_80386118;
    phi_r3_2 = arg0;
    if (temp_r31 != NULL) {
        temp_r3 = M2C_FIELD(temp_r31, void **, 0x4C);
        if (temp_r3 != NULL) {
            temp_r0 = M2C_FIELD(temp_r3, u8 *, 0xD);
            if ((temp_r0 != 5) && (temp_r0 != 0)) {
                M2C_FIELD(temp_r31, f32 *, 0x6C) = (f32) lbl_80388FE8;
                if (fn_800C3AB8(M2C_FIELD(lbl_80386068, s32 *, 0x3C)) == 0U) {
                    fn_800C3AF8(M2C_FIELD(lbl_80386068, s32 *, 0x3C));
                }
                temp_r4 = M2C_FIELD(temp_r31, void **, 0x4C);
                temp_r0_2 = M2C_FIELD(temp_r4, u8 *, 0xD);
                if ((temp_r0_2 != 5) && (temp_r0_2 != 0)) {
                    temp_r3_2 = M2C_FIELD(temp_r4, u8 *, 0xE);
                    if (temp_r3_2 < 0xFFU) {
                        M2C_FIELD(temp_r4, u8 *, 0xE) = (u8) (temp_r3_2 + 1);
                    }
                }
                temp_r4_2 = M2C_FIELD(temp_r31, void **, 0x4C);
                M2C_FIELD(temp_r4_2, f32 *, 0x18) = (f32) (s8) M2C_FIELD(temp_r4_2, u8 *, 0xC);
                M2C_FIELD(M2C_FIELD(temp_r31, void **, 0x4C), u8 *, 0xD) = 4U;
            }
        }
        temp_r4_3 = M2C_FIELD(temp_r31, void **, 0x4C);
        if (temp_r4_3 != NULL) {
            phi_r3 = 0U;
            if ((s8) M2C_FIELD(temp_r4_3, u8 *, 0xC) == -1) {
                phi_r3 = 5U;
            }
            M2C_FIELD(temp_r4_3, u8 *, 0xD) = phi_r3;
            M2C_FIELD(temp_r31, void **, 0x4C) = NULL;
        }
        M2C_FIELD(temp_r31, f32 *, 0x3C) = (f32) lbl_80388FE8;
        M2C_FIELD(temp_r31, s16 *, 0x38) = 0;
        if ((a = (s32) lbl_80386124;   /* once, before the first call that uses it */ != 0) && ((void *) lbl_80386118 != NULL)) {
            temp_r9 = (void **) (lbl_80386118 + 0x40);
            phi_r9 = temp_r9;
            if (temp_r9 != NULL) {
                lbl_80386124 = 0;
                phi_r7 = 0;
                phi_r8 = 0;
loop_26:
                if (phi_r7 < (s32) M2C_FIELD(lbl_80386118, u8 *, 0x68)) {
                    phi_r6 = 0U;
                    phi_r5 = (unsigned char *) (*phi_r9);
loop_24:
                    if (phi_r6 < (u32) *(phi_r8 + (lbl_80386118 + 0x58))) {
                        if ((s32) M2C_FIELD(phi_r5, u8 *, 0xD) != 1) {

                        } else {
                            M2C_FIELD(phi_r5, u8 *, 0xD) = 0U;
                        }
                        phi_r6 += 1;
                        phi_r5 += 0x20;
                        goto loop_24;
                    }
                    phi_r7 += 1;
                    phi_r8 += 4;
                    phi_r9 += 4;
                    goto loop_26;
                }
            }
        }
        phi_r3_2 = (u32) lbl_80386118;
        if ((void *) lbl_80386118 != NULL) {
            M2C_FIELD(lbl_80386118, s32 *, 0x388) = 1;
        }
    }
    return phi_r3_2;
}
