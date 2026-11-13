#include "types.h"

extern u8 *lbl_80386450;

u8 fn_80126758(s32 arg0) {
    if ((void *) lbl_80386450 == NULL) {
        return 0U;
    }
    return M2C_FIELD((lbl_80386450 + arg0), u8 *, 0x370);
}

u8 fn_80126778(s32 arg0) {
    if ((void *) lbl_80386450 == NULL) {
        return 0U;
    }
    return M2C_FIELD((lbl_80386450 + arg0), u8 *, 0x250);
}

u32 fn_80126798(u32 arg0, u32 arg1) {
    s32 temp_r4;
    u32 temp_r3;

    if ((s32) arg0 >= 8) {
        return 0U;
    }
    temp_r4 = arg0 * 0x18;
    if (((u32) (*(lbl_80386450 + temp_r4) + 0x10000) == 0xFFFF) || (temp_r3 = M2C_FIELD((lbl_80386450 + temp_r4), u32 *, 4), ((temp_r3 == 0) != 0))) {
        return 0U;
    }
    return temp_r3;
}

u32 fn_801267D8(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s32 temp_ctr;
    s32 temp_r0;
    s32 temp_r10;
    s32 temp_r9;
    void *temp_r7;
    u8 *phi_r8;
    s32 phi_r10;
    u8 *phi_r7;
    u8 *phi_r7_2;
    s32 phi_ctr;

    phi_r8 = lbl_80386450;
    phi_r10 = 0;
loop_1:
    if (phi_r8 != NULL) {
        if (phi_r10 >= 8) {
            phi_r7 = NULL;
        } else if (((u32) (M2C_FIELD(phi_r8, s32 *, 0) + 0x10000) != 0xFFFF) && (temp_r7 = M2C_FIELD(phi_r8, void **, 4), phi_r7 = temp_r7, ((temp_r7 == NULL) == 0))) {

        } else {
            phi_r7 = NULL;
        }
        if (phi_r7 != NULL) {
            temp_r0 = M2C_FIELD(phi_r7, s32 *, 0x14);
            if (temp_r0 != 0) {
                temp_r9 = M2C_FIELD(phi_r7, s32 *, 0x18);
                if (temp_r9 != 0) {
                    phi_r7_2 = phi_r7 + temp_r0;
                    phi_ctr = temp_r9;
                    if (temp_r9 > 0) {
loop_12:
                        if ((u32) M2C_FIELD(phi_r7_2, u32 *, 0) == arg3) {
                            M2C_FIELD(arg0, f32 *, 0) = (f32) M2C_FIELD(phi_r7_2, f32 *, 0xC);
                            M2C_FIELD(arg0, f32 *, 4) = (f32) M2C_FIELD(phi_r7_2, f32 *, 0x10);
                            M2C_FIELD(arg0, f32 *, 8) = (f32) M2C_FIELD(phi_r7_2, f32 *, 0x14);
                            if (arg1 != 0) {
                                M2C_FIELD(arg1, M2C_UNK *, 0) = (f32)(u32) M2C_FIELD(phi_r7_2, u8 ***, 0x18);
                            }
                            if (arg2 != 0) {
                                M2C_FIELD(arg2, M2C_UNK *, 0) = (f32)(u32) M2C_FIELD(phi_r7_2, u8 ***, 0x1C);
                                return arg0;
                            }
                            /* Duplicate return node #21. Try simplifying control flow for better match */
                            return arg0;
                        }
                        temp_ctr = phi_ctr - 1;
                        phi_r7_2 += 0x20;
                        phi_ctr = temp_ctr;
                        if (temp_ctr == 0) {
                            goto block_18;
                        }
                        goto loop_12;
                    }
                }
            }
        }
block_18:
        temp_r10 = phi_r10 + 1;
        phi_r8 += 0x18;
        phi_r10 = temp_r10;
        if (temp_r10 >= 8) {
            return arg0;
        }
        goto loop_1;
    }
    return arg0;
}
