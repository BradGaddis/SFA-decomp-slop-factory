#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80260458;
extern s32 lbl_8038645C;
extern const f32 lbl_8038A910;

s32 fn_801273AC(void) {
    return lbl_8038645C;
}

u32 fn_801273B4(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    f32 temp_f1;
    s32 temp_cr0_gt;
    s32 temp_ctr;
    u8 *phi_r7;
    s32 phi_ctr;

    temp_cr0_gt = (s32) M2C_FIELD(&lbl_80260458, s32 *, 0x10) > 0;
    if (temp_cr0_gt == 0) {
        return 0U;
    }
    phi_r7 = M2C_FIELD(&lbl_80260458, void **, 8);
    phi_ctr = M2C_FIELD(&lbl_80260458, s32 *, 0x10);
    if (temp_cr0_gt != 0) {
loop_3:
        if ((u32) M2C_FIELD(phi_r7, u32 *, 0x14) == arg3) {
            M2C_FIELD(arg0, f32 *, 0) = (f32) M2C_FIELD(phi_r7, f32 *, 0);
            M2C_FIELD(arg0, f32 *, 4) = (f32) M2C_FIELD(phi_r7, f32 *, 4);
            M2C_FIELD(arg0, f32 *, 8) = (f32) M2C_FIELD(phi_r7, f32 *, 8);
            M2C_FIELD(arg1, M2C_UNK *, 0) = (f32)(u32) M2C_FIELD(phi_r7, u8 ***, 0xC);
            temp_f1 = M2C_FIELD(arg1, M2C_UNK *, 0);
            if (temp_f1 < lbl_8038A910) {
                M2C_FIELD(arg1, M2C_UNK *, 0) = (f32) -temp_f1;
            }
            M2C_FIELD(arg2, M2C_UNK *, 0) = (f32)(u32) M2C_FIELD(phi_r7, u8 ***, 0x10);
            return 1U;
        }
        temp_ctr = phi_ctr - 1;
        phi_r7 += 0x18;
        phi_ctr = temp_ctr;
        if (temp_ctr == 0) {
            /* Duplicate return node #8. Try simplifying control flow for better match */
            return 0U;
        }
        goto loop_3;
    }
    return 0U;
}

u32 fn_80127440(u32 arg0, u32 arg1) {
    s32 temp_cr0_gt;
    s32 temp_ctr;
    u8 *phi_r5;
    s32 phi_ctr;

    temp_cr0_gt = (s32) M2C_FIELD(&lbl_80260458, s32 *, 0xC) > 0;
    if (temp_cr0_gt == 0) {
        return 0U;
    }
    phi_r5 = M2C_FIELD(&lbl_80260458, void **, 4);
    phi_ctr = M2C_FIELD(&lbl_80260458, s32 *, 0xC);
    if (temp_cr0_gt != 0) {
loop_3:
        if ((u32) M2C_FIELD(phi_r5, u32 *, 0xC) == arg1) {
            M2C_FIELD(arg0, f32 *, 0) = (f32) M2C_FIELD(phi_r5, f32 *, 0);
            M2C_FIELD(arg0, f32 *, 4) = (f32) M2C_FIELD(phi_r5, f32 *, 4);
            M2C_FIELD(arg0, f32 *, 8) = (f32) M2C_FIELD(phi_r5, f32 *, 8);
            return 1U;
        }
        temp_ctr = phi_ctr - 1;
        phi_r5 += 0x10;
        *((s32 *) &phi_ctr) = temp_ctr;
        if (temp_ctr == 0) {
            /* Duplicate return node #6. Try simplifying control flow for better match */
            return 0U;
        }
        goto loop_3;
    }
    return 0U;
}
