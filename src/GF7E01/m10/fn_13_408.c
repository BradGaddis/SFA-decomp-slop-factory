#include "types.h"

extern void fn_8003CE84(void *, s32);
extern void fn_8003CFD0(void *, s32);
extern u8 lbl_802B2900[];

void fn_13_408(u8 *p) {
    fn_8003CE84(lbl_802B2900, *(s32 *)(p + 0x44));
    fn_8003CFD0(lbl_802B2900, *(s32 *)(p + 0x44));
}
