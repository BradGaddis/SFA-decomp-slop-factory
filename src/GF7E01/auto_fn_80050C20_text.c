#include "types.h"

M2C_UNK fn_800421E4(u8, M2C_UNK, M2C_UNK, f32);     /* extern */
M2C_UNK fn_8012632C(M2C_UNK, M2C_UNK);                       /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern f32 lbl_80385B08;
extern const f32 lbl_8038780C;
extern const f32 lbl_8038782C;
extern f32 lbl_80387838;

void fn_80050C20(void *arg0) {
    u8 temp_r3;
    f32 temp_f1;

    M2C_FIELD(arg0, f32 *, 0x338) = (f32) (M2C_FIELD(arg0, f32 *, 0x338) - lbl_80385B08);
    if ((u32) M2C_FIELD(arg0, u32 *, 0x128) != 0U) {
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) > 4U) {
            if ((u8) M2C_FIELD(arg0, u8 *, 0x334) == 0) {
                M2C_FIELD(arg0, u8 *, 0x334) = 2U;
            }
            if (M2C_FIELD(arg0, u16 *, 0x132) & 0x20) {
                temp_r3 = M2C_FIELD(arg0, u8 *, 0x334);
                if (temp_r3 < 3U) {
                    M2C_FIELD(arg0, u8 *, 0x334) = (u8) (temp_r3 + 1);
                    if (M2C_FIELD(arg0, f32 *, 0x2E4) > lbl_8038780C) {
                        M2C_FIELD(arg0, u8 *, 0x334) = 2U;
                    } else if ((u8) M2C_FIELD(arg0, u8 *, 0x334) == 3) {
                        M2C_FIELD(arg0, f32 *, 0x338) = (f32) lbl_80387838;
                        temp_f1 = M2C_FIELD(arg0, f32 *, 0x338);
                        M2C_FIELD(arg0, s8 *, 0x336) = 1;
                        fn_800421E4(M2C_FIELD(arg0, u8 *, 0xE6), 1, 2, temp_f1);
                        M2C_FIELD(arg0, s8 *, 0x3D0) = 1;
                        if ((u8) M2C_FIELD(arg0, u8 *, 0xE6) < 4U) {
                            fn_8012632C(M2C_FIELD(arg0, u8 *, 0xE6), 1);
                        }
                    }
                } else {
                    M2C_FIELD(arg0, u8 *, 0x334) = 2U;
                }
            }
            if ((u8) M2C_FIELD(arg0, u8 *, 0x12C) == 1) {
                if (M2C_FIELD(arg0, f32 *, 0x140) < lbl_8038782C) {
                    M2C_FIELD(arg0, u8 *, 0x335) = 0U;
                    if ((u8) M2C_FIELD(arg0, u8 *, 0x334) == 1) {
                        M2C_FIELD(arg0, u8 *, 0x334) = 2U;
                    }
                } else if ((M2C_FIELD(arg0, f32 *, 0x330) > lbl_8038780C) && ((u8) M2C_FIELD(arg0, u8 *, 0x335) == 0)) {
                    M2C_FIELD(arg0, u8 *, 0x334) = 1U;
                }
            } else if (M2C_FIELD(arg0, u16 *, 0x132) & 0x400) {
                M2C_FIELD(arg0, u8 *, 0x334) = 1U;
            }
        } else {
            M2C_FIELD(arg0, u8 *, 0x334) = 0U;
        }
    } else {
        M2C_FIELD(arg0, u8 *, 0x334) = 2U;
    }
}
