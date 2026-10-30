#include "types.h"

extern void fn_8003CE84(void *, u32);
extern void fn_8003CFD0(void *, u32);
extern u8 lbl_802B2900[];

void fn_12_288(u8 *arg0) {
    fn_8003CE84(lbl_802B2900, *(u32 *) (arg0 + 0x44));
    fn_8003CFD0(lbl_802B2900, *(u32 *) (arg0 + 0x44));
}
