#include "types.h"

extern void fn_800575CC();
__declspec(section ".data") extern M2C_UNK lbl_8020A518;
__declspec(section ".data") extern M2C_UNK lbl_802B2C60;
extern u32 lbl_80385D70;
extern void fn_80160030(u32);
extern u32 fn_801F7320(u32, u32, s32, ...);
extern u32 fn_80057D18(void *, u32, u32, void *);

void fn_8005753C(s32 arg0) {
    if (lbl_80385D70 != 0) {
        fn_80160030(lbl_80385D70);
        lbl_80385D70 = 0;
    }
    if (arg0 >= 0 && arg0 < 0x12) {
        fn_801F7320((u32) &lbl_802B2C60, (u32) &lbl_8020A518, arg0);
        lbl_80385D70 = fn_80057D18((void *) &lbl_802B2C60, 0, 0, (void *) &fn_800575CC);
    }
}
