#include "types.h"

M2C_UNK fn_80160030(u32);                           /* extern */
M2C_UNK memcpy(void *, u32, M2C_UNK);               /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A3050;
extern u32 lbl_80385CA4;

s32 fn_8001F344(void) {
    memcpy((u8 *)&lbl_802A3050 + 0x618, lbl_80385CA4, 0x1428);
    if ((u32) lbl_80385CA4 != 0U) {
        fn_80160030(lbl_80385CA4);
        lbl_80385CA4 = 0U;
    }
    return 0;
}
