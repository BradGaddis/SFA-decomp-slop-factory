#include "types.h"

M2C_UNK fn_800A03A4(u32, M2C_UNK *, M2C_UNK *, s32, f32); /* extern */
s32 fn_800A16AC();                                  /* extern */
M2C_UNK fn_800A16B4(s32);                           /* extern */
s32 fn_800A6EBC();                                  /* extern */
M2C_UNK fn_800A6ECC(s32);                           /* extern */
s32 fn_800A8D4C();                                  /* extern */
M2C_UNK fn_800A8D5C(s32);                           /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802CFEA0;
__declspec(section ".data") extern M2C_UNK lbl_802CFEC0;
extern u32 lbl_80385FDC;
extern s32 lbl_80385FE0;
extern f32 lbl_80385FE4;

void fn_800A0838(void) {
    s32 temp_r31;
    s32 temp_r30;
    s32 temp_r29;

    if ((u32) lbl_80385FDC != 0U) {
        temp_r31 = fn_800A8D4C();
        temp_r30 = fn_800A6EBC();
        temp_r29 = fn_800A16AC();
        fn_800A8D5C(1);
        fn_800A6ECC(1);
        fn_800A8D5C(1);
        fn_800A16B4(1);
        fn_800A03A4(lbl_80385FDC, &lbl_802CFEA0, &lbl_802CFEC0, lbl_80385FE0, lbl_80385FE4);
        fn_800A8D5C(temp_r31);
        fn_800A6ECC(temp_r30);
        fn_800A16B4(temp_r29);
    }
}
