#include "types.h"

extern M2C_UNK fn_8001475C();                      /* extern */
extern f32 fn_80014854();                               /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802C4410;
extern s32 lbl_80385F40;
extern const f32 lbl_8038864C;
extern const f32 lbl_80388658;

u32 fn_80094DE8(u8 *arg0, u8 *arg1) {
    s16 temp_r3;
    s32 temp_r30;
    s32 temp_r30_2;
    s32 temp_r30_3;
    s32 temp_r30_4;
    s32 temp_ret;
    u8 *phi_r29;
    u8 *temp_r31;
    s32 phi_r30;
    s32 phi_r30_2;
    s32 phi_r30_3;
    u8 *phi_r29_2;
    s32 phi_r30_4;
    s16 phi_r7_2;
    u8 *phi_r3;
    s32 phi_r28;
    u8 temp_r4;
    f32 phi_f1;
    s32 phi_r28_2;
    s32 phi_r7;

    phi_r3 = arg0;
    if ((u32) arg0 == 0U) {
        return 0U;
    }
    if ((u32) arg1 == 0U) {
        return 0U;
    }
  phi_r30_4 = lbl_80385F40;
     phi_r7 = 0;
    if ((s8) M2C_FIELD(((u8 *)&lbl_802C4410 + (lbl_80385F40 * 0x148C)), u8 *, 0x1488) != 0) {
  phi_r30 = temp_r30;
         temp_r30 = lbl_80385F40 + 1;
        phi_r30_4 = temp_r30;
        if (temp_r30 >= 4) {
            phi_r30 = 0;
            phi_r30_4 = 0;
        }
        phi_r7 = 1;
        if ((s8) M2C_FIELD(((u8 *)&lbl_802C4410 + (phi_r30 * 0x148C)), u8 *, 0x1488) != 0) {
            temp_r30_2 = phi_r30 + 1;
            phi_r30_2 = temp_r30_2;
            phi_r30_4 = temp_r30_2;
            if (temp_r30_2 >= 4) {
                phi_r30_2 = 0;
                phi_r30_4 = 0;
            }
            phi_r7 = 2;
            if ((s8) M2C_FIELD(((u8 *)&lbl_802C4410 + (phi_r30_2 * 0x148C)), u8 *, 0x1488) != 0) {
                temp_r30_3 = phi_r30_2 + 1;
                phi_r30_3 = temp_r30_3;
                phi_r30_4 = temp_r30_3;
                if (temp_r30_3 >= 4) {
                    phi_r30_3 = 0;
                    phi_r30_4 = 0;
                }
                phi_r7 = 3;
                if ((s8) M2C_FIELD(((u8 *)&lbl_802C4410 + (phi_r30_3 * 0x148C)), u8 *, 0x1488) != 0) {
                    temp_r30_4 = phi_r30_3 + 1;
                    phi_r30_4 = temp_r30_4;
                    if (4 <= temp_r30_4) {
                        phi_r30_4 = 0;
                    }
                    phi_r7 = 4;
                }
            }
        }
    }
    if (phi_r7 < 4) {
        temp_r31 = (u8 *)&lbl_802C4410 + (phi_r30_4 * 0x148C);
        M2C_FIELD(temp_r31, s16 *, 6) = 0;
        M2C_FIELD(temp_r31, s16 *, 8) = 0;
        M2C_FIELD(temp_r31, s16 *, 0xA) = 0;
        M2C_FIELD(temp_r31, s16 *, 0xC) = 0;
        M2C_FIELD(temp_r31, f32 *, 0x18) = (f32) lbl_80388658;
        M2C_FIELD(temp_r31, f32 *, 0x1C) = (f32) lbl_80388658;
        M2C_FIELD(temp_r31, f32 *, 0x10) = (f32) lbl_8038864C;
        M2C_FIELD(temp_r31, f32 *, 0x14) = (f32) lbl_80388658;
        M2C_FIELD(temp_r31, s8 *, 0x20) = 0;
        M2C_FIELD(temp_r31, s8 *, 0x21) = 0;
        M2C_FIELD(temp_r31, s8 *, 0x22) = 0;
        M2C_FIELD(temp_r31, s8 *, 0x23) = 0;
        M2C_FIELD(temp_r31, s8 *, 0x1488) = 1;
        M2C_FIELD(temp_r31, u32 *, 0) = (u32) arg1;
        phi_r7_2 = 0;
        phi_f1 = lbl_80388658;
        if (arg0 != 0) {
loop_21:
            if (phi_r7_2 < 0x24) {
                temp_r4 = *phi_r3;
                if ((s8) temp_r4 != -2) {
                    *(temp_r31 + (phi_r7_2 + 0x24)) = temp_r4;
                    phi_r7_2 += 1;
                    phi_r3 += 1;
                    goto loop_21;
                }
            }
            M2C_FIELD((temp_r31 + phi_r7_2), s8 *, 0x24) = -2;
            M2C_FIELD(temp_r31, s16 *, 4) = phi_r7_2;
        } else {
            temp_ret = fn_80092D7C(temp_r31, (s32) M2C_FIELD(arg1, M2C_UNK *, 0));
            M2C_FIELD(temp_r31, s16 *, 4) = temp_ret;
            phi_f1 = (*( f32 *)(void *)&(temp_ret));
        }
        phi_r28 = 0;
        phi_r29 = temp_r31;
loop_27:
        if (phi_r28 < (s16) M2C_FIELD(temp_r31, s16 *, 4)) {
            phi_r28 += 1;
            phi_r29 += 0x30;
            /* add `extern f32 fn_80014854(s32);` at file scope if retail shows a bare `bl` with no conversion */
            phi_f1 = fn_80014854(phi_r29 + 0x48);
            goto loop_27;
        }
        if ((temp_r31 != NULL) && ((u32) M2C_FIELD(temp_r31, u32 *, 0) != 0)) {
            M2C_FIELD(temp_r31, s16 *, 6) = 0;
            M2C_FIELD(temp_r31, s16 *, 8) = 0;
            M2C_FIELD(temp_r31, s16 *, 0xA) = 0;
            M2C_FIELD(temp_r31, s16 *, 0xC) = 0;
            M2C_FIELD(temp_r31, f32 *, 0x18) = (f32) lbl_80388658;
            M2C_FIELD(temp_r31, f32 *, 0x1C) = (f32) lbl_80388658;
            M2C_FIELD(temp_r31, f32 *, 0x10) = (f32) lbl_8038864C;
            M2C_FIELD(temp_r31, f32 *, 0x14) = (f32) lbl_80388658;
            M2C_FIELD(temp_r31, s8 *, 0x20) = 0;
            M2C_FIELD(temp_r31, s8 *, 0x21) = 0;
            M2C_FIELD(temp_r31, s8 *, 0x22) = 0;
            M2C_FIELD(temp_r31, s8 *, 0x23) = 0;
            temp_r3 = (short) (*M2C_FIELD(temp_r31, u8 ***, 0));
            phi_f1 = lbl_80388658;
            if ((temp_r3 >= 0) && (temp_r3 < 0x610)) {
                M2C_FIELD(temp_r31, s8 *, 0x20) = 0;
                M2C_FIELD(temp_r31, s8 *, 0x21) = 1;
                M2C_FIELD(temp_r31, s16 *, 6) = 0;
                M2C_FIELD(temp_r31, s16 *, 8) = 0;
                M2C_FIELD(temp_r31, s16 *, 0xA) = temp_r3;
                M2C_FIELD(temp_r31, s16 *, 0xC) = temp_r3;
                M2C_FIELD(temp_r31, f32 *, 0x18) = (f32) lbl_80388658;
                M2C_FIELD(temp_r31, f32 *, 0x1C) = (f32) lbl_80388658;
            }
        }
        fn_80093638((u32) temp_r31, phi_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        phi_r28_2 = 0;
        phi_r29_2 = temp_r31;
loop_35:
        if (phi_r28_2 < (s16) M2C_FIELD(temp_r31, s16 *, 4)) {
            fn_8001475C(phi_r29_2 + 0x48, phi_r29_2 + 0x708);
            phi_r28_2 += 1;
            phi_r29_2 += 0x30;
            goto loop_35;
        }
        lbl_80385F40 = phi_r30_4;
        return (u32) temp_r31;
    }
    return 0U;
}
