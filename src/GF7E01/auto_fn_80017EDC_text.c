#include "types.h"

u32 fn_8015FFD4(M2C_UNK);                           /* extern */
M2C_UNK fn_801800C4(M2C_UNK *, void *, void *);     /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80222030;
extern u32 lbl_80385B74;
extern s32 lbl_80385B78;
extern s32 lbl_80385B7C;
extern s32 lbl_80385BD8;
extern u32 lbl_80385BDC;
extern s32 lbl_80385BE0;
extern s32 lbl_80385BE4;
extern s32 lbl_80385BE8;
extern s32 lbl_80385BEC;
extern s32 lbl_80385BF0;

s32 fn_80017EDC(void) {
    lbl_80385BD8 = 0;
    lbl_80385BE8 = 0;
    fn_801800C4(&lbl_80222030, (u8 *)&lbl_80222030 + 0xC, (u8 *)&lbl_80222030 + 0x18);
    lbl_80385BE4 = 0;
    lbl_80385BF0 = 0;
    lbl_80385BE0 = 0x4CC000;
    if (((u32) lbl_80385B74 != 0U) && ((s32) (lbl_80385B7C - lbl_80385B78) >= 0x4CC000)) {
        lbl_80385BDC = lbl_80385B74 + lbl_80385B78;
        lbl_80385B78 += 0x4CC000;
    } else {
        lbl_80385BDC = fn_8015FFD4(0x4CC000);
    }
    lbl_80385BEC = 0;
    if ((u32) lbl_80385BDC == 0U) {
        return -1;
    }
    return 0;
}
