#include "types.h"

__declspec(section ".data") extern u8 lbl_802A2B60[];
__declspec(section ".data") extern u8 lbl_802B2900;

extern void fn_80177900(s32, s32);
extern void fn_8003CE84(void *, u8 *);
extern void fn_8003CFD0(void *, u8 *);

void fn_4_1610(u8 *self) {
    u16 v;

    if (*(u32 *)(self + 0x38) == 0) {
        return;
    }
    v = *(u16 *)(lbl_802A2B60 + 0x148);
    if (v & 0x100) {
        return;
    }
    *(u16 *)(lbl_802A2B60 + 0x148) = v & 0xFFFE;
    fn_80177900(3, 1);
    fn_8003CE84(&lbl_802B2900, self);
    fn_8003CFD0(&lbl_802B2900, self);
}
