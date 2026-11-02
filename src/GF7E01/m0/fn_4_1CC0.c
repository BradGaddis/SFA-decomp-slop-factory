#include "types.h"

extern void fn_4_1DE4();
__declspec(section ".data") extern M2C_UNK lbl_4_data_8;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_4_1CC0(void *arg0) {
    s32 temp_r0;
    s32 temp_r5;
    u32 temp_r3;

    if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1)) {
        temp_r0 = M2C_FIELD(arg0, s32 *, 0x34);
        switch (temp_r0) {                          /* irregular */
        case 0:
            M2C_FIELD(arg0, f32 *, 0x3C) = (f32) (M2C_FIELD(arg0, f32 *, 0x3C) - lbl_80385B08);
            temp_r5 = M2C_FIELD(arg0, s32 *, 0x38);
            if ((f32) temp_r5 > M2C_FIELD(arg0, f32 *, 0x3C)) {
                temp_r3 = fn_80058D40((u32) arg0, (u32) ((u8 *)&lbl_4_data_8 + (temp_r5 << 5)), 1U, 0x01020004U, 0xA0U);
                if (temp_r3 != 0) {
                    M2C_FIELD(temp_r3, s32 *, 0x90) = (s32) M2C_FIELD(arg0, s32 *, 0x38);
                    M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *)(&fn_4_1DE4);
                }
                M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) - 1);
            }
            if ((s32) M2C_FIELD(arg0, s32 *, 0x38) < 0) {
                M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
                return;
            }
            break;
        case 1:
            if ((u16) M2C_FIELD(arg0, u16 *, 8) == 0) {
                fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
            }
            break;
        }
    }
}
