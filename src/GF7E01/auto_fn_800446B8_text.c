#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8020A4E8;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern s32 lbl_802273E0[];
__declspec(section ".data") extern M2C_UNK lbl_802B2B18;
extern u32 lbl_80385D58;
extern void fn_80160030(u32);
extern u32 fn_801F7320(u32, u32, s32, s32, ...);
extern u32 fn_80057D18(void *, u32, u32, u32);

void fn_800446B8(s32 arg0) {
    if (lbl_80385D58 != 0) {
        fn_80160030(lbl_80385D58);
        lbl_80385D58 = 0;
    }
    if (arg0 >= 0 && arg0 < 0x12) {
        fn_801F7320((u32) &lbl_802B2B18, (u32) &lbl_8020A4E8, arg0, lbl_802273E0[(s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x14D) > 2 ? 2 : (s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x14D)]);
        lbl_80385D58 = fn_80057D18((void *) &lbl_802B2B18, 0, 0, 0);
    }
}
