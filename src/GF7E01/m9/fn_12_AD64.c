#include "types.h"

__declspec(section ".data") extern f32 lbl_12_rodata_578;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

extern u32 fn_80122B14(u32);
void fn_12_AD64(u32 arg0) {
    s16 temp_r3;
    u16 temp_r3_2;

    if ((fn_80122B14(arg0) != 0) && ((s32) M2C_FIELD(arg0, u8 *, 0xFE) == 1)) {
        if (M2C_FIELD(arg0, u8 *, 0x1C7) & 1) {
            M2C_FIELD(arg0, s16 *, 0x1DE) *= -1;
        }
        M2C_FIELD(arg0, s16 *, 0x1DE) = (s16) ((lbl_12_rodata_578 * lbl_80385B08) + (f32) M2C_FIELD(arg0, s16 *, 0x1DE));
        temp_r3 = M2C_FIELD(arg0, s16 *, 0x1DE);
        if (temp_r3 >= 0x1000) {
            if (M2C_FIELD(arg0, u8 *, 0x1C7) & 1) {
                M2C_FIELD(arg0, s16 *, 0x1DE) *= -1;
            }
            M2C_FIELD(arg0, u8 *, 0x1C7) = (u8) (M2C_FIELD(arg0, u8 *, 0x1C7) + 1);
        } else if (M2C_FIELD(arg0, u8 *, 0x1C7) & 1) {
            M2C_FIELD(arg0, s16 *, 0x1DE) *= -1;
        }
    }
    temp_r3_2 = M2C_FIELD(arg0, u16 *, 0x100);
    if (temp_r3_2 & 0x4000) {
        if (temp_r3_2 & 0x2000) {
            fn_80123D9C(arg0 + 0x80, M2C_FIELD(arg0, u32 *, 0xA8), 0x39U, 0x230U);
            fn_80121C0C(arg0 + 0x80, arg0 + 0x110, 2U);
            M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) & 0xFFFFDFFF);
            return;
        }
        fn_8003CFD0((u32) &lbl_802B2900, arg0);
    }
}
