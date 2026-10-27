#include "types.h"

M2C_UNK fn_801FA8E4();                     /* extern */
__declspec(section ".data") extern s8 lbl_802CFEA0;
__declspec(section ".data") extern s8 lbl_802CFEC0;
extern s32 lbl_80385FDC;
extern s32 lbl_80385FE0;
extern f32 lbl_80385FE4;

void fn_800A08EC(s32 arg0, u32 arg1, u32 arg2, s32 arg3, f32 farg0) {
    lbl_80385FDC = arg0;
    if (arg1 != 0U) {
        fn_801FA8E4(&lbl_802CFEA0);
    } else {
        lbl_802CFEA0 = 0;
    }
    if (arg2 != 0U) {
        fn_801FA8E4(&lbl_802CFEC0, arg2);
    } else {
        lbl_802CFEC0 = 0;
    }
    lbl_80385FE0 = arg3;
    lbl_80385FE4 = farg0;
}
