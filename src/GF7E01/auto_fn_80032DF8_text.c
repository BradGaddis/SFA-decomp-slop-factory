#include "types.h"

__declspec(section ".data") extern u8 lbl_802A6620;
__declspec(section ".data") extern u8 lbl_802B21A0;
__declspec(section ".data") extern u8 lbl_802B2900;
void fn_80025F60(u32, void *, void *);
u8 *fn_8003D1D4(u8 *, u32, s32, u32);
void fn_80032DD8(void);

u8 *fn_80032DF8(u32 arg0) {
    u8 *p;

    fn_80025F60(300, &lbl_802A6620, &lbl_802B21A0);
    p = fn_8003D1D4(&lbl_802B2900, arg0, -1, 0x400);
    if (p != 0) {
        M2C_FIELD(p, s32 *, 0x20) = 0;
        M2C_FIELD(p, void **, 0x24) = (void *) fn_80032DD8;
    }
    return p;
}
