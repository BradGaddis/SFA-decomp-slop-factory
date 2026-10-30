#include "types.h"

extern u8 lbl_802E1740[];
extern u32 lbl_803867C0;
extern u32 lbl_803867C4;

u8* fn_80146850(void) {
    u8* p;

    p = lbl_802E1740 + lbl_803867C0 * 0x300;
    lbl_803867C0 = lbl_803867C0 + 1;
    lbl_803867C0 = lbl_803867C0 % 2;
    lbl_803867C4 = (u32)(lbl_802E1740 + lbl_803867C0 * 0x300);
    return p;
}
