#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

__declspec(section ".data") extern M2C_UNK lbl_80215148;
extern "C" f32 lbl_80389800;
extern "C" s32 lbl_8038B6D0;
extern "C" u16 lbl_8038B6D4;

extern "C" u32 fn_800EB9AC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, f32 farg0) {
    s32 sp18;
    s32 sp14;
    f32 sp10;
    u16 spC;
    s32 sp8;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r10;
    u8 temp_r11;
    u8 temp_r4;
    u8 temp_r4_2;
    u8 temp_r4_3;
    u8 temp_r4_4;
    u8 temp_r4_5;
    u8 temp_r4_7;
    void *temp_r10_2;
    void *temp_r11_2;
    void *temp_r4_6;
    void *temp_r5;
    s32 phi_r9;
    u8 *phi_r10;
    s32 phi_r10_2;
    u32 phi_r0;
    f32 *phi_r4;
    s32 phi_r10_3;
    f32 *phi_r10_4;
    f32 *phi_r10_5;
    u32 phi_r0_2;
    s32 *phi_r5;
    s32 phi_r4_2;
    s32 *phi_r4_3;
    s32 *phi_r4_4;
    u32 phi_r0_3;
    s32 phi_r4_5;
    u32 phi_r0_4;
    s32 phi_r4_6;
    u32 phi_r0_5;
    s32 phi_r5_2;
    u32 phi_r0_6;
    s32 phi_r4_7;
    s32 phi_r5_3;
    u32 phi_r0_7;
    s32 phi_r3;

    temp_r0 = M2C_FIELD(arg0, u8 *, 0x48);
    phi_r4 = (f32 *) arg1;
    phi_r5 = (s32 *) arg2;
    if (temp_r0 != 0) {
        phi_r10 = (unsigned char *) (arg0 + ((temp_r0 * 4) & 0x3FC));
    } else {
        phi_r10 = (u8 *) 0;
    }
    temp_r11 = M2C_FIELD(arg0, u8 *, 0x3B);
    phi_r9 = 0;
loop_5:
    if ((phi_r9 < (s32) temp_r11) && ((u8) *phi_r10 != 0)) {
        phi_r9 += 1;
        phi_r10 += 1;
        goto loop_5;
    }
    if (phi_r9 == (s32) temp_r11) {
        return -1U;
    }
    M2C_FIELD(arg0, u8 *, 0x3C) = (u8) (M2C_FIELD(arg0, u8 *, 0x3C) + 1);
    temp_r0_2 = M2C_FIELD(arg0, u8 *, 0x48);
    if (temp_r0_2 != 0) {
        phi_r10_2 = arg0 + ((temp_r0_2 * 4) & 0x3FC);
    } else {
        phi_r10_2 = 0;
    }
    M2C_FIELD(phi_r10_2 + phi_r9, M2C_UNK *, 0) = 0xFF;
    if ((u8) M2C_FIELD(arg0, u8 *, 0x3A) == 0) {
        sp10 = M2C_FIELD(&lbl_80215148, f32 *, 0);
        sp14 = M2C_FIELD(&lbl_80215148, s32 *, 4);
        sp18 = M2C_FIELD(&lbl_80215148, s32 *, 8);
        sp8 = lbl_8038B6D0;
        spC = lbl_8038B6D4;
        temp_r10 = M2C_FIELD(arg0, u8 *, 0x49);
        if (temp_r10 != 0) {
            phi_r0 = arg0 + ((temp_r10 * 4) & 0x3FC);
        } else {
            phi_r0 = 0U;
        }
        if (phi_r0 != 0U) {
            if (temp_r10 != 0) {
                phi_r10_3 = arg0 + ((temp_r10 * 4) & 0x3FC);
            } else {
                phi_r10_3 = 0;
            }
            temp_r11_2 = (void *) (phi_r10_3 + (phi_r9 * 0xC));
            if (arg1 != 0) {
                phi_r10_5 = (f32 *) arg1;
            } else {
                phi_r10_5 = &sp10;
            }
            if (arg1 != 0) {
                phi_r10_4 = (f32 *) arg1;
            } else {
                phi_r10_4 = &sp10;
            }
            if (arg1 != 0) {

            } else {
                phi_r4 = &sp10;
            }
            M2C_FIELD(temp_r11_2, f32 *, 0) = (f32) *phi_r4;
            M2C_FIELD(temp_r11_2, f32 *, 4) = (f32) M2C_FIELD(phi_r10_4, f32 *, 4);
            if (M2C_FIELD(temp_r11_2, f32 *, 4)) M2C_FIELD(temp_r11_2, f32 *, 8) = (f32) M2C_FIELD(phi_r10_5, f32 *, 8);
        }
        temp_r4 = M2C_FIELD(arg0, u8 *, 0x4A);
        if (temp_r4 != 0) {
            phi_r0_2 = arg0 + ((temp_r4 * 4) & 0x3FC);
        } else {
            phi_r0_2 = 0U;
        }
        if (phi_r0_2 != 0U) {
            if (temp_r4 != 0) {
                phi_r4_2 = arg0 + ((temp_r4 * 4) & 0x3FC);
            } else {
                phi_r4_2 = 0;
            }
            temp_r10_2 = (void *) (phi_r4_2 + (phi_r9 * 6));
            if (arg2 != 0) {
                phi_r4_4 = (s32 *) arg2;
            } else {
                phi_r4_4 = &sp8;
            }
            if (arg2 != 0) {
                phi_r4_3 = (s32 *) arg2;
            } else {
                phi_r4_3 = &sp8;
            }
            if (arg2 != 0) {

            } else {
                phi_r5 = &sp8;
            }
            M2C_FIELD(temp_r10_2, s16 *, 0) = (s16) *phi_r5;
            M2C_FIELD(temp_r10_2, s16 *, 2) = (s16) M2C_FIELD(phi_r4_3, s16 *, 2);
            M2C_FIELD(temp_r10_2, s16 *, 4) = (s16) M2C_FIELD(phi_r4_4, s16 *, 4);
        }
    }
    temp_r4_2 = M2C_FIELD(arg0, u8 *, 0x4B);
    if (temp_r4_2 != 0) {
        phi_r0_3 = arg0 + ((temp_r4_2 * 4) & 0x3FC);
    } else {
        phi_r0_3 = 0U;
    }
    if (phi_r0_3 != 0U) {
        if (temp_r4_2 != 0) {
            phi_r4_5 = arg0 + ((temp_r4_2 * 4) & 0x3FC);
        } else {
            phi_r4_5 = 0;
        }
        M2C_FIELD(phi_r4_5 + (phi_r9 * 4), M2C_UNK *, 0) = farg0;
    }
    temp_r4_3 = M2C_FIELD(arg0, u8 *, 0x4C);
    if (temp_r4_3 != 0) {
        phi_r0_4 = arg0 + ((temp_r4_3 * 4) & 0x3FC);
    } else {
        phi_r0_4 = 0U;
    }
    if (phi_r0_4 != 0U) {
        if (temp_r4_3 != 0) {
            phi_r4_6 = arg0 + ((temp_r4_3 * 4) & 0x3FC);
        } else {
            phi_r4_6 = 0;
        }
        M2C_FIELD(phi_r4_6 + (phi_r9 * 4), M2C_UNK *, 0) = arg3;
    }
    temp_r4_4 = M2C_FIELD(arg0, u8 *, 0x4D);
    if (temp_r4_4 != 0) {
        phi_r0_5 = arg0 + ((temp_r4_4 * 4) & 0x3FC);
    } else {
        phi_r0_5 = 0U;
    }
    if (phi_r0_5 != 0U) {
        if (temp_r4_4 != 0) {
            phi_r5_2 = arg0 + ((temp_r4_4 * 4) & 0x3FC);
        } else {
            phi_r5_2 = 0;
        }
        temp_r5 = (void *) (phi_r5_2 + (phi_r9 * 4));
        M2C_FIELD(temp_r5, u8 *, 0) = (u8) M2C_FIELD(arg4, u8 *, 0);
        M2C_FIELD(temp_r5, u8 *, 1) = (u8) M2C_FIELD(arg4, u8 *, 1);
        M2C_FIELD(temp_r5, u8 *, 2) = (u8) M2C_FIELD(arg4, u8 *, 2);
        M2C_FIELD(temp_r5, u8 *, 3) = (u8) M2C_FIELD(arg4, u8 *, 3);
    }
    temp_r4_5 = M2C_FIELD(arg0, u8 *, 0x4E);
    if (temp_r4_5 != 0) {
        phi_r0_6 = arg0 + ((temp_r4_5 * 4) & 0x3FC);
    } else {
        phi_r0_6 = 0U;
    }
    if (phi_r0_6 != 0U) {
        if (arg5 != 0) {
            phi_r5_3 = M2C_FIELD(arg5, M2C_UNK *, 0);
        } else {
            phi_r5_3 = -1;
        }
        if (temp_r4_5 != 0) {
            phi_r4_7 = arg0 + ((temp_r4_5 * 4) & 0x3FC);
        } else {
            phi_r4_7 = 0;
        }
        temp_r4_6 = (void *) (phi_r4_7 + (phi_r9 * 8));
        M2C_FIELD(temp_r4_6, u32 *, 0) = arg5;
        M2C_FIELD(temp_r4_6, s32 *, 4) = phi_r5_3;
    }
    temp_r4_7 = M2C_FIELD(arg0, u8 *, 0x4F);
    if (temp_r4_7 != 0) {
        phi_r0_7 = arg0 + ((temp_r4_7 * 4) & 0x3FC);
    } else {
        phi_r0_7 = 0U;
    }
    if (phi_r0_7 != 0U) {
        if (temp_r4_7 != 0) {
            phi_r3 = arg0 + ((temp_r4_7 * 4) & 0x3FC);
        } else {
            phi_r3 = 0;
        }
        M2C_FIELD(phi_r3 + (phi_r9 * 4), M2C_UNK *, 0) = lbl_80389800;
    }
    return (u32) phi_r9;
}
