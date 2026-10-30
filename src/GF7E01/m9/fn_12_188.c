#include "types.h"

extern u8 lbl_802A2B60[];
extern u8 lbl_802B2900[];
__declspec(section ".data") extern u32 lbl_12_bss_0;
__declspec(section ".data") extern u32 lbl_80385AF4;
__declspec(section ".data") extern u32 lbl_80385D60;
extern void *fn_8003D1D4(void *, s32, s32, s32);
extern void fn_80177900(s32, s32);
extern void fn_801263D0(s32, u8);
extern void memset(void *, s32, u32);
extern void fn_12_DF4(void *);
extern void fn_12_288(void);
extern void fn_12_2D0(void);
extern void fn_12_330(void);

void fn_12_188(s32 arg0) {
    u8 *p;

    lbl_80385AF4 = 0x3C;
    lbl_12_bss_0 = 0;
    memset(lbl_802A2B60 + 0x174, 0, 4);
    fn_80177900(3, 1);
    *(u32 *) (lbl_802A2B60 + 0x178) = 0;
    *(u8 *) (lbl_802A2B60 + 0x14C) = 0;
    lbl_80385D60 = 0;
    p = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x4C);
    if (p != 0) {
        fn_801263D0(0, *(u8 *) (lbl_802A2B60 + 0x125));
        *(u32 *) (p + 0x40) = 0;
        *(u32 *) (p + 0x44) = 0;
        *(u32 *) (p + 0x48) = 0;
        *(void **) (p + 0x20) = (void *) fn_12_330;
        *(void **) (p + 0x24) = (void *) fn_12_2D0;
        *(void **) (p + 0x28) = (void *) fn_12_288;
        fn_12_DF4(p);
        *(u32 *) (p + 0x34) = 0;
        *(u32 *) (p + 0x38) = 0;
    }
}
