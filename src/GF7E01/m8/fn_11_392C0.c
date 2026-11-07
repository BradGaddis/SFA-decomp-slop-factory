#include "types.h"

void *fn_11_34440(u8, s16);                         /* extern */
M2C_UNK fn_11_35784(s16, u8, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_1530;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;
extern s32 lbl_80386450;

void fn_11_392C0(void *arg0) {
    s32 var_r3;
    void *temp_r29;
    void *temp_r31;
    void *temp_r3;
    void *temp_r4;

    temp_r31 = M2C_FIELD(arg0, void **, 0x3C);
    temp_r29 = fn_11_34440(M2C_FIELD(temp_r31, u8 *, 0xE), M2C_FIELD(temp_r31, s16 *, 0xA));
    var_r3 = 0;
    M2C_FIELD(arg0, f32 *, 0x38) = (f32) (M2C_FIELD(arg0, f32 *, 0x38) - lbl_80385B08);
    if (M2C_FIELD(arg0, f32 *, 0x38) < lbl_11_rodata_1530) {
        var_r3 = 1;
    } else if (M2C_FIELD(temp_r29, u8 *, 6) & 1) {
        var_r3 = 1;
    }
    if (var_r3 == 1) {
        fn_11_35784(M2C_FIELD(temp_r31, s16 *, 0xA), M2C_FIELD(temp_r31, u8 *, 0xE), 4, 1, 0);
        if (M2C_FIELD(temp_r29, u8 *, 4) & 0x40) {
            temp_r4 = (void *)(lbl_80386450 + (M2C_FIELD(temp_r31, s16 *, 8) * 2));
            M2C_FIELD(temp_r4, s16 *, 0xE8) = (s16) (M2C_FIELD(temp_r4, s16 *, 0xE8) - 1);
            temp_r3 = (void *)(lbl_80386450 + (M2C_FIELD(temp_r31, s16 *, 8) * 2));
            if (M2C_FIELD(temp_r3, s16 *, 0xE8) < 0) {
                M2C_FIELD(temp_r3, s16 *, 0xE8) = 0;
            }
        }
        fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
        fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    }
}
