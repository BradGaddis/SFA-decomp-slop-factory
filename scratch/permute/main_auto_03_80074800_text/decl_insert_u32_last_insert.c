#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8022B830;
__declspec(section ".data") extern M2C_UNK lbl_802BD1A0;
extern u32 lbl_80385EAC;

u32 fn_80074800(u32 arg0) {
    void *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r4;
    u8 *temp_r4_2;
    void *temp_r5;
    void *temp_r5_2;
    void *temp_r5_3;
    void *temp_r5_4;
    u32 b0;

    lbl_80385EAC = arg0;
    temp_r4 = (u8 *)&lbl_8022B830 + (arg0 * 0x10);
    temp_r5 = M2C_FIELD(temp_r4, void **, 0);
    if (temp_r5 != NULL) {
        M2C_FIELD(&lbl_802BD1A0, f32 *, 0) = (f32) M2C_FIELD(temp_r5, f32 *, 0xC);
        M2C_FIELD(&lbl_802BD1A0, f32 *, 4) = (f32) M2C_FIELD(temp_r5, f32 *, 0x10);
        M2C_FIELD(&lbl_802BD1A0, f32 *, 8) = (f32) M2C_FIELD(temp_r5, f32 *, 0x14);
    }
    temp_r5_2 = M2C_FIELD(temp_r4, void **, 4);
    temp_r4_2 = temp_r4 + 4;
    temp_r3_2 = (u8 *)&lbl_802BD1A0 + 0xC;
    if (temp_r5_2 != NULL) {
        M2C_FIELD(&lbl_802BD1A0, f32 *, 0xC) = (f32) M2C_FIELD(temp_r5_2, f32 *, 0xC);
        M2C_FIELD(temp_r3_2, f32 *, 4) = (f32) M2C_FIELD(temp_r5_2, f32 *, 0x10);
        M2C_FIELD(temp_r3_2, f32 *, 8) = (f32) M2C_FIELD(temp_r5_2, f32 *, 0x14);
    }
    temp_r5_3 = M2C_FIELD(temp_r4_2, void **, 4);
    temp_r3_3 = temp_r3_2 + 0xC;
    if (temp_r5_3 != NULL) {
        M2C_FIELD(temp_r3_2, f32 *, 0xC) = (f32) M2C_FIELD(temp_r5_3, f32 *, 0xC);
        M2C_FIELD(temp_r3_3, f32 *, 4) = (f32) M2C_FIELD(temp_r5_3, f32 *, 0x10);
        M2C_FIELD(temp_r3_3, f32 *, 8) = (f32) M2C_FIELD(temp_r5_3, f32 *, 0x14);
    }
    temp_r5_4 = M2C_FIELD((temp_r4_2 + 4), void **, 4);
    temp_r3 = temp_r3_3 + 0xC;
    if (temp_r5_4 != NULL) {
        M2C_FIELD(temp_r3_3, f32 *, 0xC) = (f32) M2C_FIELD(temp_r5_4, f32 *, 0xC);
        M2C_FIELD(temp_r3, f32 *, 4) = (f32) M2C_FIELD(temp_r5_4, f32 *, 0x10);
        M2C_FIELD(temp_r3, f32 *, 8) = (f32) M2C_FIELD(temp_r5_4, f32 *, 0x14);
        return (u32) temp_r3;
    }
    return (u32) temp_r3;
}
