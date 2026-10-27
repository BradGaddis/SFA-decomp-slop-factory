#include "types.h"

M2C_UNK fn_800A2124(s32);                           /* extern */
u64 fn_80135BAC(M2C_UNK *);                         /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802995B0;
extern u32 lbl_80385B38;
extern s32 lbl_80385B3C;

void fn_8000DDC8(s32 *arg0) {
    s32 temp_r3;

    if ((u32) lbl_80385B38 != 0U) {
        temp_r3 = (u32) fn_80135BAC(&lbl_802995B0) - lbl_80385B3C;
        *arg0 = temp_r3;
        lbl_80385B38 = 0U;
        fn_800A2124(temp_r3);
    }
}
