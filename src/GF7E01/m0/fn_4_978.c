#include "types.h"

__declspec(section ".data") extern u8 lbl_802B2900;

extern void fn_8003CE84(void *, u32);
extern void fn_8003CFD0(void *, u32);

void fn_4_978(u8 *self) {
    fn_8003CE84(&lbl_802B2900, *(u32 *)(self + 0x40));
    fn_8003CFD0(&lbl_802B2900, *(u32 *)(self + 0x40));
}
