#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B3A70;
extern f32 lbl_80385B00;
extern const f32 lbl_80387DA4;

s32 fn_80066F38(void *arg0, s32 arg1) {
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    s32 temp_r5;
    void *temp_r4;
    void *temp_r4_2;
    void *temp_r5_2;
    void *temp_r6;

    if ((arg1 < 0) || (arg1 >= 0x200) || (temp_r5 = arg1 * 0x24, (((u32) *((u32 *)((u8 *)&lbl_802B3A70) + arg1 * 9) == 0U) != 0))) {
        M2C_FIELD(arg0, f32 *, 0) = (f32) lbl_80387DA4;
        M2C_FIELD(arg0, f32 *, 4) = (f32) lbl_80387DA4;
        M2C_FIELD(arg0, f32 *, 8) = (f32) lbl_80387DA4;
        return -1;
    }
    temp_r4 = (u8 *)&lbl_802B3A70 + temp_r5;
    temp_r5_2 = M2C_FIELD(temp_r4, void **, 0x14);
    if (temp_r5_2 == NULL) {
        M2C_FIELD(arg0, f32 *, 0) = (f32) lbl_80387DA4;
        M2C_FIELD(arg0, f32 *, 4) = (f32) lbl_80387DA4;
        M2C_FIELD(arg0, f32 *, 8) = (f32) lbl_80387DA4;
        return 0;
    }
    temp_r6 = M2C_FIELD(temp_r4, void **, 4);
    temp_f0 = lbl_80385B00 * M2C_FIELD(temp_r5_2, f32 *, 0);
    temp_f1 = lbl_80385B00 * M2C_FIELD(temp_r5_2, f32 *, 4);
    temp_f2 = lbl_80385B00 * M2C_FIELD(temp_r5_2, f32 *, 8);
    if (temp_r6 != NULL) {
        M2C_FIELD(arg0, f32 *, 0) = (f32) ((temp_f2 * M2C_FIELD(temp_r6, f32 *, 0x18)) + ((temp_f0 * M2C_FIELD(temp_r6, f32 *, 0)) + (temp_f1 * M2C_FIELD(temp_r6, f32 *, 0xC))));
        M2C_FIELD(arg0, f32 *, 4) = (f32) ((temp_f2 * M2C_FIELD(temp_r6, f32 *, 0x1C)) + ((temp_f0 * M2C_FIELD(temp_r6, f32 *, 4)) + (temp_f1 * M2C_FIELD(temp_r6, f32 *, 0x10))));
        M2C_FIELD(arg0, f32 *, 8) = (f32) ((temp_f2 * M2C_FIELD(temp_r6, f32 *, 0x20)) + ((temp_f0 * M2C_FIELD(temp_r6, f32 *, 8)) + (temp_f1 * M2C_FIELD(temp_r6, f32 *, 0x14))));
    } else {
        temp_r4_2 = M2C_FIELD(temp_r4, void **, 8);
        if (temp_r4_2 != NULL) {
            M2C_FIELD(arg0, f32 *, 0) = (f32) ((temp_f2 * M2C_FIELD(temp_r4_2, f32 *, 0x20)) + ((temp_f0 * M2C_FIELD(temp_r4_2, f32 *, 0)) + (temp_f1 * M2C_FIELD(temp_r4_2, f32 *, 0x10))));
            M2C_FIELD(arg0, f32 *, 4) = (f32) ((temp_f2 * M2C_FIELD(temp_r4_2, f32 *, 0x24)) + ((temp_f0 * M2C_FIELD(temp_r4_2, f32 *, 4)) + (temp_f1 * M2C_FIELD(temp_r4_2, f32 *, 0x14))));
            M2C_FIELD(arg0, f32 *, 8) = (f32) ((temp_f2 * M2C_FIELD(temp_r4_2, f32 *, 0x28)) + ((temp_f0 * M2C_FIELD(temp_r4_2, f32 *, 8)) + (temp_f1 * M2C_FIELD(temp_r4_2, f32 *, 0x18))));
        } else {
            M2C_FIELD(arg0, f32 *, 0) = temp_f0;
            M2C_FIELD(arg0, f32 *, 4) = temp_f1;
            M2C_FIELD(arg0, f32 *, 8) = temp_f2;
        }
    }
    return 0;
}
